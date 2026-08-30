#!/usr/bin/env python3
"""Check the active Rocket TEE IA-780i HDM path mode."""

from __future__ import annotations

import re
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
QSF = ROOT / "hardware_test_design/cxltyp2_ed.qsf"
AFU = ROOT / "hardware_test_design/common/afu/afu_top.sv"
WRAPPER = ROOT / "hardware_test_design/ed_top_wrapper_typ2.sv"


def fail(message: str, failures: list[str]) -> None:
    failures.append(message)


def require(pattern: str, text: str, message: str, failures: list[str]) -> None:
    if not re.search(pattern, text, re.M):
        fail(message, failures)


def reject(pattern: str, text: str, message: str, failures: list[str]) -> None:
    if re.search(pattern, text, re.M):
        fail(message, failures)


def main() -> int:
    failures: list[str] = []
    qsf = QSF.read_text()
    afu = AFU.read_text()
    wrapper = WRAPPER.read_text()
    diag_mask_dvsec_hdm = bool(
        re.search(
            r"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+DIAG_MASK_DVSEC_HDM\s*$",
            qsf,
            re.M,
        )
    )
    secured_bootstrap = bool(
        re.search(
            r"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+CXL_SECURED_BOOTSTRAP\s*$",
            qsf,
            re.M,
        )
    )
    vfio_only = bool(
        re.search(
            r"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+CXL_SECURED_VFIO_ONLY\s*$",
            qsf,
            re.M,
        )
    )

    require(
        r"^\s*set_global_assignment\s+-name\s+TOP_LEVEL_ENTITY\s+rv64_cxl_fpga_top\s*$",
        qsf,
        "Rocket TEE image must use rv64_cxl_fpga_top",
        failures,
    )
    reject(
        r"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+DRAM_DISABLE\s*$",
        qsf,
        "Rocket TEE image must leave wrapper-local DDR enabled",
        failures,
    )
    reject(
        r"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+ENABLE_1_SLICE\s*$",
        qsf,
        "Rocket TEE image must retain both physical DDR channels",
        failures,
    )

    reject(r"Minimal idle stub", afu, "afu_top must not be the idle stub", failures)
    if secured_bootstrap:
        if not vfio_only:
            fail("secured bootstrap image must enable CXL_SECURED_VFIO_ONLY for host VFIO handoff", failures)
        secured_patterns = {
            r"`ifdef\s+CXL_SECURED_BOOTSTRAP": "afu_top must have a secured bootstrap branch",
            r"key_install_mailbox\s+u_key_install_mbox": "CXL.io BAR page 0 must instantiate key_install_mailbox",
            r"hdm_stream_ingress\s+u_hdm0_ingress": "HDM channel 0 must terminate at the secured stream ingress",
            r"fifo2_top\s+#\([\s\S]*?\)\s+u_hdm_stream_cdc": "HDM stream must cross to the BAR clock through fifo2_top",
            r"cxl_gpu_pull_window\s+#\([\s\S]*?RESET_PATTERN_MODE\s*\(\s*1'b0\s*\)[\s\S]*?\)\s+u_gpu_pull_window": "GPU pull window must start locked in secured mode",
            r"bootstrap_keys_armed_avmm": "HDM gate must use an explicit software arm latch",
            r"bootstrap_keys_sync\s*<=\s*\{\s*bootstrap_keys_sync\[0\]\s*,\s*bootstrap_keys_armed_avmm\s*\}": "HDM gate synchronizer must sample the explicit arm latch",
            r"\.keys_valid\s*\(\s*bootstrap_keys_valid_hdm\s*\)": "HDM ingress must be gated by synchronized key-install state",
        }
        for pattern, message in secured_patterns.items():
            require(pattern, afu, message, failures)
    else:
        passthrough_patterns = {
            r"assign\s+ip2hdm_aximm_awvalid\[0\]\s*=\s*ip2hdm_aximm0_awvalid\s*;":
                "HDM channel 0 AW valid must drive MC channel 0",
            r"assign\s+ip2hdm_aximm_wvalid\[0\]\s*=\s*ip2hdm_aximm0_wvalid\s*;":
                "HDM channel 0 W valid must drive MC channel 0",
            r"assign\s+ip2hdm_aximm_arvalid\[0\]\s*=\s*ip2hdm_aximm0_arvalid\s*;":
                "HDM channel 0 AR valid must drive MC channel 0",
            r"assign\s+hdm2ip_aximm0_awready\s*=\s*hdm2ip_aximm_awready\[0\]\s*;":
                "MC channel 0 AW ready must return to HDM channel 0",
            r"assign\s+hdm2ip_aximm0_wready\s*=\s*hdm2ip_aximm_wready\[0\]\s*;":
                "MC channel 0 W ready must return to HDM channel 0",
            r"assign\s+hdm2ip_aximm0_arready\s*=\s*hdm2ip_aximm_arready\[0\]\s*;":
                "MC channel 0 AR ready must return to HDM channel 0",
            r"assign\s+hdm2ip_aximm0_bvalid\s*=\s*hdm2ip_aximm_bvalid\[0\]\s*;":
                "MC channel 0 B valid must return to HDM channel 0",
            r"assign\s+hdm2ip_aximm0_rvalid\s*=\s*hdm2ip_aximm_rvalid\[0\]\s*;":
                "MC channel 0 R valid must return to HDM channel 0",
        }
        for pattern, message in passthrough_patterns.items():
            require(pattern, afu, message, failures)

    if diag_mask_dvsec_hdm:
        require(
            r"`ifdef\s+DIAG_MASK_DVSEC_HDM[\s\S]*?localparam\s+T1IP_ENABLE\s*=\s*1'b1",
            wrapper,
            "diagnostic build must mask the DVSEC HDM range with T1IP_ENABLE=1",
            failures,
        )
    else:
        require(
            r"localparam\s+T1IP_ENABLE\s*=\s*1'b0",
            wrapper,
            "wrapper must use CXL memory DVSEC range generation",
            failures,
        )
    require(
        r"assign\s+hdm_size_256mb\s*=\s*36'h010\s*;",
        wrapper,
        "wrapper must advertise 4 GiB HDM size",
        failures,
    )
    require(
        r"mc2ip_memsize\s*=\s*mc2ip_memsize\s*\+\s*mc_chan_memsize\[i\]",
        wrapper,
        "wrapper must advertise DDR-derived mc2ip_memsize",
        failures,
    )

    if failures:
        for failure in failures:
            print(f"FAIL: {failure}")
        return 1

    if secured_bootstrap:
        if vfio_only:
            print("PASS: CXL-Secured VFIO-only bootstrap active; host CXL.mem/HDM caps are disabled and internal HDM0 is key-gated")
        elif diag_mask_dvsec_hdm:
            print("PASS: CXL-Secured bootstrap path active; HDM0 is locked behind key-install state and DVSEC HDM range is masked")
        else:
            print("PASS: CXL-Secured bootstrap path active; HDM0 is locked behind key-install state")
    elif diag_mask_dvsec_hdm:
        print("PASS: HDM channel 0 is DDR-backed; DVSEC HDM range is masked for diagnostic boot")
    else:
        print("PASS: HDM channel 0 is backed by IA-780i DDR and advertises 4 GiB")
    return 0


if __name__ == "__main__":
    sys.exit(main())
