#!/usr/bin/env python3
"""Enforce the measured Stage-1 immutable-LMA/mutable-VMA contract."""

from __future__ import annotations

import re
import subprocess
import sys
from dataclasses import dataclass


IMMUTABLE_BASE = 0x80001000
IMMUTABLE_LIMIT = 0x8000B000
MUTABLE_BASE = 0x8000B000
MUTABLE_LIMIT = 0x80021000
STACK_SIZE = 16 * 1024
STACK_BOTTOM = MUTABLE_LIMIT - STACK_SIZE

FORBIDDEN = {
    ".interp", ".dynamic", ".dynsym", ".dynstr", ".gnu.hash",
    ".got", ".got.plt", ".plt", ".plt.got", ".heap",
}
SECRET_SYMBOL = re.compile(
    r"(?:^|_)(?:secret|private_key|export_master_key|traffic_key|"
    r"session(?:_key_material)?|key_material|nonce|emk)(?:_|$)",
    re.I,
)


@dataclass(frozen=True)
class LoadSegment:
    vaddr: int
    paddr: int
    filesz: int
    memsz: int
    flags: str


def tool(*args: str) -> str:
    return subprocess.run(
        args, check=True, text=True, stdout=subprocess.PIPE
    ).stdout


def inside(base: int, limit: int, address: int, size: int) -> bool:
    return size >= 0 and base <= address <= limit and address + size <= limit


def parse_loads(program_headers: str) -> list[LoadSegment]:
    loads: list[LoadSegment] = []
    for line in program_headers.splitlines():
        fields = line.split()
        if not fields or fields[0] != "LOAD" or len(fields) < 8:
            continue
        loads.append(LoadSegment(
            vaddr=int(fields[2], 16),
            paddr=int(fields[3], 16),
            filesz=int(fields[4], 16),
            memsz=int(fields[5], 16),
            flags="".join(fields[6:-1]),
        ))
    return loads


def uses_forbidden_isa(disassembly: str) -> bool:
    instruction = re.compile(
        r"^\s*[0-9a-f]+:\t[0-9a-f]{4,8}\s+\t"
        r"([a-z][a-z0-9_.]*)\t",
        re.MULTILINE,
    )
    for mnemonic in instruction.findall(disassembly):
        if mnemonic.startswith("v") or (
            mnemonic.startswith("f") and mnemonic not in {"fence", "fence.i"}
        ):
            return True
    return False


