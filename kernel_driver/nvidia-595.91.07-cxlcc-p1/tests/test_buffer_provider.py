#!/usr/bin/env python3
"""Hosted execution of the actual P2 provider C; synthetic backends, no GPU."""
import argparse
import pathlib
import subprocess
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parent


class ProviderTests(unittest.TestCase):
    def test_provider_contract(self):
        source = DRIVER / "kernel-open/nvidia-uvm/uvm_cxlcc_buffer_provider.c"
        header = source.with_suffix(".h")
        self.assertTrue(source.is_file() and header.is_file(),
                        "missing actual driver buffer-provider implementation")
        with tempfile.TemporaryDirectory(prefix="cxlcc-provider-test-") as tmp:
            binary = pathlib.Path(tmp) / "provider"
            subprocess.run([
                "cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-g",
                "-fsanitize=address,undefined", "-fno-omit-frame-pointer",
                "-I" + str(DRIVER / "src/common/sdk/nvidia/inc"),
                "-I" + str(source.parent), str(source),
                str(ROOT / "buffer_provider_cases.c"), "-o", str(binary)], check=True)
            subprocess.run([str(binary)], check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("driver", type=pathlib.Path)
    args, remaining = parser.parse_known_args()
    DRIVER = args.driver.resolve()
    unittest.main(argv=[__file__, *remaining])
