#!/usr/bin/env python3
"""Check that the active IA-780I shell uses the CXL-Secured bootstrap path."""

from __future__ import annotations

import re
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
QSF = ROOT / "hardware_test_design/cxltyp2_ed.qsf"
AFU = ROOT / "hardware_test_design/common/afu/afu_top.sv"
GPU_PULL = ROOT / "hardware_test_design/common/rv64/cxl_gpu_pull_window.sv"


def require(pattern: str, text: str, message: str, failures: list[str]) -> None:
    if not re.search(pattern, text, re.M):
        failures.append(message)


def main() -> int:
    failures: list[str] = []
    qsf = QSF.read_text()
    afu = AFU.read_text()
    gpu_pull = GPU_PULL.read_text()

    require(
        r"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+CXL_SECURED_BOOTSTRAP\s*$",
        qsf,
        "QSF must enable CXL_SECURED_BOOTSTRAP for the TDX/VFIO image",
        failures,
    )
    require(
        r"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+CXL_SECURED_VFIO_ONLY\s*$",
        qsf,
        "QSF must enable CXL_SECURED_VFIO_ONLY so host Linux does not claim CXL.mem before VFIO",
        failures,
    )
    for rtl in (
        "key_install_mailbox.sv",
        "cxl_gpu_pull_window.sv",
        "hdm_stream_ingress.sv",
        "fifo2_top.sv",
    ):
        require(
            rf"SYSTEMVERILOG_FILE\s+\./common/rv64/{re.escape(rtl)}",
            qsf,
            f"QSF must include {rtl}",
            failures,
        )

    require(r"`ifdef\s+CXL_SECURED_BOOTSTRAP", afu, "afu_top must have a secured bootstrap branch", failures)
    require(r"key_install_mailbox\s+u_key_install_mbox", afu, "CXL.io BAR page 0 must instantiate key_install_mailbox", failures)
    require(r"hdm_stream_ingress\s+u_hdm0_ingress", afu, "HDM0 must feed hdm_stream_ingress in secured mode", failures)
    require(r"fifo2_top\s+#\([\s\S]*?\)\s+u_hdm_stream_cdc", afu, "HDM stream must cross to the BAR clock through fifo2_top", failures)
    require(r"cxl_gpu_pull_window\s+#\([\s\S]*?RESET_PATTERN_MODE\s*\(\s*1'b0\s*\)[\s\S]*?\)\s+u_gpu_pull_window", afu, "GPU pull window must start locked in secured mode", failures)
    require(r"bootstrap_keys_armed_avmm", afu, "HDM gate must use an explicit software arm latch, not raw mailbox-ready", failures)
    require(r"gpu_avmm_writedata\[1\][\s\S]*kim_msg_ready_avmm", afu, "software arm must require a complete key-install payload", failures)
    require(r"bootstrap_keys_sync\s*<=\s*\{\s*bootstrap_keys_sync\[0\]\s*,\s*bootstrap_keys_armed_avmm\s*\}", afu, "HDM gate synchronizer must sample the explicit arm latch", failures)
    require(r"bootstrap_keys_valid_hdm", afu, "HDM ingress must use a synchronized key-installed gate", failures)
    require(r"\.keys_valid\s*\(\s*bootstrap_keys_valid_hdm\s*\)", afu, "HDM ingress keys_valid must come from bootstrap_keys_valid_hdm", failures)

    require(
        r"parameter\s+logic\s+RESET_PATTERN_MODE\s*=\s*1'b1",
        gpu_pull,
        "cxl_gpu_pull_window must allow secure mode to disable reset pattern reads",
        failures,
    )

    if failures:
        for failure in failures:
            print(f"FAIL: {failure}")
        return 1

    print("PASS: active IA-780I shell has CXL-Secured bootstrap wiring")
    return 0


if __name__ == "__main__":
    sys.exit(main())
