#!/usr/bin/env python3
"""Tests for the private and integrated secure RAM inference gate."""

from __future__ import annotations

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SCRIPT_DIR = Path(__file__).resolve().parent
CHECKER = SCRIPT_DIR / "check_secure_ram_inference.py"
ALIGNED_V1_RELEASE_RAM_BITS = 512 * 64
SECURE_WRITERS = ("u_hdm0_secure_writer", "u_hdm1_secure_writer")
SECURE_RAM_BITS_PER_WRITER = {
    "u_translator|u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_translator|u_decrypt|u_release_gate|u_record_word_ram": (
        ALIGNED_V1_RELEASE_RAM_BITS
    ),
    "u_translator|u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_translator|u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_output_line_ram": 66 * 512,
}
EXPECTED_SECURE_RAMS = {
    f"{writer}|{hierarchy}": logical_bits
    for writer in SECURE_WRITERS
    for hierarchy, logical_bits in SECURE_RAM_BITS_PER_WRITER.items()
}


def secure_ram_row(
    hierarchy: str, logical_bits: int, ram_type: str = "M20K block"
) -> str:
    return (
        f"; top|{hierarchy}|memory_rtl_0|auto_generated|ALTERA_SYNCRAM ; "
        f"{ram_type} ; Simple Dual Port ; 512 ; "
        f"{logical_bits // 512} ; 512 ; {logical_bits // 512} ; "
        f"{logical_bits} ;"
    )


def synthesis_report(secure_rams: dict[str, int]) -> str:
    private_resource_rows = (
        "; |u_runtime_ram| ; 64 ; 128 ; 2097152 ;\n"
        "; |u_stage1_tcm| ; 64 ; 128 ; 1048576 ;\n"
        "; |u_workspace_ram| ; 64 ; 128 ; 524288 ;\n"
    )
    secure_ram_rows = []
    for hierarchy, logical_bits in secure_rams.items():
        secure_ram_rows.append(secure_ram_row(hierarchy, logical_bits))
    return (
        "; Resource Utilization by Entity ;\n"
        "; Compilation Hierarchy Node ; Combinational ALUTs ; "
        "Dedicated Logic Registers ; Block Memory Bits ;\n"
        + private_resource_rows
        + "; Synthesis RAM Summary for Partition root_partition ;\n"
        "; Name ; Type ; Mode ; Port A Depth ; Port A Width ; Port B Depth ; "
        "Port B Width ; Logical Size ;\n"
        + "\n".join(secure_ram_rows)
        + "\n"
    )


class SecureRamInferenceTest(unittest.TestCase):
    def run_report_checker(self, report_text: str) -> subprocess.CompletedProcess[str]:
        with tempfile.TemporaryDirectory() as tempdir:
            report = Path(tempdir) / "cxltyp2_ed.syn.rpt"
            report.write_text(report_text, encoding="utf-8")
            return subprocess.run(
                [sys.executable, str(CHECKER), str(report)],
                text=True,
                capture_output=True,
                check=False,
            )

    def run_checker(
        self, secure_rams: dict[str, int]
    ) -> subprocess.CompletedProcess[str]:
        return self.run_report_checker(synthesis_report(secure_rams))

    def test_accepts_two_channel_aligned_v1_release_ram_geometry(self) -> None:
        result = self.run_checker(dict(EXPECTED_SECURE_RAMS))
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        for writer in SECURE_WRITERS:
            self.assertIn(
                f"{writer}|u_translator|u_decrypt|u_release_gate|"
                "u_record_word_ram logical_bits=32768",
                result.stdout,
            )

    def test_rejects_missing_hdm1_secure_ram(self) -> None:
        secure_rams = dict(EXPECTED_SECURE_RAMS)
        missing_hierarchy = (
            "u_hdm1_secure_writer|u_translator|u_encrypt|u_plaintext_chunk_ram"
        )
        del secure_rams[missing_hierarchy]
        result = self.run_checker(secure_rams)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn(
            f"missing secure RAM row for {missing_hierarchy}",
            result.stdout + result.stderr,
        )

    def test_rejects_generic_72_bit_release_ram_geometry(self) -> None:
        secure_rams = dict(EXPECTED_SECURE_RAMS)
        hierarchy = (
            "u_hdm1_secure_writer|u_translator|u_decrypt|u_release_gate|"
            "u_record_word_ram"
        )
        secure_rams[hierarchy] = 512 * 72
        result = self.run_checker(secure_rams)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn(
            "logical bits 36864, expected 32768",
            result.stdout + result.stderr,
        )

    def test_rejects_non_m20k_release_ram_row(self) -> None:
        hierarchy = (
            "u_hdm1_secure_writer|u_translator|u_decrypt|u_release_gate|"
            "u_record_word_ram"
        )
        report = synthesis_report(dict(EXPECTED_SECURE_RAMS)).replace(
            secure_ram_row(hierarchy, ALIGNED_V1_RELEASE_RAM_BITS),
            secure_ram_row(
                hierarchy,
                ALIGNED_V1_RELEASE_RAM_BITS,
                ram_type="MLAB/register_bank",
            ),
        )
        result = self.run_report_checker(report)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn(
            f"{hierarchy} is not physical M20K",
            result.stdout + result.stderr,
        )

    def test_rejects_duplicate_release_ram_rows(self) -> None:
        hierarchy = (
            "u_hdm1_secure_writer|u_translator|u_decrypt|u_release_gate|"
            "u_record_word_ram"
        )
        report = synthesis_report(dict(EXPECTED_SECURE_RAMS))
        report += secure_ram_row(hierarchy, ALIGNED_V1_RELEASE_RAM_BITS) + "\n"
        result = self.run_report_checker(report)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn(
            f"{hierarchy} has multiple RAM summary rows",
            result.stdout + result.stderr,
        )


if __name__ == "__main__":
    unittest.main(verbosity=2)
