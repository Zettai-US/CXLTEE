#!/usr/bin/env python3
"""Validate the dedicated CXLTEE PF0/PF1 production Quartus revision."""

from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
QSF = ROOT / "hardware_test_design/cxltyp2_ed_pf_split.qsf"
QPF = ROOT / "hardware_test_design/cxltyp2_ed.qpf"
GENERATOR = ROOT / "scripts/create_pf_split_revision.tcl"
AUDIT = ROOT / "scripts/check_cxltee_pf_split.py"


def active_macro(text: str, macro: str) -> bool:
    return re.search(
        rf"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+{re.escape(macro)}\s*$",
        text,
        re.M,
    ) is not None


def main() -> int:
    failures: list[str] = []
    for path in (QSF, QPF, GENERATOR, AUDIT):
        if not path.is_file():
            failures.append(f"missing required path: {path.relative_to(ROOT)}")
    if failures:
        for failure in failures:
            print(f"FAIL: {failure}", file=sys.stderr)
        return 1

    qsf = QSF.read_text(encoding="utf-8")
    qpf = QPF.read_text(encoding="utf-8")
    generator = GENERATOR.read_text(encoding="utf-8")
    for macro in ("IA780I", "SYNTHESIS", "CXL_SECURED_BOOTSTRAP"):
        if not active_macro(qsf, macro):
            failures.append(f"PF-split QSF must enable {macro}")
    for macro in ("CXL_SECURED_VFIO_ONLY", "DIAG_MASK_DVSEC_HDM"):
        if active_macro(qsf, macro):
            failures.append(f"PF-split QSF must not enable {macro}")
    if re.search(
        r"^\s*set_global_assignment\s+-name\s+PROJECT_OUTPUT_DIRECTORY\s+output_files/pf_split\s*$",
        qsf,
        re.M,
    ) is None:
        failures.append("PF-split QSF must use output_files/pf_split")
    if 'PROJECT_REVISION = "cxltyp2_ed_pf_split"' not in qpf:
        failures.append("QPF must register cxltyp2_ed_pf_split")
    for marker in (
        "create_revision cxltyp2_ed_pf_split -based_on cxltyp2_ed -set_current",
        "remove_all_global_assignments -name VERILOG_MACRO",
        "remove_all_global_assignments -name PROJECT_OUTPUT_DIRECTORY",
    ):
        if marker not in generator:
            failures.append(f"revision generator is missing: {marker}")
    if not failures:
        result = subprocess.run(
            [sys.executable, str(AUDIT), "--qsf", str(QSF)],
            cwd=ROOT,
            text=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            check=False,
        )
        if result.returncode:
            failures.append(f"PF-split structural audit failed:\n{result.stdout.rstrip()}")
    if failures:
        for failure in failures:
            print(f"FAIL: {failure}", file=sys.stderr)
        return 1
    print("cxltee-pf-split-profile: PASS")
    print("  revision: cxltyp2_ed_pf_split")
    print("  PF0: host CXL.mem enabled")
    print("  PF1: VFIO security/control aperture")
    print("  output: hardware_test_design/output_files/pf_split")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
