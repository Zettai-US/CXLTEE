#!/usr/bin/env python3

import pathlib
import subprocess
import sys
import tempfile
import unittest


SCRIPT = pathlib.Path(__file__).parents[1] / "tools" / "generate_sdm_profile.py"


class GenerateProfileTest(unittest.TestCase):
    def run_tool(self, *extra: str) -> subprocess.CompletedProcess[str]:
        with tempfile.TemporaryDirectory() as directory:
            root = pathlib.Path(directory) / "root.der"
            output = pathlib.Path(directory) / "profile.c"
            root.write_bytes(bytes.fromhex("3003020100"))
            command = [
                sys.executable,
                str(SCRIPT),
                "--root-der",
                str(root),
                "--device-state-expected",
                "0000000200000000",
                "--device-state-mask",
                "ffffffff000000ff",
                "--validation-date",
                "2025-06-01",
                "--output",
                str(output),
                *extra,
            ]
            result = subprocess.run(command, text=True, capture_output=True)
            result.generated = output.read_text() if output.exists() else ""  # type: ignore[attr-defined]
            return result

    def test_emits_strong_profile_with_bearssl_date(self) -> None:
        result = self.run_tool()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("static const uint8_t sdm_root_der[]", result.generated)
        self.assertIn("0x30, 0x03, 0x02, 0x01, 0x00", result.generated)
        self.assertIn("{0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00}", result.generated)
        self.assertIn("{0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0xff}", result.generated)
        self.assertIn("profile->validation_days = UINT32_C(739768);", result.generated)

    def test_rejects_zero_policy_mask(self) -> None:
        result = self.run_tool("--device-state-mask", "0000000000000000")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("mask must select", result.stderr)

    def test_rejects_expected_bits_outside_mask(self) -> None:
        result = self.run_tool(
            "--device-state-expected", "0000000200000001",
            "--device-state-mask", "ffffffff00000000",
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("outside the mask", result.stderr)


if __name__ == "__main__":
    unittest.main()
