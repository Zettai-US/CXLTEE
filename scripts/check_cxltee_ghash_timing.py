#!/usr/bin/env python3
"""Fail closed unless the fitted CXLTEE image meets timing/resource gates."""

from __future__ import annotations

import argparse
from collections.abc import Iterable
from pathlib import Path
import re
import sys


TIMING_CLASSES = ("setup", "hold", "recovery", "removal")
MIN_SIGNOFF_SLACK = {
    "setup": 0.200,
    "recovery": 0.200,
    "hold": 0.000,
    "removal": 0.000,
}
ALM_LIMIT_PERCENT = 85.0
UNCONSTRAINED_SUFFIX = "sta.unconstrained.rpt"
REPORT_SUFFIXES = (
    "sta.summary",
    "sta.rpt",
    UNCONSTRAINED_SUFFIX,
    "fit.summary",
    "fit.rpt",
)
PROTECTED_HIERARCHIES = (
    "u_hdm0_secure_writer",
    "u_translator",
    "u_encrypt",
    "u_decrypt",
    "u_k1_decrypt",
    "u_k2_encrypt",
)
ROUTING_KEYS = tuple(
    (category, direction)
    for category in ("short", "long high speed")
    for direction in ("right", "left", "up", "down")
)
PROJECT_INPUT_SUFFIXES = {
    ".hex", ".ip", ".mif", ".qip", ".qsf", ".qsys", ".sdc", ".sv",
    ".svh", ".tcl", ".v", ".vh", ".vhd", ".vhdl",
}
EXCLUDED_INPUT_DIRS = {"db", "incremental_db", "output_files", "sim", "simulation", "tb"}
QSF_INPUT_ASSIGNMENTS = (
    "HEX_FILE|IP_FILE|MIF_FILE|QIP_FILE|QSYS_FILE|SDC_FILE|SYSTEMVERILOG_FILE|"
    "TCL_SCRIPT_FILE|VERILOG_FILE|VHDL_FILE"
)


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


def parse_setup_path_tables(text: str) -> list[tuple[int, list[tuple[str, str]]]]:
    """Parse each Quartus setup Summary-of-Paths table."""
    header_re = re.compile(
        r"^\s*Report Timing:\s*Found\s+(\d+)\s+setup paths\b", re.I
    )
    columns_re = re.compile(r";\s*Slack\s*;\s*From Node\s*;\s*To Node\s*;", re.I)
    numeric = re.compile(r"^[+-]?(?:\d+(?:\.\d*)?|\.\d+)$")
    tables: list[tuple[int, list[tuple[str, str]]]] = []
    claimed: int | None = None
    rows: list[tuple[str, str]] = []
    in_table = False

    def finish_table() -> None:
        nonlocal claimed, rows, in_table
        if claimed is not None:
            tables.append((claimed, rows))
        claimed = None
        rows = []
        in_table = False

    for line in text.splitlines():
        if line.lstrip().startswith("Report Timing:"):
            finish_table()
            match = header_re.match(line)
            if match:
                claimed = int(match.group(1))
            continue
        if claimed is None:
            continue
        if columns_re.search(line):
            in_table = True
            continue
        if not in_table:
            continue
        fields = [field.strip() for field in line.strip().strip(";").split(";")]
        if len(fields) >= 3 and numeric.fullmatch(fields[0]):
            rows.append((fields[1], fields[2]))
        elif rows:
            in_table = False
    finish_table()
    return tables


def validate_sta_report(text: str) -> list[tuple[int, list[tuple[str, str]]]]:
    """Require complete Quartus setup tables with a ten-path production sample."""
    tables = parse_setup_path_tables(text)
    if not tables:
        raise ReportError("unrecognized Quartus STA report structure")
    for claimed, rows in tables:
        if claimed == 0:
            raise ReportError("Quartus STA report contains zero setup paths")
        if len(rows) < claimed:
            raise ReportError(
                f"Quartus STA report claims {claimed} setup paths "
                f"but contains {len(rows)} parseable rows"
            )
    if max(len(rows) for _, rows in tables) < 10:
        raise ReportError("Quartus STA report has fewer than 10 parsed worst setup rows")
    return tables


