#!/usr/bin/env python3
"""Fail closed unless the fitted CXLTEE image meets timing/resource gates."""

from __future__ import annotations

import argparse
from collections.abc import Iterable
from pathlib import Path
import re
import sys


TIMING_CLASSES = ("setup", "hold", "recovery", "removal")
ALM_LIMIT_PERCENT = 85.0
REPORT_SUFFIXES = ("sta.summary", "sta.rpt", "fit.summary", "fit.rpt")


class ReportError(ValueError):
    """A required Quartus result could not be parsed safely."""


def parse_worst_slacks(text: str) -> dict[str, float]:
    """Return the minimum slack for every timing class in a STA summary."""
    values: dict[str, list[float]] = {kind: [] for kind in TIMING_CLASSES}
    current: str | None = None
    type_re = re.compile(r"^\s*Type\s*:\s*(Setup|Hold|Recovery|Removal)\b", re.I)
    slack_re = re.compile(
        r"^\s*Slack\s*:\s*([+-]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][+-]?\d+)?)\b",
        re.I,
    )

    for line in text.splitlines():
        type_match = type_re.match(line)
        if type_match:
            current = type_match.group(1).lower()
            continue
        slack_match = slack_re.match(line)
        if current is not None and slack_match:
            values[current].append(float(slack_match.group(1)))
            current = None

    missing = [kind for kind in TIMING_CLASSES if not values[kind]]
    if missing:
        raise ReportError("missing timing summary classes: " + ", ".join(missing))
    return {kind: min(values[kind]) for kind in TIMING_CLASSES}


def parse_alm_usage(*texts: str) -> tuple[int, int, float]:
    """Return the most conservative full-device ALM utilization found."""
    pattern = re.compile(
        r"Logic\s+utilization\s*\(in\s+ALMs\)\D+"
        r"([0-9][0-9,]*)\s*/\s*([0-9][0-9,]*)",
        re.I,
    )
    candidates: list[tuple[int, int, float]] = []
    for text in texts:
        for used_text, total_text in pattern.findall(text):
            used = int(used_text.replace(",", ""))
            total = int(total_text.replace(",", ""))
            if total <= 0 or used < 0:
                continue
            candidates.append((used, total, 100.0 * used / total))
    if not candidates:
        raise ReportError("missing Logic utilization (in ALMs)")
    return max(candidates, key=lambda value: value[2])


def validate_sta_report(text: str) -> None:
    """Require the Quartus setup-path table used by recurrence analysis."""
    setup_command = re.search(
        r"^\s*Report Timing:\s*Found\s+\d+\s+setup paths\b", text, re.I | re.M
    )
    path_columns = re.search(
        r";\s*Slack\s*;\s*From Node\s*;\s*To Node\s*;", text, re.I
    )
    if setup_command is None or path_columns is None:
        raise ReportError("unrecognized Quartus STA report structure")


def validate_fitter_report(text: str) -> tuple[int, int, float]:
    """Require a successful Quartus Fitter report with resource content."""
    if re.search(r"Fitter Status\s*(?::|;)\s*Successful\b", text, re.I) is None:
        raise ReportError("unrecognized Quartus Fitter report structure")
    try:
        return parse_alm_usage(text)
    except ReportError as error:
        raise ReportError("unrecognized Quartus Fitter report resource content") from error


def count_setup_ghash_recurrences(text: str) -> int:
    """Count reported setup paths whose source and target are GHASH state."""
    setup_header = re.compile(r"Report Timing:.*\bsetup paths\b", re.I)
    numeric = re.compile(r"^[+-]?(?:\d+(?:\.\d*)?|\.\d+)$")
    active_setup_section = False
    path_count = 0

    for line in text.splitlines():
        if line.lstrip().startswith("Report Timing:"):
            active_setup_section = bool(setup_header.search(line))
            continue
        if not active_setup_section or ";" not in line:
            continue
        fields = [field.strip() for field in line.strip().strip(";").split(";")]
        if len(fields) < 3 or not numeric.fullmatch(fields[0]):
            continue
        source, target = fields[1], fields[2]
        if "ghash_state" in source.lower() and "ghash_state" in target.lower():
            path_count += 1
    return path_count


