#!/usr/bin/env python3
"""Mutation tests for the persistent Ubuntu 7 module artifact checker."""

from __future__ import annotations

import hashlib
import importlib.util
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


sys.dont_write_bytecode = True

BUNDLE = Path(__file__).resolve().parents[1]
CHECKER = BUNDLE / "check-modules.sh"
CHECKER_PY = BUNDLE / "tools" / "check_modules.py"
OUT = BUNDLE / "out"
RELEASE = "7.0.0-30-generic"
MODULE_NAMES = (
    "cxl_core.ko",
    "cxl_port.ko",
    "cxl_acpi.ko",
    "cxl_cache.ko",
    "cxl_type2_accel.ko",
    "dax_cxl.ko",
)

spec = importlib.util.spec_from_file_location("ubuntu7_check_modules", CHECKER_PY)
assert spec is not None and spec.loader is not None
checker_module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(checker_module)
ElfModule = checker_module.ElfModule


def run_checker(root: Path) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [str(CHECKER), "--artifact-root", str(root)],
        cwd=BUNDLE,
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        check=False,
        env={"PATH": "/usr/bin:/bin:/usr/sbin", "LC_ALL": "C"},
    )


def run_preload_checker(root: Path, config: Path) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(CHECKER_PY), "--artifact-root", str(root),
         "--pre-load", "--test-modprobe-config", str(config)],
        cwd=BUNDLE,
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        check=False,
        env={
            "PATH": "/usr/bin:/bin:/usr/sbin",
            "LC_ALL": "C",
            "KERNEL_DRIVER_CHECKER_TEST_MODE": "1",
        },
    )


def rewrite_module_hashes(root: Path) -> None:
    lines = []
    for name in MODULE_NAMES:
        relative = Path("modules") / RELEASE / name
        digest = hashlib.sha256((root / relative).read_bytes()).hexdigest()
        lines.append(f"{digest}  {relative.as_posix()}\n")
    (root / "SHA256SUMS").write_text("".join(lines), encoding="ascii")


def required_artifacts() -> list[Path]:
    required = [OUT / "SHA256SUMS", OUT / "Module.symvers"]
    required.extend(OUT / "modules" / RELEASE / name for name in MODULE_NAMES)
    return required


class ArtifactPrerequisiteTests(unittest.TestCase):
    def test_checker_and_persistent_artifacts_exist(self) -> None:
        self.assertTrue(CHECKER.is_file(), f"required checker is missing: {CHECKER}")
        missing = [str(path) for path in required_artifacts() if not path.is_file()]
        self.assertEqual(missing, [], f"build artifacts are missing: {missing}")


