#!/usr/bin/env python3
"""Reject an IA-780i build that cannot provide two protected 16-GiB HDM slices.

This is a source-level preflight check.  It deliberately distinguishes the
CXL link/configuration plane from HDM payload traffic: the former must remain
available before a TEE session exists; both HDM AXI payload ports must remain
fail-closed until the Rocket-owned session keys and policy are live.
"""

from __future__ import annotations

import re
import sys
import xml.etree.ElementTree as ET
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
QSF = ROOT / "hardware_test_design/cxltyp2_ed.qsf"
TOP = ROOT / "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv"
WRAPPER = ROOT / "hardware_test_design/ed_top_wrapper_typ2.sv"
PINS = ROOT / "hardware_test_design/constraints/ia780i_pinout.tcl"
MC_PKG = ROOT / "hardware_test_design/common/mc_top/ddr_mc_top_common_pkg.sv"
CXL_IP = ROOT / "intel_rtile_cxl_top_cxltyp2_ed.ip"
EMIF_IP = ROOT / "hardware_test_design/common/mc_top/emif_ddr4_gen/emif_ddr4.ip"
EMIF_SOPC = ROOT / "hardware_test_design/common/mc_top/emif_ddr4_gen/emif_ddr4/emif_ddr4.sopcinfo"
CAL_IP = ROOT / "hardware_test_design/common/mc_top/emif_ip/emif_cal_two_ch.ip"
CAL_SOPC = ROOT / "hardware_test_design/common/mc_top/emif_ip/emif_cal_two_ch/emif_cal_two_ch.sopcinfo"

# Board-approved DDR4-2666 configuration, ported from the known-good IA-780i
# 32-GiB build.  The package/speed-grade is deliberately E2VR0/E2 here; the
# electrical timing, 64-bit geometry, and 333.3 MHz user clock are shared.
EMIF_IA780I_32G_PROFILE = {
    "SYS_INFO_DEVICE": "AGIB023R18A1E2VR0",
    "SYS_INFO_DEVICE_SPEEDGRADE": "2",
    "device": "AGIB023R18A1E2VR0",
    "deviceSpeedGrade": "2",
    "MEM_DDR4_FORMAT_ENUM": "MEM_FORMAT_DISCRETE",
    "MEM_DDR4_DQ_WIDTH": "64",
    "MEM_DDR4_ROW_ADDR_WIDTH": "17",
    "MEM_DDR4_SPEEDBIN_ENUM": "DDR4_SPEEDBIN_2666",
    "MEM_DDR4_TCCD_L_CYC": "7",
    "MEM_DDR4_TCL": "22",
    "MEM_DDR4_TDIVW_TOTAL_UI": "0.22",
    "MEM_DDR4_TDQSCK_PS": "170",
    "MEM_DDR4_TDQSQ_UI": "0.18",
    "MEM_DDR4_TIH_DC_MV": "65",
    "MEM_DDR4_TIH_PS": "80",
    "MEM_DDR4_TIS_AC_MV": "90",
    "MEM_DDR4_TIS_PS": "55",
    "MEM_DDR4_TQH_UI": "0.74",
    "MEM_DDR4_TQSH_CYC": "0.4",
    "MEM_DDR4_TRCD_NS": "14.25",
    "MEM_DDR4_TREFI_US": "3.9",
    "MEM_DDR4_TRFC_NS": "350.0",
    "MEM_DDR4_TRP_NS": "14.25",
    "MEM_DDR4_TRRD_L_CYC": "7",
    "MEM_DDR4_TWTR_L_CYC": "10",
    "MEM_DDR4_TWTR_S_CYC": "4",
    "MEM_DDR4_VDIVW_TOTAL": "120",
    "MEM_DDR4_WTCL": "18",
    "MEM_DDR4_ALERT_N_AC_LANE": "3",
    "MEM_DDR4_ALERT_N_AC_PIN": "8",
    "MEM_DDR4_ALERT_N_PLACEMENT_ENUM": "DDR4_ALERT_N_PLACEMENT_FM_LANE2",
    "PHY_DDR4_DEFAULT_REF_CLK_FREQ": "false",
    "PHY_DDR4_MEM_CLK_FREQ_MHZ": "1333.2",
    "PHY_DDR4_USER_REF_CLK_FREQ_MHZ": "33.33",
    "PHY_DDR4_USER_AC_IO_STD_ENUM": "IO_STD_SSTL_12",
    "PHY_DDR4_USER_AC_MODE_ENUM": "OUT_OCT_40_CAL",
    "PHY_DDR4_USER_AC_DEEMPHASIS_ENUM": "DEEMPHASIS_MODE_OFF",
    "PHY_DDR4_USER_CK_IO_STD_ENUM": "IO_STD_SSTL_12",
    "PHY_DDR4_USER_CK_MODE_ENUM": "OUT_OCT_40_CAL",
    "PHY_DDR4_USER_CK_DEEMPHASIS_ENUM": "DEEMPHASIS_MODE_OFF",
    "PHY_DDR4_USER_DATA_IO_STD_ENUM": "IO_STD_POD_12",
    "PHY_DDR4_USER_DATA_IN_MODE_ENUM": "IN_OCT_60_CAL",
    "PHY_DDR4_USER_DATA_OUT_MODE_ENUM": "OUT_OCT_40_CAL",
    "PHY_DDR4_USER_DATA_OUT_DEEMPHASIS_ENUM": "DEEMPHASIS_MODE_HIGH",
    "PHY_DDR4_USER_PLL_REF_CLK_IO_STD_ENUM": "IO_STD_TRUE_DIFF_SIGNALING",
    "PHY_DDR4_USER_RZQ_IO_STD_ENUM": "IO_STD_CMOS_12",
    "BOARD_DDR4_IS_SKEW_WITHIN_DQS_DESKEWED": "true",
    "DIAG_EXPORT_PLL_LOCKED": "true",
}


