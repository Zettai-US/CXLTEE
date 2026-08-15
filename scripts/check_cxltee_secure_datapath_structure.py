#!/usr/bin/env python3
"""Fail closed unless fitted secure buffers are physical RAMs with safe controls."""

from __future__ import annotations

import argparse
from pathlib import Path
import re
import sys


EXPECTED_SECURE_RAMS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": 512 * 72,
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


def logical_ram_entries(text: str) -> dict[str, list[tuple[str, int]]]:
    """Return names and Logical Size values from semicolon RAM tables."""
    rows: dict[str, list[tuple[str, int]]] = {
        name: [] for name in EXPECTED_SECURE_RAMS
    }
    logical_size_index: int | None = None
    for line in text.splitlines():
        if ";" not in line:
            continue
        fields = semicolon_fields(line)
        lowered = [field.lower() for field in fields]
        if "name" in lowered and "logical size" in lowered:
            logical_size_index = lowered.index("logical size")
            continue
        if logical_size_index is None or len(fields) <= logical_size_index:
            continue
        full_name = fields[0]
        for hierarchy in EXPECTED_SECURE_RAMS:
            if hierarchy not in full_name:
                continue
            value = fields[logical_size_index].replace(",", "")
            if re.fullmatch(r"\d+", value):
                rows[hierarchy].append((full_name, int(value)))
    return rows


def validate_ram_report(kind: str, text: str) -> list[str]:
    errors: list[str] = []
    rows = logical_ram_entries(text)
    for hierarchy, expected_bits in EXPECTED_SECURE_RAMS.items():
        entries = rows[hierarchy]
        if not entries:
            errors.append(f"{kind} report missing secure RAM {hierarchy}")
            continue
        if kind == "fitter" and not any(
            "u_hdm0_secure_writer" in full_name for full_name, _ in entries
        ):
            errors.append(
                f"fitter secure RAM {hierarchy} is not under u_hdm0_secure_writer"
            )
            continue
        values = [bits for _, bits in entries]
        if expected_bits not in values:
            errors.append(
                f"{kind} secure RAM {hierarchy} has {values[0]} bits; "
                f"expected {expected_bits}"
            )
    return errors


def setup_rows(text: str) -> list[tuple[str, str]]:
    rows: list[tuple[str, str]] = []
    in_setup_table = False
    for line in text.splitlines():
        if line.lstrip().startswith("Report Timing:"):
            in_setup_table = "setup paths" in line.lower()
            continue
        if not in_setup_table or ";" not in line:
            continue
        fields = semicolon_fields(line)
        if len(fields) >= 3 and re.fullmatch(r"[+-]?(?:\d+(?:\.\d*)?|\.\d+)", fields[0]):
            rows.append((fields[1], fields[2]))
    return rows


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

    for pattern, label in FORBIDDEN_FITTED_NODES:
        if pattern.search(texts["fitter"]):
            errors.append(f"forbidden fitted node {label}")

    rows = setup_rows(texts["timing"])
    if len(rows) < 10:
        errors.append(
            f"timing report has {len(rows)} setup rows; cannot inspect worst 10"
        )
    for source, target in rows[:10]:
        source_lower = source.lower()
        target_lower = target.lower()
        for lifecycle in RAW_LIFECYCLE_ENDPOINTS:
            if lifecycle.lower() in source_lower and any(
                marker.lower() in target_lower for marker in SECURE_RAM_WRITE_MARKERS
            ):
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
