"""Check that malformed evidence cannot become a passing authentication test."""
import importlib.util
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]


class AcceptanceToolsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temporary = tempfile.TemporaryDirectory(prefix="native-tools-test-")
        cls.directory = Path(cls.temporary.name)
        cls.consumer = cls.directory / "consumer"
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        str(HERE / "openssl_consumer.c"), "-lcrypto", "-o",
                        str(cls.consumer)], check=True)
        spec = importlib.util.spec_from_file_location("native_vectors", HERE / "generate_vectors.py")
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        cls.fixtures = cls.directory / "fixtures"
        module.generate(cls.fixtures)
        cls.command = [str(cls.consumer), module.K2.hex(),
                       "a0a1a2a3a4a5a6a700000000",
                       str(cls.fixtures / "expected_0.bin"),
                       str(cls.fixtures / "plain_0.bin")]

    @classmethod
    def tearDownClass(cls):
        cls.temporary.cleanup()

    def invoke(self, command, expected):
        result = subprocess.run(command, capture_output=True, text=True, check=False)
        self.assertEqual(result.returncode, expected, result.stdout + result.stderr)
        return result

    def test_valid_reference_authenticates_full_payload(self):
        self.assertIn("4096", self.invoke(self.command, 0).stdout)

    def test_changed_ciphertext_is_authentication_rejection(self):
        self.corrupt_record(0)

    def test_changed_tag_is_authentication_rejection(self):
        self.corrupt_record(4096)

    def corrupt_record(self, offset):
        data = bytearray((self.fixtures / "expected_0.bin").read_bytes())
        data[offset] ^= 1
        path = self.directory / f"corrupt-{offset}.bin"
        path.write_bytes(data)
        command = self.command.copy()
        command[3] = str(path)
        self.assertIn("authentication failed", self.invoke(command, 2).stdout)

    def test_changed_nonce_is_authentication_rejection(self):
        command = self.command.copy()
        command[2] = "b0a1a2a3a4a5a6a700000000"
        self.invoke(command, 2)

    def test_truncated_input_is_not_counted_as_authentication_rejection(self):
        path = self.directory / "short.bin"
        path.write_bytes(b"\x00" * 32)
        command = self.command.copy()
        command[3] = str(path)
        self.invoke(command, 1)

    def test_authenticated_wrong_plaintext_is_a_comparison_failure(self):
        path = self.directory / "wrong-expected.bin"
        path.write_bytes(b"\x00" * 4096)
        command = self.command.copy()
        command[4] = str(path)
        self.invoke(command, 3)

    def test_invalid_key_text_is_not_authentication_rejection(self):
        command = self.command.copy()
        command[1] = "z" * 64
        self.invoke(command, 1)

    def test_existing_evidence_is_never_overwritten(self):
        output = self.directory / "existing-evidence"
        output.mkdir()
        sentinel = output / "sentinel"
        sentinel.write_text("preserve\n")
        result = self.invoke([sys.executable, str(ROOT / "scripts/run_gpu_native_sim.py"),
                              "--output", str(output)], 2)
        self.assertIn("already exists", result.stderr)
        self.assertEqual(sentinel.read_text(), "preserve\n")
        self.assertEqual(list(output.iterdir()), [sentinel])


if __name__ == "__main__":
    unittest.main()
