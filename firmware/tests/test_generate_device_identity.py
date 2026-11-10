#!/usr/bin/env python3

import datetime
import json
import pathlib
import struct
import subprocess
import sys
import tempfile
import unittest

from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.x509.oid import NameOID


SCRIPT = pathlib.Path(__file__).parents[1] / "tools" / \
         "generate_device_identity.py"


def make_chain(root: pathlib.Path, *, wrong_leaf_curve=False):
    now = datetime.datetime.now(datetime.timezone.utc)
    root_key = ec.generate_private_key(ec.SECP384R1())
    root_name = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, "root")])
    root_cert = (x509.CertificateBuilder()
                 .subject_name(root_name).issuer_name(root_name)
                 .public_key(root_key.public_key()).serial_number(1)
                 .not_valid_before(now - datetime.timedelta(days=1))
                 .not_valid_after(now + datetime.timedelta(days=30))
                 .add_extension(x509.BasicConstraints(ca=True, path_length=1), True)
                 .sign(root_key, hashes.SHA384()))
    curve = ec.SECP256R1() if wrong_leaf_curve else ec.SECP384R1()
    leaf_key = ec.generate_private_key(curve)
    leaf_name = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, "device")])
    leaf_cert = (x509.CertificateBuilder()
                 .subject_name(leaf_name).issuer_name(root_name)
                 .public_key(leaf_key.public_key()).serial_number(2)
                 .not_valid_before(now - datetime.timedelta(days=1))
                 .not_valid_after(now + datetime.timedelta(days=30))
                 .add_extension(x509.BasicConstraints(ca=False, path_length=None), True)
                 .add_extension(x509.KeyUsage(True, False, False, False, False,
                                              False, False, False, False), True)
                 .sign(root_key, hashes.SHA384()))
    (root / "root.der").write_bytes(
        root_cert.public_bytes(serialization.Encoding.DER))
    (root / "leaf.der").write_bytes(
        leaf_cert.public_bytes(serialization.Encoding.DER))
    return leaf_key


def fixture() -> dict:
    return {
        "format": "altera-fcs-exported-key-object-v1",
        "certificates_der": ["root.der", "leaf.der"],
        "wrapped_key_object": "device.fcskey",
        "key_uid": "0x11223344",
        "first_context_id": 7,
    }


def wrapped_envelope() -> bytearray:
    """Synthetic syntax fixture; its dummy MAC cannot authenticate to SDM."""
    blob = bytearray(160)
    struct.pack_into("<IHHI", blob, 0, 0x43736B4F, 160, 0, 0x11223344)
    blob[20:24] = bytes([1, 0, 3, 3])
    struct.pack_into("<I", blob, 24, 4)
    struct.pack_into("<I", blob, 44, 0x43736B64)
    blob[48:] = b"\xa5" * 112
    return blob


class GenerateDeviceIdentityTest(unittest.TestCase):
    def run_tool(self, config, *, wrong_leaf_curve=False,
                 plaintext_key=False, unaligned=False, object_bytes=None):
        directory = tempfile.TemporaryDirectory()
        root = pathlib.Path(directory.name)
        leaf_key = make_chain(root, wrong_leaf_curve=wrong_leaf_curve)
        if plaintext_key:
            blob = leaf_key.private_bytes(serialization.Encoding.PEM,
                                          serialization.PrivateFormat.PKCS8,
                                          serialization.NoEncryption())
        else:
            blob = b"abc" if unaligned else wrapped_envelope()
        if object_bytes is not None:
            blob = object_bytes
        (root / "device.fcskey").write_bytes(blob)
        config_path = root / "identity.json"
        output = root / "identity.c"
        config_path.write_text(json.dumps(config), encoding="utf-8")
        result = subprocess.run([
            sys.executable, str(SCRIPT), "--config", str(config_path),
            "--output", str(output),
        ], text=True, capture_output=True)
        result.generated = output.read_text() if output.exists() else ""  # type: ignore[attr-defined]
        directory.cleanup()
        return result

    def test_emits_chain_wrapped_object_and_public_binding(self):
        result = self.run_tool(fixture())
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("device_spdm_chain", result.generated)
        self.assertIn("device_wrapped_key", result.generated)
        self.assertIn("device_leaf_public_key", result.generated)
        self.assertIn(".key_uid = UINT32_C(287454020)", result.generated)
        self.assertIn("return cxltee_device_identity_validate(identity);",
                      result.generated)

    def test_rejects_ambiguous_format_and_zero_identifier(self):
        config = fixture()
        config["format"] = "raw-private-key"
        result = self.run_tool(config)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("format must be", result.stderr)
        config = fixture()
        config["key_uid"] = 0
        result = self.run_tool(config)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("nonzero uint32", result.stderr)

    def test_rejects_plaintext_private_key(self):
        result = self.run_tool(fixture(), plaintext_key=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("must not contain a PEM private key", result.stderr)

    def test_rejects_native_plaintext_fcs_object(self):
        blob = wrapped_envelope()
        blob[20] = 0  # FCS unprotected, even though it is neither PEM nor DER.
        result = self.run_tool(fixture(), object_bytes=blob)
        self.assertNotEqual(result.returncode, 0, "native plaintext was embedded")
        self.assertEqual(result.generated, "")

    def test_rejects_malformed_or_wrong_purpose_fcs_objects(self):
        cases = [(0, 0), (4, 112), (6, 1), (7, 1), (8, 0), (12, 1),
                 (16, 1), (20, 3), (21, 1), (22, 2), (23, 1), (24, 0),
                 (24, 0x14), (28, 1), (31, 0xff), (44, 0)]
        for offset, value in cases:
            with self.subTest(offset=offset, value=value):
                blob = wrapped_envelope()
                blob[offset] = value
                result = self.run_tool(fixture(), object_bytes=blob)
                self.assertNotEqual(result.returncode, 0)
                self.assertEqual(result.generated, "")
        for blob in (bytes(range(32)), wrapped_envelope()[:-4],
                     wrapped_envelope() + b"\0" * 4,
                     wrapped_envelope()[:-48] + bytes(48)):
            with self.subTest(length=len(blob)):
                self.assertNotEqual(self.run_tool(fixture(), object_bytes=blob).returncode, 0)

    def test_accepts_wrapped_verification_permission_and_puf_envelope(self):
        blob = wrapped_envelope()
        blob[20] = 2
        blob[24] = 12
        result = self.run_tool(fixture(), object_bytes=blob)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_bounded_condition_lengths(self):
        # Conditions are syntax-only here; SDM validates the actual CBOR policy.
        for length in (8, 200, 208):
            blob = wrapped_envelope()
            blob[32:32] = bytes(length)
            struct.pack_into("<H", blob, 4, len(blob))
            struct.pack_into("<I", blob, 28, length)
            result = self.run_tool(fixture(), object_bytes=blob)
            with self.subTest(condition_bytes=length):
                self.assertEqual(result.returncode == 0, length <= 200, result.stderr)

    def test_rejects_wrong_curve_and_unaligned_object(self):
        result = self.run_tool(fixture(), wrong_leaf_curve=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("P-384", result.stderr)
        result = self.run_tool(fixture(), unaligned=True)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("4-byte aligned", result.stderr)


if __name__ == "__main__":
    unittest.main()
