#!/usr/bin/env python3
"""Reject a Quartus synthesis that implements private firmware RAM as FFs."""

from __future__ import annotations

import argparse
from pathlib import Path


EXPECTED_BITS = {
    "|u_runtime_ram|": 256 * 1024 * 8,
    "|u_stage1_tcm|": 128 * 1024 * 8,
    "|u_workspace_ram|": 64 * 1024 * 8,
}
ALIGNED_V1_RELEASE_RAM_BITS = 512 * 64
EXPECTED_SECURE_RAM_BITS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": ALIGNED_V1_RELEASE_RAM_BITS,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}
MAX_WRAPPER_REGISTERS = 4096


def resource_rows(report: str) -> dict[str, tuple[int, int, int]]:
    rows: dict[str, tuple[int, int, int]] = {}
    for line in report.splitlines():
        fields = [field.strip() for field in line.split(";")]
        if len(fields) < 5 or fields[1] not in EXPECTED_BITS:
            continue
        try:
            combinational = int(fields[2].split()[0])
            registers = int(fields[3].split()[0])
            block_bits = int(fields[4].split()[0])
        except (ValueError, IndexError):
            continue
        rows[fields[1]] = (combinational, registers, block_bits)
    return rows


def secure_ram_rows(report: str) -> dict[str, list[int]]:
    rows = {hierarchy: [] for hierarchy in EXPECTED_SECURE_RAM_BITS}
    logical_size_index: int | None = None
    for line in report.splitlines():
        fields = [field.strip() for field in line.strip().strip(";").split(";")]
        lowered = [field.lower() for field in fields]
        if "name" in lowered and "logical size" in lowered:
            logical_size_index = lowered.index("logical size")
            continue
        if logical_size_index is None or len(fields) <= logical_size_index:
            continue
        for hierarchy in EXPECTED_SECURE_RAM_BITS:
            if hierarchy not in fields[0]:
                continue
            value = fields[logical_size_index].replace(",", "")
            if value.isdigit():
                rows[hierarchy].append(int(value))
    return rows


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "report",
        nargs="?",
        type=Path,
        default=Path("hardware_test_design/output_files/cxltyp2_ed.syn.rpt"),
    )
    args = parser.parse_args()
    if not args.report.is_file():
        print(f"secure-ram-inference: missing synthesis report {args.report}")
        return 1

    report_text = args.report.read_text(encoding="utf-8", errors="replace")
    rows = resource_rows(report_text)
    secure_rows = secure_ram_rows(report_text)
    errors: list[str] = []
    for hierarchy, expected_bits in EXPECTED_BITS.items():
        if hierarchy not in rows:
            errors.append(f"missing resource row for {hierarchy}")
            continue
        combinational, registers, block_bits = rows[hierarchy]
        if block_bits != expected_bits:
            errors.append(
                f"{hierarchy} block bits {block_bits}, expected {expected_bits}"
            )
        if registers > MAX_WRAPPER_REGISTERS:
            errors.append(
                f"{hierarchy} uses {registers} registers; private RAM was not "
                "implemented as block memory"
            )
        print(
            f"secure-ram-inference: {hierarchy} comb={combinational} "
            f"regs={registers} block_bits={block_bits}"
        )
    for hierarchy, expected_bits in EXPECTED_SECURE_RAM_BITS.items():
        logical_sizes = secure_rows[hierarchy]
        if not logical_sizes:
            errors.append(f"missing secure RAM row for {hierarchy}")
            continue
        if expected_bits not in logical_sizes:
            errors.append(
                f"{hierarchy} logical bits {logical_sizes[0]}, expected {expected_bits}"
            )
        print(
            f"secure-ram-inference: {hierarchy} logical_bits={logical_sizes[0]}"
        )

    if errors:
        print("\n".join(f"secure-ram-inference: ERROR {error}" for error in errors))
        return 1
    print("secure-ram-inference: PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
