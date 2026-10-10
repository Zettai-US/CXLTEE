#!/usr/bin/env python3
"""Hosted execution of the actual P2 provider C; synthetic backends, no GPU."""
import argparse
import pathlib
import subprocess
import tempfile
import unittest
from test_native_snapshot import function

ROOT = pathlib.Path(__file__).resolve().parent


class ProviderTests(unittest.TestCase):
    def run_native(self, code):
        with tempfile.TemporaryDirectory(prefix="cxlcc-provider-native-") as tmp:
            source = pathlib.Path(tmp) / "test.c"
            binary = pathlib.Path(tmp) / "test"
            source.write_text(code)
            subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-g",
                            "-fsanitize=address,undefined", "-fno-omit-frame-pointer",
                            "-I" + str(DRIVER / "src/common/sdk/nvidia/inc"),
                            "-I" + str(DRIVER / "kernel-open/nvidia-uvm"),
                            str(DRIVER / "kernel-open/nvidia-uvm/uvm_cxlcc_buffer_provider.c"),
                            str(source), "-o", str(binary)], check=True)
            subprocess.run([str(binary)], check=True)

    def backend_source(self):
        native = DRIVER / "kernel-open/nvidia-uvm"
        self.assertTrue((native / "uvm_cxlcc_buffer_sysmem.c").is_file(),
                        "missing actual UVM buffer backend")
        # Only native includes are replaced by the boundary shim. All backend
        # definitions and function bodies are compiled exactly as distributed.
        code = (ROOT / "buffer_native_prefix.h").read_text()
        for name in ("uvm_cxlcc_buffer_sysmem.h", "uvm_cxlcc_buffer_sysmem.c"):
            code += "\n" + "\n".join(line for line in (native / name).read_text().splitlines()
                                       if not line.startswith("#include"))
        return code

    def test_sysmem_backend(self):
        self.run_native(self.backend_source() + "\n" + (ROOT / "buffer_native_cases.c").read_text())

    def test_worker_integration(self):
        code = self.backend_source()
        source = (DRIVER / "kernel-open/nvidia-uvm/uvm_cxlcc_p1.c").read_text()
        self.assertTrue("static cxlcc_buffer_scope_t p1_source_scope" in source,
                        "P1 worker has not adopted the provider")
        code += "\nstatic cxlcc_buffer_scope_t p1_source_scope = {1, 0, NULL};\n"
        code += "\n" + (ROOT / "buffer_worker_prefix.h").read_text()
        code += source[source.index("typedef struct {"):source.index("static NV_STATUS p1_wait")]
        code += "\n" + function(source, "p1_transfer")
        code += "\n" + (ROOT / "buffer_worker_cases.c").read_text()
        self.run_native(code)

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
