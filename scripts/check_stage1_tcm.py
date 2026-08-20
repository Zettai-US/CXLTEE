#!/usr/bin/env python3
"""Fail closed unless Stage 1 is executable from authenticated local TCM."""

from pathlib import Path


BASE = 0x80001000
LIMIT = 0x80021000
TCM_BYTES = LIMIT - BASE


def require_text(path: Path, needles: tuple[str, ...], errors: list[str]) -> None:
    if not path.is_file():
        errors.append(f"missing required file: {path}")
        return
    text = path.read_text(encoding="utf-8")
    for needle in needles:
        if needle not in text:
            errors.append(f"{path}: missing {needle!r}")


def main() -> int:
    errors: list[str] = []

    require_text(
        Path("hardware_test_design/common/rv64/rv64_stage1_tcm.sv"),
        (
            "BASE_ADDR = 35'h0_8000_1000",
            "END_ADDR  = 35'h0_8002_1000",
            'INIT_FILE = "rv64/stage1.hex"',
            "rv64_m20k_ram",
            "write_selected",
            "read_selected",
        ),
        errors,
    )
    require_text(
        Path("hardware_test_design/common/rv64/rv64_cxl_top.sv"),
        (
            "rv64_stage1_tcm u_stage1_tcm",
            "aw_is_stage1",
            "ar_is_stage1",
            "stage1_write_selected",
            "stage1_read_selected",
        ),
        errors,
    )
    require_text(
        Path("hardware_test_design/cxltyp2_ed.qsf"),
        (
            "common/rv64/rv64_m20k_ram.sv",
            "common/rv64/rv64_stage1_tcm.sv",
        ),
        errors,
    )
    require_text(
        Path("firmware/stage1/link.ld"),
        (
            "ORIGIN = 0x80001000",
            "LENGTH = 128K",
            "ASSERT",
        ),
        errors,
    )

    firmware_bin = Path("firmware/stage1.bin")
    firmware_hex = Path("firmware/stage1.hex")
    hardware_hex = Path("hardware_test_design/common/rv64/stage1.hex")
    if not firmware_bin.is_file():
        errors.append(f"missing generated Stage-1 image: {firmware_bin}")
    else:
        image = firmware_bin.read_bytes()
        if len(image) != TCM_BYTES:
            errors.append(
                f"{firmware_bin}: expected {TCM_BYTES} bytes, found {len(image)}"
            )
        if not any(image):
            errors.append(f"{firmware_bin}: image is entirely zero")

    for artifact in (firmware_hex, hardware_hex):
        if not artifact.is_file():
            errors.append(f"missing generated Stage-1 artifact: {artifact}")
    if firmware_hex.is_file() and hardware_hex.is_file():
        if firmware_hex.read_bytes() != hardware_hex.read_bytes():
            errors.append("firmware and hardware Stage-1 hex artifacts differ")

    if errors:
        print("\n".join(errors))
        return 1
    print(
        f"stage1-tcm: PASS base=0x{BASE:x} limit=0x{LIMIT:x} "
        f"capacity={TCM_BYTES}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
