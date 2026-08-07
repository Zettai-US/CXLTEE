#!/usr/bin/env python3
"""Check the bounded Stage 0 and secure-boot control integration contract."""

from pathlib import Path


REQUIREMENTS = {
    "hardware_test_design/common/rv64/rv64_cxl_top.sv": [
        '$readmemh("rv64/stage0.hex", boot_rom)',
        "output logic        bulk_data_enable",
        "output logic        control_plane_enable",
        "output logic        security_zeroize",
        "secure_boot_control u_secure_boot_control",
    ],
    "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv": [
        ".bulk_data_enable        (secure_bulk_data_enable)",
        ".control_plane_enable    (secure_control_plane_enable)",
        ".security_zeroize        (secure_zeroize)",
    ],
    "hardware_test_design/cxltyp2_ed.qsf": [
        "secure_boot_policy.sv",
        "secure_boot_mmio.sv",
        "secure_boot_control.sv",
    ],
}


def main() -> int:
    missing = []
    for filename, needles in REQUIREMENTS.items():
        text = Path(filename).read_text(encoding="utf-8")
        for needle in needles:
            if needle not in text:
                missing.append(f"{filename}: missing {needle!r}")

    firmware_hex = Path("firmware/stage0.hex")
    hardware_hex = Path("hardware_test_design/common/rv64/stage0.hex")
    if not firmware_hex.is_file():
        missing.append(f"missing generated firmware artifact: {firmware_hex}")
    if not hardware_hex.is_file():
        missing.append(f"missing hardware ROM artifact: {hardware_hex}")
    if firmware_hex.is_file() and hardware_hex.is_file():
        if firmware_hex.read_bytes() != hardware_hex.read_bytes():
            missing.append("firmware and hardware Stage 0 hex artifacts differ")

    if missing:
        print("\n".join(missing))
        return 1

    print("secure-boot-wiring: PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
