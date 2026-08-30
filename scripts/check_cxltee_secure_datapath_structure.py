#!/usr/bin/env python3
"""Fail closed unless fitted secure buffers are physical RAMs with safe controls."""

from __future__ import annotations

import argparse
from pathlib import Path
import re
import sys


ALIGNED_V1_RELEASE_RAM_BITS = 512 * 64
EXPECTED_SECURE_RAMS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": ALIGNED_V1_RELEASE_RAM_BITS,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}

FORBIDDEN_FITTED_NODES = (
    (re.compile(r"output_words\[\d+\]", re.I), "output_words[*]"),
    (re.compile(r"ciphertext_words\[\d+\]~RTM", re.I), "ciphertext_words[*]~RTM"),
    (re.compile(r"record_data\[\d+\]", re.I), "record_data[*]"),
    (re.compile(r"Decoder_2~", re.I), "Decoder_2~"),
)
RAW_LIFECYCLE_ENDPOINTS = ("secure_zeroize_cxl", "session_valid_dst")
SECURE_RAM_WRITE_MARKERS = (
    "u_ciphertext_chunk_ram",
    "u_record_word_ram",
    "u_plaintext_chunk_ram",
    "u_output_line_ram",
)


class StructureError(ValueError):
    """A required structural proof could not be established."""


def semicolon_fields(line: str) -> list[str]:
    return [field.strip() for field in line.strip().strip(";").split(";")]


def logical_ram_entries(text: str) -> dict[str, list[tuple[str, int, bool]]]:
    """Return names and Logical Size values from semicolon RAM tables."""
    rows: dict[str, list[tuple[str, int, bool]]] = {
        name: [] for name in EXPECTED_SECURE_RAMS
    }
    logical_size_index: int | None = None
    for line in text.splitlines():
        if ";" not in line:
            continue
        fields = semicolon_fields(line)
        lowered = [field.lower() for field in fields]
        if "name" in lowered:
            logical_size_index = (
                lowered.index("logical size")
                if "logical size" in lowered
                else None
            )
            continue
        if logical_size_index is None or len(fields) <= logical_size_index:
            continue
        full_name = fields[0]
        for hierarchy in EXPECTED_SECURE_RAMS:
            if hierarchy not in full_name:
                continue
            value = fields[logical_size_index].replace(",", "")
            if re.fullmatch(r"\d+", value):
                physical = len(fields) > 1 and re.search(
                    r"(?:\bM20K\b|ALTERA_SYNCRAM)", fields[1], re.I
                ) is not None
                rows[hierarchy].append((full_name, int(value), physical))
    return rows


def validate_ram_report(kind: str, text: str) -> list[str]:
    errors: list[str] = []
    rows = logical_ram_entries(text)
    for hierarchy, expected_bits in EXPECTED_SECURE_RAMS.items():
        entries = rows[hierarchy]
        if not entries:
            errors.append(f"{kind} report missing secure RAM {hierarchy}")
            continue
        candidates = entries
        if kind == "fitter":
            candidates = [
                entry
                for entry in entries
                if "u_hdm0_secure_writer" in entry[0]
            ]
            if not candidates:
                errors.append(
                    f"fitter secure RAM {hierarchy} is not under "
                    "u_hdm0_secure_writer"
                )
                continue
            if not all(physical for _, _, physical in candidates):
                errors.append(
                    f"fitter secure RAM {hierarchy} lacks physical "
                    "M20K/ALTERA_SYNCRAM evidence"
                )
                continue
        values = [bits for _, bits, _ in candidates]
        if expected_bits not in values:
            errors.append(
                f"{kind} secure RAM {hierarchy} has {values[0]} bits; "
                f"expected {expected_bits}"
            )
    return errors


