#!/usr/bin/env python3
"""Tests for the fail-closed CXLTEE post-STA acceptance gate."""

from __future__ import annotations

import os
from pathlib import Path
import shutil
import shlex
import subprocess
import sys
import tempfile
import time
import unittest


SCRIPT_DIR = Path(__file__).resolve().parent
CHECKER = SCRIPT_DIR / "check_cxltee_ghash_timing.py"
BUILD_SCRIPT = SCRIPT_DIR / "build_cxltee_sof.sh"
STRUCTURE_CHECKER = SCRIPT_DIR / "check_cxltee_secure_datapath_structure.py"
SIGNOFF_SCRIPT = SCRIPT_DIR / "run_cxltee_two_seed_signoff.sh"
DETACHED_SCRIPT = SCRIPT_DIR / "run_detached_cxltee_build.sh"
PREFIX = "cxltyp2_ed"
UNCONSTRAINED_SUFFIX = "sta.unconstrained.rpt"
ADMISSION_SUFFIX = "sta.admission.rpt"
CXL_DOMAIN_SUFFIX = "sta.cxl-domain.rpt"
ROUTING_KEYS = tuple(
    (category, direction)
    for category in ("short", "long high speed")
    for direction in ("right", "left", "up", "down")
)
DEFAULT_ROUTE_DEMANDS = {
    ("short", "right"): 90,
    ("short", "left"): 65,
    ("short", "up"): 98,
    ("short", "down"): 100,
    ("long high speed", "right"): 88,
    ("long high speed", "left"): 91,
    ("long high speed", "up"): 93,
    ("long high speed", "down"): 95,
}
EXPECTED_SECURE_RAMS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": 64 * 512,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}
PROTECTED_HIERARCHIES = (
    "u_hdm0_secure_writer",
    "u_translator",
    "u_encrypt",
    "u_decrypt",
    "u_k1_decrypt",
    "u_k2_encrypt",
)
EXCEPTION_COMMANDS = ("set_false_path", "set_multicycle_path 2")
EXCEPTION_SELECTORS = ("-from", "-through", "-to")
ALLOWED_UCP_PAIRS = (
    ("top|tennm_pll~pll_e_reg__nff", "pll_lock_o"),
    ("top|cxl_pld_core_cold_sync|dreg[1]", "cxl_cold_rst_n"),
    ("top|cxl_pld_core_warm_sync|dreg[1]~SynDup", "cxl_warm_rst_n"),
    ("u_rocket_tee|tee_key_ready", "tee_key_ready"),
    (
        "u_rocket_tee|u_cxltee_trust_control|u_boundary|"
        "u_ingress_key_vault|active_valid",
        "crypto_ready",
    ),
    (
        "u_rocket_tee|u_cxltee_trust_control|u_boundary|"
        "u_key_vault|tx_active_valid",
        "crypto_ready",
    ),
    (
        "u_rocket_tee|u_cxltee_trust_control|u_boundary|"
        "u_key_vault|rx_active_valid",
        "crypto_ready",
    ),
)
VIRTUAL_OUTPUT_PORTS = tuple(sorted({target for _, target in ALLOWED_UCP_PAIRS}))


def quartus_table_borders(
    header: tuple[str, ...], rows: tuple[tuple[str, ...], ...]
) -> tuple[str, str]:
    widths = tuple(
        max(len(row[column]) for row in (header,) + rows) + 2
        for column in range(len(header))
    )
    column_border = "+" + "+".join("-" * width for width in widths) + "+\n"
    title_border = "+" + "-" * (sum(widths) + len(widths) - 1) + "+\n"
    return title_border, column_border


def quartus_table_row(fields: tuple[str, ...], border: str) -> str:
    widths = tuple(len(segment) for segment in border.strip()[1:-1].split("+"))
    return ";" + ";".join(
        f" {field:<{width - 2}} " for field, width in zip(fields, widths)
    ) + ";\n"


SUMMARY_TITLE_BORDER = "+" + "-" * 66 + "+\n"
SUMMARY_COLUMN_BORDER = (
    "+" + "-" * 51 + "+" + "-" * 7 + "+" + "-" * 6 + "+\n"
)
PAIR_TITLE_BORDER, PAIR_COLUMN_BORDER = quartus_table_borders(
    ("From", "To", "From Clocks"),
    tuple((source, target, "coreclk") for source, target in ALLOWED_UCP_PAIRS),
)
PAIR_HEADER_ROW = quartus_table_row(("From", "To", "From Clocks"), PAIR_COLUMN_BORDER)


def virtual_pin_assignments(
    ports: tuple[str, ...] = VIRTUAL_OUTPUT_PORTS,
) -> str:
    return "".join(
        "set_instance_assignment -name VIRTUAL_PIN ON "
        f"-to {port} -entity rv64_cxl_fpga_top\n"
        for port in ports
    )


def write_static_ucp_sources(repo_root: Path) -> tuple[Path, Path]:
    source_dir = repo_root / "hardware_test_design" / "common" / "rv64"
    source_dir.mkdir(parents=True, exist_ok=True)
    rv64_top = source_dir / "rv64_cxl_top.sv"
    rv64_top.write_text(
        "module rv64_cxl_top;\n"
        "// Key derivation state machine\n"
        "always_ff @(posedge sys_clk or negedge sys_rst_n) begin\n"
        "    if (!sys_rst_n) tee_key_ready <= 1'b0;\n"
        "    else tee_key_ready <= trust_keys_ready;\n"
        "end\n"
        "assign crypto_ready = trust_keys_ready;\n"
        "endmodule\n",
        encoding="utf-8",
    )
    boundary = source_dir / "cxltee_security_boundary.sv"
    boundary.write_text(
        "module cxltee_security_boundary;\n"
        "assign keys_ready = gpu_pair_ready && active_producer_valid;\n"
        "endmodule\n",
        encoding="utf-8",
    )
    return rv64_top, boundary


def timing_summary(*, setup: float = 0.250, hold: float = 0.050,
                   recovery: float = 0.250, removal: float = 0.025) -> str:
    entries = (
        ("Setup", setup),
        ("Hold", hold),
        ("Recovery", recovery),
        ("Removal", removal),
    )
    return "\n".join(
        f"Type  : {kind} 'coreclk'\nSlack : {slack:.3f}\nTNS   : 0.000\n"
        for kind, slack in entries
    )


def timing_report(
    *,
    recurrence: bool = False,
    found: int = 10,
    row_count: int | None = None,
    ucp_pair_count: int = len(ALLOWED_UCP_PAIRS),
) -> str:
    if row_count is None:
        row_count = found
    rows = []
    for index in range(row_count):
        if recurrence and index == 0:
            source = "top|u_aes|ghash_state[33]"
            target = "top|u_aes|ghash_state[13]"
        else:
            source = f"top|source_reg[{index}]"
            target = f"top|target_reg[{index}]"
        rows.append(f"; 0.250 ; {source} ; {target} ; coreclk ; coreclk ;")
    report = (
        f"Report Timing: Found {found} setup paths (0 violated).  "
        "Worst case slack is 0.250\n\n"
        "; Summary of Paths ;\n"
        "; Slack ; From Node ; To Node ; Launch Clock ; Latch Clock ;\n"
        "+-------+-----------+---------+--------------+-------------+\n"
        + "\n".join(rows)
        + "\n\nPath #1: Setup slack is 0.250\n"
    )
    report += (
        "\n"
        + SUMMARY_TITLE_BORDER
        + "; Unconstrained Paths Summary                                      ;\n"
        + SUMMARY_COLUMN_BORDER
        + "; Property                                          ; Setup ; Hold ;\n"
        + SUMMARY_COLUMN_BORDER
        + "; Illegal Clocks                                    ; 0     ; 0    ;\n"
        "; Unconstrained Clocks                              ; 0     ; 0    ;\n"
        "; Unconstrained Input Ports                         ; 0     ; 0    ;\n"
        "; Paths from Unconstrained Input Ports (Pairs-Only) ; 0     ; 0    ;\n"
        "; Unconstrained Output Ports                        ; 5     ; 5    ;\n"
        "; Paths to Unconstrained Output Ports (Pairs-Only)  ; "
        f"{ucp_pair_count}     ; {ucp_pair_count}    ;\n"
        + SUMMARY_COLUMN_BORDER
    )
    return report


def admission_timing_report(*, forbidden: str = "") -> str:
    return (
        "CXLTEE_ADMISSION_SOURCE_COUNT=2\n"
        "CXLTEE_ADMISSION_TARGET_COUNT=2\n"
        "CXLTEE_ADMISSION_DIRECT_PATHS=0\n"
        "Report Timing: Found 0 setup paths (0 violated).\n"
        f"{forbidden}\n"
    )


def hard_ip_admission_timing_report() -> str:
    source = (
        "u_cxl_ip|intel_rtile_cxl_top_0|inst_cxl_type2_top|"
        "cxl_t2ip_sip_top|inst_devmem_requests|aw_req_state.AW_IDLE"
    )
    target = (
        "u_cxl_ip|intel_rtile_cxl_top_0|inst_cxl_type2_top|"
        "cxl_t2ip_sip_top|inst_devmem_requests|"
        "fifo_requests_to_mc_top|valid[1]"
    )
    return (
        "CXLTEE_ADMISSION_SOURCE_COUNT=14\n"
        "CXLTEE_ADMISSION_TARGET_COUNT=12\n"
        "CXLTEE_ADMISSION_DIRECT_PATHS=1\n"
        "Report Timing: Found 1 setup paths (0 violated).  "
        "Worst case slack is 0.492\n"
        "; Slack ; From Node ; To Node ;\n"
        f"; 0.492 ; {source} ; {target} ;\n"
    )


def cxl_domain_timing_report(
    *, slack: float = 0.250, editable: bool = False, found: int = 250
) -> str:
    rows = []
    for index in range(found):
        source = (
            f"top|u_hdm0_secure_writer|audit_reg[{index}]"
            if editable and index == 0
            else f"top|cxl_hard_source[{index}]"
        )
        target = f"top|cxl_hard_target[{index}]"
        row_slack = slack if index == 0 else 0.250
        rows.append(
            f"; {row_slack:.3f} ; {source} ; {target} ; cxl_coreclk ; cxl_coreclk ;"
        )
    return (
        "CXLTEE_CXL_CLOCK_COUNT=1\n"
        "CXLTEE_CXL_DOMAIN_NPATHS=250\n"
        f"Report Timing: Found {found} setup paths (0 violated).  "
        f"Worst case slack is {slack:.3f}\n\n"
        "; Summary of Paths ;\n"
        "; Slack ; From Node ; To Node ; Launch Clock ; Latch Clock ;\n"
        "+-------+-----------+---------+--------------+-------------+\n"
        + "\n".join(rows)
        + "\n\nPath #1: Setup slack is "
        f"{slack:.3f}\n"
    )


def fit_summary(*, used: int = 840, total: int = 1000) -> str:
    rounded = round(100 * used / total)
    return (
        "Fitter Status : Successful\n"
        f"Logic utilization (in ALMs) : {used:,} / {total:,} ( {rounded} % )\n"
    )


