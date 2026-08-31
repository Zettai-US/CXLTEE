#!/usr/bin/env python3
"""Fail closed unless PF1 exclusively owns the CXLTEE control aperture."""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_TOP = ROOT / "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv"
DEFAULT_WRAPPER = ROOT / "hardware_test_design/ed_top_wrapper_typ2.sv"
DEFAULT_QSF = ROOT / "hardware_test_design/cxltyp2_ed.qsf"


def require(pattern: str, text: str, message: str, failures: list[str]) -> None:
    if re.search(pattern, text, re.M | re.S) is None:
        failures.append(message)


def reject(pattern: str, text: str, message: str, failures: list[str]) -> None:
    if re.search(pattern, text, re.M | re.S) is not None:
        failures.append(message)


def validate(top: str, wrapper: str, qsf: str) -> list[str]:
    failures: list[str] = []
    for page, value in (("key", "000"), ("control", "001"), ("attest", "002")):
        require(
            rf"assign\s+pf1_bar_{page}_hit\s*=\s*!?\s*pf1_request_valid.*?"
            rf"ip2csr_avmm_address\[21:12\]\s*==\s*10'h{value}",
            top,
            f"PF1 {page} page must decode 10'h{value} from ip2csr_avmm_address",
            failures,
        )
    require(
        r"assign\s+pf1_bar_reserved\s*=\s*!\(pf1_bar_key_hit\s*\|\|\s*"
        r"pf1_bar_control_hit\s*\|\|\s*pf1_bar_attest_hit\s*\)",
        top,
        "PF1 must define a total reserved-page decode",
        failures,
    )
    require(
        r"assign\s+pf1_request_valid\s*=\s*!ip2csr_avmm_poison",
        top,
        "poisoned PF1 requests must be routed to the fail-closed response",
        failures,
    )
    for pattern, message in (
        (r"\.clk\s*\(\s*ip2csr_avmm_clk\s*\).*?\.rst_n\s*\(\s*ip2csr_avmm_rstn\s*\).*?u_key_install_mbox", "key mailbox must use the PF1 clock/reset"),
        (r"u_key_install_mbox\s*\(.*?\.avmm_write\s*\(\s*ip2csr_avmm_write\s*&&\s*pf1_bar_key_hit\s*\).*?\.avmm_read\s*\(\s*ip2csr_avmm_read\s*&&\s*pf1_bar_key_hit\s*\)", "key mailbox requests must come only from PF1"),
        (r"u_gpu_pull_window\s*\(.*?\.clk\s*\(\s*ip2csr_avmm_clk\s*\).*?\.avmm_write\s*\(\s*ip2csr_avmm_write\s*&&\s*pf1_bar_control_hit\s*\).*?\.avmm_read\s*\(\s*ip2csr_avmm_read\s*&&\s*pf1_bar_control_hit\s*\)", "control window requests must come only from PF1"),
        (r"u_attestation_cdc\s*\(.*?\.m_clk\s*\(\s*ip2csr_avmm_clk\s*\).*?\.m_read\s*\(\s*ip2csr_avmm_read\s*&&\s*pf1_bar_attest_hit\s*\).*?\.m_write\s*\(\s*ip2csr_avmm_write\s*&&\s*pf1_bar_attest_hit\s*\)", "attestation mailbox requests must come only from PF1"),
        (r"assign\s+csr2ip_avmm_readdatavalid\s*=.*?\(ip2csr_avmm_read\s*&&\s*pf1_bar_reserved\)", "reserved and poisoned PF1 reads must complete with a defined response"),
        (r"\.ip2cafu_avmm_write\s*\(\s*ip2cafu_avmm_write\s*\).*?\.ip2cafu_avmm_read\s*\(\s*ip2cafu_avmm_read\s*\)", "PF0 CAFU requests must reach the wrapper unintercepted"),
    ):
        require(pattern, top, message, failures)

    reject(r"cafu_bar_(?:key|pull|attest)_hit", top,
           "secure-page decoding must not remain on PF0 CAFU", failures)
    reject(r"wrapper_ip2cafu_avmm_(?:write|read)", top,
           "PF0 CAFU must not retain secure-page interception", failures)
    reject(r"\bex_default_csr_top\b|\bvx_[A-Za-z0-9_]+", wrapper,
           "legacy ex_default_csr/Vortex PF1 termination remains active", failures)
    reject(r"\b(?:ip2csr|csr2ip)_avmm_", wrapper,
           "PF1 AVMM must terminate in rv64_cxl_fpga_top, not the wrapper", failures)
    reject(r"common/ex_default_csr/", qsf,
           "production file set must not compile ex_default_csr", failures)
    return failures


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--top", type=Path, default=DEFAULT_TOP)
    parser.add_argument("--wrapper", type=Path, default=DEFAULT_WRAPPER)
    parser.add_argument("--qsf", type=Path, default=DEFAULT_QSF)
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    missing = [path for path in (args.top, args.wrapper, args.qsf) if not path.is_file()]
    if missing:
        for path in missing:
            print(f"FAIL: missing input {path}", file=sys.stderr)
        return 2
    failures = validate(
        args.top.read_text(encoding="utf-8"),
        args.wrapper.read_text(encoding="utf-8", errors="replace"),
        args.qsf.read_text(encoding="utf-8"),
    )
    if failures:
        for failure in failures:
            print(f"FAIL: {failure}", file=sys.stderr)
        print("CXLTEE_PF_SPLIT=FAIL", file=sys.stderr)
        return 1
    print("CXLTEE_PF_SPLIT=PASS")
    print("  PF0: unintercepted CXL.mem/CAFU path")
    print("  PF1: key, control, and attestation pages; reserved reads complete")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
