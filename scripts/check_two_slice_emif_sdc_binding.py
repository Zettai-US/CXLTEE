#!/usr/bin/env python3
"""Guard the two-slice EMIF clock fallback in the CXL timing constraints."""

from pathlib import Path
import sys


ROOT = Path(__file__).resolve().parents[1]
SDC = ROOT / "hardware_test_design/constraints/cxltyp2_ed.sdc"


def fail(message: str) -> None:
    print(f"FAIL: {message}", file=sys.stderr)
    raise SystemExit(1)


def main() -> None:
    text = SDC.read_text()
    required = (
        "set emif_usr_clk_candidates [get_clocks -nowarn {*core_usr_clk}]",
        "elseif { [get_collection_size $emif_usr_clk_candidates] == 2 } {",
        "set emif_usr_clk_0 $emif_usr_clk_candidates",
    )
    for fragment in required:
        if fragment not in text:
            fail("two-slice EMIF user-clock fallback is not present")

    if "[get_collection_size $emif_usr_clk_candidates] > 1" in text:
        fail("two valid EMIF user clocks are still treated as ambiguous")

    print("two-slice-emif-sdc-binding: PASS")


if __name__ == "__main__":
    main()