def validate_fitter_report(text: str) -> tuple[int, int, float]:
    """Require a successful Quartus Fitter report with resource content."""
    if re.search(r"Fitter Status\s*(?::|;)\s*Successful\b", text, re.I) is None:
        raise ReportError("unrecognized Quartus Fitter report structure")
    try:
        return parse_alm_usage(text)
    except ReportError as error:
        raise ReportError("unrecognized Quartus Fitter report resource content") from error


def count_setup_ghash_recurrences(
    tables: Iterable[tuple[int, list[tuple[str, str]]]],
) -> int:
    """Count reported setup paths whose source and target are GHASH state."""
    return sum(
        1
        for _, rows in tables
        for source, target in rows
        if "ghash_state" in source.lower() and "ghash_state" in target.lower()
    )


def parse_unconstrained_summary_counts(text: str) -> tuple[int, int]:
    """Return summed setup and hold pair counts from an UCP summary."""
    pattern = re.compile(
        r";\s*(?:Paths from Unconstrained Input Ports \(Pairs-Only\)|"
        r"Paths to Unconstrained Output Ports \(Pairs-Only\))\s*;\s*"
        r"(\d+)\s*;\s*(\d+)\s*;",
        re.I,
    )
    matches = pattern.findall(text)
    if not matches:
        raise ReportError("truncated unconstrained-path endpoint report")
    return (
        sum(int(setup) for setup, _ in matches),
        sum(int(hold) for _, hold in matches),
    )


def validate_unconstrained_evidence(
    sta_text: str, endpoint_text: str
) -> list[tuple[str, str]]:
    sta_setup, sta_hold = parse_unconstrained_summary_counts(sta_text)
    endpoint_setup, endpoint_hold = parse_unconstrained_summary_counts(endpoint_text)
    tables = parse_setup_path_tables(endpoint_text)
    rows = [row for _, table_rows in tables for row in table_rows]
    if (
        endpoint_setup != len(rows)
        or sta_setup != endpoint_setup
        or sta_hold != endpoint_hold
    ):
        raise ReportError(
            "unconstrained-path evidence count mismatch: "
            f"STA-setup={sta_setup}, STA-hold={sta_hold}, "
            f"endpoint-setup={endpoint_setup}, endpoint-hold={endpoint_hold}, "
            f"rows={len(rows)}"
        )
    return rows


def parse_tcl_commands(text: str) -> list[tuple[int, str]]:
    """Reconstruct top-level Tcl commands, failing on uncertain grouping."""
    commands: list[tuple[int, str]] = []
    buffer: list[str] = []
    command_start_line = 1
    line_number = 1
    escaped = False
    in_comment = False
    # Each bracket substitution has its own Tcl word-grouping context.
    contexts: list[dict[str, int | bool]] = [
        {"brace": 0, "quote": False, "command_start": True}
    ]

    def append(character: str) -> None:
        nonlocal command_start_line
        if not buffer and not character.isspace():
            command_start_line = line_number
        buffer.append(character)
        if not character.isspace():
            contexts[-1]["command_start"] = False

    def emit() -> None:
        command = "".join(buffer).strip()
        if command:
            commands.append((command_start_line, command))
        buffer.clear()
        contexts[0]["command_start"] = True

    for character in text:
        context = contexts[-1]
        brace_depth = int(context["brace"])
        quoted = bool(context["quote"])

        if in_comment:
            if character == "\n":
                in_comment = False
                if len(contexts) == 1 and brace_depth == 0 and not quoted:
                    emit()
                else:
                    append(" ")
                    contexts[-1]["command_start"] = True
                line_number += 1
            continue

        if escaped:
            escaped = False
            if character == "\n":
                append(" ")
                line_number += 1
            elif character in "xuU" or character in "01234567":
                raise ReportError(
                    f"numeric Tcl escape sequence \\{character} is forbidden"
                )
            elif character in "[]":
                # Preserve literal brackets so the indirection gate does not
                # mistake escaped selector text for command substitution.
                append("\\")
                append(character)
            else:
                append(character)
            continue

        if character == "\\":
            escaped = True
            continue

        comment_position = (
            brace_depth == 0
            and not quoted
            and (
                bool(context["command_start"])
                or (
                    len(contexts) == 1
                    and bool(buffer)
                    and buffer[-1].isspace()
                )
            )
        )
        if character == "#" and comment_position:
            in_comment = True
            continue

        if brace_depth > 0:
            if character == "{":
                context["brace"] = brace_depth + 1
            elif character == "}":
                context["brace"] = brace_depth - 1
            append(character)
            continue

        if character == '"':
            context["quote"] = not quoted
            append(character)
            continue
        if not quoted and character == "{":
            context["brace"] = 1
            append(character)
            continue
        if character == "[":
            append(character)
            contexts.append(
                {"brace": 0, "quote": False, "command_start": True}
            )
            continue
        if character == "]":
            if len(contexts) == 1:
                raise ReportError("unmatched closing bracket")
            if quoted:
                append(character)
                continue
            append(character)
            contexts.pop()
            contexts[-1]["command_start"] = False
            continue
        if character == "}":
            raise ReportError("unmatched closing brace")

        if character == ";" and not quoted:
            if len(contexts) == 1:
                emit()
            else:
                append(character)
                contexts[-1]["command_start"] = True
            continue
        if character == "\n":
            if len(contexts) == 1 and not quoted:
                emit()
            else:
                append(" ")
                if not quoted:
                    contexts[-1]["command_start"] = True
            line_number += 1
            continue
        append(character)

    if escaped:
        raise ReportError("dangling escape at end of file")
    if len(contexts) != 1:
        raise ReportError("unclosed bracket group at end of file")
    if int(contexts[0]["brace"]) != 0:
        raise ReportError("unclosed brace group at end of file")
    if bool(contexts[0]["quote"]):
        raise ReportError("unclosed quote group at end of file")
    emit()
    return commands


