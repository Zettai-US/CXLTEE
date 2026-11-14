#!/usr/bin/env python3
"""Update a cloned fit's Stage1 MIF, after proving its binding and old contents.

Quartus synthesizes $readmemh into an .hdl.mif. Changing stage1.hex alone does
not update that file. This tool changes only the generated Stage1 MIF; follow
it with quartus_cdb --update_mif, timing checks, then quartus_asm.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re

WORDS = 16384
WIDTH = 64
INSTANCE = "u_rocket_tee|u_stage1_tcm|u_memory|memory_rtl_0"


def require(condition, message):
    if not condition:
        raise ValueError(message)


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def read_hex(path):
    words = {}
    address = 0
    for token in path.read_text().split():
        if re.fullmatch(r"@[0-9a-fA-F]+", token):
            address = int(token[1:], 16)
            continue
        require(re.fullmatch(r"[0-9a-fA-F]{1,16}", token), "Invalid HEX word")
        require(address not in words, "Duplicate HEX address")
        words[address] = int(token, 16)
        address += 1
    require(set(words) == set(range(WORDS)), "Stage1 HEX must cover all 128 KiB")
    return [words[i] for i in range(WORDS)]


def read_mif(text):
    # Deliberately accept only Quartus's fully specified UNS/BIN export.
    clean = re.sub(r"--[^\n]*", "", text)
    match = re.fullmatch(
        r"\s*WIDTH=64;\s*DEPTH=16384;\s*ADDRESS_RADIX=UNS;\s*"
        r"DATA_RADIX=BIN;\s*CONTENT BEGIN\s*(.*?)\s*END;\s*",
        clean, re.S)
    require(match, "Unsupported Stage1 MIF shape or format")
    body = match[1]
    row = r"\s*(\d+)\s*:\s*([01]{64});"
    require(not re.sub(row, "", body).strip(), "Unknown MIF contents")
    pairs = re.findall(row, body)
    words = {int(address): int(value, 2) for address, value in pairs}
    require(len(pairs) == WORDS and set(words) == set(range(WORDS)),
            "MIF must specify every address exactly once")
    return [words[i] for i in range(WORDS)]


def bound_mif(project, report):
    header = "Parameter Settings for Inferred Entity Instance: " + INSTANCE
    # The contents index also mentions the heading; only the actual table has
    # parameter rows. Require a single table to avoid guessing an instance.
    sections = [part.split("\n\n", 1)[0]
                for part in report.read_text().split(header)[1:]]
    sections = [part for part in sections if re.search(r"; INIT_FILE\s*;", part)]
    require(len(sections) == 1, "Missing or ambiguous Stage1 parameter table")
    fields = {}
    for line in sections[0].splitlines():
        columns = [value.strip() for value in line.split(";")]
        if len(columns) >= 4:
            fields[columns[1]] = columns[2]
    require(fields.get("NUMWORDS_A") == str(WORDS)
            and fields.get("WIDTH_A") == str(WIDTH)
            and fields.get("INIT_FILE_LAYOUT") == "PORT_A",
            "Stage1 RAM geometry changed")
    name = fields.get("INIT_FILE", "")
    truncated = name.endswith(" <truncated>")
    prefix = name.removesuffix(" <truncated>")
    require(prefix.startswith("qdb/") and ".." not in Path(prefix).parts,
            "Unexpected generated MIF path")
    candidates = list(project.glob(prefix + "*.hdl.mif")) if truncated else [project / prefix]
    require(len(candidates) == 1 and candidates[0].is_file(),
            "Missing or ambiguous generated Stage1 MIF")
    candidate = candidates[0]
    require(candidate.resolve().is_relative_to((project / "qdb").resolve()),
            "Generated MIF escapes project QDB")
    return candidate


def prepare(project, report, old_hex, new_hex, receipt, apply=False):
    mif = bound_mif(project, report)
    old, new = read_hex(old_hex), read_hex(new_hex)
    text = mif.read_text()
    require(read_mif(text) == old, "Fitted Stage1 MIF does not match baseline HEX")
    require(old != new, "No Stage1 firmware change")
    updated = re.sub(r"(\d+)(\s*:\s*)([01]{64})(;)",
                     lambda m: f"{m[1]}{m[2]}{new[int(m[1])]:064b};", text)
    require(read_mif(updated) == new, "Updated MIF does not match new HEX")
    record = {
        "status": "PREPARED" if apply else "DRY_RUN_PASS",
        "instance": INSTANCE, "mif": str(mif.absolute()),
        "mif_resolved": str(mif.resolve()), "width": WIDTH, "words": WORDS,
        "changed_words": sum(a != b for a, b in zip(old, new)),
        "report_sha256": sha(report), "old_hex_sha256": sha(old_hex),
        "new_hex_sha256": sha(new_hex), "mif_before_sha256": sha(mif),
        "mif_after_sha256": hashlib.sha256(updated.encode()).hexdigest(),
        "quartus_update_complete": False, "assembled": False,
    }
    if apply:
        require(not receipt.exists(), "Refusing to overwrite existing receipt")
        backup = receipt.with_suffix(".original.mif")
        with backup.open("xb") as output:
            output.write(mif.read_bytes())
        # Preserve the generated file's path, header, geometry and address order.
        temporary = mif.with_suffix(".replacement")
        with temporary.open("x") as output:
            output.write(updated)
        temporary.replace(mif)
        require(read_mif(mif.read_text()) == new, "Post-write verification failed")
        receipt.write_text(json.dumps(record, indent=2) + "\n")
    return record


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("project", "report", "old-hex", "new-hex", "receipt"):
        parser.add_argument("--" + name, required=True, type=Path)
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()
    print(json.dumps(prepare(args.project, args.report, args.old_hex,
                             args.new_hex, args.receipt, args.apply), indent=2))


if __name__ == "__main__":
    main()
