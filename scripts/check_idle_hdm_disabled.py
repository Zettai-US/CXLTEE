#!/usr/bin/env python3
"""Check that the idle AFU build does not advertise or accept HDM memory."""

from __future__ import annotations

import re
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
AFU = ROOT / "hardware_test_design/common/afu/afu_top.sv"
WRAPPER = ROOT / "hardware_test_design/ed_top_wrapper_typ2.sv"
TOP = ROOT / "hardware_test_design/cxltyp2_ed.sv"


def fail(message: str, failures: list[str]) -> None:
    failures.append(message)


def main() -> int:
    failures: list[str] = []
    afu = AFU.read_text()
    wrapper = WRAPPER.read_text()
    top = TOP.read_text()

    if "Minimal idle stub" not in afu:
        print("PASS: afu_top is not the idle stub; HDM response path must be checked separately")
        return 0

    if not re.search(r"assign\s+hdm_size_256mb\s*=\s*36'h0\s*;", wrapper):
        fail("idle AFU must advertise zero HDM size through hdm_size_256mb", failures)

    if re.search(r"mc2ip_memsize\s*=\s*mc2ip_memsize\s*\+\s*mc_chan_memsize", wrapper):
        fail("idle AFU must not advertise DDR-derived mc2ip_memsize", failures)

    if not re.search(r"mc2ip_memsize\s*=\s*0\s*;", wrapper):
        fail("idle AFU must drive mc2ip_memsize to zero", failures)

    if not re.search(r"localparam\s+T1IP_ENABLE\s*=\s*1'b1", wrapper):
        fail("idle AFU boot image must disable Type-1 memory DVSEC generation", failures)

    if re.search(r"csr2ip_avmm_readdatavalid\s*=\s*1'b0\s*;", wrapper):
        fail("ip2csr AVMM readdatavalid must not be tied off", failures)

    if not re.search(r"csr2ip_avmm_readdatavalid\s*=\s*defcsr_readdatavalid\s*;", wrapper):
        fail("ip2csr AVMM return path must come from ex_default_csr", failures)

    if not re.search(r"\.csr_avmm_clk\s*\(\s*ip2csr_avmm_clk\s*\)", wrapper):
        fail("ex_default_csr must be clocked from ip2csr_avmm_clk", failures)

    if re.search(r"nInit_done_raw|init_delay_done|INIT_DELAY_BITS", top):
        fail("R-Tile nInit_done must not be delayed in the boot image", failures)

    if not re.search(r"\.ninit_done\s*\(\s*nInit_done\s*\)", top):
        fail("R-Tile reset release must drive nInit_done directly", failures)

    accepting = re.findall(
        r"assign\s+(hdm2ip_aximm[0-9]+_(?:awready|wready|arready))\s*=\s*1'b1\s*;",
        afu,
    )
    if accepting:
        fail(
            "idle AFU must not accept host HDM requests without completions: "
            + ", ".join(sorted(set(accepting))),
            failures,
        )

    if failures:
        for failure in failures:
            print(f"FAIL: {failure}")
        return 1

    print("PASS: idle AFU does not advertise or accept HDM memory")
    return 0


if __name__ == "__main__":
    sys.exit(main())
