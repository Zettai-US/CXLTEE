#!/usr/bin/env python3

import json
import pathlib
import subprocess
import sys
import tempfile
import unittest

from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import ec


SCRIPT = pathlib.Path(__file__).parents[1] / "tools" / "generate_runtime_profile.py"


def fixture() -> dict:
    private = ec.derive_private_key(1, ec.SECP384R1())
    public = private.public_key().public_bytes(
        serialization.Encoding.X962,
        serialization.PublicFormat.UncompressedPoint,
    ).hex()
    return {
        "flash": {"slot_base": "0x100000", "slot_size": "0x80000", "chip_select": 0},
        "manifest": {"min_security_version": 7},
        "signing_keys": [{"key_id": 3, "public_key_hex": public}],
        "pmp": {
            "shared_ciphertext": {"base": "0x100000000", "size": "0x40000000"},
            "safe_mmio": {"base": "0x47ffc0000", "size": "0x40000"},
        },
        "iopmp": [{
            "allow_read": True, "allow_write": True,
            "source_mask": "0x3", "base": "0x100000000",
            "limit": "0x13fffffff",
        }],
    }


class GenerateRuntimeProfileTest(unittest.TestCase):
    def run_tool(self, config: dict) -> subprocess.CompletedProcess[str]:
        with tempfile.TemporaryDirectory() as directory:
            config_path = pathlib.Path(directory) / "runtime.json"
            output = pathlib.Path(directory) / "profile.c"
            config_path.write_text(json.dumps(config))
            result = subprocess.run([
                sys.executable, str(SCRIPT), "--config", str(config_path),
                "--output", str(output),
            ], text=True, capture_output=True)
            result.generated = output.read_text() if output.exists() else ""  # type: ignore[attr-defined]
            return result

    def test_emits_pinned_w_x_profile(self) -> None:
        result = self.run_tool(fixture())
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("UINT64_C(0x80040000), UINT64_C(0x40000), SB_PMP_RX", result.generated)
        self.assertIn("UINT64_C(0x80080000), UINT64_C(0x10000), SB_PMP_RW", result.generated)
        self.assertIn("UINT64_C(0x8)", result.generated)
        self.assertIn("return sb_runtime_profile_validate(profile);", result.generated)

    def test_rejects_off_curve_key(self) -> None:
        config = fixture()
        config["signing_keys"][0]["public_key_hex"] = "04" + "00" * 96
        result = self.run_tool(config)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("not on secp384r1", result.stderr)

    def test_explicitly_disabled_shared_window(self):
        config = fixture()
        config["pmp"]["shared_ciphertext"] = {"disabled": True}
        result = self.run_tool(config)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn(".shared_ciphertext = { UINT64_C(0x0), UINT64_C(0x0), 0u }", result.generated)
        for value in (None, {}, {"disabled": False}, {"disabled": 1},
                      {"disabled": True, "base": 0}, {"base": 0, "size": 0}):
            with self.subTest(value=value):
                config["pmp"]["shared_ciphertext"] = value
                self.assertNotEqual(self.run_tool(config).returncode, 0)

    def test_rejects_mmio_without_fail_stop_path(self) -> None:
        config = fixture()
        config["pmp"]["safe_mmio"] = {"base": "0x400000000", "size": "0x1000"}
        result = self.run_tool(config)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("exactly cover", result.stderr)

    def test_rejects_overbroad_mmio_window(self) -> None:
        config = fixture()
        config["pmp"]["safe_mmio"] = {
            "base": "0x47ff80000", "size": "0x80000"
        }
        result = self.run_tool(config)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("exactly cover", result.stderr)

    def test_embedded_media_and_conflicting_storage(self):
        config = fixture()
        del config["flash"]
        config["media"] = {"kind": "embedded_rom", "slot_base": "0x800a0000", "slot_size": "0x20000"}
        result = self.run_tool(config)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn(".media_kind = 1u", result.generated)
        config["flash"] = fixture()["flash"]
        self.assertNotEqual(self.run_tool(config).returncode, 0)
        del config["flash"]
        config["media"]["slot_base"] = "0x800b0000"
        self.assertNotEqual(self.run_tool(config).returncode, 0)

    def test_rom_cannot_be_granted_as_shared_ciphertext(self):
        config = fixture()
        config["pmp"]["shared_ciphertext"] = {"base": "0x800a0000", "size": "0x20000"}
        self.assertNotEqual(self.run_tool(config).returncode, 0)

    def test_sdm_chip_select_matches_mailbox_abi(self):
        config = fixture()
        config["flash"]["chip_select"] = 4
        self.assertNotEqual(self.run_tool(config).returncode, 0)


if __name__ == "__main__":
    unittest.main()