def local_name(tag: str) -> str:
    return tag.rsplit("}", 1)[-1]


def xml_values(path: Path) -> dict[str, set[str]]:
    values: dict[str, set[str]] = {}
    root = ET.parse(path).getroot()
    for elem in root.iter():
        if local_name(elem.tag) != "parameter":
            continue
        name = elem.attrib.get("name")
        value = elem.attrib.get("value")
        for child in elem:
            if local_name(child.tag) == "name":
                name = (child.text or "").strip()
            elif local_name(child.tag) == "value":
                value = (child.text or "").strip()
        if name and value is not None:
            values.setdefault(name, set()).add(value)
    return values


def require(condition: bool, message: str, failures: list[str]) -> None:
    if not condition:
        failures.append(message)


def active_macro(qsf: str, macro: str) -> bool:
    return bool(
        re.search(
            rf"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+{re.escape(macro)}\s*$",
            qsf,
            re.M,
        )
    )


def parameter_is(values: dict[str, set[str]], name: str, wanted: str) -> bool:
    return values.get(name) == {wanted}


def main() -> int:
    failures: list[str] = []
    for path in (QSF, TOP, WRAPPER, PINS, MC_PKG, CXL_IP, EMIF_IP, EMIF_SOPC, CAL_IP, CAL_SOPC):
        require(path.is_file(), f"missing required path: {path.relative_to(ROOT)}", failures)
    if failures:
        print("\n".join(f"FAIL: {failure}" for failure in failures))
        return 1

    qsf = QSF.read_text(encoding="utf-8")
    top = TOP.read_text(encoding="utf-8")
    wrapper = WRAPPER.read_text(encoding="utf-8")
    pins = PINS.read_text(encoding="utf-8")
    mc_pkg = MC_PKG.read_text(encoding="utf-8")
    cxl_values = xml_values(CXL_IP)
    emif_values = xml_values(EMIF_IP)
    emif_sopc = EMIF_SOPC.read_text(encoding="utf-8")
    cal_values = xml_values(CAL_IP)
    cal_sopc = CAL_SOPC.read_text(encoding="utf-8")

    require(
        not active_macro(qsf, "ENABLE_1_SLICE"),
        "QSF selects ENABLE_1_SLICE even though the R-Tile has two slices",
        failures,
    )
    require(
        not active_macro(qsf, "DRAM_DISABLE"),
        "Rocket TEE image must use wrapper-local DDR ownership",
        failures,
    )
    require(
        parameter_is(cxl_values, "NUM_OF_SLICES", "2"),
        "R-Tile IP must remain a two-slice configuration",
        failures,
    )
    require(
        re.search(
            r"`ifdef\s+IA780I(?:\s|//[^\n]*\n)*localparam\s+MCTOP_EMIF_AMM_ADDR_WIDTH\s*=\s*28\s*;",
            mc_pkg,
        ) is not None,
        "IA-780i mc_top must expose 28 AVMM address bits (16 GiB/channel)",
        failures,
    )
    for parameter, expected in EMIF_IA780I_32G_PROFILE.items():
        require(
            parameter_is(emif_values, parameter, expected),
            f"EMIF source {parameter} must be {expected!r} for the 32-GiB IA-780i profile",
            failures,
        )
    require(
        "&lt;key&gt;CLOCK_RATE&lt;/key&gt;\n                        &lt;value&gt;333300000&lt;/value&gt;"
        in EMIF_IP.read_text(encoding="utf-8"),
        "EMIF system metadata must report the 333.3-MHz user clock",
        failures,
    )
    require(
        re.search(r"<name>amm_address_0</name>\s*<direction>Input</direction>\s*<width>28</width>", emif_sopc)
        is not None,
        "generated EMIF collateral must expose a 28-bit AVMM address port",
        failures,
    )
    require(
        parameter_is(cal_values, "NUM_CALBUS_INTERFACE", "2"),
        "calibration IP must service both physical EMIF channels",
        failures,
    )
    require(
        "<name>calbus_read_1</name>" in cal_sopc,
        "generated calibration collateral must expose channel-1 calbus",
        failures,
    )
    require(
        "if {0} {" not in pins[pins.find("#-------DDR4 COMP CH1 PIN ASSIGNMENT--------#"):],
        "channel-1 DDR4 pins are suppressed instead of physically constrained",
        failures,
    )
    require("set_location_assignment PIN_CA1  -to mem_refclk[1]" in pins,
            "channel-1 reference clock must be pinned", failures)
    require("set_location_assignment PIN_BU11 -to mem_dq[1][0]" in pins,
            "channel-1 DQ pins must be pinned", failures)
    require(
        re.search(r"\.mc2ip_1_sr_status\s*\(\s*wrapper_mc2ip_1_sr_status\s*\)", top) is not None,
        "R-Tile slice 1 must receive real channel-1 calibration status",
        failures,
    )
    require("mc_top     mc_top" in wrapper and "mc_emif_avmm   inst_emif_avmm" in wrapper,
            "wrapper must instantiate mc_top and the shared two-channel EMIF path", failures)
    require("cxltee_axi_admission_gate u_hdm1_admission" in top,
            "HDM1 payload must traverse a key/policy admission gate", failures)
    require("u_hdm1_write_iopmp" in top and "u_hdm1_read_iopmp" in top,
            "HDM1 must receive independent read/write policy decisions", failures)
    require("cxltee_hdm_record_axi_writer" in top and "u_hdm1_secure_writer" in top,
            "HDM1 writes must use the same authenticate-before-commit path as HDM0", failures)
    require(
        "mc_ip2hdm_awvalid[1]  = hdm1_awvalid" not in top,
        "HDM1 must not bypass the payload security boundary into mc_top",
        failures,
    )
    require(
        "CXL.io BAR page 0" in top or "key_install_mailbox" in top,
        "control-plane key installation must remain available independently of HDM data admission",
        failures,
    )

    if failures:
        print("\n".join(f"FAIL: {failure}" for failure in failures))
        return 1

    print("two-slice-32g-contract: PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