def setup_rows(text: str) -> list[tuple[float, str, str]]:
    """Parse only complete setup Summary-of-Paths tables."""
    all_rows: list[tuple[float, str, str]] = []
    header_re = re.compile(
        r"^\s*Report Timing:\s*Found\s+(\d+)\s+setup paths\b", re.I
    )
    columns_re = re.compile(
        r";\s*Slack\s*;\s*From Node\s*;\s*To Node\s*;", re.I
    )
    numeric = re.compile(r"^[+-]?(?:\d+(?:\.\d*)?|\.\d+)$")
    claimed: int | None = None
    rows: list[tuple[float, str, str]] = []
    in_table = False

    def finish_table() -> None:
        nonlocal claimed, rows, in_table
        if claimed is None:
            return
        if len(rows) != claimed:
            raise StructureError(
                f"timing report claims {claimed} setup paths but contains "
                f"{len(rows)} parseable rows"
            )
        if claimed == 0:
            raise StructureError("timing report contains zero setup paths")
        all_rows.extend(rows)
        claimed = None
        rows = []
        in_table = False

    for line in text.splitlines():
        if line.lstrip().startswith("Report Timing:"):
            finish_table()
            match = header_re.match(line)
            if match is not None:
                claimed = int(match.group(1))
            continue
        if claimed is None:
            continue
        if columns_re.search(line):
            in_table = True
            continue
        if not in_table or ";" not in line:
            if rows:
                finish_table()
            continue
        fields = semicolon_fields(line)
        if len(fields) >= 3 and numeric.fullmatch(fields[0]):
            rows.append((float(fields[0]), fields[1], fields[2]))
            if len(rows) == claimed:
                finish_table()
        elif rows:
            finish_table()
    finish_table()
    if not all_rows:
        raise StructureError("timing report contains no setup Summary-of-Paths tables")
    return all_rows


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--report-dir",
        type=Path,
        default=Path("hardware_test_design/output_files"),
    )
    parser.add_argument("--prefix", default="cxltyp2_ed")
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    paths = {
        "synthesis": args.report_dir / f"{args.prefix}.syn.rpt",
        "fitter": args.report_dir / f"{args.prefix}.fit.rpt",
        "timing": args.report_dir / f"{args.prefix}.sta.rpt",
    }
    missing = [path for path in paths.values() if not path.is_file()]
    if missing:
        for path in missing:
            print(f"ERROR: missing required report {path}", file=sys.stderr)
        return 2

    texts = {
        kind: path.read_text(encoding="utf-8", errors="replace")
        for kind, path in paths.items()
    }
    errors = validate_ram_report("synthesis", texts["synthesis"])
    errors.extend(validate_ram_report("fitter", texts["fitter"]))

    protected_fitter_text = "\n".join(
        line
        for line in texts["fitter"].splitlines()
        if "u_hdm0_secure_writer" in line
    )
    for pattern, label in FORBIDDEN_FITTED_NODES:
        if pattern.search(protected_fitter_text):
            errors.append(f"forbidden fitted node {label}")

    try:
        rows = setup_rows(texts["timing"])
    except StructureError as error:
        errors.append(str(error))
        rows = []
    if rows and len(rows) < 10:
        errors.append(
            f"timing report has {len(rows)} setup rows; cannot inspect worst 10"
        )
    lifecycle_failures: set[tuple[str, str]] = set()
    for _, source, target in rows:
        source_lower = source.lower()
        target_lower = target.lower()
        for lifecycle in RAW_LIFECYCLE_ENDPOINTS:
            if lifecycle.lower() in source_lower and any(
                marker.lower() in target_lower for marker in SECURE_RAM_WRITE_MARKERS
            ):
                lifecycle_failures.add((lifecycle, source))

    for lifecycle, _ in sorted(lifecycle_failures):
        errors.append(
            f"raw lifecycle endpoint {lifecycle} reaches secure RAM write endpoint"
        )

    if errors:
        for error in errors:
            print(f"ERROR: {error}", file=sys.stderr)
        print("CXLTEE_SECURE_DATAPATH_STRUCTURE=FAIL", file=sys.stderr)
        return 1

    for hierarchy, block_bits in EXPECTED_SECURE_RAMS.items():
        print(f"CXLTEE_SECURE_RAM={hierarchy} block_bits={block_bits} PASS")
    print("CXLTEE_SECURE_DATAPATH_STRUCTURE=PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
