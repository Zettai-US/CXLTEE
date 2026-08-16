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

ALIGNED_V1_RELEASE_RAM_BITS = 512 * 64
EXPECTED_SECURE_RAMS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": ALIGNED_V1_RELEASE_RAM_BITS,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}
PHYSICAL_RAM_SUFFIX = (
    "memory_rtl_0|auto_generated|altera_syncram_impl1|ALTERA_SYNCRAM"
)
SECURE_RAM_WRITE_ENDPOINT = (
    "top|u_hdm0_secure_writer|u_output_line_ram|memory_rtl_0|"
    "auto_generated|altera_syncram_impl1|ram_block2a30~reg0"
)


def fitted_hierarchy(hierarchy: str) -> str:
    root = "ed_top_wrapper_typ2_inst|u_hdm0_secure_writer"
    if hierarchy.startswith("u_hdm0_secure_writer|"):
        return "ed_top_wrapper_typ2_inst|" + hierarchy
    return f"{root}|u_translator|{hierarchy}"


def ram_geometry(block_bits: int) -> tuple[int, int]:
    depth = 512
    if block_bits % depth:
        raise ValueError(f"synthetic RAM size {block_bits} is not divisible by {depth}")
    return depth, block_bits // depth


def synthesis_report(rams: dict[str, int]) -> str:
    rows = []
    for hierarchy, block_bits in rams.items():
        depth, width = ram_geometry(block_bits)
        rows.append(
            f"; {fitted_hierarchy(hierarchy)}|{PHYSICAL_RAM_SUFFIX} ; "
            "M20K block ; "
            f"Simple Dual Port ; {depth} ; {width} ; {depth} ; {width} ; "
            f"{block_bits} ; {depth} ; {width} ; {depth} ; {width} ; "
            f"{block_bits} ; None ;"
        )
    return (
        '; Synthesis RAM Summary for Partition "root_partition" ;\n'
        "; Name ; Type ; Mode ; Port A Depth ; Port A Width ; Port B Depth ; "
        "Port B Width ; Logical Size ; Implementation Port A Depth ; "
        "Implementation Port A Width ; Implementation Port B Depth ; "
        "Implementation Port B Width ; Implementation Bits ; MIF ;\n"
        + "\n".join(rows)
        + "\n"
    )


def fitter_ram_summary(rams: dict[str, int]) -> str:
    rows = []
    for hierarchy, block_bits in rams.items():
        depth, width = ram_geometry(block_bits)
        rows.append(
            f"; {fitted_hierarchy(hierarchy)}|{PHYSICAL_RAM_SUFFIX} ; M20K ; "
            f"Simple Dual Port ; Single Clock ; {depth} ; {width} ; {depth} ; "
            f"{width} ; yes ; no ; yes ; no ; {block_bits} ; {depth} ; "
            f"{width} ; {depth} ; {width} ; {block_bits} ; 2.000 ; 0.000 ; "
            "None ; M20K_X1_Y1_N0 ;"
        )
    return (
        "; Fitter RAM Summary ;\n"
        "; Name ; Type ; Mode ; Clock Mode ; Port A Depth ; Port A Width ; "
        "Port B Depth ; Port B Width ; Port A Input Registers ; "
        "Port A Output Registers ; Port B Input Registers ; "
        "Port B Output Registers ; Logical Size ; Implementation Port A Depth ; "
        "Implementation Port A Width ; Implementation Port B Depth ; "
        "Implementation Port B Width ; Implementation Bits ; M20K blocks ; "
        "MLABs ; MIF ; Location ;\n"
        + "\n".join(rows)
        + "\n"
    )


def fitter_resource_summary() -> str:
    rows = [
        "; |u_hdm0_secure_writer| ; 120.0 (0.0) ; 128.0 (0.0) ; 8.0 (0.0) ; "
        "0.0 (0.0) ; 0.0 (0.0) ; 64 (0) ; 96 (0) ; 0 (0) ; 33792 ; 2 ; "
        "0 ; 0 ; 0 ; 0 ; 0 ; "
        "ed_top_wrapper_typ2_inst|u_hdm0_secure_writer ; "
        "cxltee_hdm_record_axi_writer ; altera_work ;"
    ]
    return (
        "; Fitter Resource Utilization by Entity ;\n"
        "; Compilation Hierarchy Node ; ALMs needed [=A-B+C] ; "
        "[A] ALMs used in final placement ; "
        "[B] Estimate of ALMs recoverable by dense packing ; "
        "[C] Estimate of ALMs unavailable ; ALMs used for memory ; "
        "Combinational ALUTs ; Dedicated Logic Registers ; I/O Registers ; "
        "Block Memory Bits ; M20Ks ; DSP Blocks needed [=A-B] ; "
        "[A] DSP Blocks used in final placement ; "
        "[B] Estimate of DSPs recoverable by dense merging ; Pins ; IOPLLs ; "
        "Full Hierarchy Name ; Entity Name ; Library Name ;\n"
        + "\n".join(rows)
        + "\n"
    )


