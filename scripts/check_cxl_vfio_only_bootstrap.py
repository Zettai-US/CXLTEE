#!/usr/bin/env python3
"""Check that the CXL-Secured image advertises host VFIO-only capabilities."""

from __future__ import annotations

import re
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
QSF = ROOT / "hardware_test_design/cxltyp2_ed.qsf"
WRAPPER = ROOT / "hardware_test_design/ed_top_wrapper_typ2.sv"
CAFU_AVMM = ROOT / "hardware_test_design/common/cafu_csr0/cafu_csr0_avmm_wrapper.sv"
CAFU = ROOT / "hardware_test_design/common/cafu_csr0/cafu_csr0_wrapper.sv"
CAFU_CFG = ROOT / "hardware_test_design/common/cafu_csr0/cafu_csr0_cfg.sv"


def require(pattern: str, text: str, message: str, failures: list[str]) -> None:
    if not re.search(pattern, text, re.M):
        failures.append(message)


def reject(pattern: str, text: str, message: str, failures: list[str]) -> None:
    if re.search(pattern, text, re.M):
        failures.append(message)


def main() -> int:
    failures: list[str] = []
    qsf = QSF.read_text()
    wrapper = WRAPPER.read_text()
    cafu_avmm = CAFU_AVMM.read_text()
    cafu = CAFU.read_text()
    cafu_cfg = CAFU_CFG.read_text()

    require(
        r"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+CXL_SECURED_BOOTSTRAP\s*$",
        qsf,
        "QSF must enable CXL_SECURED_BOOTSTRAP",
        failures,
    )
    require(
        r"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+CXL_SECURED_VFIO_ONLY\s*$",
        qsf,
        "QSF must enable CXL_SECURED_VFIO_ONLY",
        failures,
    )

    require(
        r"`ifdef\s+CXL_SECURED_VFIO_ONLY[\s\S]*?localparam\s+VFIO_ONLY_ENABLE\s*=\s*1'b1",
        wrapper,
        "top wrapper must derive VFIO_ONLY_ENABLE from CXL_SECURED_VFIO_ONLY",
        failures,
    )
    require(
        r"\.VFIO_ONLY_ENABLE\s*\(\s*VFIO_ONLY_ENABLE\s*\)",
        wrapper,
        "top wrapper must pass VFIO_ONLY_ENABLE into cafu_csr0_avmm_wrapper",
        failures,
    )
    require(
        r"parameter\s+VFIO_ONLY_ENABLE\s*=\s*0",
        cafu_avmm,
        "cafu_csr0_avmm_wrapper must expose a VFIO_ONLY_ENABLE parameter",
        failures,
    )
    require(
        r"\.VFIO_ONLY_ENABLE\s*\(\s*VFIO_ONLY_ENABLE\s*\)",
        cafu_avmm,
        "cafu_csr0_avmm_wrapper must pass VFIO_ONLY_ENABLE into cafu_csr0_wrapper",
        failures,
    )
    require(
        r"parameter\s+VFIO_ONLY_ENABLE\s*=\s*0",
        cafu,
        "cafu_csr0_wrapper must expose a VFIO_ONLY_ENABLE parameter",
        failures,
    )

    require(
        r"POR_DVSEC_FBCAP_HDR2\.mem_capable\s*=\s*VFIO_ONLY_ENABLE\s*\?\s*1'b0\s*:\s*1'b1",
        cafu,
        "VFIO-only mode must clear DVSEC mem_capable",
        failures,
    )
    require(
        r"POR_DVSEC_FBCAP_HDR2\.cache_capable\s*=\s*VFIO_ONLY_ENABLE\s*\?\s*1'b0\s*:\s*1'b1",
        cafu,
        "VFIO-only mode must clear DVSEC cache_capable",
        failures,
    )
    require(
        r"cxl_dev_type_mb\s*=\s*VFIO_ONLY_ENABLE\s*\?\s*cafu_common_pkg::CAFU_INV_TYPE_DEV",
        cafu,
        "VFIO-only mode must advertise an invalid/no-mem CXL device type to DOE",
        failures,
    )
    require(
        r"POR_DVSEC_FBCAP_HDR2\.hdm_count\s*=\s*2'b00",
        cafu,
        "VFIO-only mode must keep hdm_count at zero",
        failures,
    )
    require(
        r"`ifdef\s+CXL_SECURED_VFIO_ONLY[\s\S]*?RTLGEN_CAFU_CSR0_CFG_EN_FF\([^`]*?1'h0[^`]*?DVSEC_FBCTRL_STATUS\.mem_enable",
        cafu_cfg,
        "VFIO-only mode must reset DVSEC mem_enable to zero",
        failures,
    )
    reject(
        r"`ifdef\s+CXL_SECURED_VFIO_ONLY(?:(?!`else)[\s\S])*RTLGEN_CAFU_CSR0_CFG_EN_FF\([^`]*?1'h1[^`]*?DVSEC_FBCTRL_STATUS\.mem_enable",
        cafu_cfg,
        "VFIO-only mode must not reset DVSEC mem_enable to one",
        failures,
    )

    if failures:
        for failure in failures:
            print(f"FAIL: {failure}")
        return 1

    print("PASS: CXL-Secured image advertises host VFIO-only CXL capabilities")
    return 0


if __name__ == "__main__":
    sys.exit(main())
