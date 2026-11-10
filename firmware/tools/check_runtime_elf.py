#!/usr/bin/env python3
"""Enforce the signed S-mode Runtime RX/RW/NX linker contract."""

from __future__ import annotations

import re
import subprocess
import sys
from dataclasses import dataclass


RUNTIME_BASE = 0x80040000
RUNTIME_LIMIT = 0x80080000
WORKSPACE_BASE = 0x80080000
WORKSPACE_LIMIT = 0x80090000
HANDOFF_LIMIT = 0x80080100
STACK_BOTTOM = 0x8008C000

FORBIDDEN = {
    ".interp", ".dynamic", ".dynsym", ".dynstr", ".gnu.hash",
    ".plt", ".plt.got", ".got.plt", ".heap",
}
SECRET_SYMBOL = re.compile(
    r"(?:^|_)(?:secret|private_key|export_master_key|traffic_key|"
    r"session(?:_key_material)?|key_material|nonce|emk)(?:_|$)",
    re.I,
)


@dataclass(frozen=True)
class LoadSegment:
    offset: int
    vaddr: int
    paddr: int
    filesz: int
    memsz: int
    flags: str


def tool(*args: str) -> str:
    return subprocess.run(
        args, check=True, text=True, stdout=subprocess.PIPE
    ).stdout


def parse_loads(program_headers: str) -> list[LoadSegment]:
    loads: list[LoadSegment] = []
    for line in program_headers.splitlines():
        fields = line.split()
        if not fields or fields[0] != "LOAD" or len(fields) < 8:
            continue
        try:
            loads.append(LoadSegment(
                offset=int(fields[1], 16),
                vaddr=int(fields[2], 16),
                paddr=int(fields[3], 16),
                filesz=int(fields[4], 16),
                memsz=int(fields[5], 16),
                flags="".join(fields[6:-1]),
            ))
        except ValueError:
            continue
    return loads