def default_security_sources(repo_root: Path) -> list[Path]:
    rtl_dir = repo_root / "hardware_test_design" / "common" / "rv64"
    sources = [
        path
        for pattern in ("*.sv", "*.v", "*.hex", "*.qsys", "*.ip", "*.tcl")
        for path in rtl_dir.rglob(pattern)
        if path.is_file()
    ]
    sources.extend(
        (
            repo_root / "hardware_test_design" / "cxltyp2_ed.qsf",
            repo_root / "firmware" / "stage0.hex",
            repo_root / "firmware" / "stage1.hex",
        )
    )
    return sources


def stale_reports(reports: Iterable[Path], sources: Iterable[Path]) -> list[tuple[Path, Path]]:
    existing_sources = [source for source in sources if source.is_file()]
    if not existing_sources:
        raise ReportError("no security RTL inputs found for freshness check")
    newest_source = max(existing_sources, key=lambda path: path.stat().st_mtime_ns)
    source_time = newest_source.stat().st_mtime_ns
    return [
        (report, newest_source)
        for report in reports
        if report.stat().st_mtime_ns < source_time
    ]


def parse_args(argv: list[str]) -> argparse.Namespace:
    repo_root = Path(__file__).resolve().parent.parent
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--report-dir",
        type=Path,
        default=repo_root / "hardware_test_design" / "output_files",
        help="directory containing the four final Quartus reports",
    )
    parser.add_argument("--prefix", default="cxltyp2_ed", help="Quartus revision prefix")
    parser.add_argument(
        "--source",
        action="append",
        type=Path,
        help="security input for freshness checking (repeatable; defaults to RV64 RTL and QSF)",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    repo_root = Path(__file__).resolve().parent.parent
    reports = {
        suffix: args.report_dir / f"{args.prefix}.{suffix}" for suffix in REPORT_SUFFIXES
    }
    missing = [str(path) for path in reports.values() if not path.is_file()]
    if missing:
        for path in missing:
            print(f"ERROR: missing required report {path}", file=sys.stderr)
        return 2

    try:
        texts = {suffix: path.read_text(encoding="utf-8", errors="replace")
                 for suffix, path in reports.items()}
        slacks = parse_worst_slacks(texts["sta.summary"])
        validate_sta_report(texts["sta.rpt"])
        fit_summary_usage = validate_fitter_report(texts["fit.summary"])
        fit_report_usage = validate_fitter_report(texts["fit.rpt"])
        alm_used, alm_total, alm_percent = max(
            (fit_summary_usage, fit_report_usage), key=lambda value: value[2]
        )
        recurrence_count = count_setup_ghash_recurrences(texts["sta.rpt"])
        sources = args.source if args.source else default_security_sources(repo_root)
        stale = stale_reports(reports.values(), sources)
    except (OSError, ReportError) as error:
        print(f"ERROR: cannot validate Quartus reports: {error}", file=sys.stderr)
        return 2

    print(
        "CXLTEE_TIMING "
        + " ".join(f"{kind}={slacks[kind]:.3f} ns" for kind in TIMING_CLASSES)
    )
    print(
        f"CXLTEE_RESOURCES ALM={alm_percent:.2f}% "
        f"({alm_used:,}/{alm_total:,})"
    )
    print(f"CXLTEE_GHASH residual_ghash_recurrences={recurrence_count}")

    violations: list[str] = []
    for kind in TIMING_CLASSES:
        if slacks[kind] < 0.0:
            violations.append(f"{kind} slack {slacks[kind]:.3f} ns")
    if alm_percent >= ALM_LIMIT_PERCENT:
        violations.append(
            f"ALM utilization {alm_percent:.2f}% is at or above {ALM_LIMIT_PERCENT:.2f}%"
        )
    if recurrence_count:
        violations.append(f"residual GHASH recurrence paths: {recurrence_count}")
    for report, source in stale:
        violations.append(f"stale report {report} older than security RTL input {source}")

    if violations:
        for violation in violations:
            print(f"ERROR: {violation}", file=sys.stderr)
        print("CXLTEE_GHASH_TIMING_GATE=FAIL", file=sys.stderr)
        return 1

    print("CXLTEE_GHASH_TIMING_GATE=PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