def fitted_forbidden_node_tables(forbidden_node: str | None = None) -> str:
    control_rows = [
        "; u_mc_top|u_safe_control|enable_pipe ; Unassigned ; 4 ; "
        "Clock enable ;"
    ]
    critical_rows = [
        "; Long Path ; ALM Register ; #1 ; "
        "u_mc_top|u_safe_control|payload_pipe[0] ;"
    ]

    if forbidden_node is not None:
        full_node = fitted_hierarchy(forbidden_node)
    else:
        full_node = None
    if full_node is not None and (
        "output_words[" in forbidden_node or "Decoder_2~" in forbidden_node
    ):
        fan_out, usage = (
            ("65", "Sync. clear")
            if "Decoder_2~" in forbidden_node
            else ("64", "Clock enable")
        )
        control_rows.append(
            f"; {full_node} ; Unassigned ; {fan_out} ; {usage} ;"
        )
    elif full_node is not None:
        critical_rows.append(
            f"; Retiming Restriction ; ALM Register ; #2 ; {full_node} ;"
        )
    return (
        "; Control Signals ;\n"
        "; Name ; Location ; Fan-Out ; Usage ;\n"
        + "\n".join(control_rows)
        + "\n"
        "; Critical Chain Details ;\n"
        "; Path Info ; Register ; Register ID ; Element ;\n"
        + "\n".join(critical_rows)
        + "\n"
    )


def fitter_report(
    rams: dict[str, int], *, forbidden_node: str | None = None,
    extra_line: str | None = None,
) -> str:
    return (
        "Fitter Status : Successful\n"
        + fitter_ram_summary(rams)
        + fitter_resource_summary()
        + fitted_forbidden_node_tables(forbidden_node)
        + ((extra_line + "\n") if extra_line is not None else "")
    )