def project_owned_sdc_inputs(repo_root: Path) -> list[Path]:
    """Return only explicit project SDC inputs, excluding generated-IP collateral."""
    design_dir = repo_root / "hardware_test_design"
    qsf = design_dir / "cxltyp2_ed.qsf"
    if not qsf.is_file():
        return []
    assignment_re = re.compile(
        r"^\s*set_global_assignment\s+-name\s+SDC_FILE\s+"
        r"(?:\{([^}]+)\}|\"([^\"]+)\"|(\S+))",
        re.I,
    )
    sources: set[Path] = set()
    for line in qsf.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.lstrip().startswith("#"):
            continue
        match = assignment_re.match(line)
        if match is None:
            continue
        value = next(group for group in match.groups() if group is not None)
        if "$" in value:
            continue
        referenced = (design_dir / value).resolve()
        if referenced.is_file():
            sources.add(referenced)
    return sorted(sources)


def dynamic_timing_exception_reason(command: str) -> str | None:
    """Reject Tcl substitutions that can hide a protected endpoint."""
    if "$" in command:
        return "variable substitution"
    allowed_queries = {
        "get_cells", "get_clocks", "get_keepers", "get_nets", "get_pins",
        "get_ports", "get_registers",
    }
    for match in re.finditer(
        r"(?<!\\)\[\s*([A-Za-z_][A-Za-z0-9_:]*)", command
    ):
        command_name = match.group(1).rsplit("::", 1)[-1].lower()
        if command_name not in allowed_queries:
            return f"non-whitelisted command substitution [{match.group(1)}]"
    return None


def timing_exception_commands(command: str) -> list[str]:
    """Extract set_false/multicycle invocations from a parsed Tcl command/body."""
    starts = list(
        re.finditer(r"\bset_(?:false|multicycle)_path\b", command, re.I)
    )
    extracted: list[str] = []
    for start in starts:
        fragment: list[str] = []
        brace_depth = 0
        bracket_depth = 0
        quoted = False
        escaped = False
        for character in command[start.start():]:
            if escaped:
                fragment.extend(("\\", character))
                escaped = False
                continue
            if character == "\\":
                escaped = True
                continue
            if character == '"':
                quoted = not quoted
            elif not quoted:
                if character == "{":
                    brace_depth += 1
                elif character == "}" and brace_depth:
                    brace_depth -= 1
                elif character == "[":
                    bracket_depth += 1
                elif character == "]" and bracket_depth:
                    bracket_depth -= 1
                elif (
                    character in ";\n"
                    and brace_depth == 0
                    and bracket_depth == 0
                ):
                    break
            fragment.append(character)
        if escaped:
            fragment.append("\\")
        extracted.append("".join(fragment).strip())
    return extracted


