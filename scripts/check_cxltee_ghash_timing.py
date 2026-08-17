#!/usr/bin/env python3
"""Fail closed unless the fitted CXLTEE image meets timing/resource gates."""

from __future__ import annotations

import argparse
from collections.abc import Iterable
from dataclasses import dataclass
from fnmatch import fnmatchcase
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
ADMISSION_SUFFIX = "sta.admission.rpt"
CXL_DOMAIN_SUFFIX = "sta.cxl-domain.rpt"
REPORT_SUFFIXES = (
    "sta.summary",
    "sta.rpt",
    UNCONSTRAINED_SUFFIX,
    ADMISSION_SUFFIX,
    CXL_DOMAIN_SUFFIX,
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
EDITABLE_CXL_HIERARCHIES = (
    "u_hdm0_secure_writer",
    "u_rocket_tee",
    "u_mc_top",
    "u_cxltee_axi_admission_gate",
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
VIRTUAL_OUTPUT_PORTS = frozenset(
    {
        "pll_lock_o",
        "cxl_cold_rst_n",
        "cxl_warm_rst_n",
        "tee_key_ready",
        "crypto_ready",
    }
)
UCP_ROLE_SPECS = {
    "pll_lock": ("pll_lock_o", r"tennm_pll~pll_e_reg__nff$"),
    "cold_reset": (
        "cxl_cold_rst_n",
        r"cxl_pld_core_cold_sync\|dreg\[1\]$",
    ),
    "warm_reset": (
        "cxl_warm_rst_n",
        r"cxl_pld_core_warm_sync\|dreg\[1\](?:~SynDup)?$",
    ),
    "tee_key_ready": ("tee_key_ready", r"u_rocket_tee\|tee_key_ready$"),
    "crypto_ingress": (
        "crypto_ready",
        r"u_rocket_tee\|u_cxltee_trust_control\|u_boundary\|"
        r"u_ingress_key_vault\|active_valid(?:~DUPLICATE)?$",
    ),
    "crypto_tx": (
        "crypto_ready",
        r"u_rocket_tee\|u_cxltee_trust_control\|u_boundary\|"
        r"u_key_vault\|tx_active_valid(?:~DUPLICATE)?$",
    ),
    "crypto_rx": (
        "crypto_ready",
        r"u_rocket_tee\|u_cxltee_trust_control\|u_boundary\|"
        r"u_key_vault\|rx_active_valid(?:~DUPLICATE)?$",
    ),
}
UCP_SOURCE_PATTERNS = {
    target: tuple(
        pattern
        for role_target, pattern in UCP_ROLE_SPECS.values()
        if role_target == target
    )
    for target in VIRTUAL_OUTPUT_PORTS
}


@dataclass(frozen=True)
class UcpPair:
    source: str
    target: str
    clock: str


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


def _exact_integer_marker(text: str, name: str) -> int:
    matches = re.findall(rf"(?m)^{re.escape(name)}=(\d+)\s*$", text)
    if len(matches) != 1:
        raise ReportError(f"missing unique {name} marker")
    return int(matches[0])


def validate_admission_report(text: str) -> None:
    """Prove the former BBS-to-FIFO feedback path is cut by registers."""
    sources = _exact_integer_marker(text, "CXLTEE_ADMISSION_SOURCE_COUNT")
    targets = _exact_integer_marker(text, "CXLTEE_ADMISSION_TARGET_COUNT")
    direct = _exact_integer_marker(text, "CXLTEE_ADMISSION_DIRECT_PATHS")
    if sources < 1 or targets < 1:
        raise ReportError("admission timing endpoint collection is empty")
    forbidden = (
        "u_hdm0_read_iopmp",
        "u_hdm0_write_iopmp",
        "write_permit",
        "read_permit",
    )
    if any(token in text for token in forbidden):
        raise ReportError("legacy combinational admission logic remains in path")
    found_match = re.search(
        r"Report Timing:\s*Found\s+(\d+)\s+setup paths\b", text
    )
    if found_match is None or int(found_match.group(1)) != direct:
        raise ReportError("admission direct-path marker disagrees with timing table")
    if direct == 0:
        return

    # The wildcard endpoint names also match an immutable request-state to
    # FIFO path inside the R-Tile CXL hard IP.  It is not the removed editable
    # admission feedback path, so allow it only when every reported summary
    # row remains wholly under the hard-IP request engine.
    rows: list[tuple[str, str]] = []
    for line in text.splitlines():
        fields = _semicolon_fields(line)
        if fields is None or len(fields) < 3:
            continue
        try:
            float(fields[0])
        except ValueError:
            continue
        if "|" in fields[1] and "|" in fields[2]:
            rows.append((fields[1], fields[2]))
    if len(rows) != direct:
        raise ReportError(
            f"admission timing report claims {direct} direct paths but "
            f"contains {len(rows)} summary rows"
        )
    required = ("u_cxl_ip|", "inst_devmem_requests|")
    for source, target in rows:
        if not all(token in source and token in target for token in required):
            raise ReportError("admission direct path escapes immutable CXL hard IP")
        if any(token in source or token in target for token in EDITABLE_CXL_HIERARCHIES):
            raise ReportError("editable admission logic remains in direct path")


def parse_cxl_domain_paths(text: str) -> list[tuple[float, str, str]]:
    """Parse the complete 250-row CXL-core setup audit."""
    clock_count = _exact_integer_marker(text, "CXLTEE_CXL_CLOCK_COUNT")
    requested = _exact_integer_marker(text, "CXLTEE_CXL_DOMAIN_NPATHS")
    if clock_count != 1:
        raise ReportError(
            f"CXL core clock selection matched {clock_count}, expected exactly 1"
        )
    if requested != 250:
        raise ReportError(f"CXL domain audit requested {requested} paths, expected 250")
    tables = validate_sta_report(text)
    if len(tables) != 1 or tables[0][0] != 250 or len(tables[0][1]) != 250:
        raise ReportError("CXL domain audit must contain exactly 250 setup paths")

    numeric = re.compile(r"^[+-]?(?:\d+(?:\.\d*)?|\.\d+)$")
    paths: list[tuple[float, str, str]] = []
    in_summary = False
    for line in text.splitlines():
        if re.search(r";\s*Slack\s*;\s*From Node\s*;\s*To Node\s*;", line):
            in_summary = True
            continue
        if not in_summary:
            continue
        fields = [field.strip() for field in line.strip().strip(";").split(";")]
        if len(fields) >= 3 and numeric.fullmatch(fields[0]):
            paths.append((float(fields[0]), fields[1], fields[2]))
            if len(paths) == requested:
                break
        elif paths:
            in_summary = False
    if len(paths) != 250:
        raise ReportError(
            f"CXL domain audit has {len(paths)} detailed rows, expected 250"
        )
    return paths


def validate_fitter_report(text: str) -> tuple[int, int, float]:
    """Require a successful Quartus Fitter report with resource content."""
    if re.search(r"Fitter Status\s*(?::|;)\s*Successful\b", text, re.I) is None:
        raise ReportError("unrecognized Quartus Fitter report structure")
    try:
        return parse_alm_usage(text)
    except ReportError as error:
        raise ReportError("unrecognized Quartus Fitter report resource content") from error


def validate_k2_retiming_evidence(fit_text: str) -> None:
    """Reject asynchronous-clear retiming restrictions in the K2 hierarchy."""
    previous_table_row = ""
    for line in fit_text.splitlines():
        fields = _semicolon_fields(line)
        is_continuation_row = (
            fields is not None
            and len(fields) == 6
            and not any(fields[:5])
        )
        if "HAS_ASYNCH_CLEAR" in line and (
            "u_k2_encrypt|" in line
            or (
                is_continuation_row
                and "u_k2_encrypt|" in previous_table_row
            )
        ):
            raise ReportError(
                "K2 key schedule retains asynchronous-clear restriction"
            )
        previous_table_row = line if fields is not None else ""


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
    """Return counts from complete, heading-delimited canonical UCP summaries."""
    expected_properties = (
        "Illegal Clocks",
        "Unconstrained Clocks",
        "Unconstrained Input Ports",
        "Paths from Unconstrained Input Ports (Pairs-Only)",
        "Unconstrained Output Ports",
        "Paths to Unconstrained Output Ports (Pairs-Only)",
    )
    summaries: list[tuple[tuple[int, int], ...]] = []
    state = "outside"
    rows: list[tuple[str, int, int]] = []
    border_shape: tuple[int, ...] | None = None
    title_border_shape: tuple[int, ...] | None = None
    previous_line = ""

    for line in text.splitlines():
        stripped = line.strip()
        preceding_line = previous_line
        previous_line = stripped
        fields = _semicolon_fields(line)
        field_widths = _semicolon_field_widths(line)
        if fields == ["Unconstrained Paths Summary"]:
            if state != "outside":
                raise ReportError("truncated unconstrained-path summary section")
            title_border = _quartus_border_shape(preceding_line)
            if (
                title_border is None
                or len(title_border) != 1
                or title_border[0] < len("Unconstrained Paths Summary")
                or field_widths != title_border
            ):
                raise ReportError(
                    "malformed unconstrained-path summary structure"
                )
            state = "column_border"
            title_border_shape = title_border
            rows = []
            continue
        if state == "outside":
            continue
        if not stripped:
            continue
        if state == "column_border":
            border_shape = _quartus_border_shape(stripped)
            if (
                border_shape is None
                or len(border_shape) != 3
                or any(width < 3 for width in border_shape)
            ):
                raise ReportError(
                    "malformed unconstrained-path summary structure"
                )
            state = "header"
            continue
        if state == "header":
            if fields is None or [field.lower() for field in fields] != [
                "property",
                "setup",
                "hold",
            ]:
                raise ReportError("malformed unconstrained-path summary header")
            header_widths = field_widths
            state = "header_border"
            continue
        if state == "header_border":
            if (
                _quartus_border_shape(stripped) != border_shape
                or header_widths != border_shape
            ):
                raise ReportError(
                    "malformed unconstrained-path summary structure"
                )
            state = "rows"
            continue
        closing_border = _quartus_border_shape(stripped)
        if closing_border is not None:
            if closing_border != border_shape:
                raise ReportError(
                    "malformed unconstrained-path summary structure"
                )
            if title_border_shape != (
                sum(border_shape) + len(border_shape) - 1,
            ):
                raise ReportError(
                    "malformed unconstrained-path summary structure"
                )
            if tuple(row[0] for row in rows) != expected_properties:
                raise ReportError("malformed unconstrained-path summary property order")
            summaries.append(tuple((row[1], row[2]) for row in rows))
            rows = []
            state = "outside"
            continue
        if fields is None:
            raise ReportError("malformed unconstrained-path summary structure")
        if len(fields) != 3 or not fields[1].isdigit() or not fields[2].isdigit():
            raise ReportError("malformed unconstrained-path summary row")
        if field_widths != border_shape:
            raise ReportError("malformed unconstrained-path summary structure")
        rows.append((fields[0], int(fields[1]), int(fields[2])))

    if state != "outside":
        raise ReportError("truncated unconstrained-path summary section")
    if not summaries:
        raise ReportError("truncated unconstrained-path endpoint report")
    canonical = set(summaries)
    if len(canonical) != 1:
        raise ReportError("conflicting unconstrained-path summaries")
    summary = next(iter(canonical))
    expected_counts = ((0, 0), (0, 0), (0, 0), (0, 0), (5, 5))
    if summary[:5] != expected_counts:
        property_index = next(
            index
            for index, expected in enumerate(expected_counts)
            if summary[index] != expected
        )
        raise ReportError(
            "unconstrained-path summary property mismatch for "
            f"{expected_properties[property_index]}"
        )
    if summary[3] != (0, 0):
        raise ReportError("unconstrained input pair count must be zero")
    return summary[5]


def _semicolon_fields(line: str) -> list[str] | None:
    stripped = line.strip()
    if not stripped.startswith(";") or not stripped.endswith(";"):
        return None
    return [field.strip() for field in stripped[1:-1].split(";")]


def _semicolon_field_widths(line: str) -> tuple[int, ...] | None:
    stripped = line.strip()
    if not stripped.startswith(";") or not stripped.endswith(";"):
        return None
    return tuple(len(field) for field in stripped[1:-1].split(";"))


def _quartus_border_shape(line: str) -> tuple[int, ...] | None:
    if re.fullmatch(r"\+(?:-{3,}\+)+", line) is None:
        return None
    return tuple(len(segment) for segment in line[1:-1].split("+"))


def parse_ucp_pair_tables(text: str) -> tuple[tuple[UcpPair, ...], tuple[UcpPair, ...]]:
    """Parse exact Quartus Setup/Hold pairs-only output-port tables."""
    tables: dict[str, list[UcpPair]] = {}
    analysis: str | None = None
    state = "outside"
    seen_analyses: set[str] = set()
    complete_analyses: set[str] = set()
    border_shape: tuple[int, ...] | None = None
    title_border_shape: tuple[int, ...] | None = None
    previous_line = ""

    for line in text.splitlines():
        stripped = line.strip()
        preceding_line = previous_line
        previous_line = stripped
        fields = _semicolon_fields(line)
        field_widths = _semicolon_field_widths(line)
        if fields in (["Setup Analysis"], ["Hold Analysis"]):
            if analysis is not None and state != "done":
                if state == "rows":
                    raise ReportError(
                        f"missing {analysis} unconstrained pair table terminator"
                    )
                if state == "header":
                    raise ReportError(
                        "missing exact From ; To ; From Clocks header"
                    )
                raise ReportError(
                    f"incomplete {analysis} analysis section before new analysis"
                )
            next_analysis = fields[0].split()[0]
            if next_analysis in seen_analyses:
                raise ReportError(f"duplicate {next_analysis} analysis section")
            analysis = next_analysis
            seen_analyses.add(analysis)
            state = "analysis"
            continue
        if analysis is None:
            continue
        if fields == ["Paths to Unconstrained Output Ports (Pairs-Only)"]:
            if analysis in tables:
                raise ReportError(
                    f"duplicate unconstrained pair table in {analysis} analysis"
                )
            title_border = _quartus_border_shape(preceding_line)
            if (
                state != "analysis"
                or title_border is None
                or len(title_border) != 1
                or title_border[0]
                < len("Paths to Unconstrained Output Ports (Pairs-Only)")
                or field_widths != title_border
            ):
                raise ReportError(
                    f"malformed {analysis} unconstrained pair table structure"
                )
            tables[analysis] = []
            title_border_shape = title_border
            state = "column_border"
            continue
        if state == "column_border":
            if not stripped:
                continue
            border_shape = _quartus_border_shape(stripped)
            if (
                border_shape is None
                or len(border_shape) != 3
                or any(width < 3 for width in border_shape)
            ):
                raise ReportError(
                    f"malformed {analysis} unconstrained pair table structure"
                )
            state = "header"
            continue
        if state == "header":
            if not stripped:
                continue
            if fields is None:
                raise ReportError(
                    f"malformed {analysis} unconstrained pair table structure"
                )
            if fields != ["From", "To", "From Clocks"]:
                raise ReportError("missing exact From ; To ; From Clocks header")
            header_widths = field_widths
            state = "header_border"
            continue
        if state == "header_border":
            if not stripped:
                continue
            if (
                _quartus_border_shape(stripped) != border_shape
                or header_widths != border_shape
            ):
                raise ReportError(
                    f"malformed {analysis} unconstrained pair table structure"
                )
            state = "rows"
            continue
        if state != "rows":
            continue
        if fields is None:
            if not stripped:
                continue
            closing_border = _quartus_border_shape(stripped)
            if closing_border is not None:
                if closing_border != border_shape or not tables[analysis]:
                    raise ReportError(
                        f"malformed {analysis} unconstrained pair table structure"
                    )
                if title_border_shape != (
                    sum(border_shape) + len(border_shape) - 1,
                ):
                    raise ReportError(
                        f"malformed {analysis} unconstrained pair table structure"
                    )
                state = "done"
                complete_analyses.add(analysis)
                continue
            if stripped.startswith("+") or stripped.endswith("+"):
                raise ReportError(
                    f"malformed {analysis} unconstrained pair table structure"
                )
            raise ReportError(
                f"malformed unconstrained pair row in {analysis} analysis"
            )
        if len(fields) == 1:
            raise ReportError(
                f"missing {analysis} unconstrained pair table terminator"
            )
        if len(fields) != 3 or any(not field for field in fields):
            raise ReportError(
                f"malformed unconstrained pair row in {analysis} analysis"
            )
        if field_widths != border_shape:
            raise ReportError(
                f"malformed {analysis} unconstrained pair table structure"
            )
        pair = UcpPair(*fields)
        pair_key = (pair.source, pair.target)
        if any((row.source, row.target) == pair_key for row in tables[analysis]):
            raise ReportError(
                f"duplicate unconstrained pair in {analysis} analysis: "
                f"{pair.source} -> {pair.target}"
            )
        tables[analysis].append(pair)

    if analysis is not None and state == "header":
        raise ReportError("missing exact From ; To ; From Clocks header")
    if analysis is not None and state in ("column_border", "header_border"):
        raise ReportError(
            f"malformed {analysis} unconstrained pair table structure"
        )
    if analysis is not None and state == "rows":
        raise ReportError(
            f"missing {analysis} unconstrained pair table terminator"
        )
    if analysis is not None and state == "analysis":
        raise ReportError(f"incomplete {analysis} analysis section at EOF")
    for required in ("Setup", "Hold"):
        if required not in seen_analyses:
            raise ReportError(f"missing {required} unconstrained pair table")
        if required not in tables:
            raise ReportError(f"missing {required} unconstrained pair table")
        if required not in complete_analyses or not tables[required]:
            raise ReportError(f"truncated {required} unconstrained pair table")
    return tuple(tables["Setup"]), tuple(tables["Hold"])


def validate_virtual_output_policy(
    setup_pairs: tuple[UcpPair, ...], hold_pairs: tuple[UcpPair, ...]
) -> None:
    """Require the same seven reviewed virtual-output pairs in both analyses."""
    for analysis, pairs in (("Setup", setup_pairs), ("Hold", hold_pairs)):
        targets = {pair.target for pair in pairs}
        if targets != VIRTUAL_OUTPUT_PORTS:
            raise ReportError(
                f"virtual output target set mismatch in {analysis} analysis"
            )
        if len(pairs) != 7:
            raise ReportError(
                f"unreviewed unconstrained pair count in {analysis} analysis: "
                f"expected exactly 7, found {len(pairs)}"
            )
        roles: list[str] = []
        for pair in pairs:
            patterns = UCP_SOURCE_PATTERNS[pair.target]
            matches = sum(
                re.search(pattern, pair.source) is not None for pattern in patterns
            )
            if matches != 1:
                raise ReportError(
                    f"source is not approved for {pair.target} in {analysis} "
                    f"analysis: {pair.source}"
                )
            matching_roles = [
                role
                for role, (target, pattern) in UCP_ROLE_SPECS.items()
                if target == pair.target and re.search(pattern, pair.source) is not None
            ]
            if len(matching_roles) != 1:
                raise ReportError(
                    f"unconstrained pair has ambiguous role in {analysis} "
                    f"analysis: {pair.source} -> {pair.target}"
                )
            roles.append(matching_roles[0])
        role_counts = {role: roles.count(role) for role in UCP_ROLE_SPECS}
        if set(roles) != set(UCP_ROLE_SPECS) or any(
            count != 1 for count in role_counts.values()
        ):
            missing = sorted(role for role, count in role_counts.items() if count == 0)
            duplicate = sorted(role for role, count in role_counts.items() if count > 1)
            raise ReportError(
                f"unconstrained role set mismatch in {analysis} analysis: "
                f"missing={missing}, duplicate={duplicate}"
            )
    setup_set = set(setup_pairs)
    hold_set = set(hold_pairs)
    if setup_set != hold_set:
        raise ReportError("Setup and Hold unconstrained pair sets differ")


def validate_unconstrained_evidence(
    sta_text: str, endpoint_text: str
) -> tuple[tuple[UcpPair, ...], tuple[UcpPair, ...]]:
    sta_setup, sta_hold = parse_unconstrained_summary_counts(sta_text)
    endpoint_setup, endpoint_hold = parse_unconstrained_summary_counts(endpoint_text)
    setup_pairs, hold_pairs = parse_ucp_pair_tables(endpoint_text)
    if (
        endpoint_setup != len(setup_pairs)
        or endpoint_hold != len(hold_pairs)
        or sta_setup != endpoint_setup
        or sta_hold != endpoint_hold
    ):
        raise ReportError(
            "unconstrained-path evidence count mismatch: "
            f"STA-setup={sta_setup}, STA-hold={sta_hold}, "
            f"endpoint-setup={endpoint_setup}, endpoint-hold={endpoint_hold}, "
            f"setup-rows={len(setup_pairs)}, hold-rows={len(hold_pairs)}"
        )
    validate_virtual_output_policy(setup_pairs, hold_pairs)
    return setup_pairs, hold_pairs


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


def _normalize_simple_tcl_word(
    word: str, *, allow_glob: bool = False
) -> str | None:
    """Normalize one substitution-free Tcl word used as a QSF selector."""
    if len(word) >= 2 and (
        (word[0] == "{" and word[-1] == "}")
        or (word[0] == '"' and word[-1] == '"')
    ):
        value = word[1:-1]
    elif any(character in word for character in "{}\""):
        return None
    else:
        value = word
    if not value or any(character.isspace() for character in value):
        return None
    if any(character in value for character in "$\\{}\""):
        return None
    if not allow_glob and any(character in value for character in "[]"):
        return None
    if allow_glob and any(
        character in value.replace("[*]", "") for character in "[]"
    ):
        return None
    return value


def validate_virtual_pin_assignments(repo_root: Path) -> None:
    """Require literal, unique QSF evidence for the five reviewed UCP ports."""
    qsf = repo_root / "hardware_test_design" / "cxltyp2_ed.qsf"
    if not qsf.is_file():
        raise ReportError(f"missing active QSF {qsf}")
    tcl_word = r'(?:\{[^{}\s]*\}|"[^"\s]*"|\S+)'
    assignment_re = re.compile(
        rf"^\s*set_instance_assignment\s+-name\s+VIRTUAL_PIN\s+({tcl_word})\s+"
        rf"-to\s+({tcl_word})\s+-entity\s+({tcl_word})\s*$",
        re.I,
    )
    approved_assignments: dict[str, list[tuple[str, str, int]]] = {
        target: [] for target in VIRTUAL_OUTPUT_PORTS
    }
    for line_number, line in enumerate(
        qsf.read_text(encoding="utf-8", errors="replace").splitlines(), 1
    ):
        stripped = line.strip()
        if not stripped or stripped.startswith("#"):
            continue
        if re.search(r"(?:^|\s)-name\s+VIRTUAL_PIN\b", line, re.I) is None:
            continue
        match = assignment_re.fullmatch(line)
        if match is None:
            raise ReportError(
                f"malformed or dynamic VIRTUAL_PIN assignment "
                f"in {qsf}:{line_number}"
            )
        raw_state, raw_target, raw_entity = match.groups()
        state = _normalize_simple_tcl_word(raw_state)
        parsed_target = _normalize_simple_tcl_word(raw_target, allow_glob=True)
        entity = _normalize_simple_tcl_word(raw_entity)
        if state is None or parsed_target is None or entity is None:
            raise ReportError(
                f"dynamic VIRTUAL_PIN assignment in {qsf}:{line_number}"
            )
        overlapping_targets = sorted(
            target
            for target in VIRTUAL_OUTPUT_PORTS
            if fnmatchcase(target, parsed_target)
        )
        if parsed_target not in VIRTUAL_OUTPUT_PORTS:
            if overlapping_targets:
                raise ReportError(
                    f"VIRTUAL_PIN selector {parsed_target} overlaps approved target "
                    f"in {qsf}:{line_number}: {overlapping_targets}"
                )
            continue
        target = parsed_target
        if state.upper() == "OFF":
            raise ReportError(
                f"VIRTUAL_PIN OFF assignment in {qsf}:{line_number}: {target}"
            )
        if state.upper() != "ON":
            raise ReportError(
                f"malformed VIRTUAL_PIN assignment for {target} "
                f"in {qsf}:{line_number}"
            )
        if entity != "rv64_cxl_fpga_top":
            raise ReportError(
                f"VIRTUAL_PIN assignment for {target} has wrong entity "
                f"in {qsf}:{line_number}"
            )
        approved_assignments[target].append((state, entity, line_number))
    for target in sorted(VIRTUAL_OUTPUT_PORTS):
        count = len(approved_assignments[target])
        if count == 0:
            raise ReportError(f"missing exact VIRTUAL_PIN assignment for {target}")
        if count != 1:
            raise ReportError(
                f"duplicate exact VIRTUAL_PIN assignments for {target}: {count}"
            )


def _strip_sv_comments(text: str) -> str:
    def blank(match: re.Match[str]) -> str:
        return "".join("\n" if character == "\n" else " " for character in match.group())

    without_blocks = re.sub(r"/\*.*?\*/", blank, text, flags=re.S)
    return re.sub(r"//[^\n]*", blank, without_blocks)


def _colon_closes_ternary(text: str, colon_offset: int) -> bool:
    prefix = text[:colon_offset]
    prefix = re.sub(r'"(?:\\.|[^"\\])*"', "", prefix)
    prefix = re.sub(
        r"\b(?:\d+)?'[sS]?[bBoOdDhH][0-9a-fA-F_xXzZ?]+",
        "",
        prefix,
    )
    pending_ternaries = 0
    for index, character in enumerate(prefix):
        if character == ";":
            pending_ternaries = 0
        elif character == "?":
            pending_ternaries += 1
        elif character == ":" and pending_ternaries:
            previous = prefix[index - 1] if index else ""
            following = prefix[index + 1] if index + 1 < len(prefix) else ""
            if previous != ":" and following != ":":
                pending_ternaries -= 1
    return pending_ternaries > 0


def validate_static_virtual_output_sources(repo_root: Path) -> None:
    """Validate the source equations that intentionally drive virtual outputs."""
    source_dir = repo_root / "hardware_test_design" / "common" / "rv64"
    rv64_top = source_dir / "rv64_cxl_top.sv"
    boundary = source_dir / "cxltee_security_boundary.sv"
    if not rv64_top.is_file() or not boundary.is_file():
        raise ReportError("missing CXLTEE virtual-output source RTL")

    rv64_text = rv64_top.read_text(encoding="utf-8", errors="replace")
    clean_rv64 = _strip_sv_comments(rv64_text)
    crypto_assign_re = re.compile(
        r"\bassign\s+crypto_ready\s*=\s*trust_keys_ready\s*;"
    )
    crypto_assignments = list(
        re.finditer(r"\bassign\s+crypto_ready\s*=", clean_rv64)
    )
    exact_crypto = list(crypto_assign_re.finditer(clean_rv64))
    if len(crypto_assignments) != 1 or len(exact_crypto) != 1:
        raise ReportError(
            "rv64_cxl_top.sv must contain exactly one "
            "assign crypto_ready = trust_keys_ready; source equation"
        )

    marker = "// Key derivation state machine"
    if rv64_text.count(marker) != 1:
        raise ReportError("missing unique Key derivation state machine marker")
    marker_offset = rv64_text.index(marker) + len(marker)
    crypto_offset = exact_crypto[0].start()
    if marker_offset >= crypto_offset:
        raise ReportError("crypto_ready assignment must follow key derivation state")
    owner_region = clean_rv64[marker_offset:crypto_offset]
    always_ff_re = re.compile(
        r"\balways_ff\s*@\s*\([^)]*\)\s*begin\b"
    )
    expected_owner_re = re.compile(
        r"always_ff\s*@\s*\(\s*posedge\s+sys_clk\s+or\s+"
        r"negedge\s+sys_rst_n\s*\)\s*begin\b"
    )
    blocks: list[tuple[int, int, str]] = []
    for always_ff in always_ff_re.finditer(owner_region):
        block_start = marker_offset + always_ff.start()
        begin_start = marker_offset + always_ff.end() - len("begin")
        depth = 0
        block_end: int | None = None
        for token in re.finditer(r"\bbegin\b|\bend\b", clean_rv64[begin_start:]):
            if token.group() == "begin":
                depth += 1
            else:
                depth -= 1
                if depth == 0:
                    block_end = begin_start + token.end()
                    break
        if block_end is None or block_end > crypto_offset:
            raise ReportError("truncated always_ff block in key derivation state")
        blocks.append((block_start, block_end, always_ff.group()))

    unambiguous_tee_write_re = re.compile(
        r"(?:(?P<prefix>\+\+|--)\s*(?P<prefix_signal>tee_key_ready)\b|"
        r"(?P<signal>tee_key_ready)\b\s*"
        r"(?P<operator><<<=|>>>=|<<=|>>=|\+=|-=|\*=|/=|%=|&=|\|=(?!>)|\^=|"
        r"=(?!=|>)|\+\+|--))"
    )
    tee_writes = [
        (
            match.start("prefix_signal")
            if match.group("prefix_signal") is not None
            else match.start("signal"),
            match.group("prefix") or match.group("operator"),
        )
        for match in unambiguous_tee_write_re.finditer(clean_rv64)
    ]
    nonblocking_tee_write_re = re.compile(
        r"(?:\A|(?P<delimiter>[;:])|\bbegin\b|\belse\b|\))\s*"
        r"(?P<signal>tee_key_ready)\b\s*(?P<operator><=)"
    )
    for match in nonblocking_tee_write_re.finditer(clean_rv64):
        if (
            match.group("delimiter") == ":"
            and _colon_closes_ternary(clean_rv64, match.start("delimiter"))
        ):
            continue
        offset = match.start("signal")
        prefix = clean_rv64[:offset]
        if prefix.count("(") == prefix.count(")"):
            tee_writes.append((offset, match.group("operator")))
    tee_owners = [
        block
        for block in blocks
        if any(block[0] <= offset < block[1] for offset, _ in tee_writes)
    ]
    if len(tee_owners) != 1:
        raise ReportError("tee_key_ready must have exactly one tee_key_ready always_ff owner")
    owner_start, owner_end, owner_header = tee_owners[0]
    if expected_owner_re.fullmatch(owner_header) is None:
        raise ReportError(
            "tee_key_ready always_ff owner must use sys_clk and asynchronous sys_rst_n"
        )
    if any(
        not (owner_start <= offset < owner_end)
        for offset, _ in tee_writes
    ):
        raise ReportError(
            "tee_key_ready assignment exists outside its unique always_ff owner"
        )
    if not tee_writes or any(operator != "<=" for _, operator in tee_writes):
        raise ReportError("all tee_key_ready assignments must be nonblocking")

    clean_boundary = _strip_sv_comments(
        boundary.read_text(encoding="utf-8", errors="replace")
    )
    exact_keys = re.findall(
        r"\bassign\s+keys_ready\s*=\s*gpu_pair_ready\s*&&\s*"
        r"active_producer_valid\s*;",
        clean_boundary,
    )
    all_keys = re.findall(r"\bassign\s+keys_ready\s*=", clean_boundary)
    if len(exact_keys) != 1 or len(all_keys) != 1:
        raise ReportError(
            "cxltee_security_boundary.sv must contain exactly one keys_ready "
            "source equation using gpu_pair_ready && active_producer_valid"
        )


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
        setup_ucp_pairs, hold_ucp_pairs = validate_unconstrained_evidence(
            texts["sta.rpt"], texts[UNCONSTRAINED_SUFFIX]
        )
        validate_admission_report(texts[ADMISSION_SUFFIX])
        cxl_domain_paths = parse_cxl_domain_paths(texts[CXL_DOMAIN_SUFFIX])
        validate_virtual_pin_assignments(repo_root)
        validate_static_virtual_output_sources(repo_root)
        fit_summary_usage = validate_fitter_report(texts["fit.summary"])
        fit_report_usage = validate_fitter_report(texts["fit.rpt"])
        validate_k2_retiming_evidence(texts["fit.rpt"])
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
    editable_below_margin = 0
    for slack, source, target in cxl_domain_paths:
        if (
            any(name in source or name in target for name in EDITABLE_CXL_HIERARCHIES)
            and slack < MIN_SIGNOFF_SLACK["setup"]
        ):
            editable_below_margin += 1
            violations.append(
                f"editable CXL path slack {slack:.3f} ns is below "
                f"{MIN_SIGNOFF_SLACK['setup']:.3f} ns: {source} -> {target}"
            )
    print(
        "CXLTEE_CXL_DOMAIN "
        f"audited_setup_paths={len(cxl_domain_paths)} "
        f"editable_below_margin={editable_below_margin}"
    )
    for kind in TIMING_CLASSES:
        minimum = MIN_SIGNOFF_SLACK[kind]
        if slacks[kind] < minimum:
            violations.append(
                f"{kind} slack {slacks[kind]:.3f} ns is below {minimum:.3f} ns"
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

    print(
        "CXLTEE_UCP allowed_virtual_ports=5 "
        f"setup_pairs={len(setup_ucp_pairs)} hold_pairs={len(hold_ucp_pairs)} "
        "unexpected=0"
    )
    print("CXLTEE_GHASH_TIMING_GATE=PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