def routing_report(
    demands: dict[tuple[str, str], int],
    *,
    summary_demands: dict[tuple[str, str], int] | None = None,
    extra_samples: tuple[tuple[str, str, int], ...] = (),
    malformed: bool = False,
) -> str:
    if summary_demands is None:
        summary_demands = demands
    samples = [(*key, demand) for key, demand in demands.items()]
    samples.extend(extra_samples)
    lines = []
    for category in ("short", "long high speed"):
        category_samples = [
            (direction, demand)
            for (sample_category, direction), demand in summary_demands.items()
            if sample_category == category
        ]
        if category_samples:
            direction, demand = max(category_samples, key=lambda item: item[1])
            lines.append(
                "Info (20215): Router estimated peak "
                f"{category} interconnect demand : {demand}% of {direction} "
                "directional wire in region X0_Y0 to X11_Y7"
            )
    lines.extend(
        "    Info (20265): Estimated peak "
        f"{category} {direction} directional wire demand : {demand}% "
        "in region X0_Y0 to X11_Y7"
        for category, direction, demand in samples
    )
    if malformed:
        lines.append(
            "    Info (20265): Estimated peak long high speed left directional "
            "wire demand : unknown% in region X0_Y0 to X11_Y7"
        )
    return "\n".join(lines) + ("\n" if lines else "")


def fit_report(
    *,
    used: int = 840,
    total: int = 1000,
    route_demands: dict[tuple[str, str], int] | None = None,
    route_summary_demands: dict[tuple[str, str], int] | None = None,
    extra_route_samples: tuple[tuple[str, str, int], ...] = (),
    malformed_route: bool = False,
    async_clear_k2: bool = False,
) -> str:
    demands = DEFAULT_ROUTE_DEMANDS if route_demands is None else route_demands
    report = fit_summary(used=used, total=total) + routing_report(
        demands,
        summary_demands=route_summary_demands,
        extra_samples=extra_route_samples,
        malformed=malformed_route,
    )
    if async_clear_k2:
        report += (
            "; u_hdm0_secure_writer|u_translator|u_encrypt|u_k2_encrypt|"
            "round_keys[4][30]~DUPLICATE:CE_LOOP:0 [FF]: "
            "HAS_ASYNCH_CLEAR ;\n"
        )
    return report


def unconstrained_paths_report(
    pairs: tuple[tuple[str, str], ...] = ALLOWED_UCP_PAIRS,
) -> str:
    """Model the Quartus Pro 25.1 report_ucp virtual-output artifact."""
    count = len(pairs)
    summary = (
        SUMMARY_TITLE_BORDER
        + quartus_table_row(("Unconstrained Paths Summary",), SUMMARY_TITLE_BORDER)
        + SUMMARY_COLUMN_BORDER
        + quartus_table_row(("Property", "Setup", "Hold"), SUMMARY_COLUMN_BORDER)
        + SUMMARY_COLUMN_BORDER
        + quartus_table_row(("Illegal Clocks", "0", "0"), SUMMARY_COLUMN_BORDER)
        + quartus_table_row(
            ("Unconstrained Clocks", "0", "0"), SUMMARY_COLUMN_BORDER
        )
        + quartus_table_row(
            ("Unconstrained Input Ports", "0", "0"), SUMMARY_COLUMN_BORDER
        )
        + quartus_table_row(
            ("Paths from Unconstrained Input Ports (Pairs-Only)", "0", "0"),
            SUMMARY_COLUMN_BORDER,
        )
        + quartus_table_row(
            ("Unconstrained Output Ports", "5", "5"), SUMMARY_COLUMN_BORDER
        )
        + quartus_table_row(
            (
                "Paths to Unconstrained Output Ports (Pairs-Only)",
                str(count),
                str(count),
            ),
            SUMMARY_COLUMN_BORDER,
        )
        + SUMMARY_COLUMN_BORDER
    )
    output_rows = "".join(
        f"; {port} ; intentional virtual output ;\n"
        for port in VIRTUAL_OUTPUT_PORTS
    )
    pair_title_border, pair_column_border = quartus_table_borders(
        ("From", "To", "From Clocks"),
        tuple((source, target, "coreclk") for source, target in pairs),
    )
    pair_rows = "".join(
        quartus_table_row((source, target, "coreclk"), pair_column_border)
        for source, target in pairs
    )
    analyses = ""
    for analysis in ("Setup", "Hold"):
        analyses += (
            f"; {analysis} Analysis ;\n"
            "; Unconstrained Output Ports ;\n"
            "; Output Port ; Comment ;\n"
            f"{output_rows}"
            + pair_title_border
            + quartus_table_row(
                ("Paths to Unconstrained Output Ports (Pairs-Only)",),
                pair_title_border,
            )
            + pair_column_border
            + quartus_table_row(
                ("From", "To", "From Clocks"), pair_column_border
            )
            + pair_column_border
            + f"{pair_rows}"
            + pair_column_border
        )
    return summary + analyses


def pair_closing_border_offset(text: str, analysis: str) -> int:
    position = text.index(f"; {analysis} Analysis ;")
    for _ in range(3):
        position = text.index(PAIR_COLUMN_BORDER, position + 1)
    return position


def secure_ram_table(*, fitted: bool) -> str:
    header = (
        "; Name ; Type ; Mode ; Clock Mode ; Port A Depth ; Port A Width ; "
        "Port B Depth ; Port B Width ; Logical Size ;\n"
        if fitted
        else "; Name ; Type ; Mode ; Port A Depth ; Port A Width ; "
        "Port B Depth ; Port B Width ; Logical Size ;\n"
    )
    rows = []
    for hierarchy, bits in EXPECTED_SECURE_RAMS.items():
        prefix = "top|u_hdm0_secure_writer|u_translator|"
        if hierarchy.startswith("u_hdm0_secure_writer|"):
            full_name = f"top|{hierarchy}|memory_rtl_0|ALTERA_SYNCRAM"
        else:
            full_name = f"{prefix}{hierarchy}|memory_rtl_0|ALTERA_SYNCRAM"
        if fitted:
            rows.append(
                f"; {full_name} ; M20K ; Simple Dual Port ; Single Clock ; "
                f"512 ; 64 ; 512 ; 64 ; {bits} ;"
            )
        else:
            rows.append(
                f"; {full_name} ; M20K ; Simple Dual Port ; "
                f"512 ; 64 ; 512 ; 64 ; {bits} ;"
            )
    return header + "\n".join(rows) + "\n"


