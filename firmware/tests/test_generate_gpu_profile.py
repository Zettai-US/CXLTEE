#!/usr/bin/env python3

import datetime
import json
import pathlib
import subprocess
import sys
import tempfile
import unittest
import importlib.util

from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.x509.oid import NameOID


SCRIPT = pathlib.Path(__file__).parents[1] / "tools" / "generate_gpu_profile.py"
spec = importlib.util.spec_from_file_location("gpu_profile_generator", SCRIPT)
generator = importlib.util.module_from_spec(spec)
spec.loader.exec_module(generator)


def make_root(path: pathlib.Path, curve: ec.EllipticCurve = ec.SECP384R1(),
              ca: bool = True) -> None:
    key = ec.generate_private_key(curve)
    name = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, "test GPU root")])
    now = datetime.datetime.now(datetime.timezone.utc)
    cert = (x509.CertificateBuilder()
            .subject_name(name).issuer_name(name).public_key(key.public_key())
            .serial_number(1).not_valid_before(now - datetime.timedelta(days=1))
            .not_valid_after(now + datetime.timedelta(days=30))
            .add_extension(x509.BasicConstraints(ca=ca, path_length=None), critical=True)
            .sign(key, hashes.SHA384()))
    path.write_bytes(cert.public_bytes(serialization.Encoding.DER))


def fixture() -> dict:
    return {
        "root_der": "root.der",
        "validation": {"days": 739768, "seconds": 0},
        "goldens": [{
            "index": 0,
            "size": 48,
            "alternatives_hex": ["a5" * 48],
        }, {
            "index": 35,
            "size": 48,
            "alternatives_hex": ["5a" * 48, "3c" * 48],
        }],
    }


class GenerateGpuProfileTest(unittest.TestCase):
    def test_boot_identity_is_an_ordered_root_signed_public_chain(self):
        with tempfile.TemporaryDirectory() as directory:
            path = pathlib.Path(directory)
            keys = [ec.generate_private_key(ec.SECP384R1()) for _ in range(3)]
            names = [x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, n)])
                     for n in ("root", "IK", "AK")]
            now = datetime.datetime.now(datetime.timezone.utc)
            for i in range(3):
                parent = max(i - 1, 0)
                cert = (x509.CertificateBuilder().subject_name(names[i])
                        .issuer_name(names[parent]).public_key(keys[i].public_key())
                        .serial_number(i + 1).not_valid_before(now - datetime.timedelta(days=1))
                        .not_valid_after(now + datetime.timedelta(days=30))
                        .add_extension(x509.BasicConstraints(ca=i != 2, path_length=None), True)
                        .sign(keys[parent], hashes.SHA384()))
                (path / f"{i}.der").write_bytes(cert.public_bytes(serialization.Encoding.DER))
            raw = fixture(); raw["root_der"] = "0.der"
            raw["boot_identity_der"] = ["2.der", "1.der"]
            self.assertEqual(len(generator.normalize(path / "gpu.json", raw)["boot_certs"]), 2)
            for chain in (["2.der"], ["1.der", "2.der"], ["2.der", "2.der"],
                          ["2.der", "0.der"], ["2.der", "1.der", "0.der"]):
                raw["boot_identity_der"] = chain
                with self.subTest(chain=chain), self.assertRaises(ValueError):
                    generator.normalize(path / "gpu.json", raw)
            raw["boot_identity_der"] = ["2.der", "1.der"]
            damaged = bytearray((path / "2.der").read_bytes()); damaged[-1] ^= 1
            (path / "2.der").write_bytes(damaged)
            with self.assertRaisesRegex(ValueError, "invalid signature"):
                generator.normalize(path / "gpu.json", raw)

    def test_missing_issuers_are_verified_to_original_root(self):
        with tempfile.TemporaryDirectory() as directory:
            path = pathlib.Path(directory)
            keys = [ec.generate_private_key(ec.SECP384R1()) for _ in range(3)]
            names = [x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, n)])
                     for n in ("root", "L2", "L3")]
            now = datetime.datetime.now(datetime.timezone.utc)
            for i in range(3):
                parent = max(i-1, 0)
                cert = (x509.CertificateBuilder().subject_name(names[i])
                        .issuer_name(names[parent]).public_key(keys[i].public_key())
                        .serial_number(i+1).not_valid_before(now-datetime.timedelta(days=1))
                        .not_valid_after(now+datetime.timedelta(days=30))
                        .add_extension(x509.BasicConstraints(ca=True, path_length=None), True)
                        .sign(keys[parent], hashes.SHA384()))
                (path/f"{i}.der").write_bytes(cert.public_bytes(serialization.Encoding.DER))
            raw = fixture();raw["root_der"] = "0.der";raw["issuer_der"] = ["2.der", "1.der"]
            self.assertEqual(len(generator.normalize(path/"gpu.json", raw)["issuers"]), 2)
            for issuers in (["1.der", "2.der"], ["2.der"], ["0.der"], ["1.der", "1.der"]):
                raw["issuer_der"] = issuers
                with self.subTest(issuers=issuers), self.assertRaises(ValueError):
                    generator.normalize(path/"gpu.json", raw)
            raw["issuer_der"] = ["2.der", "1.der"]
            damaged = bytearray((path/"1.der").read_bytes());damaged[-1] ^= 1
            (path/"1.der").write_bytes(damaged)
            with self.assertRaisesRegex(ValueError, "invalid CA signature"):
                generator.normalize(path/"gpu.json", raw)

    def run_tool(self, config: dict, *, curve=ec.SECP384R1(), ca=True):
        directory = tempfile.TemporaryDirectory()
        root = pathlib.Path(directory.name)
        make_root(root / "root.der", curve, ca)
        config_path = root / "gpu.json"
        output = root / "profile.c"
        config_path.write_text(json.dumps(config))
        result = subprocess.run([
            sys.executable, str(SCRIPT), "--config", str(config_path),
            "--output", str(output),
        ], text=True, capture_output=True)
        result.generated = output.read_text() if output.exists() else ""  # type: ignore[attr-defined]
        directory.cleanup()
        return result

    def test_emits_root_time_and_independent_goldens(self) -> None:
        result = self.run_tool(fixture())
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn(".validation_days = UINT32_C(739768)", result.generated)
        self.assertIn(".golden_count = 2u", result.generated)
        self.assertIn(".index = 35u", result.generated)
        self.assertIn(".n_alts = 2u", result.generated)
        self.assertIn("return cxltee_gpu_profile_validate(profile);", result.generated)

    def test_rejects_empty_policy(self) -> None:
        config = fixture()
        config["goldens"] = []
        result = self.run_tool(config)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("at least one", result.stderr)

    def test_rejects_duplicate_index(self) -> None:
        config = fixture()
        config["goldens"][1]["index"] = 0
        result = self.run_tool(config)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("unique", result.stderr)

    def test_rejects_digest_length_mismatch(self) -> None:
        config = fixture()
        config["goldens"][0]["alternatives_hex"] = ["aa"]
        result = self.run_tool(config)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("exactly 48 bytes", result.stderr)

    def test_rejects_non_p384_or_non_ca_root(self) -> None:
        result = self.run_tool(fixture(), curve=ec.SECP256R1())
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("P-384", result.stderr)
        result = self.run_tool(fixture(), ca=False)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("CA certificate", result.stderr)


if __name__ == "__main__":
    unittest.main()
