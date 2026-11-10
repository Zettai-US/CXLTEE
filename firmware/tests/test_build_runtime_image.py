#!/usr/bin/env python3

import pathlib
import shutil
import subprocess
import sys
import tempfile
import unittest

from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec, utils


SCRIPT = pathlib.Path(__file__).parents[1] / "tools" / "build_runtime_image.py"
FIRMWARE = pathlib.Path(__file__).parents[1]


class BuildRuntimeImageTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        subprocess.run(["make", "-C", str(FIRMWARE), "runtime-image"],
                       check=True, stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE, text=True)

    def setUp(self) -> None:
        self.temp = tempfile.TemporaryDirectory()
        self.root = pathlib.Path(self.temp.name)
        self.image = self.root / "runtime.bin"
        self.elf = self.root / "runtime.elf"
        self.manifest = self.root / "manifest.bin"
        self.digest = self.root / "digest.bin"
        self.signature = self.root / "signature.bin"
        self.public = self.root / "public.bin"
        self.output = self.root / "slot.bin"
        shutil.copyfile(FIRMWARE / "runtime.bin", self.image)
        shutil.copyfile(FIRMWARE / "runtime.elf", self.elf)
        self.private = ec.derive_private_key(9, ec.SECP384R1())
        self.public.write_bytes(self.private.public_key().public_bytes(
            serialization.Encoding.X962,
            serialization.PublicFormat.UncompressedPoint,
        ))

    def tearDown(self) -> None:
        self.temp.cleanup()

    def run_tool(self, *args: str) -> subprocess.CompletedProcess[str]:
        return subprocess.run([sys.executable, str(SCRIPT), *args],
                              text=True, capture_output=True)

    def prepare(self) -> subprocess.CompletedProcess[str]:
        return self.run_tool(
            "prepare", "--elf", str(self.elf), "--image", str(self.image),
            "--image-version", "5", "--security-version", "7",
            "--entry-point", "0x80040000",
            "--key-id", "3", "--manifest", str(self.manifest),
            "--digest", str(self.digest),
        )

    def sign(self) -> None:
        der = self.private.sign(
            self.digest.read_bytes(),
            ec.ECDSA(utils.Prehashed(hashes.SHA384())),
        )
        r, s = utils.decode_dss_signature(der)
        self.signature.write_bytes(r.to_bytes(48, "big") + s.to_bytes(48, "big"))

    def test_external_signature_builds_exact_slot(self) -> None:
        # Match the Stage-1 runtime-profile fixture. The signed Runtime and
        # 256-byte manifest must fit; the undersized-slot case is tested below.
        slot_size = 0x80000
        result = self.prepare()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(len(self.manifest.read_bytes()), 256)
        self.assertEqual(len(self.digest.read_bytes()), 48)
        self.assertEqual(self.manifest.read_bytes()[0:4], b"CXLT")
        self.assertEqual(self.manifest.read_bytes()[0x60:0xC0], bytes(96))
        self.sign()
        result = self.run_tool(
            "finalize", "--elf", str(self.elf), "--image", str(self.image),
            "--manifest", str(self.manifest),
            "--signature", str(self.signature),
            "--public-key", str(self.public), "--slot-size", hex(slot_size),
            "--output", str(self.output),
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        slot = self.output.read_bytes()
        image_size = len(self.image.read_bytes())
        self.assertEqual(len(slot), slot_size)
        self.assertEqual(slot[0x60:0xC0], self.signature.read_bytes())
        self.assertEqual(slot[0x100:0x100 + image_size],
                         self.image.read_bytes())
        self.assertEqual(slot[0x100 + image_size:],
                         b"\xff" * (slot_size - 0x100 - image_size))

    def test_undersized_slot_is_rejected(self) -> None:
        self.assertEqual(self.prepare().returncode, 0)
        self.sign()
        result = self.run_tool(
            "finalize", "--elf", str(self.elf), "--image", str(self.image),
            "--manifest", str(self.manifest),
            "--signature", str(self.signature),
            "--public-key", str(self.public), "--slot-size", "0x1000",
            "--output", str(self.output),
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("exceeds the requested flash slot size", result.stderr)
        self.assertFalse(self.output.exists())

    def test_tampered_image_is_rejected(self) -> None:
        self.assertEqual(self.prepare().returncode, 0)
        self.sign()
        data = bytearray(self.image.read_bytes()); data[0] ^= 1
        self.image.write_bytes(data)
        result = self.run_tool(
            "finalize", "--elf", str(self.elf), "--image", str(self.image),
            "--manifest", str(self.manifest),
            "--signature", str(self.signature),
            "--public-key", str(self.public), "--output", str(self.output),
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertFalse(self.output.exists())

    def test_bad_signature_is_rejected(self) -> None:
        self.assertEqual(self.prepare().returncode, 0)
        self.sign()
        data = bytearray(self.signature.read_bytes()); data[-1] ^= 1
        self.signature.write_bytes(data)
        result = self.run_tool(
            "finalize", "--elf", str(self.elf), "--image", str(self.image),
            "--manifest", str(self.manifest),
            "--signature", str(self.signature),
            "--public-key", str(self.public), "--output", str(self.output),
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("does not verify", result.stderr)

    def test_elf_entry_policy_cannot_be_bypassed(self) -> None:
        subprocess.run([
            "riscv64-linux-gnu-objcopy", "--set-start", "0x80080000",
            str(self.elf),
        ], check=True)
        result = self.prepare()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("violates the RX/RW/NX policy", result.stderr)

    def test_image_must_be_byte_exact_with_elf(self) -> None:
        data = bytearray(self.image.read_bytes())
        data[-1] ^= 1
        self.image.write_bytes(data)
        result = self.prepare()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("not byte-exact", result.stderr)


if __name__ == "__main__":
    unittest.main()
