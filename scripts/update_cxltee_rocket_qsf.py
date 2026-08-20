#!/usr/bin/env python3
"""Synchronize the generated Rocket RTL assignments in cxltyp2_ed.qsf."""

from pathlib import Path
import sys


ROOT = Path(__file__).resolve().parents[1]
QSF = ROOT / "hardware_test_design/cxltyp2_ed.qsf"
COLLATERAL = ROOT / "hardware_test_design/common/rv64/gen-collateral"
BEGIN = "# Chipyard/RocketChip generated RTL (DigitalTop hierarchy)"
END = "# End rv64 RocketChip + CXL TEE"
SIMULATION_ONLY = {"TestDriver.v"}


def generated_block() -> str:
    files = sorted(
        (
            path
            for path in COLLATERAL.iterdir()
            if path.suffix in {".sv", ".v"} and path.name not in SIMULATION_ONLY
        ),
        key=lambda path: path.name,
    )
    if not files:
        raise SystemExit("FAIL: Rocket collateral directory has no Verilog sources")
    if not any(path.name == "DigitalTop.sv" for path in files):
        raise SystemExit("FAIL: Rocket collateral lacks DigitalTop.sv")

    lines = [BEGIN]
    for path in files:
        assignment = "SYSTEMVERILOG_FILE" if path.suffix == ".sv" else "VERILOG_FILE"
        lines.append(
            f"set_global_assignment -name {assignment} "
            f"./common/rv64/gen-collateral/{path.name}"
        )
    lines.append(
        "# TestDriver.v is simulator-only (delay controls and CLOCK_PERIOD macro)."
    )
    lines.extend([
        "# ============================================================================",
        END,
        "# ============================================================================",
    ])
    return "\n".join(lines)


def main() -> int:
    current = QSF.read_text()
    begin = current.find(BEGIN)
    end = current.find(END)
    if begin < 0 or end < 0 or end <= begin:
        raise SystemExit("FAIL: generated Rocket QSF block markers are missing or malformed")

    line_end = current.find("\n", end)
    if line_end < 0:
        line_end = len(current)
    separator_end = current.find("\n", line_end + 1)
    if separator_end < 0:
        separator_end = len(current)

    updated = current[:begin] + generated_block() + current[separator_end:]
    if "--check" in sys.argv:
        if updated != current:
            raise SystemExit("FAIL: cxltyp2_ed.qsf Rocket collateral list is stale")
        print("cxltee-rocket-qsf: PASS")
        return 0

    QSF.write_text(updated)
    print("cxltee-rocket-qsf: updated")
    return 0


if __name__ == "__main__":
    sys.exit(main())