def timing_report(*, lifecycle_source: str | None = None) -> str:
    rows = []
    for index in range(10):
        if lifecycle_source is not None and index == 0:
            source = f"top|{lifecycle_source}"
            target = SECURE_RAM_WRITE_ENDPOINT
        else:
            source = f"top|ordinary_source[{index}]"
            target = f"top|ordinary_target[{index}]"
        rows.append(f"; 0.250 ; {source} ; {target} ; coreclk ; coreclk ;")
    return (
        "Report Timing: Found 10 setup paths (0 violated).  "
        "Worst case slack is 0.250\n\n"
        "; Summary of Paths ;\n"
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
        synthesis_rams: dict[str, int] | None = None,
        fitter_rams: dict[str, int] | None = None,
        forbidden_node: str | None = None,
        extra_fit_line: str | None = None,
        lifecycle_source: str | None = None,
    ) -> None:
        syn_rams = (
            dict(EXPECTED_SECURE_RAMS)
            if synthesis_rams is None
            else synthesis_rams
        )
        fit_rams = (
            dict(EXPECTED_SECURE_RAMS) if fitter_rams is None else fitter_rams
        )
        reports = {
            f"{PREFIX}.syn.rpt": synthesis_report(syn_rams),
            f"{PREFIX}.fit.rpt": fitter_report(
                fit_rams,
                forbidden_node=forbidden_node,
                extra_line=extra_fit_line,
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

    def test_rejects_each_ram_missing_from_each_report(self) -> None:
        for report_kind in ("synthesis", "fitter"):
            for hierarchy in EXPECTED_SECURE_RAMS:
                with self.subTest(report=report_kind, hierarchy=hierarchy):
                    rams = dict(EXPECTED_SECURE_RAMS)
                    rams.pop(hierarchy)
                    arguments = {f"{report_kind}_rams": rams}
                    self.write_reports(**arguments)
                    self.assert_rejected(
                        f"{report_kind} report missing secure RAM {hierarchy}"
                    )

    def test_rejects_each_wrong_ram_size_in_each_report(self) -> None:
        for report_kind in ("synthesis", "fitter"):
            for hierarchy, expected_bits in EXPECTED_SECURE_RAMS.items():
                with self.subTest(report=report_kind, hierarchy=hierarchy):
                    wrong_bits = expected_bits - 512
                    rams = dict(EXPECTED_SECURE_RAMS)
                    rams[hierarchy] = wrong_bits
                    arguments = {f"{report_kind}_rams": rams}
                    self.write_reports(**arguments)
                    self.assert_rejected(
                        f"{report_kind} secure RAM {hierarchy} has "
                        f"{wrong_bits} bits; expected {expected_bits}"
                    )

    def test_rejects_generic_72_bit_geometry_for_aligned_v1_release_ram(
        self,
    ) -> None:
        hierarchy = "u_decrypt|u_release_gate|u_record_word_ram"
        generic_72_bit_geometry = 512 * 72
        for report_kind in ("synthesis", "fitter"):
            with self.subTest(report=report_kind):
                rams = dict(EXPECTED_SECURE_RAMS)
                rams[hierarchy] = generic_72_bit_geometry
                arguments = {f"{report_kind}_rams": rams}
                self.write_reports(**arguments)
                self.assert_rejected(
                    f"{report_kind} secure RAM {hierarchy} has 36864 bits; "
                    "expected 32768"
                )

    def test_rejects_fitted_ram_outside_secure_writer_hierarchy(self) -> None:
        fit = self.report_dir / f"{PREFIX}.fit.rpt"
        fit.write_text(
            fit.read_text(encoding="utf-8").replace(
                "ed_top_wrapper_typ2_inst|u_hdm0_secure_writer|u_translator|"
                "u_encrypt|u_plaintext_chunk_ram",
                "ed_top_wrapper_typ2_inst|u_untrusted_path|"
                "u_encrypt|u_plaintext_chunk_ram",
            ),
            encoding="utf-8",
        )
        self.assert_rejected(
            "fitter secure RAM u_encrypt|u_plaintext_chunk_ram is not under "
            "u_hdm0_secure_writer"
        )

    def test_rejects_fitted_ram_without_physical_memory_type(self) -> None:
        fit = self.report_dir / f"{PREFIX}.fit.rpt"
        hierarchy = fitted_hierarchy("u_encrypt|u_plaintext_chunk_ram")
        lines = fit.read_text(encoding="utf-8").splitlines()
        rewritten = []
        for line in lines:
            if hierarchy in line:
                line = line.replace("ALTERA_SYNCRAM", "register_bank")
                line = line.replace("M20K", "ALM registers")
            rewritten.append(line)
        fit.write_text("\n".join(rewritten) + "\n", encoding="utf-8")
        self.assert_rejected(
            "fitter secure RAM u_encrypt|u_plaintext_chunk_ram lacks "
            "physical M20K/ALTERA_SYNCRAM evidence"
        )

    def test_rejects_zero_block_bits_in_each_report(self) -> None:
        for report_kind in ("synthesis", "fitter"):
            for hierarchy, expected_bits in EXPECTED_SECURE_RAMS.items():
                with self.subTest(report=report_kind, hierarchy=hierarchy):
                    rams = dict(EXPECTED_SECURE_RAMS)
                    rams[hierarchy] = 0
                    arguments = {f"{report_kind}_rams": rams}
                    self.write_reports(**arguments)
                    self.assert_rejected(
                        f"{report_kind} secure RAM {hierarchy} has 0 bits; "
                        f"expected {expected_bits}"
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

    def test_accepts_unrelated_attestation_mailbox_decoder(self) -> None:
        self.write_reports(
            extra_fit_line=(
                "; top|u_rocket_tee|u_cxltee_trust_control|"
                "u_attest_mailbox|EnabledDecoder_2~SynDup_29 ;"
            )
        )
        result = self.run_checker()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_rejects_raw_lifecycle_setup_paths_to_secure_ram_write(self) -> None:
        for source in ("secure_zeroize_cxl", "session_valid_dst"):
            with self.subTest(source=source):
                self.write_reports(lifecycle_source=source)
                self.assert_rejected(
                    f"raw lifecycle endpoint {source} reaches secure RAM write endpoint"
                )

    def test_inspects_global_worst_ten_across_multiple_setup_tables(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        first_rows = "\n".join(
            f"; {0.500 + index / 1000:.3f} ; top|first_source[{index}] ; "
            f"top|first_target[{index}] ; coreclk ; coreclk ;"
            for index in range(10)
        )
        second_rows = [
            f"; 0.100 ; top|secure_zeroize_cxl ; {SECURE_RAM_WRITE_ENDPOINT} ; "
            "coreclk ; coreclk ;"
        ]
        second_rows.extend(
            f"; {0.600 + index / 1000:.3f} ; top|second_source[{index}] ; "
            f"top|second_target[{index}] ; coreclk ; coreclk ;"
            for index in range(9)
        )
        report.write_text(
            "Report Timing: Found 10 setup paths (0 violated).  "
            "Worst case slack is 0.500\n"
            "; Slack ; From Node ; To Node ; Launch Clock ; Latch Clock ;\n"
            + first_rows
            + "\nReport Timing: Found 10 setup paths (0 violated).  "
            "Worst case slack is 0.100\n"
            "; Slack ; From Node ; To Node ; Launch Clock ; Latch Clock ;\n"
            + "\n".join(second_rows)
            + "\n",
            encoding="utf-8",
        )
        self.assert_rejected(
            "raw lifecycle endpoint secure_zeroize_cxl reaches secure RAM write endpoint"
        )

    def test_rejects_incomplete_setup_table(self) -> None:
        report = self.report_dir / f"{PREFIX}.sta.rpt"
        report.write_text(
            "Report Timing: Found 10 setup paths (0 violated).  "
            "Worst case slack is 0.250\n"
            "; Slack ; From Node ; To Node ; Launch Clock ; Latch Clock ;\n"
            "; 0.250 ; top|source ; top|target ; coreclk ; coreclk ;\n",
            encoding="utf-8",
        )
        self.assert_rejected(
            "timing report claims 10 setup paths but contains 1 parseable rows"
        )


if __name__ == "__main__":
    unittest.main(verbosity=2)