@unittest.skipUnless(
    CHECKER.is_file() and all(path.is_file() for path in required_artifacts()),
    "checker and build artifacts are not implemented yet",
)
class ModuleCheckerMutationTests(unittest.TestCase):

    def setUp(self) -> None:
        self.tempdir = tempfile.TemporaryDirectory(
            prefix=".module-check-fixture.", dir=BUNDLE
        )
        self.fixture = Path(self.tempdir.name) / "out"
        shutil.copytree(OUT, self.fixture)

    def tearDown(self) -> None:
        self.tempdir.cleanup()

    def assert_rejected(self, diagnostic: str) -> None:
        result = run_checker(self.fixture)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn(diagnostic, result.stdout)

    def mutate_symbol(self, module_name: str, symbol: str, size: int,
                      replacement: bytes) -> None:
        self.assertEqual(len(replacement), size)
        module = self.fixture / "modules" / RELEASE / module_name
        elf = ElfModule(module)
        offset = elf.symbol_file_offset(symbol, size)
        data = bytearray(module.read_bytes())
        data[offset:offset + size] = replacement
        module.write_bytes(data)
        rewrite_module_hashes(self.fixture)

    def test_valid_artifact_set_passes(self) -> None:
        result = run_checker(self.fixture)
        self.assertEqual(result.returncode, 0, result.stdout)
        self.assertIn("PASS: module artifact contract", result.stdout)
        self.assertIn("cxl_mem shared imports: 12/12", result.stdout)
        self.assertIn("cxl_pmem shared imports: 14/14", result.stdout)

    def test_published_modules_do_not_embed_random_build_paths(self) -> None:
        module_dir = self.fixture / "modules" / RELEASE
        for name in MODULE_NAMES:
            data = (module_dir / name).read_bytes()
            self.assertFalse(b".build-stage." in data,
                             f"{name} embeds a randomized staging path")

    def test_published_tree_contains_exactly_six_ko_files(self) -> None:
        observed = sorted(path.relative_to(self.fixture).as_posix()
                          for path in self.fixture.rglob("*.ko"))
        expected = sorted(f"modules/{RELEASE}/{name}" for name in MODULE_NAMES)
        self.assertEqual(observed, expected)

    def test_rejects_wrong_vermagic(self) -> None:
        module = self.fixture / "modules" / RELEASE / "cxl_cache.ko"
        data = module.read_bytes()
        old = b"vermagic=7.0.0-30-generic"
        new = b"vermagic=7.0.0-31-generic"
        self.assertIn(old, data)
        module.write_bytes(data.replace(old, new, 1))
        rewrite_module_hashes(self.fixture)
        self.assert_rejected("vermagic mismatch")

    def test_rejects_missing_module(self) -> None:
        (self.fixture / "modules" / RELEASE / "cxl_cache.ko").unlink()
        self.assert_rejected("module set mismatch")

    def test_rejects_extra_module(self) -> None:
        modules = self.fixture / "modules" / RELEASE
        shutil.copy2(modules / "cxl_cache.ko", modules / "unexpected.ko")
        self.assert_rejected("module set mismatch")

    def test_rejects_altered_hash(self) -> None:
        sums = self.fixture / "SHA256SUMS"
        lines = sums.read_text(encoding="ascii").splitlines()
        lines[0] = "0" * 64 + lines[0][64:]
        sums.write_text("\n".join(lines) + "\n", encoding="ascii")
        self.assert_rejected("SHA-256 mismatch")

    def test_rejects_altered_cxl_rwsem_import_crc(self) -> None:
        module = self.fixture / "modules" / RELEASE / "cxl_type2_accel.ko"
        versions = subprocess.check_output(
            ["modprobe", "--dump-modversions", str(module)], text=True
        ).splitlines()
        crc_hex = next(line.split()[0] for line in versions
                       if line.split()[1] == "cxl_rwsem")
        crc = int(crc_hex, 16)
        data = module.read_bytes()
        marker = struct.pack("<Q", crc) + b"cxl_rwsem\0"
        self.assertIn(marker, data)
        replacement = struct.pack("<Q", crc ^ 1) + b"cxl_rwsem\0"
        module.write_bytes(data.replace(marker, replacement, 1))
        rewrite_module_hashes(self.fixture)
        self.assert_rejected("cxl_rwsem import CRC mismatch")

    def test_rejects_altered_provider_export_crc_in_elf(self) -> None:
        module = self.fixture / "modules" / RELEASE / "cxl_core.ko"
        old = ElfModule(module).symbol_bytes("__crc_cxl_rwsem", 4)
        self.mutate_symbol("cxl_core.ko", "__crc_cxl_rwsem", 4,
                           bytes((old[0] ^ 1,)) + old[1:])
        self.assert_rejected("ELF export metadata differs from Module.symvers")

    def test_rejects_altered_provider_export_namespace_in_elf(self) -> None:
        self.mutate_symbol("cxl_core.ko", "__kstrtabns_cxl_rwsem", 4, b"BAD\0")
        self.assert_rejected("ELF export metadata differs from Module.symvers")

    def test_rejects_altered_stock_replacement_export_crc_in_elf(self) -> None:
        module = self.fixture / "modules" / RELEASE / "cxl_core.ko"
        symbol = "__crc___cxl_driver_register"
        old = ElfModule(module).symbol_bytes(symbol, 4)
        self.mutate_symbol("cxl_core.ko", symbol, 4,
                           bytes((old[0] ^ 1,)) + old[1:])
        self.assert_rejected("ELF export metadata differs from Module.symvers")

    def test_rejects_altered_general_import_crc(self) -> None:
        module = self.fixture / "modules" / RELEASE / "cxl_type2_accel.ko"
        versions = subprocess.check_output(
            ["modprobe", "--dump-modversions", str(module)], text=True
        ).splitlines()
        crc_hex = next(line.split()[0] for line in versions
                       if line.split()[1] == "devm_cxl_add_cachedev")
        crc = int(crc_hex, 16)
        data = module.read_bytes()
        marker = struct.pack("<Q", crc) + b"devm_cxl_add_cachedev\0"
        self.assertIn(marker, data)
        replacement = struct.pack("<Q", crc ^ 1) + b"devm_cxl_add_cachedev\0"
        module.write_bytes(data.replace(marker, replacement, 1))
        rewrite_module_hashes(self.fixture)
        self.assert_rejected("import CRC closure mismatch")

    def test_rejects_altered_elf_parameter_default(self) -> None:
        self.mutate_symbol("cxl_type2_accel.ko", "type2_hpa_base", 8,
                           (0x180000001000).to_bytes(8, "little"))
        self.assert_rejected("ELF parameter default mismatch for type2_hpa_base")

    def test_artifact_check_ignores_host_modprobe_options(self) -> None:
        # Artifact dependency resolution must use -C /dev/null. This host has
        # stale options, but they are a pre-load concern, not an ELF build input.
        result = run_checker(self.fixture)
        self.assertEqual(result.returncode, 0, result.stdout)

    def test_preload_rejects_unsupported_effective_modprobe_option(self) -> None:
        config = Path(self.tempdir.name) / "modprobe.conf"
        config.write_text(
            "options cxl_type2_accel enable_memdev=0 unsupported_legacy_option=1\n"
            "options cxl_acpi rch_parent_uid=3 type2_override_enable=1\n",
            encoding="utf-8",
        )
        result = run_preload_checker(self.fixture, config)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn("unsupported live modprobe parameters", result.stdout)
        self.assertIn("cxl_type2_accel.unsupported_legacy_option", result.stdout)
        self.assertIn("cxl_acpi.type2_override_enable", result.stdout)

    def test_preload_accepts_supported_effective_modprobe_options(self) -> None:
        config = Path(self.tempdir.name) / "modprobe.conf"
        config.write_text(
            "options cxl_type2_accel enable_memdev=0 type2_hpa_base=0x180000000000\n"
            "options cxl_acpi rch_parent_uid=3 rch_hpa_size=0\n",
            encoding="utf-8",
        )
        result = run_preload_checker(self.fixture, config)
        self.assertEqual(result.returncode, 0, result.stdout)
        self.assertIn("effective live modprobe options", result.stdout)

    def test_rejects_altered_dependency(self) -> None:
        modules_dep = (
            self.fixture / "dependency" / "modules.dep"
        )
        lines = modules_dep.read_text(encoding="utf-8").splitlines()
        target = next(i for i, line in enumerate(lines)
                      if line.startswith("updates/cxl/cxl_type2_accel.ko:"))
        lines[target] = "updates/cxl/cxl_type2_accel.ko: missing/cxl_core.ko"
        modules_dep.write_text("\n".join(lines) + "\n", encoding="utf-8")
        self.assert_rejected("dependency target is missing")

    def test_rejects_symlinked_module(self) -> None:
        module = self.fixture / "modules" / RELEASE / "cxl_cache.ko"
        backup = module.with_suffix(".real")
        module.rename(backup)
        module.symlink_to(backup.name)
        self.assert_rejected("symlink is forbidden")

    def test_rejects_embedded_random_build_path(self) -> None:
        module = self.fixture / "modules" / RELEASE / "cxl_cache.ko"
        module.write_bytes(module.read_bytes() + b"/.build-stage.injected/source\0")
        rewrite_module_hashes(self.fixture)
        self.assert_rejected("randomized staging path")


if __name__ == "__main__":
    unittest.main(verbosity=2)
