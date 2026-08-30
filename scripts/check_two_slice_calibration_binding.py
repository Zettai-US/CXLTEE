#!/usr/bin/env python3
"""Reject a two-slice top that is not bound to the matching calibration IP."""

from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parents[1]
QSF = ROOT / "hardware_test_design/cxltyp2_ed.qsf"
TOP = ROOT / "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv"
CAL_IP = ROOT / "hardware_test_design/common/mc_top/emif_ip/emif_cal_two_ch.ip"
CAL_RTL = ROOT / "hardware_test_design/common/mc_top/emif_ip/emif_cal_two_ch/synth/emif_cal_two_ch.v"


def active_assignment(qsf: str, assignment: str) -> bool:
    return bool(re.search(rf"^\s*set_global_assignment\s+-name\s+{re.escape(assignment)}\s*$", qsf, re.M))


def main() -> int:
    qsf = QSF.read_text(encoding="utf-8")
    top = TOP.read_text(encoding="utf-8")
    failures = []

    if "emif_cal_two_ch u_emif_cal" not in top:
        failures.append("two-slice top does not instantiate emif_cal_two_ch")
    if not active_assignment(qsf, "IP_FILE ./common/mc_top/emif_ip/emif_cal_two_ch.ip"):
        failures.append("QSF does not include the two-channel calibration IP")
    if active_assignment(qsf, "QIP_FILE ./common/mc_top/emif_cal_gen/emif_cal/emif_cal.qip"):
        failures.append("QSF still includes the incompatible one-channel calibration QIP")
    if not CAL_IP.is_file() or not CAL_RTL.is_file():
        failures.append("generated two-channel calibration collateral is missing")
    elif "calbus_read_1" not in CAL_RTL.read_text(encoding="utf-8"):
        failures.append("two-channel calibration RTL lacks the channel-1 calbus")

    if failures:
        print("\n".join(f"FAIL: {failure}" for failure in failures))
        return 1

    print("two-slice-calibration-binding: PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
