#!/usr/bin/env python3
"""Regression tests for the legacy fitted CXLTEE hierarchy gate."""

from __future__ import annotations

from contextlib import redirect_stderr, redirect_stdout
import io
from pathlib import Path
import tempfile
import unittest

from scripts import check_cxltee_fitted_security_hierarchy as checker


REQUIRED_SECURE_RAMS = (
    "u_decrypt|u_ciphertext_chunk_ram",
    "u_decrypt|u_release_gate|u_record_word_ram",
    "u_encrypt|u_plaintext_chunk_ram",
    "u_encrypt|u_ciphertext_chunk_ram",
    "u_hdm0_secure_writer|u_output_line_ram",
)


def valid_fit_report(extra_line: str) -> str:
    physical_rows = "\n".join(
        f"; top|u_hdm0_secure_writer|u_translator|{ram}|ALTERA_SYNCRAM ; M20K ;"
        for ram in REQUIRED_SECURE_RAMS
    )
    return "\n".join(
        (
            "u_secure_session_cdc",
            "u_iopmp_policy_cdc",
            "u_hdm0_write_iopmp",
            "u_hdm0_read_iopmp",
            "u_hdm0_secure_writer",
            physical_rows,
            "; |u_k1_decrypt| ; 120.0 ;",
            "; |u_k2_encrypt| ; 121.0 ;",
            extra_line,
        )
    )


def valid_syn_report() -> str:
    return "\n".join(
        (
            "state.WR_INPUT_W",
            "state.WR_FEED_LINE",
            "state.WR_WAIT_RESULT",
            "state.WR_EMIT_AW",
            "state.WR_EMIT_W",
        )
    )


class FittedSecurityHierarchyTest(unittest.TestCase):
    def run_checker(self, extra_fit_line: str) -> tuple[int, str]:
        with tempfile.TemporaryDirectory() as tempdir:
            output = Path(tempdir)
            (output / "cxltyp2_ed.fit.rpt").write_text(
                valid_fit_report(extra_fit_line), encoding="utf-8"
            )
            (output / "cxltyp2_ed.syn.rpt").write_text(
                valid_syn_report(), encoding="utf-8"
            )
            original_output = checker.OUTPUT
            checker.OUTPUT = output
            stdout = io.StringIO()
            stderr = io.StringIO()
            try:
                with redirect_stdout(stdout), redirect_stderr(stderr):
                    try:
                        result = checker.main()
                    except SystemExit as error:
                        if isinstance(error.code, int):
                            result = error.code
                        else:
                            result = 1
                            stderr.write(str(error.code) + "\n")
            finally:
                checker.OUTPUT = original_output
            return result, stdout.getvalue() + stderr.getvalue()

    def test_accepts_unrelated_attestation_mailbox_decoder(self) -> None:
        result, output = self.run_checker(
            "; top|u_rocket_tee|u_cxltee_trust_control|"
            "u_attest_mailbox|EnabledDecoder_2~SynDup_29 ;"
        )
        self.assertEqual(result, 0, output)

    def test_rejects_secure_writer_decoder_fallback(self) -> None:
        result, output = self.run_checker(
            "; top|u_hdm0_secure_writer|Decoder_2~0 ;"
        )
        self.assertNotEqual(result, 0, output)
        self.assertIn("Decoder_2~", output)


if __name__ == "__main__":
    unittest.main(verbosity=2)