def main() -> int:
    if len(sys.argv) != 4:
        print("usage: check_stage1_elf.py ELF ORIGIN LIMIT", file=sys.stderr)
        return 2

    elf = sys.argv[1]
    origin = int(sys.argv[2], 0)
    limit = int(sys.argv[3], 0)
    errors: list[str] = []

    if origin != IMMUTABLE_BASE or limit != MUTABLE_LIMIT:
        errors.append("invocation does not name the fixed Stage-1 partition")

    header = tool("riscv64-linux-gnu-readelf", "-hW", elf)
    entry_match = re.search(r"Entry point address:\s*(0x[0-9a-fA-F]+)",
                            header)
    entry = int(entry_match.group(1), 0) if entry_match else -1
    if entry != IMMUTABLE_BASE:
        errors.append(
            f"entry point 0x{entry:x} is not Stage-1 base "
            f"0x{IMMUTABLE_BASE:x}"
        )
    flags_match = re.search(r"Flags:\s*([^\n]+)", header)
    elf_flags = flags_match.group(1) if flags_match else ""
    if "soft-float ABI" not in elf_flags or re.search(
        r"(?:single|double|quad)-float ABI", elf_flags
    ):
        errors.append("Stage-1 ELF does not use the required soft-float ABI")

    sections = tool("riscv64-linux-gnu-readelf", "-SW", elf)
    section_re = re.compile(
        r"\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-fA-F]+)\s+"
        r"[0-9a-fA-F]+\s+([0-9a-fA-F]+)\s+\S+\s+([A-Z]*)"
    )
    mutable_end = MUTABLE_BASE
    for line in sections.splitlines():
        match = section_re.search(line)
        if match is None:
            continue
        name, section_type, address_text, size_text, flags = match.groups()
        address = int(address_text, 16)
        size = int(size_text, 16)
        if name in FORBIDDEN or name.startswith(
            (".rel.", ".rela.", ".heap")
        ):
            errors.append(f"forbidden heap/dynamic section {name}")
        if "A" not in flags or size == 0:
            continue
        if "W" in flags and "X" in flags:
            errors.append(f"section {name} is writable and executable")
        if "W" in flags:
            if not inside(MUTABLE_BASE, STACK_BOTTOM, address, size):
                errors.append(f"writable Stage-1 section {name} escapes scrub")
            mutable_end = max(mutable_end, address + size)
        elif not inside(IMMUTABLE_BASE, IMMUTABLE_LIMIT, address, size):
            errors.append(f"retained Stage-1 section {name} escapes immutable TCM")
        if "X" in flags and not inside(
            IMMUTABLE_BASE, IMMUTABLE_LIMIT, address, size
        ):
            errors.append(f"executable Stage-1 section {name} is mutable")
        if section_type == "NOBITS" and "W" not in flags:
            errors.append(f"NOBITS section {name} is not mutable")

    relocations = tool("riscv64-linux-gnu-readelf", "-rW", elf)
    if "There are no relocations in this file" not in relocations:
        errors.append("ELF contains relocations")

    program = tool("riscv64-linux-gnu-readelf", "-lW", elf)
    loads = parse_loads(program)
    executable = [segment for segment in loads if "E" in segment.flags]
    writable = [segment for segment in loads if "W" in segment.flags]
    if len(loads) != 2 or len(executable) != 1 or len(writable) != 1:
        errors.append("ELF must contain exactly one RX and one RW PT_LOAD")
    for segment in loads:
        if "W" in segment.flags and "E" in segment.flags:
            errors.append("ELF contains an RWX load segment")
        if "R" not in segment.flags:
            errors.append("PT_LOAD lacks read permission")
        if not inside(IMMUTABLE_BASE, IMMUTABLE_LIMIT,
                      segment.paddr, segment.filesz):
            errors.append("Stage-1 load-image bytes escape immutable TCM")
    for segment in executable:
        if segment.vaddr != segment.paddr or not inside(
            IMMUTABLE_BASE, IMMUTABLE_LIMIT, segment.vaddr, segment.memsz
        ):
            errors.append("executable segment is not immutable Stage-1 RX")
    for segment in writable:
        if not inside(MUTABLE_BASE, STACK_BOTTOM,
                      segment.vaddr, segment.memsz):
            errors.append("writable segment is not in mutable scrub range")
        if not inside(IMMUTABLE_BASE, IMMUTABLE_LIMIT,
                      segment.paddr, segment.filesz):
            errors.append(".data LMA is not retained in immutable TCM")
    if re.search(r"GNU_STACK\s+.*\sRWE\s", program):
        errors.append("ELF requests an executable stack")

    symbols = tool("riscv64-linux-gnu-nm", "-n", elf)
    symbol_values: dict[str, int] = {}
    for line in symbols.splitlines():
        fields = line.split()
        if len(fields) != 3:
            continue
        try:
            value = int(fields[0], 16)
        except ValueError:
            continue
        name = fields[2]
        symbol_values[name] = value

    symbol_table = tool("riscv64-linux-gnu-readelf", "-sW", elf)
    for line in symbol_table.splitlines():
        fields = line.split()
        if len(fields) < 8 or not fields[0].endswith(":") or \
                fields[3] != "OBJECT":
            continue
        try:
            value = int(fields[1], 16)
        except ValueError:
            continue
        name = fields[7]
        if inside(IMMUTABLE_BASE, IMMUTABLE_LIMIT, value, 0) and \
                SECRET_SYMBOL.search(name):
            errors.append(f"secret symbol {name} is retained in immutable TCM")

    expected = {
        "_start": IMMUTABLE_BASE,
        "__data_start": MUTABLE_BASE,
        "__stack_bottom": STACK_BOTTOM,
        "__stack_top": MUTABLE_LIMIT,
    }
    for name, value in expected.items():
        if symbol_values.get(name) != value:
            errors.append(f"symbol {name} does not equal 0x{value:x}")
    data_load = symbol_values.get("__data_load_start", -1)
    data_load_end = symbol_values.get("__data_load_end", -1)
    if not (IMMUTABLE_BASE <= data_load <= data_load_end <= IMMUTABLE_LIMIT):
        errors.append("__data_load_start/end escape immutable Stage-1 memory")

    disassembly = tool("riscv64-linux-gnu-objdump", "-d", elf)
    if uses_forbidden_isa(disassembly):
        errors.append("ELF uses floating-point or vector ISA register state")
    trap_match = re.search(
        r"<stage1_trap>:\n(?P<body>.*?)(?:\n\n|\Z)",
        disassembly, re.DOTALL,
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
        "stage1-policy: PASS immutable="
        f"0x{IMMUTABLE_BASE:x}..0x{IMMUTABLE_LIMIT:x}, mutable="
        f"0x{MUTABLE_BASE:x}..0x{mutable_end:x}, stack=16 KiB"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
