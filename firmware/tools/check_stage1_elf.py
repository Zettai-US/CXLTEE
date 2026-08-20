#!/usr/bin/env python3
"""Reject Stage-1 ELFs that cannot execute safely from the private TCM."""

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

STACK_SIZE = 16 * 1024


def tool(*args: str) -> str:
    return subprocess.run(
        args, check=True, text=True, stdout=subprocess.PIPE
    ).stdout


def main() -> int:
    if len(sys.argv) != 4:
        print("usage: check_stage1_elf.py ELF ORIGIN LIMIT", file=sys.stderr)
        return 2

    elf = sys.argv[1]
    origin = int(sys.argv[2], 0)
    limit = int(sys.argv[3], 0)
    stack_bottom = limit - STACK_SIZE
    errors: list[str] = []
    allocated_end = origin

    header = tool("riscv64-linux-gnu-readelf", "-hW", elf)
    entry_match = re.search(r"Entry point address:\s*(0x[0-9a-fA-F]+)", header)
    if entry_match is None or int(entry_match.group(1), 0) != origin:
        errors.append(f"entry point is not Stage-1 base 0x{origin:x}")

    sections = tool("riscv64-linux-gnu-readelf", "-SW", elf)
    section_re = re.compile(
        r"\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-fA-F]+)\s+"
        r"[0-9a-fA-F]+\s+([0-9a-fA-F]+)\s+\S+\s+([A-Z]*)"
    )
    for line in sections.splitlines():
        match = section_re.search(line)
        if not match:
            continue
        name, address_text, size_text, flags = match.groups()
        address = int(address_text, 16)
        size = int(size_text, 16)
        if name in FORBIDDEN or name.startswith((".rel.", ".rela.")):
            errors.append(f"forbidden section {name}")
        if "A" in flags and size:
            if address < origin or address + size > stack_bottom:
                errors.append(
                    f"allocated section {name} spans "
                    f"0x{address:x}..0x{address + size:x}; "
                    f"stack begins at 0x{stack_bottom:x}"
                )
            allocated_end = max(allocated_end, address + size)

    relocations = tool("riscv64-linux-gnu-readelf", "-rW", elf)
    if "There are no relocations in this file" not in relocations:
        errors.append("ELF contains relocations")

    program = tool("riscv64-linux-gnu-readelf", "-lW", elf)
    if re.search(r"LOAD\s+.*\sRWE\s", program):
        errors.append("ELF contains an RWX load segment")
    if re.search(r"GNU_STACK\s+.*\sRWE\s", program):
        errors.append("ELF requests an executable stack")

    disassembly = tool("riscv64-linux-gnu-objdump", "-d", elf)
    trap_match = re.search(
        r"<stage1_trap>:\n(?P<body>.*?)(?:\n\n|\Z)",
        disassembly,
        re.DOTALL,
    )
    if trap_match is None:
        errors.append("ELF has no Stage-1 machine-mode trap")
    else:
        trap = trap_match.group("body")
        for operation in (r"csrw\tmie,zero", r"sw\tt1,0\(t0\)",
                          r"fence", r"wfi"):
            if re.search(operation, trap) is None:
                errors.append(
                    f"Stage-1 trap lacks fail-closed operation {operation!r}"
                )

    if errors:
        for error in errors:
            print(f"stage1-policy: {error}", file=sys.stderr)
        return 1

    print(
        f"stage1-policy: PASS ({allocated_end - origin} bytes allocated, "
        f"{STACK_SIZE}-byte stack reserved)"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
