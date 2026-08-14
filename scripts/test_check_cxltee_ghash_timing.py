#!/usr/bin/env python3
"""Tests for the fail-closed CXLTEE post-STA acceptance gate."""

from __future__ import annotations

import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SCRIPT_DIR = Path(__file__).resolve().parent
CHECKER = SCRIPT_DIR / "check_cxltee_ghash_timing.py"
BUILD_SCRIPT = SCRIPT_DIR / "build_cxltee_sof.sh"
PREFIX = "cxltyp2_ed"


def timing_summary(*, setup: float = 0.125, hold: float = 0.050,
                   recovery: float = 0.075, removal: float = 0.025) -> str:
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


def timing_report(*, recurrence: bool = False) -> str:
    source = "top|u_aes|ghash_state[33]" if recurrence else "top|source_reg[0]"
    target = "top|u_aes|ghash_state[13]" if recurrence else "top|target_reg[0]"
    return f"""\
Report Timing: Found 1 setup paths (0 violated).  Worst case slack is 0.125

; Summary of Paths ;
; Slack ; From Node ; To Node ; Launch Clock ; Latch Clock ;
; 0.125 ; {source} ; {target} ; coreclk ; coreclk ;

Path #1: Setup slack is 0.125
"""


def fit_summary(*, used: int = 840, total: int = 1000) -> str:
    rounded = round(100 * used / total)
    return (
        "Fitter Status : Successful\n"
        f"Logic utilization (in ALMs) : {used:,} / {total:,} ( {rounded} % )\n"
    )


class TimingGateTest(unittest.TestCase):
    def setUp(self) -> None:
        self.tempdir = tempfile.TemporaryDirectory()
        self.report_dir = Path(self.tempdir.name)
        self.source = self.report_dir / "security_input.sv"
        self.source.write_text("module security_input; endmodule\n", encoding="utf-8")
        self.write_reports()

    def tearDown(self) -> None:
        self.tempdir.cleanup()

    def write_reports(
        self,
        *,
        setup: float = 0.125,
        hold: float = 0.050,
        recovery: float = 0.075,
        removal: float = 0.025,
        recurrence: bool = False,
        alm_used: int = 840,
        alm_total: int = 1000,
    ) -> None:
        contents = {
            f"{PREFIX}.sta.summary": timing_summary(
                setup=setup, hold=hold, recovery=recovery, removal=removal
            ),
            f"{PREFIX}.sta.rpt": timing_report(recurrence=recurrence),
            f"{PREFIX}.fit.summary": fit_summary(used=alm_used, total=alm_total),
            f"{PREFIX}.fit.rpt": fit_summary(used=alm_used, total=alm_total),
        }
        for name, content in contents.items():
            path = self.report_dir / name
            path.write_text(content, encoding="utf-8")
            os.utime(path, (200, 200))
        os.utime(self.source, (100, 100))

    def run_checker(self) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            [
                sys.executable,
                str(CHECKER),
                "--report-dir",
                str(self.report_dir),
                "--source",
                str(self.source),
            ],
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
            "setup=0.125 ns",
            "hold=0.050 ns",
            "recovery=0.075 ns",
            "removal=0.025 ns",
            "ALM=84.00%",
            "residual_ghash_recurrences=0",
            "CXLTEE_GHASH_TIMING_GATE=PASS",
        ):
            self.assertIn(expected, result.stdout)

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
        row = "; 0.125 ; top|ghash_state[33] ; top|ghash_state[13] ; coreclk ; coreclk ;\n"
        report.write_text(
            "Report Timing: Found 2 setup paths (0 violated).  Worst case slack is 0.125\n"
            "; Slack ; From Node ; To Node ; Launch Clock ; Latch Clock ;\n"
            + row
            + row,
            encoding="utf-8",
        )
        os.utime(report, (200, 200))
        self.assert_rejected("residual GHASH recurrence paths: 2")

    def test_rejects_reports_older_than_security_input(self) -> None:
        os.utime(self.source, (300, 300))
        self.assert_rejected("stale report")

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
        gate = text.index('python3 "${repo_root}/scripts/check_cxltee_ghash_timing.py"')
        assembler = text.index('run_stage assembler')
        self.assertLess(sta, gate)
        self.assertLess(gate, assembler)


if __name__ == "__main__":
    unittest.main(verbosity=2)
