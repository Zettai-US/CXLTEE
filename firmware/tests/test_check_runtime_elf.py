#!/usr/bin/env python3

import pathlib
import shutil
import subprocess
import sys
import tempfile
import unittest


FIRMWARE = pathlib.Path(__file__).parents[1]
CHECKER = FIRMWARE / "tools" / "check_runtime_elf.py"
RUNTIME_ELF = FIRMWARE / "runtime.elf"
OBJCOPY = "riscv64-linux-gnu-objcopy"


class RuntimeElfPolicyTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        subprocess.run(["make", "-C", str(FIRMWARE), "runtime.elf"],
                       check=True, stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE, text=True)

    def run_checker(self, elf: pathlib.Path) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            [sys.executable, str(CHECKER), str(elf)],
            text=True, capture_output=True,
        )

    def test_split_runtime_image_is_accepted(self) -> None:
        result = self.run_checker(RUNTIME_ELF)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("runtime-elf-policy: PASS", result.stdout)

    def test_entry_in_workspace_is_rejected(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            bad = pathlib.Path(directory) / "bad-entry.elf"
            shutil.copyfile(RUNTIME_ELF, bad)
            subprocess.run([OBJCOPY, "--set-start", "0x80080000",
                            str(bad)], check=True)
            result = self.run_checker(bad)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("entry point", result.stderr)

    def test_runtime_image_contract_is_not_optional(self) -> None:
        source = CHECKER.read_text()
        for required in ("0x80040000", "0x80080000", "0x80090000",
                         "writable Runtime", "executable workspace",
                         "ELF contains relocations", ".heap",
                         "secret symbol", "soft-float", "vector ISA",
                         "cxltee_teardown_ack_and_park"):
            self.assertIn(required, source)

    def test_heap_section_is_rejected(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            directory_path = pathlib.Path(directory)
            payload = directory_path / "heap.bin"
            payload.write_bytes(b"heap-state")
            bad = directory_path / "heap.elf"
            shutil.copyfile(RUNTIME_ELF, bad)
            subprocess.run([
                OBJCOPY, "--add-section", f".heap={payload}",
                "--set-section-flags", ".heap=alloc,load,data",
                "--change-section-address", ".heap=0x80081000", str(bad),
            ], check=True, stderr=subprocess.PIPE, text=True)
            result = self.run_checker(bad)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("heap", result.stderr)

    def test_secret_symbol_in_retained_image_is_rejected(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            directory_path = pathlib.Path(directory)
            payload = directory_path / "secret.bin"
            payload.write_bytes(b"retained-secret")
            bad = directory_path / "secret.elf"
            shutil.copyfile(RUNTIME_ELF, bad)
            subprocess.run([
                OBJCOPY, "--add-section", f".secret={payload}",
                "--set-section-flags", ".secret=alloc,load,readonly,data",
                "--change-section-address", ".secret=0x8007f000",
                "--add-symbol",
                "cxltee_session_secret=.secret:0,global,object", str(bad),
            ], check=True, stderr=subprocess.PIPE, text=True)
            result = self.run_checker(bad)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("secret symbol", result.stderr)

    def test_retained_secret_object_vocabulary_is_rejected(self) -> None:
        secret_objects = (
            "export_master_key", "gpu_traffic_key", "session_key_material",
            "request_nonce", "cc_emk",
        )
        for symbol in secret_objects:
            with self.subTest(symbol=symbol), tempfile.TemporaryDirectory() as directory:
                bad = pathlib.Path(directory) / f"{symbol}.elf"
                shutil.copyfile(RUNTIME_ELF, bad)
                subprocess.run([
                    OBJCOPY, "--add-symbol",
                    f"{symbol}=.text:0,global,object", str(bad),
                ], check=True, stderr=subprocess.PIPE, text=True)
                result = self.run_checker(bad)
                self.assertNotEqual(result.returncode, 0)
                self.assertIn(f"secret symbol {symbol}", result.stderr)

    def test_secret_named_function_is_not_an_object_false_positive(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            candidate = pathlib.Path(directory) / "function.elf"
            shutil.copyfile(RUNTIME_ELF, candidate)
            subprocess.run([
                OBJCOPY, "--add-symbol",
                "session_nonce_handler=.text:0,global,function", str(candidate),
            ], check=True, stderr=subprocess.PIPE, text=True)
            result = self.run_checker(candidate)
        self.assertEqual(result.returncode, 0, result.stderr)


if __name__ == "__main__":
    unittest.main()