def timing_exception_violations(repo_root: Path) -> list[str]:
    violations: list[str] = []
    design_dir = repo_root / "hardware_test_design"
    if not design_dir.is_dir():
        return violations
    sdc_files = project_owned_sdc_inputs(repo_root)
    for sdc in sdc_files:
        try:
            commands = parse_tcl_commands(
                sdc.read_text(encoding="utf-8", errors="replace")
            )
        except (OSError, ReportError) as error:
            violations.append(
                f"cannot safely parse timing constraints: {sdc}: {error}"
            )
            continue

        for line_number, active in commands:
            for exception in timing_exception_commands(active):
                dynamic_reason = dynamic_timing_exception_reason(exception)
                if dynamic_reason is not None:
                    violations.append(
                        f"dynamic timing exception is not allowed: "
                        f"{sdc}:{line_number}: {dynamic_reason}: {exception}"
                    )
                    continue
                if any(
                    name.lower() in exception.lower()
                    for name in PROTECTED_HIERARCHIES
                ):
                    violations.append(
                        f"timing exception targets secure datapath: "
                        f"{sdc}:{line_number}: {exception}"
                    )
    return violations


def parse_routing_demands(*texts: str) -> dict[tuple[str, str], int]:
    detail_prefix = re.compile(
        r"Estimated peak\s+(short|long high speed)\s+"
        r"(right|left|up|down)\s+directional wire demand\s*:",
        re.I,
    )
    detail = re.compile(
        r"Estimated peak\s+(short|long high speed)\s+"
        r"(right|left|up|down)\s+directional wire demand\s*:\s*(\d+)%",
        re.I,
    )
    demands: dict[tuple[str, str], int] = {}
    malformed = False
    for text in texts:
        for line in text.splitlines():
            if detail_prefix.search(line) is None:
                continue
            match = detail.search(line)
            if match is None:
                malformed = True
                continue
            key = (match.group(1).lower(), match.group(2).lower())
            demands[key] = max(demands.get(key, 0), int(match.group(3)))
    if malformed:
        raise ReportError("malformed routing demand evidence")
    missing = [key for key in ROUTING_KEYS if key not in demands]
    if missing:
        if not demands:
            raise ReportError("missing routing demand evidence")
        category, direction = missing[0]
        raise ReportError(
            f"missing routing demand evidence for {category} {direction}"
        )
    return demands