class TimingGateTest(unittest.TestCase):
    def setUp(self) -> None:
        self.tempdir = tempfile.TemporaryDirectory()
        self.report_dir = Path(self.tempdir.name)
        self.repo_root = self.report_dir / "project"
        constraints = self.repo_root / "hardware_test_design" / "constraints"
        constraints.mkdir(parents=True)
        self.sdc = constraints / "cxltyp2_ed.sdc"
        self.sdc.write_text(
            "create_clock -period 2.5 [get_ports clk]\n", encoding="utf-8"
        )
        self.qsf = self.repo_root / "hardware_test_design" / "cxltyp2_ed.qsf"
        self.qsf.write_text(
            "set_global_assignment -name SDC_FILE "
            "./constraints/cxltyp2_ed.sdc\n"
            + virtual_pin_assignments(),
            encoding="utf-8",
        )
        self.rv64_top, self.security_boundary = write_static_ucp_sources(
            self.repo_root
        )
        self.source = self.report_dir / "security_input.sv"
        self.source.write_text("module security_input; endmodule\n", encoding="utf-8")
        self.write_reports()

    def tearDown(self) -> None:
        self.tempdir.cleanup()

    def write_reports(
        self,
        *,
        setup: float = 0.250,
        hold: float = 0.050,
        recovery: float = 0.250,
        removal: float = 0.025,
        recurrence: bool = False,
        alm_used: int = 840,
        alm_total: int = 1000,
        ucp_pairs: tuple[tuple[str, str], ...] = ALLOWED_UCP_PAIRS,
        route_demands: dict[tuple[str, str], int] | None = None,
        route_summary_demands: dict[tuple[str, str], int] | None = None,
        extra_route_samples: tuple[tuple[str, str, int], ...] = (),
        malformed_route: bool = False,
        async_clear_k2: bool = False,
    ) -> None:
        contents = {
            f"{PREFIX}.sta.summary": timing_summary(
                setup=setup, hold=hold, recovery=recovery, removal=removal
            ),
            f"{PREFIX}.sta.rpt": timing_report(
                recurrence=recurrence,
                ucp_pair_count=len(ucp_pairs),
            ),
            f"{PREFIX}.{UNCONSTRAINED_SUFFIX}": unconstrained_paths_report(
                ucp_pairs
            ),
            f"{PREFIX}.{ADMISSION_SUFFIX}": admission_timing_report(),
            f"{PREFIX}.{CXL_DOMAIN_SUFFIX}": cxl_domain_timing_report(),
            f"{PREFIX}.fit.summary": fit_summary(used=alm_used, total=alm_total),
            f"{PREFIX}.fit.rpt": fit_report(
                used=alm_used,
                total=alm_total,
                route_demands=route_demands,
                route_summary_demands=route_summary_demands,
                extra_route_samples=extra_route_samples,
                malformed_route=malformed_route,
                async_clear_k2=async_clear_k2,
            ),
        }
        for name, content in contents.items():
            path = self.report_dir / name
            path.write_text(content, encoding="utf-8")
            os.utime(path, (200, 200))
        os.utime(self.source, (100, 100))
        os.utime(self.sdc, (100, 100))
        os.utime(self.qsf, (100, 100))
        os.utime(self.rv64_top, (100, 100))
        os.utime(self.security_boundary, (100, 100))

    def run_checker(self, *extra_args: str, use_source: bool = True) -> subprocess.CompletedProcess[str]:
        command = [
            sys.executable,
            str(CHECKER),
            "--report-dir",
            str(self.report_dir),
            "--repo-root",
            str(self.repo_root),
        ]
        if use_source:
            command.extend(("--source", str(self.source)))
        command.extend(extra_args)
        return subprocess.run(
            command,
            text=True,
            capture_output=True,
            check=False,
        )

    def assert_rejected(self, expected: str) -> None:
        result = self.run_checker()
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn(expected, result.stdout + result.stderr)

    def test_positive_reports_pass_and_print_all_metrics(self) -> None:
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        for expected in (
            "setup=0.250 ns",
            "hold=0.050 ns",
            "recovery=0.250 ns",
            "removal=0.025 ns",
            "ALM=84.00%",
            "residual_ghash_recurrences=0",
            "CXLTEE_CXL_DOMAIN audited_setup_paths=250 editable_below_margin=0",
            "CXLTEE_UCP allowed_virtual_ports=5 setup_pairs=7 "
            "hold_pairs=7 unexpected=0",
            "CXLTEE_GHASH_TIMING_GATE=PASS",
        ):
            self.assertIn(expected, result.stdout)

    def test_rejects_k2_async_clear_retiming_restriction(self) -> None:
        self.write_reports(async_clear_k2=True)
        self.assert_rejected(
            "K2 key schedule retains asynchronous-clear restriction"
        )

    def test_rejects_missing_cxl_domain_audit(self) -> None:
        (self.report_dir / f"{PREFIX}.{CXL_DOMAIN_SUFFIX}").unlink()
        self.assert_rejected("missing required report")

    def test_rejects_old_combinational_admission_path(self) -> None:
        report = self.report_dir / f"{PREFIX}.{ADMISSION_SUFFIX}"
        report.write_text(
            admission_timing_report(forbidden="u_hdm0_read_iopmp|LessThan_7"),
            encoding="utf-8",
        )
        os.utime(report, (200, 200))
        self.assert_rejected("legacy combinational admission logic")

    def test_accepts_hard_ip_internal_admission_path(self) -> None:
        report = self.report_dir / f"{PREFIX}.{ADMISSION_SUFFIX}"
        report.write_text(hard_ip_admission_timing_report(), encoding="utf-8")
        os.utime(report, (200, 200))
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_editable_cxl_path_below_margin(self) -> None:
        report = self.report_dir / f"{PREFIX}.{CXL_DOMAIN_SUFFIX}"
        report.write_text(
            cxl_domain_timing_report(slack=0.199, editable=True),
            encoding="utf-8",
        )
        os.utime(report, (200, 200))
        self.assert_rejected("editable CXL path slack 0.199 ns is below 0.200 ns")

    def test_does_not_reject_async_clear_outside_k2(self) -> None:
        report = self.report_dir / f"{PREFIX}.fit.rpt"
        report.write_text(
            report.read_text(encoding="utf-8")
            + "; top|ordinary_reset_reg: HAS_ASYNCH_CLEAR ;\n",
            encoding="utf-8",
        )
        os.utime(report, (201, 201))

        result = self.run_checker()

        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_k2_async_clear_on_immediate_continuation_row(self) -> None:
        report = self.report_dir / f"{PREFIX}.fit.rpt"
        report.write_text(
            report.read_text(encoding="utf-8")
            + "; 134176 --> 0 type(!touch) ; u_hdm0_secure_writer|u_translator|"
            "u_encrypt|u_k2_encrypt|round_keys[4][30]~ce_loop.comb ; 20408824 ;"
            " -1 ; -1 ; DST_DONT_TOUCH ;\n"
            "; ; ; ; ; ; HAS_ASYNCH_CLEAR ;\n",
            encoding="utf-8",
        )
        os.utime(report, (201, 201))

        self.assert_rejected(
            "K2 key schedule retains asynchronous-clear restriction"
        )

    def test_does_not_associate_distant_async_clear_with_k2_row(self) -> None:
        report = self.report_dir / f"{PREFIX}.fit.rpt"
        report.write_text(
            report.read_text(encoding="utf-8")
            + "; Retiming Restriction ; ALM Register ; #2 ; "
            "u_hdm0_secure_writer|u_translator|u_encrypt|u_k2_encrypt|"
            "round_keys[4][30] ;\n"
            "; unrelated logical row ;\n"
            "; ; ; ; ; ; top|ordinary_reset_reg: HAS_ASYNCH_CLEAR ;\n",
            encoding="utf-8",
        )
        os.utime(report, (201, 201))

        result = self.run_checker()

        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_does_not_associate_adjacent_distinct_async_clear_row_with_k2(
        self,
    ) -> None:
        report = self.report_dir / f"{PREFIX}.fit.rpt"
        report.write_text(
            report.read_text(encoding="utf-8")
            + "; Retiming Restriction ; ALM Register ; #2 ; "
            "u_hdm0_secure_writer|u_translator|u_encrypt|u_k2_encrypt|"
            "round_keys[4][30] ;\n"
            "; top|ordinary_reset_reg ; ; ; ; ; HAS_ASYNCH_CLEAR ;\n",
            encoding="utf-8",
        )
        os.utime(report, (201, 201))

        result = self.run_checker()

        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_setup_below_signoff_margin(self) -> None:
        self.write_reports(setup=0.199)
        self.assert_rejected("setup slack 0.199 ns is below 0.200 ns")

    def test_rejects_recovery_below_signoff_margin(self) -> None:
        self.write_reports(recovery=0.199)
        self.assert_rejected("recovery slack 0.199 ns is below 0.200 ns")

    def test_accepts_exact_signoff_margin(self) -> None:
        self.write_reports(setup=0.200, recovery=0.200)
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_deduplicates_identical_repeated_full_sta_ucp_summary(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        text = report.read_text(encoding="utf-8")
        summary = text[text.index(SUMMARY_TITLE_BORDER) :]
        report.write_text(text + summary, encoding="utf-8")
        os.utime(report, (200, 200))
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("setup_pairs=7 hold_pairs=7 unexpected=0", result.stdout)

    def test_rejects_conflicting_repeated_full_sta_ucp_summaries(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        text = report.read_text(encoding="utf-8")
        summary = text[text.index(SUMMARY_TITLE_BORDER) :].replace(
            "; Paths to Unconstrained Output Ports (Pairs-Only)  ; 7     ; 7    ;",
            "; Paths to Unconstrained Output Ports (Pairs-Only)  ; 6     ; 6    ;",
        )
        report.write_text(text + summary, encoding="utf-8")
        os.utime(report, (200, 200))
        self.assert_rejected("conflicting unconstrained-path summaries")

    def test_rejects_appended_bare_ucp_summary_heading(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        report.write_text(
            report.read_text(encoding="utf-8")
            + "\n; Unconstrained Paths Summary ;\n",
            encoding="utf-8",
        )
        os.utime(report, (200, 200))
        self.assert_rejected("malformed unconstrained-path summary structure")

    def test_rejects_malformed_content_and_fake_ucp_summary_border(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        text = report.read_text(encoding="utf-8")
        terminator = "+---------------------------------------------------+-------+------+\n"
        summary_start = text.index("; Unconstrained Paths Summary")
        terminator_offset = text.index(terminator, summary_start)
        terminator_offset = text.index(
            terminator, terminator_offset + len(terminator)
        )
        terminator_offset = text.index(
            terminator, terminator_offset + len(terminator)
        )
        report.write_text(
            text[:terminator_offset]
            + "MALFORMED SUMMARY CONTENT WITHOUT SEMICOLONS\n"
            + "+NOT-A-QUARTUS-TABLE-TERMINATOR\n"
            + text[terminator_offset + len(terminator) :],
            encoding="utf-8",
        )
        os.utime(report, (200, 200))
        self.assert_rejected("malformed unconstrained-path summary structure")

    def test_rejects_undersized_or_wrong_shape_summary_borders(self) -> None:
        baseline = (self.report_dir / f"{PREFIX}.sta.rpt").read_text(
            encoding="utf-8"
        )
        summary_start = baseline.index("; Unconstrained Paths Summary")
        title_border = baseline.rfind(SUMMARY_TITLE_BORDER, 0, summary_start)
        column_borders = []
        position = summary_start
        for _ in range(3):
            position = baseline.index(SUMMARY_COLUMN_BORDER, position)
            column_borders.append(position)
            position += len(SUMMARY_COLUMN_BORDER)
        mutations = [(title_border, len(SUMMARY_TITLE_BORDER))] + [
            (offset, len(SUMMARY_COLUMN_BORDER)) for offset in column_borders
        ]
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        for offset, length in mutations:
            with self.subTest(offset=offset):
                report.write_text(
                    baseline[:offset] + "+-+\n" + baseline[offset + length :],
                    encoding="utf-8",
                )
                os.utime(report, (200, 200))
                self.assert_rejected("malformed unconstrained-path summary structure")
        geometry_mutations = {
            "wrong_title_width": baseline.replace(
                SUMMARY_TITLE_BORDER, "+" + "-" * 67 + "+\n", 1
            ),
            "consistent_wrong_column_widths": baseline.replace(
                SUMMARY_COLUMN_BORDER,
                "+" + "-" * 52 + "+" + "-" * 7 + "+" + "-" * 6 + "+\n",
            ),
        }
        for mutation, text in geometry_mutations.items():
            with self.subTest(mutation=mutation):
                report.write_text(text, encoding="utf-8")
                os.utime(report, (200, 200))
                self.assert_rejected("malformed unconstrained-path summary structure")
        report.write_text(baseline, encoding="utf-8")

    def test_rejects_unreviewed_source(self) -> None:
        pairs = ALLOWED_UCP_PAIRS + (("top|unreviewed_reg", "crypto_ready"),)
        self.write_reports(ucp_pairs=pairs)
        self.assert_rejected("unreviewed unconstrained pair")

    def test_rejects_wrong_source_for_allowlisted_port(self) -> None:
        pairs = list(ALLOWED_UCP_PAIRS)
        pairs[0] = ("top|wrong_pll_register", "pll_lock_o")
        self.write_reports(ucp_pairs=tuple(pairs))
        self.assert_rejected("source is not approved for pll_lock_o")

    def test_rejects_duplicate_semantic_role_under_different_prefix(self) -> None:
        pairs = list(ALLOWED_UCP_PAIRS)
        pairs[-1] = (
            "different_prefix|u_rocket_tee|u_cxltee_trust_control|u_boundary|"
            "u_key_vault|tx_active_valid",
            "crypto_ready",
        )
        self.write_reports(ucp_pairs=tuple(pairs))
        self.assert_rejected("unconstrained role set mismatch")

    def test_accepts_exact_crypto_source_fitter_duplicates(self) -> None:
        crypto_indexes = tuple(
            index
            for index, (_, target) in enumerate(ALLOWED_UCP_PAIRS)
            if target == "crypto_ready"
        )
        for index in crypto_indexes:
            with self.subTest(index=index):
                pairs = list(ALLOWED_UCP_PAIRS)
                source, target = pairs[index]
                pairs[index] = (source + "~DUPLICATE", target)
                self.write_reports(ucp_pairs=tuple(pairs))
                result = self.run_checker()
                self.assertEqual(
                    result.returncode, 0, result.stdout + result.stderr
                )

    def test_rejects_near_match_crypto_source_duplicate_suffixes(self) -> None:
        crypto_index = next(
            index
            for index, (_, target) in enumerate(ALLOWED_UCP_PAIRS)
            if target == "crypto_ready"
        )
        for suffix in ("~SynDup", "~DUPLICATE_EXTRA", "~DUPLICATE|unreviewed"):
            with self.subTest(suffix=suffix):
                pairs = list(ALLOWED_UCP_PAIRS)
                source, target = pairs[crypto_index]
                pairs[crypto_index] = (source + suffix, target)
                self.write_reports(ucp_pairs=tuple(pairs))
                self.assert_rejected("source is not approved for crypto_ready")

    def test_rejects_allowlisted_port_assigned_virtual_pin_off(self) -> None:
        self.qsf.write_text(
            self.qsf.read_text(encoding="utf-8").replace(
                "VIRTUAL_PIN ON -to pll_lock_o",
                "VIRTUAL_PIN OFF -to pll_lock_o",
            ),
            encoding="utf-8",
        )
        self.assert_rejected("VIRTUAL_PIN OFF assignment")

    def test_allows_unrelated_live_style_virtual_pin_assignments(self) -> None:
        self.qsf.write_text(
            self.qsf.read_text(encoding="utf-8")
            + "set_instance_assignment -name VIRTUAL_PIN ON -to phy_sys_ial_* "
            "-entity rv64_cxl_fpga_top\n"
            "set_instance_assignment -name VIRTUAL_PIN ON -to heartbeat[*] "
            "-entity rv64_cxl_fpga_top\n"
            "set_instance_assignment -name VIRTUAL_PIN ON -to debug_dmactive "
            "-entity rv64_cxl_fpga_top\n",
            encoding="utf-8",
        )
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_wildcard_in_place_of_approved_exact_assignment(self) -> None:
        self.qsf.write_text(
            self.qsf.read_text(encoding="utf-8").replace(
                "set_instance_assignment -name VIRTUAL_PIN ON -to crypto_ready "
                "-entity rv64_cxl_fpga_top\n",
                "set_instance_assignment -name VIRTUAL_PIN ON -to *_ready "
                "-entity rv64_cxl_fpga_top\n",
            ),
            encoding="utf-8",
        )
        self.assert_rejected("overlaps approved target")

    def test_rejects_overlapping_or_dynamic_virtual_pin_selectors(self) -> None:
        baseline = self.qsf.read_text(encoding="utf-8")
        cases = (
            (
                "set_instance_assignment -name VIRTUAL_PIN OFF -to crypto_* "
                "-entity rv64_cxl_fpga_top\n",
                "overlaps approved target",
            ),
            (
                "set_instance_assignment -name VIRTUAL_PIN OFF -to $target "
                "-entity rv64_cxl_fpga_top\n",
                "dynamic VIRTUAL_PIN assignment",
            ),
            (
                "set_instance_assignment -name VIRTUAL_PIN ON -to debug_only "
                "-entity $entity\n",
                "dynamic VIRTUAL_PIN assignment",
            ),
        )
        for assignment, expected in cases:
            with self.subTest(assignment=assignment):
                self.qsf.write_text(baseline + assignment, encoding="utf-8")
                self.assert_rejected(expected)
        self.qsf.write_text(baseline, encoding="utf-8")

    def test_rejects_duplicate_pair_in_each_analysis(self) -> None:
        for analysis in ("Setup", "Hold"):
            with self.subTest(analysis=analysis):
                self.write_reports()
                report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
                text = report.read_text(encoding="utf-8")
                end = pair_closing_border_offset(text, analysis)
                row = quartus_table_row(
                    (
                        "top|tennm_pll~pll_e_reg__nff",
                        "pll_lock_o",
                        "coreclk",
                    ),
                    PAIR_COLUMN_BORDER,
                )
                report.write_text(text[:end] + row + text[end:], encoding="utf-8")
                os.utime(report, (200, 200))
                self.assert_rejected(
                    f"duplicate unconstrained pair in {analysis} analysis"
                )

    def test_rejects_hold_clock_change_for_matching_pair(self) -> None:
        report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
        text = report.read_text(encoding="utf-8")
        hold_start = text.index("; Hold Analysis ;")
        clock_offset = text.index("coreclk", hold_start)
        report.write_text(
            text[:clock_offset]
            + "aux_clk"
            + text[clock_offset + len("coreclk") :],
            encoding="utf-8",
        )
        os.utime(report, (200, 200))
        self.assert_rejected("Setup and Hold unconstrained pair sets differ")

    def test_rejects_changed_keys_ready_source_equation(self) -> None:
        self.security_boundary.write_text(
            self.security_boundary.read_text(encoding="utf-8").replace(
                "gpu_pair_ready && active_producer_valid",
                "gpu_pair_ready || active_producer_valid",
            ),
            encoding="utf-8",
        )
        self.assert_rejected("keys_ready source equation")

    def test_rejects_changed_crypto_ready_source_equation(self) -> None:
        self.rv64_top.write_text(
            self.rv64_top.read_text(encoding="utf-8").replace(
                "assign crypto_ready = trust_keys_ready;",
                "assign crypto_ready = keys_valid;",
            ),
            encoding="utf-8",
        )
        self.assert_rejected("assign crypto_ready = trust_keys_ready")

    def test_allows_unrelated_always_ff_between_marker_and_crypto_ready(self) -> None:
        self.rv64_top.write_text(
            self.rv64_top.read_text(encoding="utf-8").replace(
                "// Key derivation state machine\n",
                "// Key derivation state machine\n"
                "always_ff @(posedge sys_clk or negedge sys_rst_n) begin\n"
                "    if (!sys_rst_n) unrelated_state <= 1'b0;\n"
                "    else unrelated_state <= !unrelated_state;\n"
                "end\n",
            ),
            encoding="utf-8",
        )
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_second_tee_key_ready_always_ff_owner(self) -> None:
        self.rv64_top.write_text(
            self.rv64_top.read_text(encoding="utf-8").replace(
                "assign crypto_ready = trust_keys_ready;",
                "always_ff @(posedge aux_clk) begin\n"
                "    tee_key_ready <= aux_ready;\n"
                "end\n"
                "assign crypto_ready = trust_keys_ready;",
            ),
            encoding="utf-8",
        )
        self.assert_rejected("exactly one tee_key_ready always_ff owner")

    def test_rejects_compound_or_increment_second_tee_key_ready_owner(self) -> None:
        baseline = self.rv64_top.read_text(encoding="utf-8")
        for write in ("tee_key_ready |= aux_ready;", "tee_key_ready++;"):
            with self.subTest(write=write):
                self.rv64_top.write_text(
                    baseline.replace(
                        "assign crypto_ready = trust_keys_ready;",
                        "always_ff @(posedge aux_clk) begin\n"
                        f"    {write}\n"
                        "end\n"
                        "assign crypto_ready = trust_keys_ready;",
                    ),
                    encoding="utf-8",
                )
                self.assert_rejected("exactly one tee_key_ready always_ff owner")
        self.rv64_top.write_text(baseline, encoding="utf-8")

    def test_rejects_tee_key_ready_write_after_case_label(self) -> None:
        self.rv64_top.write_text(
            self.rv64_top.read_text(encoding="utf-8").replace(
                "assign crypto_ready = trust_keys_ready;",
                "always_ff @(posedge aux_clk) begin\n"
                "    case (mode)\n"
                "        \"?\": tee_key_ready <= aux_ready;\n"
                "    endcase\n"
                "end\n"
                "assign crypto_ready = trust_keys_ready;",
            ),
            encoding="utf-8",
        )
        self.assert_rejected("exactly one tee_key_ready always_ff owner")

    def test_allows_tee_key_ready_comparison_outside_owner(self) -> None:
        self.rv64_top.write_text(
            self.rv64_top.read_text(encoding="utf-8").replace(
                "assign crypto_ready = trust_keys_ready;",
                "always_comb begin\n"
                "    comparison_only = (tee_key_ready <= aux_ready);\n"
                "    ternary_comparison = flag ? 1'b0 : "
                "tee_key_ready <= aux_ready;\n"
                "end\n"
                "assign crypto_ready = trust_keys_ready;",
            ),
            encoding="utf-8",
        )
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_tee_key_ready_assignment_outside_owner(self) -> None:
        self.rv64_top.write_text(
            self.rv64_top.read_text(encoding="utf-8").replace(
                "assign crypto_ready = trust_keys_ready;",
                "if (escape_ready) tee_key_ready <= 1'b1;\n"
                "assign crypto_ready = trust_keys_ready;",
            ),
            encoding="utf-8",
        )
        self.assert_rejected("outside its unique always_ff owner")

    def test_rejects_continuous_tee_key_ready_assignment_outside_owner(self) -> None:
        self.rv64_top.write_text(
            self.rv64_top.read_text(encoding="utf-8").replace(
                "assign crypto_ready = trust_keys_ready;",
                "assign tee_key_ready = aux_ready;\n"
                "assign crypto_ready = trust_keys_ready;",
            ),
            encoding="utf-8",
        )
        self.assert_rejected("outside its unique always_ff owner")

    def test_rejects_missing_hold_pair_table(self) -> None:
        report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
        text = report.read_text(encoding="utf-8")
        report.write_text(text[: text.index("; Hold Analysis ;")], encoding="utf-8")
        os.utime(report, (200, 200))
        self.assert_rejected("missing Hold unconstrained pair table")

    def test_rejects_appended_bare_analysis_heading(self) -> None:
        for analysis in ("Setup", "Hold"):
            with self.subTest(analysis=analysis):
                self.write_reports()
                report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
                report.write_text(
                    report.read_text(encoding="utf-8")
                    + f"; {analysis} Analysis ;\n",
                    encoding="utf-8",
                )
                os.utime(report, (200, 200))
                self.assert_rejected(f"duplicate {analysis} analysis section")

    def test_rejects_duplicate_complete_analysis_section(self) -> None:
        report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
        text = report.read_text(encoding="utf-8")
        start = text.index("; Setup Analysis ;")
        end = text.index("; Hold Analysis ;")
        report.write_text(text + text[start:end], encoding="utf-8")
        os.utime(report, (200, 200))
        self.assert_rejected("duplicate Setup analysis section")

    def test_rejects_missing_pair_table_terminator_by_analysis(self) -> None:
        for analysis in ("Setup", "Hold"):
            with self.subTest(analysis=analysis):
                self.write_reports()
                report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
                text = report.read_text(encoding="utf-8")
                position = pair_closing_border_offset(text, analysis)
                report.write_text(
                    text[:position] + text[position + len(PAIR_COLUMN_BORDER) :],
                    encoding="utf-8",
                )
                os.utime(report, (200, 200))
                self.assert_rejected(
                    f"missing {analysis} unconstrained pair table terminator"
                )

    def test_rejects_nonsemicolon_garbage_pair_row_by_analysis(self) -> None:
        garbage = "MALFORMED EXTRA PAIR ROW WITHOUT SEMICOLONS\n"
        for analysis in ("Setup", "Hold"):
            with self.subTest(analysis=analysis):
                self.write_reports()
                report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
                text = report.read_text(encoding="utf-8")
                position = pair_closing_border_offset(text, analysis)
                report.write_text(
                    text[:position] + garbage + text[position:],
                    encoding="utf-8",
                )
                os.utime(report, (200, 200))
                self.assert_rejected(
                    f"malformed unconstrained pair row in {analysis} analysis"
                )

    def test_rejects_malformed_or_missing_pair_header(self) -> None:
        for replacement in (
            "; From ; To ; Clock ;",
            "; From ; To ;",
        ):
            with self.subTest(replacement=replacement):
                self.write_reports()
                report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
                text = report.read_text(encoding="utf-8").replace(
                    PAIR_HEADER_ROW, replacement + "\n", 1
                )
                report.write_text(text, encoding="utf-8")
                os.utime(report, (200, 200))
                self.assert_rejected("exact From ; To ; From Clocks header")

    def test_rejects_pair_table_border_and_preheader_corruption(self) -> None:
        report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
        baseline = report.read_text(encoding="utf-8")
        analysis_start = baseline.index("; Hold Analysis ;")
        title = baseline.index(
            "Paths to Unconstrained Output Ports (Pairs-Only)",
            analysis_start,
        )
        title_border = baseline.rfind(PAIR_TITLE_BORDER, analysis_start, title)
        before_header = baseline.index(PAIR_COLUMN_BORDER, title)
        header = baseline.index(PAIR_HEADER_ROW, before_header)
        after_header = baseline.index(PAIR_COLUMN_BORDER, header)
        first_row = after_header + len(PAIR_COLUMN_BORDER)
        closing = pair_closing_border_offset(baseline, "Hold")
        mutations = {
            "delete_before_header": (
                baseline[:before_header]
                + baseline[before_header + len(PAIR_COLUMN_BORDER) :]
            ),
            "delete_after_header": (
                baseline[:after_header]
                + baseline[after_header + len(PAIR_COLUMN_BORDER) :]
            ),
            "delete_both_header_borders": (
                baseline[:before_header]
                + baseline[before_header + len(PAIR_COLUMN_BORDER) : after_header]
                + baseline[after_header + len(PAIR_COLUMN_BORDER) :]
            ),
            "garbage_before_header": (
                baseline[:header]
                + "MALFORMED EXTRA CONTENT BEFORE HEADER\n"
                + baseline[header:]
            ),
            "undersized_title_border": (
                baseline[:title_border]
                + "+-+\n"
                + baseline[title_border + len(PAIR_TITLE_BORDER) :]
            ),
            "wrong_title_width": (
                baseline[:title_border]
                + "+"
                + "-" * 320
                + "+\n"
                + baseline[title_border + len(PAIR_TITLE_BORDER) :]
            ),
            "undersized_before_header_border": (
                baseline[:before_header]
                + "+-+\n"
                + baseline[before_header + len(PAIR_COLUMN_BORDER) :]
            ),
            "undersized_after_header_border": (
                baseline[:after_header]
                + "+-+\n"
                + baseline[after_header + len(PAIR_COLUMN_BORDER) :]
            ),
            "duplicate_after_header_border": (
                baseline[:first_row] + PAIR_COLUMN_BORDER + baseline[first_row:]
            ),
            "consistent_wrong_column_widths": baseline.replace(
                PAIR_COLUMN_BORDER,
                "+" + "-" * 170 + "+" + "-" * 16 + "+" + "-" * 132 + "+\n",
            ),
            "undersized_closing_border": (
                baseline[:closing]
                + "+-+\n"
                + baseline[closing + len(PAIR_COLUMN_BORDER) :]
            ),
        }
        for mutation, text in mutations.items():
            with self.subTest(mutation=mutation):
                report.write_text(text, encoding="utf-8")
                os.utime(report, (200, 200))
                self.assert_rejected("unconstrained pair table structure")
        report.write_text(baseline, encoding="utf-8")

    def test_rejects_missing_or_extra_target(self) -> None:
        cases = (
            tuple(pair for pair in ALLOWED_UCP_PAIRS if pair[1] != "tee_key_ready"),
            ALLOWED_UCP_PAIRS + (("top|extra", "extra_ready"),),
        )
        for pairs in cases:
            with self.subTest(pairs=pairs):
                self.write_reports(ucp_pairs=pairs)
                self.assert_rejected("virtual output target set mismatch")

    def test_rejects_missing_duplicate_or_invalid_approved_qsf_assignment(self) -> None:
        baseline = self.qsf.read_text(encoding="utf-8")
        missing = baseline.replace(
            "set_instance_assignment -name VIRTUAL_PIN ON -to tee_key_ready "
            "-entity rv64_cxl_fpga_top\n",
            "",
        )
        duplicate = baseline + (
            "set_instance_assignment -name VIRTUAL_PIN ON -to crypto_ready "
            "-entity rv64_cxl_fpga_top\n"
        )
        wrong_entity = baseline.replace(
            "VIRTUAL_PIN ON -to crypto_ready -entity rv64_cxl_fpga_top",
            "VIRTUAL_PIN ON -to crypto_ready -entity wrong_top",
        )
        malformed = baseline.replace(
            "VIRTUAL_PIN ON -to crypto_ready -entity rv64_cxl_fpga_top",
            "VIRTUAL_PIN MAYBE -to crypto_ready -entity rv64_cxl_fpga_top",
        )
        cases = (
            (missing, "tee_key_ready"),
            (duplicate, "crypto_ready"),
            (wrong_entity, "crypto_ready"),
            (malformed, "crypto_ready"),
        )
        for qsf_text, target in cases:
            with self.subTest(qsf_text=qsf_text):
                self.qsf.write_text(qsf_text, encoding="utf-8")
                self.assert_rejected(target)
        self.qsf.write_text(baseline, encoding="utf-8")

    def test_rejects_tcl_equivalent_off_or_duplicate_approved_assignment(self) -> None:
        baseline = self.qsf.read_text(encoding="utf-8")
        cases = (
            "set_instance_assignment -name VIRTUAL_PIN OFF -to {crypto_ready} "
            "-entity rv64_cxl_fpga_top\n",
            "set_instance_assignment -name VIRTUAL_PIN OFF -to \"crypto_ready\" "
            "-entity rv64_cxl_fpga_top\n",
            "set_instance_assignment -name VIRTUAL_PIN ON -to {crypto_ready} "
            "-entity rv64_cxl_fpga_top\n",
            "set_instance_assignment -name VIRTUAL_PIN ON -to \"crypto_ready\" "
            "-entity rv64_cxl_fpga_top\n",
        )
        for assignment in cases:
            with self.subTest(assignment=assignment):
                self.qsf.write_text(baseline + assignment, encoding="utf-8")
                self.assert_rejected("crypto_ready")
        self.qsf.write_text(baseline, encoding="utf-8")

    def test_accepts_braced_target_and_quoted_entity_for_approved_assignment(self) -> None:
        self.qsf.write_text(
            self.qsf.read_text(encoding="utf-8").replace(
                "-to crypto_ready -entity rv64_cxl_fpga_top",
                "-to {crypto_ready} -entity \"rv64_cxl_fpga_top\"",
            ),
            encoding="utf-8",
        )
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_summary_pair_count_mismatch(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        report.write_text(timing_report(ucp_pair_count=6), encoding="utf-8")
        os.utime(report, (200, 200))
        self.assert_rejected("unconstrained-path evidence count mismatch")

    def test_rejects_hold_count_mismatch_even_when_setup_matches(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        report.write_text(
            timing_report().replace(
                "; Paths to Unconstrained Output Ports (Pairs-Only)  ; 7     ; 7    ;",
                "; Paths to Unconstrained Output Ports (Pairs-Only)  ; 7     ; 6    ;",
            ),
            encoding="utf-8",
        )
        os.utime(report, (200, 200))
        self.assert_rejected("unconstrained-path evidence count mismatch")

    def test_rejects_stale_unconstrained_endpoint_artifact(self) -> None:
        endpoint_report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
        os.utime(endpoint_report, (50, 50))
        self.assert_rejected("stale unconstrained-path endpoint report")

    def test_rejects_missing_unconstrained_endpoint_report(self) -> None:
        (self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}").unlink()
        self.assert_rejected("missing unconstrained-path endpoint report")

    def test_rejects_truncated_unconstrained_endpoint_report(self) -> None:
        report = self.report_dir / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}"
        summary = unconstrained_paths_report().split("; Setup Analysis ;", 1)[0]
        report.write_text(
            summary
            + "; Setup Analysis ;\n"
            + PAIR_TITLE_BORDER
            + quartus_table_row(
                ("Paths to Unconstrained Output Ports (Pairs-Only)",),
                PAIR_TITLE_BORDER,
            )
            + PAIR_COLUMN_BORDER
            + PAIR_HEADER_ROW
            + PAIR_COLUMN_BORDER
            + "; truncated ; row ;",
            encoding="utf-8",
        )
        os.utime(report, (200, 200))
        self.assert_rejected("malformed unconstrained pair row")

    def test_rejects_secure_false_or_multicycle_exception(self) -> None:
        for hierarchy in PROTECTED_HIERARCHIES:
            for command in EXCEPTION_COMMANDS:
                for selector in EXCEPTION_SELECTORS:
                    with self.subTest(
                        hierarchy=hierarchy,
                        command=command,
                        selector=selector,
                    ):
                        endpoint = f"*{hierarchy}*"
                        self.sdc.write_text(
                            f"{command} {selector} [get_cells {{{endpoint}}}]\n",
                            encoding="utf-8",
                        )
                        os.utime(self.sdc, (100, 100))
                        self.assert_rejected(
                            "timing exception targets secure datapath"
                        )

    def test_accepts_representative_nonsecure_timing_exceptions(self) -> None:
        benign_commands = (
            "set_false_path -from [get_ports {pcie_perst_n}]\n",
            "set_multicycle_path 2 -to [get_cells {*u_mc_top*}]\n",
        )
        for command in benign_commands:
            with self.subTest(command=command.strip()):
                self.sdc.write_text(
                    command,
                    encoding="utf-8",
                )
                os.utime(self.sdc, (100, 100))
                result = self.run_checker()
                self.assertEqual(
                    result.returncode, 0, result.stdout + result.stderr
                )

    def test_rejects_dynamic_timing_exception_indirection(self) -> None:
        commands = {
            "variable": "set_false_path -to [get_cells $target]\n",
            "format": "set_false_path -to [get_cells [format {%s} ordinary_sink]]\n",
            "concat": "set_false_path -to [get_cells [concat ordinary sink]]\n",
            "alias_proc": "set_false_path -to [secure_endpoint_alias ordinary_sink]\n",
        }
        for kind, command in commands.items():
            with self.subTest(kind=kind):
                self.sdc.write_text(command, encoding="utf-8")
                os.utime(self.sdc, (100, 100))
                self.assert_rejected("dynamic timing exception")

    def test_ignores_generated_vendor_dynamic_sdc_not_owned_by_project(self) -> None:
        vendor_sdc = (
            self.repo_root / "hardware_test_design" / "generated_ip" / "vendor.sdc"
        )
        vendor_sdc.parent.mkdir(parents=True)
        vendor_sdc.write_text(
            "set_false_path -to [get_cells $vendor_internal_target]\n",
            encoding="utf-8",
        )
        os.utime(vendor_sdc, (50, 50))
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_accepts_dynamic_control_logic_around_literal_exception(self) -> None:
        self.sdc.write_text(
            "proc install_debug_exception {} {\n"
            "    if {$debug_enabled && [get_collection_size [get_ports clk]]} {\n"
            "        set_false_path -from [get_ports {debug_in}] "
            "-to [get_ports {debug_out}]\n"
            "    }\n"
            "}\n",
            encoding="utf-8",
        )
        os.utime(self.sdc, (100, 100))
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_multiline_secure_timing_exception(self) -> None:
        self.sdc.write_text(
            "set_false_path \\\n"
            "    -from [get_cells {*ordinary_source*}] \\\n"
            "    -to [get_cells {*u_encrypt*}]\n",
            encoding="utf-8",
        )
        os.utime(self.sdc, (100, 100))
        self.assert_rejected("timing exception targets secure datapath")

    def test_accepts_multiline_nonsecure_timing_exception(self) -> None:
        self.sdc.write_text(
            "set_multicycle_path 2 \\\n"
            "    -from [get_cells {*u_mc_top*}] \\\n"
            "    -to [get_cells {*ordinary_sink*}]\n",
            encoding="utf-8",
        )
        os.utime(self.sdc, (100, 100))
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_secure_hierarchy_in_no_backslash_tcl_groups(self) -> None:
        cases = {
            "braces": (
                "set_false_path -to [get_cells {\n"
                "    *u_decrypt*\n"
                "}]\n"
            ),
            "brackets": (
                "set_multicycle_path 2 -to [\n"
                "    get_cells {*u_k2_encrypt*}\n"
                "]\n"
            ),
            "quotes": (
                "set_false_path -through [get_cells \"\n"
                "    *u_hdm0_secure_writer*\n"
                "\"]\n"
            ),
        }
        for grouping, command in cases.items():
            with self.subTest(grouping=grouping):
                self.sdc.write_text(command, encoding="utf-8")
                os.utime(self.sdc, (100, 100))
                self.assert_rejected("timing exception targets secure datapath")

    def test_ignores_protected_hierarchy_in_inline_comment(self) -> None:
        self.sdc.write_text(
            "set_false_path -to [get_cells {*ordinary_sink*}] "
            "# documentation mentions *u_encrypt* only\n",
            encoding="utf-8",
        )
        os.utime(self.sdc, (100, 100))
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_truncated_multiline_tcl_command(self) -> None:
        self.sdc.write_text(
            "set_false_path -to [get_cells {\n"
            "    *ordinary_sink*\n",
            encoding="utf-8",
        )
        os.utime(self.sdc, (100, 100))
        self.assert_rejected("cannot safely parse timing constraints")

    def test_rejects_numeric_tcl_escape_sequences(self) -> None:
        commands = (
            "set_false_path -to [get_cells {*u_\\x65ncrypt*}]\n",
            "set_false_path -to [get_cells {*u_d\\u0065crypt*}]\n",
            "set_false_path -to [get_cells {*u_\\U00000065ncrypt*}]\n",
            "set_false_\\x70ath -to [get_cells {*ordinary_sink*}]\n",
            "set_false_\\160ath -to [get_cells {*ordinary_sink*}]\n",
        )
        for command in commands:
            with self.subTest(command=command.strip()):
                self.sdc.write_text(command, encoding="utf-8")
                os.utime(self.sdc, (100, 100))
                self.assert_rejected("numeric Tcl escape sequence")

    def test_accepts_ordinary_escaped_tcl_punctuation(self) -> None:
        self.sdc.write_text(
            "set_false_path -to [get_cells \\{ordinary_sink\\}]\n"
            'set_false_path -to [get_cells \\"ordinary_sink\\"]\n'
            "set_false_path -to [get_cells \\[ordinary_sink\\]]\n",
            encoding="utf-8",
        )
        os.utime(self.sdc, (100, 100))
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_accepts_exact_routing_limit_in_every_category_and_direction(self) -> None:
        self.write_reports(route_demands={key: 100 for key in ROUTING_KEYS})
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_hidden_overfull_detail_in_every_category_and_direction(self) -> None:
        for key in ROUTING_KEYS:
            with self.subTest(category=key[0], direction=key[1]):
                demands = dict(DEFAULT_ROUTE_DEMANDS)
                demands[key] = 101
                self.write_reports(
                    route_demands=demands,
                    route_summary_demands=dict(DEFAULT_ROUTE_DEMANDS),
                )
                self.assert_rejected("routing demand 101% exceeds 100%")

    def test_rejects_each_missing_routing_detail_despite_valid_summaries(self) -> None:
        for key in ROUTING_KEYS:
            with self.subTest(category=key[0], direction=key[1]):
                demands = dict(DEFAULT_ROUTE_DEMANDS)
                demands.pop(key)
                self.write_reports(
                    route_demands=demands,
                    route_summary_demands=dict(DEFAULT_ROUTE_DEMANDS),
                )
                self.assert_rejected(
                    f"missing routing demand evidence for {key[0]} {key[1]}"
                )

    def test_uses_maximum_routing_demand_across_repeated_samples(self) -> None:
        self.write_reports(
            extra_route_samples=(("short", "right", 101),)
        )
        self.assert_rejected("routing demand 101% exceeds 100%")

    def test_rejects_missing_routing_evidence(self) -> None:
        self.write_reports(route_demands={})
        self.assert_rejected("missing routing demand evidence")

    def test_rejects_malformed_routing_evidence(self) -> None:
        self.write_reports(route_demands={}, malformed_route=True)
        self.assert_rejected("malformed routing demand evidence")

    def test_rejects_negative_setup_slack(self) -> None:
        self.write_reports(setup=-10.876)
        self.assert_rejected("setup slack -10.876 ns")

    def test_uses_minimum_slack_across_all_summary_entries(self) -> None:
        summary = self.report_dir / f"{PREFIX}.sta.summary"
        summary.write_text(
            timing_summary()
            + "Type  : Setup 'second_clock'\nSlack : -0.250\nTNS   : -1.000\n",
            encoding="utf-8",
        )
        os.utime(summary, (200, 200))
        self.assert_rejected("setup slack -0.250 ns")

    def test_rejects_negative_recovery_slack(self) -> None:
        self.write_reports(recovery=-1.061)
        self.assert_rejected("recovery slack -1.061 ns")

    def test_rejects_setup_path_between_two_ghash_state_endpoints(self) -> None:
        self.write_reports(recurrence=True)
        self.assert_rejected("residual GHASH recurrence paths: 1")

    def test_counts_each_reported_ghash_recurrence_path(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        recurrent_row = (
            "; 0.125 ; top|ghash_state[33] ; top|ghash_state[13] ; "
            "coreclk ; coreclk ;\n"
        )
        ordinary_rows = "".join(
            f"; 0.125 ; top|source_reg[{index}] ; top|target_reg[{index}] ; "
            "coreclk ; coreclk ;\n"
            for index in range(8)
        )
        report.write_text(
            "Report Timing: Found 10 setup paths (0 violated).  Worst case slack is 0.125\n"
            "; Slack ; From Node ; To Node ; Launch Clock ; Latch Clock ;\n"
            + recurrent_row
            + recurrent_row
            + ordinary_rows
            + timing_report()[timing_report().index(SUMMARY_TITLE_BORDER) :],
            encoding="utf-8",
        )
        os.utime(report, (200, 200))
        self.assert_rejected("residual GHASH recurrence paths: 2")

    def test_rejects_zero_setup_paths(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        report.write_text(timing_report(found=0), encoding="utf-8")
        os.utime(report, (200, 200))
        self.assert_rejected("zero setup paths")

    def test_rejects_truncated_setup_path_table(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        report.write_text(timing_report(found=10, row_count=9), encoding="utf-8")
        os.utime(report, (200, 200))
        self.assert_rejected("claims 10 setup paths but contains 9 parseable rows")

    def test_rejects_complete_report_with_fewer_than_ten_worst_paths(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        report.write_text(timing_report(found=9), encoding="utf-8")
        os.utime(report, (200, 200))
        self.assert_rejected("fewer than 10 parsed worst setup rows")

    def test_rejects_reports_older_than_security_input(self) -> None:
        os.utime(self.source, (300, 300))
        self.assert_rejected("stale report")

    def test_rejects_reports_older_than_project_sdc(self) -> None:
        repo_root = self.report_dir / "project"
        design_dir = repo_root / "hardware_test_design"
        (design_dir / "constraints").mkdir(parents=True, exist_ok=True)
        qsf = design_dir / "cxltyp2_ed.qsf"
        sdc = design_dir / "constraints" / "cxltyp2_ed.sdc"
        qsf.write_text(
            "set_global_assignment -name SDC_FILE ./constraints/cxltyp2_ed.sdc\n"
            + virtual_pin_assignments()
        )
        sdc.write_text("create_clock -period 2.5 [get_ports clk]\n")
        os.utime(qsf, (100, 100))
        os.utime(sdc, (300, 300))
        result = self.run_checker(
            "--repo-root", str(repo_root), use_source=False
        )
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("cxltyp2_ed.sdc", result.stdout + result.stderr)

    def test_effective_input_inventory_covers_constraints_and_non_rv64_sources(self) -> None:
        repo_root = self.report_dir / "inventory"
        external_qip = repo_root / "external_ip" / "cxl.qip"
        external_rtl = repo_root / "external_ip" / "core.sv"
        odd_include = repo_root / "hardware_test_design" / "common" / "ed.vh.iv"
        expected = (
            repo_root / "hardware_test_design" / "constraints" / "cxltyp2_ed.sdc",
            repo_root / "hardware_test_design" / "common" / "mc_top" / "cdc.sdc",
            repo_root / "hardware_test_design" / "common" / "afu" / "afu_top.sv",
            repo_root / "hardware_test_design" / "common" / "ip" / "device.qsys",
            repo_root / "hardware_test_design" / "common" / "timing" / "generated.tcl",
            external_qip,
            external_rtl,
            odd_include,
        )
        for path in expected:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text("input\n", encoding="utf-8")
        (repo_root / "hardware_test_design" / "cxltyp2_ed.qsf").write_text(
            "set_global_assignment -name SDC_FILE ./constraints/cxltyp2_ed.sdc\n"
            "set_global_assignment -name QIP_FILE ./../external_ip/cxl.qip\n"
            "set_global_assignment -name SYSTEMVERILOG_FILE ./common/ed.vh.iv\n",
            encoding="utf-8",
        )
        result = subprocess.run(
            [
                sys.executable,
                str(CHECKER),
                "--repo-root",
                str(repo_root),
                "--list-inputs",
            ],
            text=True,
            capture_output=True,
            check=False,
        )
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        listed = set(result.stdout.splitlines())
        for path in expected:
            self.assertIn(str(path.resolve()), listed)

    def test_rejects_empty_sta_report_instead_of_assuming_zero_recurrence(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        report.write_text("", encoding="utf-8")
        os.utime(report, (200, 200))
        self.assert_rejected("unrecognized Quartus STA report")

    def test_rejects_empty_fit_report_despite_valid_fit_summary(self) -> None:
        report = self.report_dir / f"{PREFIX}.fit.rpt"
        report.write_text("", encoding="utf-8")
        os.utime(report, (200, 200))
        self.assert_rejected("unrecognized Quartus Fitter report")

    def test_rejects_alm_at_threshold(self) -> None:
        self.write_reports(alm_used=850, alm_total=1000)
        self.assert_rejected("ALM utilization 85.00%")

    def test_build_invokes_gate_after_sta_before_assembly(self) -> None:
        text = BUILD_SCRIPT.read_text(encoding="utf-8")
        sta = text.index('run_stage timing')
        structure_gate = text.index(
            'python3 "${repo_root}/scripts/check_cxltee_secure_datapath_structure.py"'
        )
        gate = text.rindex('python3 "${repo_root}/scripts/check_cxltee_ghash_timing.py"')
        assembler = text.index('run_stage assembler')
        freshness = text.index("unchanged pre-existing SOF")
        artifact_check = text.index("check_one_slice_pin_contract.py --artifact")
        self.assertLess(sta, gate)
        self.assertLess(sta, structure_gate)
        self.assertLess(structure_gate, gate)
        self.assertLess(gate, assembler)
        self.assertLess(assembler, freshness)
        self.assertLess(freshness, artifact_check)
        self.assertIn("check_cxltee_ghash_timing.py\" --list-inputs", text)
        self.assertGreaterEqual(
            text.count("scripts/check_cxltee_secure_datapath_structure.py"), 2
        )
        self.assertIn("report_ucp -panel_name {CXLTEE Unconstrained Paths}", text)
        self.assertIn('--report_script="${timing_report_script}"', text)
        self.assertIn("CXLTEE_CXL_DOMAIN_NPATHS=250", text)
        self.assertIn("CXLTEE_ADMISSION_DIRECT_PATHS", text)
        self.assertIn("scripts/run_mc_reqfifo_input_register_test.py", text)
        self.assertLess(
            text.index("python3 scripts/run_mc_reqfifo_input_register_test.py"),
            text.index('run_stage ipgenerate'),
        )


class FakeQuartusBuildTest(unittest.TestCase):
    build_check_scripts = (
        "check_secure_boot_wiring.py",
        "check_stage1_tcm.py",
        "check_secure_local_memory.py",
        "check_secure_ram_inference.py",
        "run_cxltee_security_rtl_tests.py",
        "run_mc_reqfifo_input_register_test.py",
        "check_secure_session_control.py",
        "check_cxltee_rocket_mmio.py",
        "check_cxltee_fitted_security_hierarchy.py",
        "update_cxltee_rocket_qsf.py",
        "check_one_slice_pin_contract.py",
    )

    def setUp(self) -> None:
        self.tempdir = tempfile.TemporaryDirectory()
        self.root = Path(self.tempdir.name) / "repo"
        self.scripts = self.root / "scripts"
        self.design = self.root / "hardware_test_design"
        self.output = self.design / "output_files"
        self.firmware = self.root / "firmware"
        self.fake_bin = Path(self.tempdir.name) / "bin"
        self.fake_quartus = Path(self.tempdir.name) / "quartus"
        for directory in (
            self.scripts,
            self.output,
            self.firmware,
            self.fake_bin,
            self.fake_quartus,
            self.design / "common" / "afu",
            self.design / "constraints",
        ):
            directory.mkdir(parents=True, exist_ok=True)

        shutil.copy2(BUILD_SCRIPT, self.scripts / BUILD_SCRIPT.name)
        shutil.copy2(CHECKER, self.scripts / CHECKER.name)
        shutil.copy2(STRUCTURE_CHECKER, self.scripts / STRUCTURE_CHECKER.name)
        for script in self.build_check_scripts:
            (self.scripts / script).write_text("# fake prebuild input\n", encoding="utf-8")
        (self.design / "cxltyp2_ed.qsf").write_text(
            "set_global_assignment -name SDC_FILE "
            "./constraints/cxltyp2_ed.sdc\n"
            + virtual_pin_assignments(),
            encoding="utf-8",
        )
        (self.design / "constraints" / "cxltyp2_ed.sdc").write_text(
            "create_clock -period 2.5 [get_ports clk]\n", encoding="utf-8"
        )
        (self.design / "common" / "afu" / "afu_top.sv").write_text(
            "module afu_top; endmodule\n", encoding="utf-8"
        )
        write_static_ucp_sources(self.root)
        (self.firmware / "stage0.hex").write_text("00\n", encoding="utf-8")
        (self.firmware / "stage1.hex").write_text("00\n", encoding="utf-8")

        (self.output / f"{PREFIX}.sta.summary").write_text(
            timing_summary(), encoding="utf-8"
        )
        (self.output / f"{PREFIX}.sta.rpt").write_text(
            timing_report(), encoding="utf-8"
        )
        (self.output / f"{PREFIX}.{UNCONSTRAINED_SUFFIX}").write_text(
            unconstrained_paths_report(), encoding="utf-8"
        )
        (self.output / f"{PREFIX}.{ADMISSION_SUFFIX}").write_text(
            admission_timing_report(), encoding="utf-8"
        )
        (self.output / f"{PREFIX}.{CXL_DOMAIN_SUFFIX}").write_text(
            cxl_domain_timing_report(), encoding="utf-8"
        )
        (self.output / f"{PREFIX}.fit.summary").write_text(
            fit_summary(), encoding="utf-8"
        )
        (self.output / f"{PREFIX}.fit.rpt").write_text(
            fit_report() + secure_ram_table(fitted=True), encoding="utf-8"
        )
        (self.output / f"{PREFIX}.syn.rpt").write_text(
            secure_ram_table(fitted=False), encoding="utf-8"
        )

        self.write_executable(self.fake_bin / "make", "#!/bin/sh\nexit 0\n")
        real_python = shlex.quote(sys.executable)
        self.write_executable(
            self.fake_bin / "python3",
            "#!/bin/sh\n"
            "case \"$1\" in\n"
            f"  */{CHECKER.name}) exec {real_python} \"$@\" ;;\n"
            f"  */{STRUCTURE_CHECKER.name}) exec {real_python} \"$@\" ;;\n"
            "  *) exit 0 ;;\n"
            "esac\n",
        )
        for tool in ("quartus_ipgenerate", "quartus_syn"):
            self.write_executable(self.fake_quartus / tool, "#!/bin/sh\nexit 0\n")
        self.write_executable(
            self.fake_quartus / "quartus_fit",
            "#!/bin/sh\n"
            "printf '%s\\n' \"$*\" > \"${FAKE_FIT_ARGS:?}\"\n"
            "touch output_files/cxltyp2_ed.fit.summary "
            "output_files/cxltyp2_ed.fit.rpt\n",
        )
        self.write_executable(
            self.fake_quartus / "quartus_sta",
            "#!/bin/sh\ntouch output_files/cxltyp2_ed.sta.summary "
            "output_files/cxltyp2_ed.sta.rpt\n",
        )
        self.asm_marker = Path(self.tempdir.name) / "asm-ran"
        self.fit_args = Path(self.tempdir.name) / "fit-args"
        self.staging = Path(self.tempdir.name) / "signoff-staging"
        self.staging.mkdir()
        self.build_log = self.staging / "build.log"
        self.build_log.write_text("fake build log\n", encoding="utf-8")
        self.write_executable(
            self.fake_quartus / "quartus_asm",
            "#!/bin/sh\n"
            "touch \"${FAKE_ASM_MARKER:?}\"\n"
            "if [ \"${FAKE_ASM_WRITE_SOF:-0}\" = 1 ]; then\n"
            "  date +%s%N > output_files/cxltyp2_ed.sof\n"
            "fi\n"
            "if [ \"${FAKE_ASM_TOUCH_SOF:-0}\" = 1 ]; then\n"
            "  touch output_files/cxltyp2_ed.sof\n"
            "fi\n",
        )

    def tearDown(self) -> None:
        self.tempdir.cleanup()

    @staticmethod
    def write_executable(path: Path, text: str) -> None:
        path.write_text(text, encoding="utf-8")
        path.chmod(0o755)

    def run_build(
        self,
        *,
        asm_writes_sof: bool = False,
        asm_touches_sof: bool = False,
        fitter_seed: int = 1,
        provide_build_log: bool = True,
        provide_staging_dir: bool = True,
    ) -> subprocess.CompletedProcess[str]:
        env = os.environ.copy()
        env.update(
            {
                "PATH": f"{self.fake_bin}:{env['PATH']}",
                "QUARTUS_BIN_DIR": str(self.fake_quartus),
                "TMPDIR": str(Path(self.tempdir.name) / "tmp"),
                "FAKE_ASM_MARKER": str(self.asm_marker),
                "FAKE_FIT_ARGS": str(self.fit_args),
                "FAKE_ASM_WRITE_SOF": "1" if asm_writes_sof else "0",
                "FAKE_ASM_TOUCH_SOF": "1" if asm_touches_sof else "0",
                "CXLTEE_FITTER_SEED": str(fitter_seed),
            }
        )
        if provide_build_log:
            env["CXLTEE_BUILD_LOG"] = str(self.build_log)
        else:
            env.pop("CXLTEE_BUILD_LOG", None)
        if provide_staging_dir:
            env["CXLTEE_SIGNOFF_STAGING_DIR"] = str(self.staging)
        else:
            env.pop("CXLTEE_SIGNOFF_STAGING_DIR", None)
        Path(env["TMPDIR"]).mkdir()
        return subprocess.run(
            [str(self.scripts / BUILD_SCRIPT.name)],
            cwd=self.root,
            env=env,
            text=True,
            capture_output=True,
            check=False,
        )

    def test_failing_timing_gate_prevents_assembler_execution(self) -> None:
        (self.output / f"{PREFIX}.sta.summary").write_text(
            timing_summary(setup=-0.100), encoding="utf-8"
        )
        result = self.run_build()
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("setup slack -0.100 ns", result.stdout + result.stderr)
        self.assertFalse(self.asm_marker.exists())

    def test_missing_secure_ram_prevents_assembler_execution(self) -> None:
        report = self.output / f"{PREFIX}.syn.rpt"
        report.write_text(
            report.read_text(encoding="utf-8").replace(
                "u_encrypt|u_plaintext_chunk_ram", "u_encrypt|missing_ram"
            ),
            encoding="utf-8",
        )
        result = self.run_build()
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("synthesis report missing secure RAM", result.stdout + result.stderr)
        self.assertFalse(self.asm_marker.exists())

    def test_fitter_seed_is_forwarded_and_recorded(self) -> None:
        result = self.run_build(asm_writes_sof=True, fitter_seed=17)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("--seed=17", self.fit_args.read_text(encoding="utf-8"))
        self.assertIn("CXLTEE_FITTER_SEED=17", result.stdout)
        self.assertIn("CXLTEE_SECURITY_INPUT_HASH=", result.stdout)

    def test_missing_build_log_fails_closed_before_assembly(self) -> None:
        result = self.run_build(provide_build_log=False)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("CXLTEE_BUILD_LOG is required", result.stdout + result.stderr)
        self.assertFalse(self.asm_marker.exists())

    def test_missing_signoff_staging_dir_fails_closed(self) -> None:
        result = self.run_build(provide_staging_dir=False)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("CXLTEE_SIGNOFF_STAGING_DIR is required", result.stdout + result.stderr)
        self.assertFalse(self.asm_marker.exists())

    def test_unchanged_preexisting_sof_is_rejected_after_assembler(self) -> None:
        sof = self.output / f"{PREFIX}.sof"
        sof.write_bytes(b"stale-sof")
        old_time = time.time() - 60
        os.utime(sof, (old_time, old_time))
        result = self.run_build()
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertTrue(self.asm_marker.exists())
        self.assertIn("unchanged pre-existing SOF", result.stdout + result.stderr)

    def test_fresh_sof_from_assembler_passes(self) -> None:
        result = self.run_build(asm_writes_sof=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertTrue(self.asm_marker.exists())
        self.assertIn("CXLTEE_SOF_PREEXISTED=0", result.stdout)
        for suffix in (
            "syn.rpt", "fit.rpt", "fit.summary", "sta.rpt", "sta.summary",
            UNCONSTRAINED_SUFFIX, ADMISSION_SUFFIX, CXL_DOMAIN_SUFFIX, "sof",
        ):
            self.assertTrue((self.staging / f"{PREFIX}.{suffix}").is_file())

    def test_touched_preexisting_sof_with_identical_hash_is_rejected(self) -> None:
        sof = self.output / f"{PREFIX}.sof"
        sof.write_bytes(b"identical-sof")
        old_time = time.time() - 60
        os.utime(sof, (old_time, old_time))
        result = self.run_build(asm_touches_sof=True)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertTrue(self.asm_marker.exists())
        self.assertIn("unchanged pre-existing SOF content", result.stdout + result.stderr)


class TwoSeedSignoffTest(unittest.TestCase):
    def setUp(self) -> None:
        self.tempdir = tempfile.TemporaryDirectory()
        self.root = Path(self.tempdir.name) / "repo"
        self.scripts = self.root / "scripts"
        self.output = self.root / "hardware_test_design" / "output_files"
        self.fixtures = Path(self.tempdir.name) / "fixtures"
        self.scripts.mkdir(parents=True)
        self.output.mkdir(parents=True)
        self.fixtures.mkdir()
        shutil.copy2(SIGNOFF_SCRIPT, self.scripts / SIGNOFF_SCRIPT.name)
        shutil.copy2(CHECKER, self.scripts / CHECKER.name)
        shutil.copy2(STRUCTURE_CHECKER, self.scripts / STRUCTURE_CHECKER.name)
        (self.root / "hardware_test_design" / "cxltyp2_ed.qsf").write_text(
            virtual_pin_assignments(), encoding="utf-8"
        )
        write_static_ucp_sources(self.root)
        fixture_contents = {
            "syn.rpt": secure_ram_table(fitted=False),
            "fit.rpt": fit_report() + secure_ram_table(fitted=True),
            "fit.summary": fit_summary(),
            "sta.rpt": timing_report(),
            "sta.summary": timing_summary(),
            UNCONSTRAINED_SUFFIX: unconstrained_paths_report(),
            ADMISSION_SUFFIX: admission_timing_report(),
            CXL_DOMAIN_SUFFIX: cxl_domain_timing_report(),
        }
        for suffix, content in fixture_contents.items():
            (self.fixtures / f"{PREFIX}.{suffix}").write_text(
                content, encoding="utf-8"
            )
        self.calls = Path(self.tempdir.name) / "calls"
        FakeQuartusBuildTest.write_executable(
            self.scripts / BUILD_SCRIPT.name,
            "#!/usr/bin/env bash\n"
            "set -eu\n"
            "seed=${CXLTEE_FITTER_SEED:?}\n"
            "printf '%s\\n' \"${seed}\" >> \"${FAKE_CALLS:?}\"\n"
            "if [[ \"${seed}\" == \"${FAKE_FAIL_SEED:-none}\" ]]; then exit 42; fi\n"
            ": \"${CXLTEE_BUILD_LOG:?}\"\n"
            "staging=${CXLTEE_SIGNOFF_STAGING_DIR:?}\n"
            "for suffix in syn.rpt fit.rpt fit.summary sta.rpt sta.summary "
            "sta.unconstrained.rpt sta.admission.rpt sta.cxl-domain.rpt; do\n"
            "  cp \"${FAKE_FIXTURES:?}/cxltyp2_ed.${suffix}\" "
            "\"${staging}/cxltyp2_ed.${suffix}\"\n"
            "done\n"
            "sof_seed=${seed}\n"
            "if [[ \"${FAKE_SAME_SOF:-0}\" == 1 ]]; then sof_seed=constant; fi\n"
            "if [[ -n \"${FAKE_SOF_AS_SEED:-}\" ]]; then "
            "sof_seed=${FAKE_SOF_AS_SEED}; fi\n"
            "printf 'sof=%s\\n' \"${sof_seed}\" > \"${staging}/cxltyp2_ed.sof\"\n"
            "printf 'CXLTEE_FITTER_SEED=%s\\n' \"${seed}\"\n"
            "hash_seed=7\n"
            "if [[ \"${FAKE_HASH_MISMATCH:-0}\" == 1 ]]; then hash_seed=${seed}; fi\n"
            "printf 'CXLTEE_SECURITY_INPUT_HASH=%064d\\n' \"${hash_seed}\"\n"
            "printf 'CXLTEE_SOF=%s SIZE=8 MTIME=fake\\n' "
            "\"${staging}/cxltyp2_ed.sof\"\n",
        )

    def tearDown(self) -> None:
        self.tempdir.cleanup()

    def run_signoff(
        self,
        *seeds: int,
        fail_seed: int | None = None,
        hash_mismatch: bool = False,
        same_sof: bool = False,
        sof_as_seed: int | None = None,
        fail_publish_after_backup: bool = False,
    ) -> subprocess.CompletedProcess[str]:
        env = os.environ.copy()
        env["FAKE_CALLS"] = str(self.calls)
        env["FAKE_FIXTURES"] = str(self.fixtures)
        if fail_seed is not None:
            env["FAKE_FAIL_SEED"] = str(fail_seed)
        env["FAKE_HASH_MISMATCH"] = "1" if hash_mismatch else "0"
        env["FAKE_SAME_SOF"] = "1" if same_sof else "0"
        if sof_as_seed is not None:
            env["FAKE_SOF_AS_SEED"] = str(sof_as_seed)
        else:
            env.pop("FAKE_SOF_AS_SEED", None)
        env["CXLTEE_TEST_FAIL_PUBLISH_AFTER_BACKUP"] = (
            "1" if fail_publish_after_backup else "0"
        )
        command = [str(self.scripts / SIGNOFF_SCRIPT.name)]
        command.extend(str(seed) for seed in seeds)
        return subprocess.run(
            command,
            cwd=self.root,
            env=env,
            text=True,
            capture_output=True,
            check=False,
        )

    def test_default_seeds_run_sequentially_and_archive_required_artifacts(self) -> None:
        result = self.run_signoff()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertEqual(self.calls.read_text(encoding="utf-8").splitlines(), ["1", "17"])
        for seed in (1, 17):
            archive = self.root / "hardware_test_design" / "signoff" / f"seed-{seed}"
            for suffix in (
                "syn.rpt", "fit.rpt", "fit.summary", "sta.rpt", "sta.summary",
                UNCONSTRAINED_SUFFIX, ADMISSION_SUFFIX, CXL_DOMAIN_SUFFIX, "sof",
            ):
                self.assertTrue((archive / f"{PREFIX}.{suffix}").is_file())
            self.assertTrue((archive / "build.log").is_file())
            self.assertTrue((archive / "metadata.txt").is_file())
            hashes = (archive / "sha256sum.txt").read_text(encoding="utf-8")
            self.assertIn(f"{PREFIX}.sof", hashes)
            self.assertIn(f"{PREFIX}.{ADMISSION_SUFFIX}", hashes)
            self.assertIn(f"{PREFIX}.{CXL_DOMAIN_SUFFIX}", hashes)
            self.assertIn("metadata.txt", hashes)
        self.assertEqual(
            result.stdout.count("CXLTEE_SECURE_DATAPATH_STRUCTURE=PASS"), 2
        )
        self.assertEqual(result.stdout.count("CXLTEE_GHASH_TIMING_GATE=PASS"), 2)

    def test_first_failed_seed_stops_before_second_build(self) -> None:
        result = self.run_signoff(1, 17, fail_seed=1)
        self.assertEqual(result.returncode, 42, result.stdout + result.stderr)
        self.assertEqual(self.calls.read_text(encoding="utf-8").splitlines(), ["1"])
        self.assertFalse(
            (self.root / "hardware_test_design" / "signoff" / "seed-17").exists()
        )

    def test_rejects_security_input_hash_mismatch_without_publishing_second(self) -> None:
        result = self.run_signoff(1, 17, hash_mismatch=True)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("security-input hash differs", result.stdout + result.stderr)
        signoff = self.root / "hardware_test_design" / "signoff"
        self.assertTrue((signoff / "seed-1").is_dir())
        self.assertFalse((signoff / "seed-17").exists())

    def test_rejects_identical_sof_hash_without_publishing_second(self) -> None:
        result = self.run_signoff(1, 17, same_sof=True)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("SOF hash is identical", result.stdout + result.stderr)
        signoff = self.root / "hardware_test_design" / "signoff"
        self.assertTrue((signoff / "seed-1").is_dir())
        self.assertFalse((signoff / "seed-17").exists())

    def test_failed_rebuild_preserves_prior_published_seed(self) -> None:
        published = (
            self.root / "hardware_test_design" / "signoff" / "seed-1"
        )
        published.mkdir(parents=True)
        marker = published / "prior-marker"
        marker.write_text("keep\n", encoding="utf-8")
        result = self.run_signoff(1, fail_seed=1)
        self.assertEqual(result.returncode, 42, result.stdout + result.stderr)
        self.assertEqual(marker.read_text(encoding="utf-8"), "keep\n")

    def test_seed_17_only_revalidates_seed_1_and_completes_pair(self) -> None:
        first = self.run_signoff(1)
        self.assertEqual(first.returncode, 0, first.stdout + first.stderr)
        self.assertIn("CXLTEE_SINGLE_SEED_SIGNOFF=PASS", first.stdout)
        self.calls.write_text("", encoding="utf-8")
        second = self.run_signoff(17)
        self.assertEqual(second.returncode, 0, second.stdout + second.stderr)
        self.assertEqual(self.calls.read_text(encoding="utf-8").splitlines(), ["17"])
        self.assertIn("CXLTEE_TWO_SEED_SIGNOFF=PASS", second.stdout)
        self.assertEqual(
            second.stdout.count("CXLTEE_SECURE_DATAPATH_STRUCTURE=PASS"), 2
        )
        self.assertEqual(second.stdout.count("CXLTEE_GHASH_TIMING_GATE=PASS"), 2)

    def test_seed_17_only_rejects_missing_seed_1_without_building(self) -> None:
        result = self.run_signoff(17)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("requires validated seed-1 archive", result.stdout + result.stderr)
        self.assertFalse(self.calls.exists())
        self.assertNotIn("CXLTEE_TWO_SEED_SIGNOFF=PASS", result.stdout)

    def test_seed_17_only_rejects_input_hash_mismatch(self) -> None:
        self.assertEqual(self.run_signoff(1).returncode, 0)
        self.calls.write_text("", encoding="utf-8")
        result = self.run_signoff(17, hash_mismatch=True)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("security-input hash differs", result.stdout + result.stderr)
        self.assertNotIn("CXLTEE_TWO_SEED_SIGNOFF=PASS", result.stdout)

    def test_seed_17_only_rejects_identical_sof(self) -> None:
        self.assertEqual(self.run_signoff(1).returncode, 0)
        self.calls.write_text("", encoding="utf-8")
        result = self.run_signoff(17, sof_as_seed=1)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("SOF hash is identical", result.stdout + result.stderr)
        self.assertNotIn("CXLTEE_TWO_SEED_SIGNOFF=PASS", result.stdout)

    def test_seed_17_only_rejects_corrupt_seed_1_archive_before_build(self) -> None:
        self.assertEqual(self.run_signoff(1).returncode, 0)
        archive = self.root / "hardware_test_design" / "signoff" / "seed-1"
        (archive / f"{PREFIX}.syn.rpt").write_text("corrupt\n", encoding="utf-8")
        self.calls.write_text("", encoding="utf-8")
        result = self.run_signoff(17)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("FAILED", result.stdout + result.stderr)
        self.assertEqual(self.calls.read_text(encoding="utf-8"), "")
        self.assertNotIn("CXLTEE_TWO_SEED_SIGNOFF=PASS", result.stdout)

    def test_publish_failure_restores_previous_archive_and_cleans_backup(self) -> None:
        self.assertEqual(self.run_signoff(1).returncode, 0)
        archive = self.root / "hardware_test_design" / "signoff" / "seed-1"
        marker = archive / "prior-marker"
        marker.write_text("keep\n", encoding="utf-8")
        result = self.run_signoff(1, fail_publish_after_backup=True)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertEqual(marker.read_text(encoding="utf-8"), "keep\n")
        leftovers = list(archive.parent.glob(".seed-1.*"))
        self.assertEqual(leftovers, [])
        self.assertNotIn("CXLTEE_SINGLE_SEED_SIGNOFF=PASS", result.stdout)


class DetachedBuildLauncherTest(unittest.TestCase):
    def setUp(self) -> None:
        self.tempdir = tempfile.TemporaryDirectory()
        self.root = Path(self.tempdir.name) / "repo"
        self.scripts = self.root / "scripts"
        self.design = self.root / "hardware_test_design"
        self.scripts.mkdir(parents=True)
        self.design.mkdir()
        shutil.copy2(DETACHED_SCRIPT, self.scripts / DETACHED_SCRIPT.name)
        FakeQuartusBuildTest.write_executable(
            self.scripts / SIGNOFF_SCRIPT.name,
            "#!/usr/bin/env bash\n"
            "set -eu\n"
            "seed=${1:?}\n"
            "printf '%s\\n' \"${seed}\" > \"${FAKE_DETACHED_SEED:?}\"\n"
            "if [[ \"${FAKE_DETACHED_FAIL:-0}\" == 1 ]]; then exit 43; fi\n"
            "mkdir -p \"hardware_test_design/signoff/seed-${seed}\"\n"
            "printf 'CXLTEE_SINGLE_SEED_SIGNOFF=PASS seed=%s\\n' \"${seed}\"\n",
        )
        self.log = self.design / "detached.log"
        self.status = self.design / "detached.status"
        self.seed_record = Path(self.tempdir.name) / "seed"

    def tearDown(self) -> None:
        self.tempdir.cleanup()

    def run_launcher(
        self, *, seed: int | None = None, fail: bool = False
    ) -> subprocess.CompletedProcess[str]:
        env = os.environ.copy()
        env["FAKE_DETACHED_SEED"] = str(self.seed_record)
        env["FAKE_DETACHED_FAIL"] = "1" if fail else "0"
        if seed is None:
            env.pop("CXLTEE_FITTER_SEED", None)
        else:
            env["CXLTEE_FITTER_SEED"] = str(seed)
        return subprocess.run(
            [
                "bash",
                str(self.scripts / DETACHED_SCRIPT.name),
                str(self.root),
                str(self.log),
                str(self.status),
            ],
            cwd=self.root,
            env=env,
            text=True,
            capture_output=True,
            check=False,
        )

    def test_launcher_defaults_seed_one_and_publishes_archive(self) -> None:
        result = self.run_launcher()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertEqual(self.seed_record.read_text(encoding="utf-8").strip(), "1")
        self.assertIn("state=passed", self.status.read_text(encoding="utf-8"))
        self.assertTrue((self.design / "signoff" / "seed-1").is_dir())
        self.assertNotIn("CXLTEE_SIGNOFF_STAGING_DIR", self.log.read_text(encoding="utf-8"))

    def test_launcher_forwards_seed_and_records_failure(self) -> None:
        result = self.run_launcher(seed=17, fail=True)
        self.assertEqual(result.returncode, 43, result.stdout + result.stderr)
        self.assertEqual(self.seed_record.read_text(encoding="utf-8").strip(), "17")
        status = self.status.read_text(encoding="utf-8")
        self.assertIn("state=failed", status)
        self.assertIn("exit_code=43", status)


if __name__ == "__main__":
    unittest.main(verbosity=2)
