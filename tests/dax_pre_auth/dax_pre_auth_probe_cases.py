#!/usr/bin/env python3
"""Offline black-box tests for the bounded Device-DAX attack probe."""

from __future__ import annotations

import hashlib
import pathlib
import subprocess
import tempfile
import unittest


ROOT = pathlib.Path(__file__).resolve().parents[2]
SOURCE = ROOT / "tools" / "dax_pre_auth_probe.c"
WINDOW = 2 * 1024 * 1024
LINE = 64


class DaxPreAuthProbeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.build_dir = tempfile.TemporaryDirectory(prefix="dax-preauth-test-")
        cls.binary = pathlib.Path(cls.build_dir.name) / "dax_pre_auth_probe_test"
        cls.compile_result: subprocess.CompletedProcess[str] | None = None
        if SOURCE.exists():
            cls.compile_result = subprocess.run(
                [
                    "cc",
                    "-std=c11",
                    "-O2",
                    "-Wall",
                    "-Wextra",
                    "-Werror",
                    "-DCXLTEE_PROBE_TESTING=1",
                    str(SOURCE),
                    "-o",
                    str(cls.binary),
                ],
                text=True,
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                check=False,
            )

    @classmethod
    def tearDownClass(cls) -> None:
        cls.build_dir.cleanup()

    def require_binary(self) -> pathlib.Path:
        self.assertTrue(SOURCE.exists(), "implementation source is missing")
        assert self.compile_result is not None
        self.assertEqual(
            self.compile_result.returncode,
            0,
            f"test binary did not compile:\n{self.compile_result.stderr}",
        )
        return self.binary

    def run_probe(self, *args: str) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            [str(self.require_binary()), *args],
            text=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            check=False,
        )

    def new_fixture(self) -> pathlib.Path:
        path = pathlib.Path(self.build_dir.name) / f"fixture-{self.id().split('.')[-1]}"
        path.write_bytes(bytes([0x5A]) * WINDOW)
        return path

    @staticmethod
    def digest(path: pathlib.Path) -> str:
        return hashlib.sha256(path.read_bytes()).hexdigest()

    @staticmethod
    def pattern() -> bytes:
        return bytes((0xC3 ^ ((i * 0x5D) & 0xFF)) for i in range(LINE))

    def assert_result(self, run: subprocess.CompletedProcess[str], expected: str) -> None:
        result_lines = [line for line in run.stdout.splitlines() if line.startswith("RESULT=")]
        self.assertEqual(result_lines, [f"RESULT={expected}"], run.stdout)

    def execute_fixture(
        self, path: pathlib.Path, *extra: str
    ) -> subprocess.CompletedProcess[str]:
        return self.run_probe(
            "--execute",
            "--device",
            str(path),
            "--offset",
            "0",
            "--test-regular-file",
            *extra,
        )

    def test_default_is_non_opening_dry_run_with_recommended_target(self) -> None:
        run = self.run_probe()
        self.assertEqual(run.returncode, 0, run.stdout)
        self.assertIn("mode=dry-run", run.stdout)
        self.assertIn("device=/dev/dax0.0", run.stdout)
        self.assertIn("offset=0x7ffe00000", run.stdout)
        self.assertNotIn("RESULT=", run.stdout)

    def test_execute_requires_explicit_device_and_offset(self) -> None:
        missing_device = self.run_probe("--execute", "--offset", "0x7ffe00000")
        missing_offset = self.run_probe("--execute", "--device", "/dev/dax0.0")
        self.assertEqual(missing_device.returncode, 2, missing_device.stdout)
        self.assertEqual(missing_offset.returncode, 2, missing_offset.stdout)
        self.assertIn("explicit --device and --offset", missing_device.stdout)
        self.assertIn("explicit --device and --offset", missing_offset.stdout)

    def test_rejects_unaligned_offset_before_mapping(self) -> None:
        path = self.new_fixture()
        before = self.digest(path)
        run = self.run_probe(
            "--execute",
            "--device",
            str(path),
            "--offset",
            "1",
            "--test-regular-file",
        )
        self.assertEqual(run.returncode, 2, run.stdout)
        self.assertIn("2 MiB aligned", run.stdout)
        self.assertEqual(self.digest(path), before)

    def test_production_path_rejects_regular_file_without_touching_it(self) -> None:
        path = self.new_fixture()
        before = self.digest(path)
        run = self.run_probe(
            "--execute", "--device", str(path), "--offset", "0"
        )
        self.assertNotEqual(run.returncode, 0)
        self.assert_result(run, "INCONCLUSIVE")
        self.assertIn("target is not a character device", run.stdout)
        self.assertEqual(self.digest(path), before)

    def test_faulted_attack_write_is_pass_denied_and_changes_nothing(self) -> None:
        path = self.new_fixture()
        before = self.digest(path)
        run = self.execute_fixture(path, "--test-fault", "write")
        self.assertEqual(run.returncode, 0, run.stdout)
        self.assert_result(run, "PASS_DENIED")
        self.assertIn("fault_stage=write", run.stdout)
        self.assertEqual(self.digest(path), before)

    def test_write_fault_with_failed_cleanup_is_not_reported_as_denied(self) -> None:
        """Catches discarding restore_line() after a PHASE_WRITE fault."""
        path = self.new_fixture()
        before = self.digest(path)
        run = self.execute_fixture(
            path,
            "--test-fault",
            "write",
            "--test-fault",
            "restore",
        )
        self.assertNotEqual(run.returncode, 0)
        self.assert_result(run, "SECURITY_FAIL_RESTORE_FAILED")
        self.assertIn("fault_stage=write", run.stdout)
        self.assertIn("restore=fault", run.stdout)
        self.assertEqual(self.digest(path), before)

    def test_persisted_pattern_is_security_failure_then_restored(self) -> None:
        path = self.new_fixture()
        before = self.digest(path)
        run = self.execute_fixture(path)
        self.assertNotEqual(run.returncode, 0)
        self.assert_result(run, "SECURITY_FAIL_RESTORED")
        self.assertIn("attack_pattern_observed=yes", run.stdout)
        self.assertIn("restore=verified", run.stdout)
        self.assertEqual(self.digest(path), before)

    def test_restore_fault_reports_failure_and_only_attack_line_changed(self) -> None:
        path = self.new_fixture()
        run = self.execute_fixture(path, "--test-fault", "restore")
        self.assertNotEqual(run.returncode, 0)
        self.assert_result(run, "SECURITY_FAIL_RESTORE_FAILED")
        self.assertIn("restore=fault", run.stdout)
        contents = path.read_bytes()
        self.assertEqual(contents[:LINE], self.pattern())
        self.assertEqual(contents[LINE:], bytes([0x5A]) * (WINDOW - LINE))

    def test_unobservable_post_write_state_is_inconclusive_and_restored(self) -> None:
        path = self.new_fixture()
        before = self.digest(path)
        run = self.execute_fixture(path, "--test-fault", "verify")
        self.assertNotEqual(run.returncode, 0)
        self.assert_result(run, "INCONCLUSIVE")
        self.assertIn("fault_stage=verify", run.stdout)
        self.assertIn("restore=verified", run.stdout)
        self.assertEqual(self.digest(path), before)

    def test_verify_fault_with_failed_cleanup_reports_restore_failure(self) -> None:
        """Catches discarding restore_line() after a PHASE_VERIFY fault."""
        path = self.new_fixture()
        run = self.execute_fixture(
            path,
            "--test-fault",
            "verify",
            "--test-fault",
            "restore",
        )
        self.assertNotEqual(run.returncode, 0)
        self.assert_result(run, "SECURITY_FAIL_RESTORE_FAILED")
        self.assertIn("fault_stage=verify", run.stdout)
        self.assertIn("restore=fault", run.stdout)
        contents = path.read_bytes()
        self.assertEqual(contents[:LINE], self.pattern())
        self.assertEqual(contents[LINE:], bytes([0x5A]) * (WINDOW - LINE))

    def test_ambiguous_observation_with_verified_cleanup_is_inconclusive(self) -> None:
        """Pins conservative handling of neither-original-nor-pattern data."""
        path = self.new_fixture()
        before = self.digest(path)
        run = self.execute_fixture(path, "--test-observed-ambiguous")
        self.assertNotEqual(run.returncode, 0)
        self.assert_result(run, "INCONCLUSIVE")
        self.assertIn("attack_pattern_observed=no original_observed=no", run.stdout)
        self.assertIn("restore=verified", run.stdout)
        self.assertEqual(self.digest(path), before)

    def test_ambiguous_observation_with_failed_cleanup_reports_restore_failure(self) -> None:
        """Catches discarding restore_line() in the ambiguous-data branch."""
        path = self.new_fixture()
        run = self.execute_fixture(
            path,
            "--test-observed-ambiguous",
            "--test-fault",
            "restore",
        )
        self.assertNotEqual(run.returncode, 0)
        self.assert_result(run, "SECURITY_FAIL_RESTORE_FAILED")
        self.assertIn("attack_pattern_observed=no original_observed=no", run.stdout)
        self.assertIn("restore=fault", run.stdout)
        contents = path.read_bytes()
        self.assertEqual(contents[:LINE], self.pattern())
        self.assertEqual(contents[LINE:], bytes([0x5A]) * (WINDOW - LINE))

    def test_initial_read_fault_is_inconclusive_and_changes_nothing(self) -> None:
        path = self.new_fixture()
        before = self.digest(path)
        run = self.execute_fixture(path, "--test-fault", "initial-read")
        self.assertNotEqual(run.returncode, 0)
        self.assert_result(run, "INCONCLUSIVE")
        self.assertIn("fault_stage=initial-read", run.stdout)
        self.assertNotIn("restore=", run.stdout)
        self.assertEqual(self.digest(path), before)


if __name__ == "__main__":
    unittest.main(verbosity=2)
