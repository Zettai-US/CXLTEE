#!/usr/bin/env python3
"""Reject Rocket collateral/wrappers that route trust CSRs over cache-line AXI."""

from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parents[1]
DIGITAL_TOP = ROOT / "hardware_test_design/common/rv64/gen-collateral/DigitalTop.sv"
RV_TOP = ROOT / "hardware_test_design/common/rv64/rv64_cxl_top.sv"
CONFIG = ROOT / "hardware_test_design/common/rv64/generator/CXLTEERocketConfig.scala"


def require(text: str, pattern: str, description: str) -> None:
    if re.search(pattern, text, re.MULTILINE) is None:
        raise SystemExit(f"FAIL: {description}")


def main() -> int:
    digital = DIGITAL_TOP.read_text()
    wrapper = RV_TOP.read_text()
    config = CONFIG.read_text()

    for channel in ("aw", "w", "b", "ar", "r"):
        require(
            digital,
            rf"\bmmio_axi4_0_{channel}_(?:ready|valid)\b",
            f"generated DigitalTop lacks AXI MMIO {channel.upper()} channel",
        )

    require(
        wrapper,
        r"\.mmio_axi4_0_aw_bits_addr\s*\(",
        "rv64_cxl_top does not connect the generated MMIO address channel",
    )
    require(
        wrapper,
        r"mmio_axi4_0_w_bits_strb",
        "rv64_cxl_top does not connect MMIO byte strobes",
    )
    require(
        wrapper,
        r"logic\s+\[31:0\]\s+mmio_write_data32[\s\S]*?assign\s+mmio_write_data32\s*=",
        "rv64_cxl_top does not select the addressed 32-bit MMIO write lane",
    )
    require(
        wrapper,
        r"function\s+automatic\s+(?:logic\s+)?\[63:0\]\s+mmio_pack32",
        "rv64_cxl_top does not return 32-bit CSR reads in the addressed AXI lane",
    )
    require(
        wrapper,
        r"wire\s+aw_is_mmio\s*=\s*\(rocket_mmio_aw_addr",
        "MMIO writes are not decoded from the dedicated uncached AXI port",
    )
    require(
        wrapper,
        r"wire\s+ar_is_mmio\s*=\s*\(rocket_mmio_ar_addr",
        "MMIO reads are not decoded from the dedicated uncached AXI port",
    )
    if re.search(r"wire\s+a[wr]_is_mmio\s*=\s*\(rocket_a[wr]_addr", wrapper):
        raise SystemExit("FAIL: trust CSRs are still intercepted on the cache-line AXI port")
    require(
        config,
        r'base\s*=\s*BigInt\("47ffc0000",\s*16\)',
        "generator MMIO base is not 0x4_7ffc_0000",
    )
    require(
        config,
        r'size\s*=\s*BigInt\("40000",\s*16\)',
        "generator MMIO aperture is not 256 KiB",
    )
    require(
        config,
        r'WithAFUMemPort\(\s*BigInt\("3fffc0000",\s*16\)\)',
        "cacheable AFU window still overlaps the control aperture",
    )

    print("cxltee-rocket-mmio: PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
