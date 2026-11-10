#!/usr/bin/env python3

import pathlib
import re
import shutil
import subprocess
import sys
import tempfile
import unittest


FIRMWARE = pathlib.Path(__file__).parents[1]
CHECKER = FIRMWARE / "tools" / "check_stage1_elf.py"
STAGE1_ELF = FIRMWARE / "stage1.elf"
OBJCOPY = "riscv64-linux-gnu-objcopy"
READELF = "riscv64-linux-gnu-readelf"
STARTUP = FIRMWARE / "stage1" / "start.S"
STAGE1_MAIN = FIRMWARE / "stage1" / "main.c"


class Stage1ElfPolicyTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        subprocess.run(["make", "-C", str(FIRMWARE), "stage1.elf"],
                       check=True, stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE, text=True)

    def run_checker(self, elf: pathlib.Path) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            [sys.executable, str(CHECKER), str(elf),
             "0x80001000", "0x80021000"],
            text=True, capture_output=True,
        )

    def test_split_stage1_image_is_accepted(self) -> None:
        result = self.run_checker(STAGE1_ELF)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("stage1-policy: PASS", result.stdout)

    def test_data_vma_is_in_the_mutable_scrub_range(self) -> None:
        sections = subprocess.run(
            [READELF, "-SW", str(STAGE1_ELF)], check=True, text=True,
            stdout=subprocess.PIPE,
        ).stdout
        data_line = next(line for line in sections.splitlines()
                         if re.search(r"\]\s+\.data\s+", line))
        match = re.search(
            r"\]\s+\.data\s+\S+\s+([0-9a-fA-F]+)", data_line
        )
        self.assertIsNotNone(match)
        address = int(match.group(1), 16)
        self.assertGreaterEqual(address, 0x8000B000)
        self.assertLess(address, 0x80021000)

    def test_startup_data_copy_advances_both_pointers(self) -> None:
        source = STARTUP.read_text()
        copy_loop = re.search(r"(?ms)^1:\s*(.*?)^2:", source)
        self.assertIsNotNone(copy_loop, "missing Stage-1 .data copy loop")
        body = copy_loop.group(1)
        expected_in_order = (
            r"bgeu\s+t1,\s*t2,\s*2f",
            r"lbu\s+t3,\s*0\(t0\)",
            r"sb\s+t3,\s*0\(t1\)",
            r"addi\s+t0,\s*t0,\s*1",
            r"addi\s+t1,\s*t1,\s*1",
            r"j\s+1b",
        )
        position = 0
        for instruction in expected_in_order:
            match = re.search(instruction, body[position:])
            self.assertIsNotNone(
                match,
                f"startup copy loop does not advance correctly: {instruction}",
            )
            position += match.end()

    def test_restart_refreshes_root_only_after_generation_locked_ready(self) -> None:
        source = STAGE1_MAIN.read_text()
        main = source[source.index("stage1_main(void)"):]
        self.assertIn("if (boot_generation == 0u)", main)
        self.assertIn("wait_for_generation_locked_ready(boot_generation)", main)
        self.assertIn("refresh_root_for_generation(boot_generation)", main)
        runtime_verified = main.index("CXLTEE_BOOT_CMD_RUNTIME_VERIFIED")
        policy_locked = main.index("CXLTEE_BOOT_POLICY_LOCKED", runtime_verified)
        wait_locked = main.index(
            "wait_for_generation_locked_ready(boot_generation)", policy_locked
        )
        refresh = main.index(
            "refresh_root_for_generation(boot_generation)", wait_locked
        )
        enter = main.index("enter_runtime_s_mode", refresh)
        self.assertLess(runtime_verified, policy_locked)
        self.assertLess(policy_locked, wait_locked)
        self.assertLess(wait_locked, refresh)
        self.assertLess(refresh, enter)

    def test_heap_section_is_rejected(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            directory_path = pathlib.Path(directory)
            payload = directory_path / "heap.bin"
            payload.write_bytes(b"heap-state")
            bad = directory_path / "heap.elf"
            shutil.copyfile(STAGE1_ELF, bad)
            subprocess.run([
                OBJCOPY, "--add-section", f".heap={payload}",
                "--set-section-flags", ".heap=alloc,load,data",
                "--change-section-address", ".heap=0x80010000", str(bad),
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
            shutil.copyfile(STAGE1_ELF, bad)
            subprocess.run([
                OBJCOPY, "--add-section", f".secret={payload}",
                "--set-section-flags", ".secret=alloc,load,readonly,data",
                "--change-section-address", ".secret=0x8000a000",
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
                shutil.copyfile(STAGE1_ELF, bad)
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
            shutil.copyfile(STAGE1_ELF, candidate)
            subprocess.run([
                OBJCOPY, "--add-symbol",
                "session_nonce_handler=.text:0,global,function", str(candidate),
            ], check=True, stderr=subprocess.PIPE, text=True)
            result = self.run_checker(candidate)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_checker_names_fixed_partition_and_isa_contract(self) -> None:
        source = CHECKER.read_text()
        for required in (
            "0x8000B000", "0x80021000", "__data_load_start",
            "__stack_bottom", ".heap", "secret symbol", "soft-float",
            "vector ISA",
        ):
            self.assertIn(required, source)


if __name__ == "__main__":
    unittest.main()
