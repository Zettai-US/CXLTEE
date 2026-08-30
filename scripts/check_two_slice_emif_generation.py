#!/usr/bin/env python3
"""Reject stale EMIF collateral that truncates the two-slice address space."""

from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parents[1]
SOURCE_IP = ROOT / "hardware_test_design/common/mc_top/emif_ddr4_gen/emif_ddr4.ip"
GENERATED_RTL = ROOT / "hardware_test_design/common/mc_top/emif_ddr4_gen/emif_ddr4/synth/emif_ddr4.v"


def parameter_value(text: str, name: str) -> str | None:
    match = re.search(
        rf'<ipxact:parameter parameterId="{re.escape(name)}"[^>]*>.*?'
        rf'<ipxact:name>{re.escape(name)}</ipxact:name>.*?'
        r'<ipxact:value>([^<]+)</ipxact:value>',
        text,
        re.S,
    )
    return match.group(1) if match else None


def main() -> int:
    source = SOURCE_IP.read_text(encoding="utf-8")
    generated = GENERATED_RTL.read_text(encoding="utf-8")
    failures = []

    if parameter_value(source, "MEM_DDR4_ROW_ADDR_WIDTH") != "17":
        failures.append("EMIF source profile must request 17 row-address bits")
    if not re.search(r"input\s+wire\s+\[27:0\]\s+amm_address_0", generated):
        failures.append("generated EMIF must expose a 28-bit AVMM address port")
    if not re.search(r"output\s+wire\s+\[16:0\]\s+mem_a", generated):
        failures.append("generated EMIF must expose 17 physical row-address bits")

    if failures:
        print("\n".join(f"FAIL: {failure}" for failure in failures))
        return 1

    print("two-slice-emif-generation: PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
