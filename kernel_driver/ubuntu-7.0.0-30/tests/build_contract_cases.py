#!/usr/bin/env python3
"""Contract checks for the persistent, atomic Ubuntu 7 module build."""

from __future__ import annotations

import os
import hashlib
import re
import subprocess
import tempfile
import unittest
from pathlib import Path


BUNDLE = Path(__file__).resolve().parents[1]
BUILD = BUNDLE / "build.sh"
OUT = BUNDLE / "out"
ATOMIC_EXCHANGE = BUNDLE / "tools" / "atomic_exchange.py"
KBUILD_SYMVERS = Path("/usr/src/linux-headers-7.0.0-30-generic/Module.symvers")
COMPILER = Path("/usr/bin/x86_64-linux-gnu-gcc")


def build_text() -> str:
    return BUILD.read_text(encoding="utf-8") if BUILD.is_file() else ""


class BuildContractTests(unittest.TestCase):
    def test_build_publishes_six_module_devdax_bundle(self) -> None:
        text = build_text()
        expected = re.search(r"expected_modules=\(([^)]*)\)", text, re.DOTALL)
        self.assertIsNotNone(expected)
        modules = re.findall(r"\b[a-z0-9_]+[.]ko\b", expected.group(1))
        self.assertEqual(
            modules,
            [
                "cxl_core.ko",
                "cxl_port.ko",
                "cxl_acpi.ko",
                "cxl_cache.ko",
                "cxl_type2_accel.ko",
                "dax_cxl.ko",
            ],
        )
        self.assertIn("exactly six requested .ko files", text)

    def test_build_entrypoint_exists_and_is_executable(self) -> None:
        self.assertTrue(BUILD.is_file(), f"missing build entrypoint: {BUILD}")
        self.assertTrue(os.access(BUILD, os.X_OK), f"build entrypoint is not executable: {BUILD}")

    def test_build_orders_live_gate_source_gate_build_and_checker(self) -> None:
        text = build_text()
        needles = (
            '"$verify_kernel"',
            'sha256sum -c source.sha256',
            '      modules\n',
            '"$checker" --artifact-root "$candidate"',
        )
        positions = [text.find(needle) for needle in needles]
        self.assertTrue(all(position >= 0 for position in positions), positions)
        self.assertEqual(positions, sorted(positions), positions)

    def test_build_pins_clean_toolchain_and_reproducible_kbuild_inputs(self) -> None:
        text = build_text()
        for needle in (
            "/usr/src/linux-headers-7.0.0-30-generic",
            "compiler=/usr/bin/x86_64-linux-gnu-gcc",
            "expected_compiler_realpath=/usr/bin/x86_64-linux-gnu-gcc-15",
            "env -i",
            "KBUILD_BUILD_TIMESTAMP=@0",
            "KBUILD_BUILD_USER=cxl-bundle",
            "KBUILD_BUILD_HOST=ubuntu7-builder",
            "SOURCE_DATE_EPOCH=0",
            "-fdebug-prefix-map=",
            "-fmacro-prefix-map=",
        ):
            self.assertIn(needle, text)

    def test_build_uses_bundle_local_staging_and_atomic_publish(self) -> None:
        text = build_text()
        for needle in (
            '/usr/bin/mktemp -d "$bundle_dir/.build-stage.XXXXXX"',
            'work_root=$bundle_dir/.build-work',
            'dependency/modules.dep',
            '/usr/bin/python3 "$atomic_exchange" "$candidate" "$out_dir"',
            '/usr/bin/mv -- "$candidate" "$out_dir"',
            "NOT INSTALLED / NOT LOADED",
        ):
            self.assertIn(needle, text)
        self.assertNotIn('mv -- "$out_dir"', text)
        self.assertNotIn("previous=$bundle_dir/.out.previous", text)

    def test_atomic_exchange_helper_swaps_two_existing_directories(self) -> None:
        self.assertTrue(ATOMIC_EXCHANGE.is_file())
        with tempfile.TemporaryDirectory(prefix="cxl-atomic-test.") as temporary:
            root = Path(temporary)
            left, right = root / "left", root / "right"
            left.mkdir()
            right.mkdir()
            (left / "candidate").write_text("new", encoding="ascii")
            (right / "published").write_text("old", encoding="ascii")
            result = subprocess.run(
                ["/usr/bin/python3", str(ATOMIC_EXCHANGE), str(left), str(right)],
                text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                check=False, env={"PATH": "/nonexistent", "LC_ALL": "C"},
            )
            self.assertEqual(result.returncode, 0, result.stdout)
            self.assertEqual((right / "candidate").read_text(encoding="ascii"), "new")
            self.assertEqual((left / "published").read_text(encoding="ascii"), "old")

    def test_build_does_not_resolve_external_commands_through_inherited_path(self) -> None:
        text = build_text()
        self.assertTrue(text.startswith("#!/bin/bash\n"))
        for forbidden in (
            "$(dirname ", "$(readlink ", "$(env ", "$(mktemp ", "$(uname ",
            "\n  rm ", "\n  cp ", "\n  mv ", "\n  mkdir ", "\n  env ",
            "\nrm ", "\ncp ", "\nmv ", "\nmkdir ", "\nenv ",
        ):
            self.assertNotIn(forbidden, text, forbidden)

    def test_published_build_input_digest_attests_current_tools(self) -> None:
        inputs = (
            BUNDLE / "source.sha256",
            BUNDLE / "build.sh",
            BUNDLE / "check-modules.sh",
            BUNDLE / "tools" / "check_modules.py",
            ATOMIC_EXCHANGE,
            BUNDLE / "verify-kernel.sh",
            KBUILD_SYMVERS,
            COMPILER,
        )
        ordered_digests = b"".join(
            hashlib.sha256(path.read_bytes()).hexdigest().encode("ascii") + b"\n"
            for path in inputs
        )
        expected = hashlib.sha256(ordered_digests).hexdigest()
        observed = (OUT / "build-input.sha256.digest").read_text(
            encoding="ascii"
        ).strip()
        self.assertEqual(observed, expected)

    def test_build_input_digest_hashes_only_ordered_content_digests(self) -> None:
        text = build_text()
        self.assertRegex(
            text,
            re.compile(
                r"build_input_digest=\$\(\s*"
                r"/usr/bin/sha256sum --.*?"
                r"\| /usr/bin/cut -d ' ' -f 1\s*"
                r"\| /usr/bin/sha256sum\s*"
                r"\|\s*(?:\\\s*)?/usr/bin/cut -d ' ' -f 1",
                re.DOTALL,
            ),
        )

    def test_published_verification_has_required_boundary(self) -> None:
        verification = OUT / "verification.txt"
        self.assertTrue(verification.is_file(), f"missing verification record: {verification}")
        text = verification.read_text(encoding="utf-8") if verification.is_file() else ""
        for needle in (
            "PASS: exact Ubuntu 7.0.0-30.30-generic ABI input",
            "Module.symvers sha256:",
            "PASS: module artifact contract",
            "REPRODUCIBILITY: PASS",
            "NOT INSTALLED / NOT LOADED",
        ):
            self.assertIn(needle, text)

    def test_build_and_depmod_logs_have_no_warnings(self) -> None:
        for name in ("build.log", "depmod.log"):
            path = OUT / name
            self.assertTrue(path.is_file(), f"missing log: {path}")
            text = path.read_text(encoding="utf-8")
            self.assertNotIn("WARNING", text, name)
            self.assertNotIn("warning:", text.lower(), name)


if __name__ == "__main__":
    unittest.main(verbosity=2)
