#!/usr/bin/env python3
"""Tests for the fitted CXLTEE secure-datapath structural gate."""

from __future__ import annotations

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SCRIPT_DIR = Path(__file__).resolve().parent
CHECKER = SCRIPT_DIR / "check_cxltee_secure_datapath_structure.py"
PREFIX = "cxltyp2_ed"

EXPECTED_SECURE_RAMS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": 512 * 72,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}


def synthesis_report(rams: dict[str, int]) -> str:
    rows = "".join(
        f"; {hierarchy} ; 8 ; 16 ; {block_bits} ;\n"
        for hierarchy, block_bits in rams.items()
    )
    return (
        "Synthesis RAM Summary for Partition \"root_partition\"\n"
        "; Hierarchy ; Combinational ALUTs ; Dedicated Logic Registers ; "
        "Block Memory Bits ;\n"
        + rows
    )


def fitter_report(rams: dict[str, int], *, forbidden_node: str | None = None) -> str:
    rows = "".join(
        f"; {hierarchy}|ram_block1a0 ; M20K ; {block_bits} ;\n"
        for hierarchy, block_bits in rams.items()
    )
    if forbidden_node is not None:
        rows += f"; {forbidden_node} ; Combinational ALUT ; 1 ;\n"
    return (
        "Fitter Status : Successful\n"
        "Fitter RAM Summary\n"
        "; Name ; Resource Type ; Block Memory Bits ;\n"
        + rows
    )


def timing_report(*, lifecycle_source: str | None = None) -> str:
    rows = []
    for index in range(10):
        if lifecycle_source is not None and index == 0:
            source = f"top|{lifecycle_source}"
            target = (
                "top|u_hdm0_secure_writer|u_output_line_ram|"
                "ram_block1a0|port_a_data_in[0]"
            )
        else:
            source = f"top|ordinary_source[{index}]"
            target = f"top|ordinary_target[{index}]"
        rows.append(f"; 0.250 ; {source} ; {target} ; coreclk ; coreclk ;")
    return (
        "Report Timing: Found 10 setup paths (0 violated).  "
        "Worst case slack is 0.250\n"
        "; Slack ; From Node ; To Node ; Launch Clock ; Latch Clock ;\n"
        + "\n".join(rows)
        + "\n"
    )


class SecureDatapathStructureTest(unittest.TestCase):
    def setUp(self) -> None:
        self.tempdir = tempfile.TemporaryDirectory()
        self.report_dir = Path(self.tempdir.name)
        self.write_reports()

    def tearDown(self) -> None:
        self.tempdir.cleanup()

    def write_reports(
        self,
        *,
        omit_ram: str | None = None,
        zero_block_bits: str | None = None,
        forbidden_node: str | None = None,
        lifecycle_source: str | None = None,
    ) -> None:
        rams = dict(EXPECTED_SECURE_RAMS)
        if omit_ram is not None:
            rams.pop(omit_ram)
        if zero_block_bits is not None:
            rams[zero_block_bits] = 0
        reports = {
            f"{PREFIX}.syn.rpt": synthesis_report(rams),
            f"{PREFIX}.fit.rpt": fitter_report(
                rams, forbidden_node=forbidden_node
            ),
            f"{PREFIX}.sta.rpt": timing_report(
                lifecycle_source=lifecycle_source
            ),
        }
        for name, contents in reports.items():
            (self.report_dir / name).write_text(contents, encoding="utf-8")

    def run_checker(self) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            [
                sys.executable,
                str(CHECKER),
                "--report-dir",
                str(self.report_dir),
            ],
            text=True,
            capture_output=True,
            check=False,
        )

    def assert_rejected(self, expected: str) -> None:
        result = self.run_checker()
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn(expected, result.stdout + result.stderr)

    def test_accepts_expected_secure_ram_structure(self) -> None:
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        for hierarchy, block_bits in EXPECTED_SECURE_RAMS.items():
            self.assertIn(
                f"CXLTEE_SECURE_RAM={hierarchy} block_bits={block_bits} PASS",
                result.stdout,
            )

    def test_rejects_each_missing_secure_ram(self) -> None:
        for hierarchy in EXPECTED_SECURE_RAMS:
            with self.subTest(hierarchy=hierarchy):
                self.write_reports(omit_ram=hierarchy)
                self.assert_rejected(f"missing secure RAM {hierarchy}")

    def test_rejects_zero_block_bits(self) -> None:
        hierarchy = "u_hdm0_secure_writer|u_output_line_ram"
        self.write_reports(zero_block_bits=hierarchy)
        self.assert_rejected(
            f"secure RAM {hierarchy} has 0 block bits; "
            f"expected {EXPECTED_SECURE_RAMS[hierarchy]}"
        )

    def test_rejects_old_register_and_decoder_nodes(self) -> None:
        forbidden_nodes = (
            ("u_hdm0_secure_writer|output_words[0]", "output_words[*]"),
            ("u_decrypt|ciphertext_words[0]~RTM", "ciphertext_words[*]~RTM"),
            ("u_decrypt|u_release_gate|record_data[0]", "record_data[*]"),
            ("u_hdm0_secure_writer|Decoder_2~0", "Decoder_2~"),
        )
        for node, pattern in forbidden_nodes:
            with self.subTest(pattern=pattern):
                self.write_reports(forbidden_node=node)
                self.assert_rejected(f"forbidden fitted node {pattern}")

    def test_rejects_raw_lifecycle_setup_paths_to_secure_ram_write(self) -> None:
        for source in ("secure_zeroize_cxl", "session_valid_dst"):
            with self.subTest(source=source):
                self.write_reports(lifecycle_source=source)
                self.assert_rejected(
                    f"raw lifecycle endpoint {source} reaches secure RAM write endpoint"
                )


if __name__ == "__main__":
    unittest.main(verbosity=2)
