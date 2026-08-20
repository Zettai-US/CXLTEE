#!/usr/bin/env python3
"""Fail closed when a one-slice build exposes disabled DDR channel 1 pins."""

from pathlib import Path
import argparse
import re


TOP = Path("hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv")
QSF = Path("hardware_test_design/cxltyp2_ed.qsf")
PIN = Path("hardware_test_design/output_files/cxltyp2_ed.pin")
CHANNEL1_PIN_RE = re.compile(r"^mem_[A-Za-z0-9_]+\[1\](?:\[|$)")


def is_disabled_channel_pin(line: str) -> bool:
    """Return true only when the first packed index selects channel 1."""
    signal_name = line.split(":", 1)[0].strip()
    return CHANNEL1_PIN_RE.match(signal_name) is not None


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "--artifact",
        action="store_true",
        help="also reject a fitted .pin file that exposes DDR channel 1",
    )
    args = parser.parse_args()
    errors: list[str] = []
    top = TOP.read_text(encoding="utf-8")
    qsf = QSF.read_text(encoding="utf-8")

    required_top = (
        "parameter integer DDR_CHANNELS = 1",
        "input  [DDR_CHANNELS-1:0]        mem_refclk",
        "inout  [DDR_CHANNELS-1:0]",
    )
    for needle in required_top:
        if needle not in top:
            errors.append(f"{TOP}: missing one-slice port contract {needle!r}")

    for signal in (
        "mem_ck", "mem_ck_n", "mem_a", "mem_act_n", "mem_ba", "mem_bg",
        "mem_cke", "mem_cs_n", "mem_odt", "mem_reset_n", "mem_par",
    ):
        if re.search(rf"assign\s+{signal}\[1\]", top):
            errors.append(f"{TOP}: disabled channel remains a top-level driver: {signal}[1]")

    if re.search(
        r"VIRTUAL_PIN\s+ON\s+-to\s+\{?mem_[A-Za-z0-9_]+\[1\]",
        qsf,
    ):
        errors.append(
            f"{QSF}: disabled DDR channel relies on ignored VIRTUAL_PIN assignments"
        )

    if args.artifact and PIN.is_file():
        for line in PIN.read_text(encoding="utf-8", errors="replace").splitlines():
            if is_disabled_channel_pin(line):
                errors.append(
                    f"{PIN}: fitted artifact physically exposes disabled channel: "
                    f"{line.split(':', 1)[0].strip()}"
                )
                break

    if errors:
        print("\n".join(errors))
        return 1

    print("one-slice-pin-contract: PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
