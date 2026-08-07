#!/usr/bin/env python3
"""Reject Stage 0 ELF layouts that cannot be represented by the 4 KiB ROM."""

import re
import subprocess
import sys


FORBIDDEN = {
    ".interp",
    ".dynamic",
    ".dynsym",
    ".dynstr",
    ".gnu.hash",
    ".got",
    ".got.plt",
    ".plt",
    ".plt.got",
}


def tool(*args: str) -> str:
    return subprocess.run(
        args, check=True, text=True, stdout=subprocess.PIPE
    ).stdout


def report_errors(errors: list[str]) -> int:
    for error in errors:
        print(f"stage0-policy: {error}", file=sys.stderr)
    return 1


def main() -> int:
    if len(sys.argv) != 4:
        print("usage: check_stage0_elf.py ELF ORIGIN LIMIT", file=sys.stderr)
        return 2

    elf = sys.argv[1]
    origin = int(sys.argv[2], 0)
    limit = int(sys.argv[3], 0)
    errors: list[str] = []

    sections = tool("riscv64-linux-gnu-readelf", "-SW", elf)
    allocated_end = origin
    section_re = re.compile(
        r"\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-fA-F]+)\s+"
        r"[0-9a-fA-F]+\s+([0-9a-fA-F]+)\s+\S+\s+([A-Z]*)"
    )
    for line in sections.splitlines():
        match = section_re.search(line)
        if not match:
            continue
        name, addr_text, size_text, flags = match.groups()
        address = int(addr_text, 16)
        size = int(size_text, 16)
        if name in FORBIDDEN or name.startswith((".rel.", ".rela.")):
            errors.append(f"forbidden section {name}")
        if "A" in flags and size:
            if address < origin or address + size > limit:
                errors.append(
                    f"allocated section {name} spans "
                    f"0x{address:x}..0x{address + size:x}"
                )
            if "W" in flags:
                errors.append(f"writable allocated section {name}")
            allocated_end = max(allocated_end, address + size)

    relocations = tool("riscv64-linux-gnu-readelf", "-rW", elf)
    if "There are no relocations in this file" not in relocations:
        errors.append("ELF contains relocations")

    program = tool("riscv64-linux-gnu-readelf", "-lW", elf)
    if re.search(
        r"GNU_STACK\s+\S+\s+\S+\s+\S+\s+\S+\s+\S+\s+RWE", program
    ):
        errors.append("ELF requests an executable stack")
    if allocated_end > limit:
        errors.append(f"ROM end 0x{allocated_end:x} exceeds 0x{limit:x}")

    if errors:
        return report_errors(errors)
    print(f"stage0-policy: PASS ({allocated_end - origin} bytes allocated)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