def inside(base: int, limit: int, address: int, size: int) -> bool:
    return size >= 0 and base <= address <= limit and address + size <= limit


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
    if len(sys.argv) != 2:
        print("usage: check_runtime_elf.py ELF", file=sys.stderr)
        return 2

    elf = sys.argv[1]
    errors: list[str] = []

    header = tool("riscv64-linux-gnu-readelf", "-hW", elf)
    entry_match = re.search(r"Entry point address:\s*(0x[0-9a-fA-F]+)",
                            header)
    entry = int(entry_match.group(1), 0) if entry_match else -1
    if entry != RUNTIME_BASE:
        errors.append(
            f"entry point 0x{entry:x} is not Runtime base 0x{RUNTIME_BASE:x}"
        )
    flags_match = re.search(r"Flags:\s*([^\n]+)", header)
    elf_flags = flags_match.group(1) if flags_match else ""
    if "soft-float ABI" not in elf_flags or re.search(
        r"(?:single|double|quad)-float ABI", elf_flags
    ):
        errors.append("Runtime ELF does not use the required soft-float ABI")

    sections = tool("riscv64-linux-gnu-readelf", "-SW", elf)
    section_re = re.compile(
        r"\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-fA-F]+)\s+"
        r"[0-9a-fA-F]+\s+([0-9a-fA-F]+)\s+\S+\s+([A-Z]*)"
    )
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
        if "X" in flags and not inside(RUNTIME_BASE, RUNTIME_LIMIT,
                                       address, size):
            errors.append(f"executable workspace/out-of-range section {name}")
        if "W" in flags and not inside(HANDOFF_LIMIT, STACK_BOTTOM,
                                       address, size):
            errors.append(f"writable Runtime/out-of-range section {name}")
        if "W" not in flags and "X" not in flags and not (
            inside(RUNTIME_BASE, RUNTIME_LIMIT, address, size) or
            inside(HANDOFF_LIMIT, STACK_BOTTOM, address, size)
        ):
            errors.append(f"allocated section {name} is outside private memory")
        if section_type == "NOBITS" and not inside(
            HANDOFF_LIMIT, STACK_BOTTOM, address, size
        ):
            errors.append(f"NOBITS section {name} is not in RW/NX workspace")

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
        if not inside(RUNTIME_BASE, RUNTIME_LIMIT,
                      segment.paddr, segment.filesz):
            errors.append("signed flat-image bytes escape Runtime RX memory")
    for segment in executable:
        if "W" in segment.flags or segment.vaddr != segment.paddr or not inside(
            RUNTIME_BASE, RUNTIME_LIMIT, segment.vaddr, segment.memsz
        ):
            errors.append("executable segment is not immutable Runtime RX")
    for segment in writable:
        if "E" in segment.flags or not inside(
            HANDOFF_LIMIT, STACK_BOTTOM, segment.vaddr, segment.memsz
        ):
            errors.append("writable segment is not bounded workspace RW/NX")
        if not inside(RUNTIME_BASE, RUNTIME_LIMIT,
                      segment.paddr, segment.filesz):
            errors.append("workspace initializer is not stored in signed image")

    if re.search(r"GNU_STACK\s+.*\sRWE\s", program):
        errors.append("ELF requests an executable stack")

    symbols = tool("riscv64-linux-gnu-nm", "-n", elf)
    symbol_values: dict[str, int] = {}
    for line in symbols.splitlines():
        fields = line.split()
        if len(fields) == 3:
            try:
                value = int(fields[0], 16)
                symbol_values[fields[2]] = value
            except ValueError:
                pass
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
        if inside(RUNTIME_BASE, RUNTIME_LIMIT, value, 0) and \
                SECRET_SYMBOL.search(name):
            errors.append(f"secret symbol {name} is retained in Runtime RX")
    expected = {
        "_start": RUNTIME_BASE,
        "__workspace_start": WORKSPACE_BASE,
        "__workspace_end": WORKSPACE_LIMIT,
        "__handoff_start": WORKSPACE_BASE,
        "__handoff_end": HANDOFF_LIMIT,
        "__stack_bottom": STACK_BOTTOM,
        "__stack_top": WORKSPACE_LIMIT,
    }
    for name, value in expected.items():
        if symbol_values.get(name) != value:
            errors.append(f"symbol {name} does not equal 0x{value:x}")
    data_load = symbol_values.get("__data_load_start", -1)
    if not RUNTIME_BASE <= data_load < RUNTIME_LIMIT:
        errors.append(".data load image is not stored in Runtime RX memory")

    disassembly = tool("riscv64-linux-gnu-objdump", "-d", elf)
    if uses_forbidden_isa(disassembly):
        errors.append("Runtime ELF uses floating-point or vector ISA state")
    fail_match = re.search(
        r"<runtime_fail_stop>:\n(?P<body>.*?)(?:\n\n|\Z)",
        disassembly, re.DOTALL,
    )
    if fail_match is None:
        errors.append("Runtime has no fail-closed S-mode trap target")
    else:
        fail_body = fail_match.group("body")
        for operation in (r"csrw\tsie,zero", r"sw\tt1,0\(t0\)",
                          r"fence", r"wfi"):
            if re.search(operation, fail_body) is None:
                errors.append(
                    f"Runtime fail-stop lacks operation {operation!r}"
                )

    ack_match = re.search(
        r"<cxltee_teardown_ack_and_park>:\n(?P<body>.*?)(?:\n\n|\Z)",
        disassembly, re.DOTALL,
    )
    if ack_match is None:
        errors.append("Runtime has no cxltee_teardown_ack_and_park trampoline")
    else:
        ack_body = ack_match.group("body")
        for operation in (
            r"csrw\tsie,zero", r"csrc\tsstatus,t0", r"sw\ta1,0\(a0\)",
            r"fence", r"wfi",
        ):
            if re.search(operation, ack_body) is None:
                errors.append(
                    f"teardown ack trampoline lacks operation {operation!r}"
                )

    if errors:
        for error in errors:
            print(f"runtime-elf-policy: {error}", file=sys.stderr)
        return 1

    image_end = max(segment.paddr + segment.filesz for segment in loads)
    print(
        f"runtime-elf-policy: PASS image={image_end - RUNTIME_BASE} bytes, "
        f"workspace=0x{HANDOFF_LIMIT:x}..0x{STACK_BOTTOM:x}, stack=16 KiB"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
