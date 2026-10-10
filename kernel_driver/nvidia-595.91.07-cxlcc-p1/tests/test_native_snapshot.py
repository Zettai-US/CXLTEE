#!/usr/bin/env python3
"""Execute the patched RM primitive with the pinned release's real CSL functions.

Synthetic contexts only. The OpenSSL shim substitutes for libspdm's AEAD call;
this tests native IV/freshness/accounting semantics, not a GPU or TD.
"""
import argparse
import pathlib
import re
import subprocess
import tempfile
import unittest

PIN = "9f087a6d4e86d85acc0ce1d354d6276fe5047b29"
ROOT = pathlib.Path(__file__).resolve().parent


def function(source, name):
    match = re.search(r"(?m)^(?:static )?(?:NV_STATUS|void|NvU64|NvBool|long)\s+(?:NV_API_CALL\s+)?"
                      + re.escape(name) + r"\s*\(", source)
    if not match:
        raise AssertionError(f"missing required implementation: {name}")
    start = source.index("{", match.end())
    depth = 1
    pos = start + 1
    while depth:
        depth += (source[pos] == "{") - (source[pos] == "}")
        pos += 1
    return source[match.start():pos]


class NativeSnapshotTests(unittest.TestCase):
    def test_ioctl_replay_contract(self):
        source = (DRIVER / "kernel-open/nvidia-uvm/uvm_cxlcc_p1.c").read_text()
        route = function(source, "uvm_cxlcc_p1_ioctl")
        code = (ROOT / "ioctl_replay_prefix.h").read_text() + route
        code += "\n" + (ROOT / "ioctl_replay_cases.c").read_text()
        with tempfile.TemporaryDirectory(prefix="cxlcc-ioctl-tests-") as tmp:
            path = pathlib.Path(tmp) / "test.c"
            binary = pathlib.Path(tmp) / "test"
            path.write_text(code)
            subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-g",
                            "-fsanitize=address,undefined", "-I" + str(DRIVER / "src/common/sdk/nvidia/inc"),
                            str(path), "-o", str(binary)], check=True)
            subprocess.run([str(binary)], check=True)

    def test_lease_contract(self):
        header = DRIVER / "kernel-open/nvidia-uvm/uvm_cxlcc_p1_lease.h"
        self.assertTrue(header.is_file(), "missing native single-lease implementation")
        with tempfile.TemporaryDirectory(prefix="cxlcc-lease-tests-") as tmp:
            binary = pathlib.Path(tmp) / "lease-test"
            subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-g",
                            "-fsanitize=address,undefined", "-fno-omit-frame-pointer",
                            "-I" + str(DRIVER / "src/common/sdk/nvidia/inc"),
                            "-I" + str(header.parent), str(ROOT / "lease_cases.c"),
                            "-o", str(binary)], check=True)
            subprocess.run([str(binary)], check=True)

    def native_source(self):
        self.assertEqual(subprocess.check_output(
            ["git", "-C", str(DRIVER), "rev-parse", "HEAD"], text=True).strip(), PIN)
        csl = (DRIVER / "src/nvidia/src/kernel/gpu/conf_compute/ccsl.c").read_text()
        rm = (DRIVER / "src/nvidia/src/kernel/rmapi/nv_gpu_ops.c").read_text()
        names = ["ccslSplit32", "ccslSplit64", "isChannel", "ccslIncrementCounter_IMPL",
                 "getMessageCounterAndLimit", "ccslQueryMessagePool_IMPL",
                 "ccslIncrementIv_IMPL", "ccslLogEncryption_IMPL", "ccslEncryptWithIv_IMPL"]
        code = (ROOT / "native_snapshot_prefix.h").read_text()
        manager = (DRIVER / "src/nvidia/generated/g_gpu_mgr_nvoc.h").read_text()
        caps = re.search(r"typedef struct CONF_COMPUTE_CAPS\s*\{[^}]+\}\s*CONF_COMPUTE_CAPS;", manager)
        self.assertIsNotNone(caps, "missing pinned native capability structure")
        code += "\n" + caps.group(0)
        code += "\n" + (ROOT / "platform_prefix.h").read_text()
        code += "\n" + function(rm, "cxlccPlatformAllowsH2d") + "\n"
        code += "\n\n".join(function(csl, name) for name in names)
        code += "\n" + function(rm, "nvGpuOpsCxlccPrepareH2d")
        return code

    def run_native_case(self, code):
        with tempfile.TemporaryDirectory(prefix="cxlcc-native-tests-") as tmp:
            source = pathlib.Path(tmp) / "test.c"
            binary = pathlib.Path(tmp) / "test"
            source.write_text(code)
            subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-g",
                            "-fsanitize=address,undefined", "-fno-omit-frame-pointer",
                            "-I" + str(DRIVER / "src/common/sdk/nvidia/inc"),
                            "-I" + str(DRIVER / "src/nvidia/inc/kernel"),
                            "-I" + str(DRIVER / "src/nvidia/arch/nvalloc/common/inc"),
                            str(source), "-lcrypto", "-o", str(binary)], check=True)
            subprocess.run([str(binary)], check=True)

    def test_native_snapshot_contract(self):
        self.run_native_case(self.native_source() + "\n" +
                             (ROOT / "native_snapshot_cases.c").read_text())

    def test_uvm_reservation_contract(self):
        source = (DRIVER / "kernel-open/nvidia-uvm/uvm_conf_computing.c").read_text()
        code = self.native_source()
        code += "\n" + (ROOT / "uvm_reserve_prefix.h").read_text()
        code += "\n" + function(source, "uvm_conf_computing_cxlcc_reserve")
        code += "\n" + (ROOT / "uvm_reserve_cases.c").read_text()
        self.run_native_case(code)

    def test_single_gpu_platform_contract(self):
        source = (DRIVER / "kernel-open/nvidia-uvm/uvm_conf_computing.c").read_text()
        code = self.native_source()
        code += "\n" + (ROOT / "uvm_reserve_prefix.h").read_text()
        code += "\n" + function(source, "uvm_conf_computing_cxlcc_reserve")
        code += "\n" + (ROOT / "platform_cases.c").read_text()
        self.run_native_case(code)

    def test_snapshot_diagnostics(self):
        source = (DRIVER / "kernel-open/nvidia/nv_uvm_interface.c").read_text()
        wrapper = function(source, "nvUvmInterfaceCxlccPrepareH2d")
        rm = (DRIVER / "src/nvidia/src/kernel/rmapi/nv_gpu_ops.c").read_text()
        snapshot = function(rm, "nvGpuOpsCxlccPrepareH2d")
        # Diagnostic calls must contain only a fixed string, never secret values
        # or addresses supplied as format arguments.
        for implementation in (wrapper, snapshot):
            for call in re.findall(r'(?:NV_PRINTF|nv_printf)\([^;]+;', implementation):
                if "CXLCC_P1_REJECT " in call:
                    self.assertRegex(call, r'^\w+\(\w+, "CXLCC_P1_REJECT [a-z_:]+\\n"\);$')
        code = self.native_source()
        # Use NVIDIA's actual build capability, not a synthetic assumption that
        # every CSL context owns an alternate stack.
        osapi = (DRIVER / "src/nvidia/arch/nvalloc/unix/src/osapi.c").read_text()
        code += "\n#define NV_API_CALL\n" + function(osapi, "rm_is_altstack_in_use")
        code += "\n" + (ROOT / "diagnostic_prefix.h").read_text()
        code += "\n" + wrapper
        code += "\n" + (ROOT / "diagnostic_cases.c").read_text()
        for no_tdx in (False, True):
            for altstack in (False, True):
                with self.subTest(tdx_compiled=not no_tdx, altstack=altstack):
                    defines = "#define DIAGNOSTIC_NO_TDX_BUILD\n" if no_tdx else ""
                    if altstack:
                        defines += "#define __use_altstack__\n"
                    self.run_native_case(defines + code)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("driver", type=pathlib.Path)
    args = parser.parse_args()
    DRIVER = args.driver.resolve()
    unittest.main(argv=[__file__])