def effective_design_inputs(repo_root: Path) -> list[Path]:
    """Inventory source-like hardware inputs while excluding generated results."""
    design_dir = repo_root / "hardware_test_design"
    sources: set[Path] = set()
    input_roots = [design_dir]
    qsf = design_dir / "cxltyp2_ed.qsf"
    if qsf.is_file():
        assignment_re = re.compile(
            rf"^\s*set_global_assignment\s+-name\s+(?:{QSF_INPUT_ASSIGNMENTS})\s+"
            r"(?:\{([^}]+)\}|\"([^\"]+)\"|(\S+))",
            re.I,
        )
        for line in qsf.read_text(encoding="utf-8", errors="replace").splitlines():
            if line.lstrip().startswith("#"):
                continue
            match = assignment_re.match(line)
            if match is None:
                continue
            value = next(group for group in match.groups() if group is not None)
            if "$" in value:
                continue
            referenced = (design_dir / value).resolve()
            if referenced.is_file():
                sources.add(referenced)
                try:
                    referenced.relative_to(design_dir.resolve())
                except ValueError:
                    input_roots.append(referenced.parent)

    for input_root in input_roots:
        if not input_root.is_dir():
            continue
        for path in input_root.rglob("*"):
            relative_parts = path.relative_to(input_root).parts[:-1]
            excluded = any(
                part in EXCLUDED_INPUT_DIRS or part.startswith("obj_dir")
                for part in relative_parts
            )
            if path.is_file() and not excluded and path.suffix.lower() in PROJECT_INPUT_SUFFIXES:
                sources.add(path.resolve())
    sources.update(
        (
            (repo_root / "firmware" / "stage0.hex").resolve(),
            (repo_root / "firmware" / "stage1.hex").resolve(),
        )
    )
    return sorted(path for path in sources if path.is_file())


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
    default_repo_root = Path(__file__).resolve().parent.parent
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo-root", type=Path, default=default_repo_root)
    parser.add_argument(
        "--report-dir",
        type=Path,
        default=None,
        help="directory containing the four final Quartus reports",
    )
    parser.add_argument("--prefix", default="cxltyp2_ed", help="Quartus revision prefix")
    parser.add_argument(
        "--source",
        action="append",
        type=Path,
        help=(
            "security input for freshness checking (repeatable; defaults to the "
            "effective hardware-project inventory)"
        ),
    )
    parser.add_argument(
        "--list-inputs",
        action="store_true",
        help="print the effective design-input inventory and exit",
    )
    parser.add_argument(
        "--build-log",
        type=Path,
        help="build log containing detailed fitter routing-demand messages",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    repo_root = args.repo_root.resolve()
    if args.list_inputs:
        for source in effective_design_inputs(repo_root):
            print(source)
        return 0
    report_dir = (
        args.report_dir
        if args.report_dir is not None
        else repo_root / "hardware_test_design" / "output_files"
    )
    reports = {
        suffix: report_dir / f"{args.prefix}.{suffix}" for suffix in REPORT_SUFFIXES
    }
    missing = [str(path) for path in reports.values() if not path.is_file()]
    if missing:
        for path in missing:
            if path.endswith(UNCONSTRAINED_SUFFIX):
                print(
                    f"ERROR: missing unconstrained-path endpoint report {path}",
                    file=sys.stderr,
                )
            else:
                print(f"ERROR: missing required report {path}", file=sys.stderr)
        return 2

    try:
        texts = {suffix: path.read_text(encoding="utf-8", errors="replace")
                 for suffix, path in reports.items()}
        build_log_text = ""
        if args.build_log is not None:
            if not args.build_log.is_file():
                raise ReportError(f"missing build log {args.build_log}")
            build_log_text = args.build_log.read_text(
                encoding="utf-8", errors="replace"
            )
        slacks = parse_worst_slacks(texts["sta.summary"])
        setup_tables = validate_sta_report(texts["sta.rpt"])
        unconstrained_rows = validate_unconstrained_evidence(
            texts["sta.rpt"], texts[UNCONSTRAINED_SUFFIX]
        )
        fit_summary_usage = validate_fitter_report(texts["fit.summary"])
        fit_report_usage = validate_fitter_report(texts["fit.rpt"])
        alm_used, alm_total, alm_percent = max(
            (fit_summary_usage, fit_report_usage), key=lambda value: value[2]
        )
        recurrence_count = count_setup_ghash_recurrences(setup_tables)
        routing_demands = parse_routing_demands(texts["fit.rpt"], build_log_text)
        sources = args.source if args.source else effective_design_inputs(repo_root)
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
        minimum = MIN_SIGNOFF_SLACK[kind]
        if slacks[kind] < minimum:
            violations.append(
                f"{kind} slack {slacks[kind]:.3f} ns is below {minimum:.3f} ns"
            )
    for source, target in unconstrained_rows:
        path = f"{source}|{target}".lower()
        if any(name.lower() in path for name in PROTECTED_HIERARCHIES):
            violations.append(
                f"unconstrained secure datapath: {source} -> {target}"
            )
    violations.extend(timing_exception_violations(repo_root))
    for key, demand in routing_demands.items():
        if demand > 100:
            violations.append(
                f"routing demand {demand}% exceeds 100% ({key[0]} {key[1]})"
            )
    if alm_percent >= ALM_LIMIT_PERCENT:
        violations.append(
            f"ALM utilization {alm_percent:.2f}% is at or above {ALM_LIMIT_PERCENT:.2f}%"
        )
    if recurrence_count:
        violations.append(f"residual GHASH recurrence paths: {recurrence_count}")
    for report, source in stale:
        if report.name.endswith(UNCONSTRAINED_SUFFIX):
            violations.append(
                f"stale unconstrained-path endpoint report {report} older than "
                f"security RTL input {source}"
            )
        else:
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
