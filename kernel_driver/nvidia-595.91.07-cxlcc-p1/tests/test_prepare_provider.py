"""Preparation orchestration only: no network, build, install, or device calls."""
import importlib.util
import pathlib
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

PACKAGE = pathlib.Path(__file__).resolve().parents[1]


class PrepareTests(unittest.TestCase):
    def setUp(self):
        script = PACKAGE / "prepare_provider_driver.py"
        self.assertTrue(script.is_file(), "missing reproducible P2 preparation script")
        spec = importlib.util.spec_from_file_location("provider_prepare", script)
        self.module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(self.module)
        self.tmp = tempfile.TemporaryDirectory(prefix="cxlcc-prepare-test-")
        self.addCleanup(self.tmp.cleanup)
        self.root = pathlib.Path(self.tmp.name)
        self.destination = self.root / "new-driver"
        (self.root / "patches").mkdir()
        for name in ("prepare_driver.py", "patches/0001-cxlcc-p1-native-software-producer.patch",
                     "patches/0002-cxlcc-p2-buffer-provider.patch"):
            (self.root / name).write_text("fixture\n")
        self.module.ROOT = self.root

    def test_existing_destination_untouched(self):
        self.destination.mkdir()
        marker = self.destination / "owned-by-user"
        marker.write_text("preserve me")
        with mock.patch.object(self.module.subprocess, "run") as run:
            with self.assertRaises(ValueError):
                self.module.prepare(self.destination)
            run.assert_not_called()
        self.assertEqual(marker.read_text(), "preserve me")

    def test_distributed_patch_is_parseable(self):
        # Real git, no mock: catches truncated hunk/context serialization.
        patch = PACKAGE / "patches/0002-cxlcc-p2-buffer-provider.patch"
        # Outside a repository subdirectory: git otherwise filters paths to cwd.
        result = subprocess.check_output(["git", "apply", "--numstat", str(patch)],
                                         cwd=self.root, text=True)
        self.assertEqual(len(result.splitlines()), 6)
        self.assertIn("kernel-open/nvidia-uvm/uvm_cxlcc_buffer_provider.c", result)

    def test_dangling_destination_link_rejected(self):
        self.destination.symlink_to(self.root / "absent")
        with mock.patch.object(self.module.subprocess, "run") as run:
            with self.assertRaises(ValueError):
                self.module.prepare(self.destination)
            run.assert_not_called()
        self.assertTrue(self.destination.is_symlink())

    def test_missing_inputs_rejected_before_clone(self):
        for name in ("prepare_driver.py", "patches/0001-cxlcc-p1-native-software-producer.patch",
                     "patches/0002-cxlcc-p2-buffer-provider.patch"):
            with self.subTest(name=name):
                path = self.root / name
                original = path.read_text()
                path.unlink()
                with mock.patch.object(self.module.subprocess, "run") as run:
                    with self.assertRaises(ValueError):
                        self.module.prepare(self.destination)
                    run.assert_not_called()
                path.write_text(original)

    def expected_calls(self):
        base = ["git", "-C", str(self.destination), "apply"]
        patch = str(self.root / "patches/0002-cxlcc-p2-buffer-provider.patch")
        return [mock.call([sys.executable, str(self.root / "prepare_driver.py"),
                           str(self.destination)], check=True),
                mock.call(base + ["--check", patch], check=True),
                mock.call(base + [patch], check=True)]

    def test_ordered_checked_patch_application(self):
        with mock.patch.object(self.module.subprocess, "run") as run:
            self.module.prepare(self.destination)
            self.assertEqual(run.call_args_list, self.expected_calls())

    def test_failure_stops_and_preserves_source(self):
        for step in range(3):
            with self.subTest(step=step):
                calls = 0
                def fake_run(*args, **kwargs):
                    nonlocal calls
                    self.destination.mkdir(exist_ok=True)
                    (self.destination / "failure-evidence").write_text("retained")
                    calls += 1
                    if calls == step + 1:
                        raise subprocess.CalledProcessError(7, args[0])
                with mock.patch.object(self.module.subprocess, "run", side_effect=fake_run) as run:
                    with self.assertRaises(subprocess.CalledProcessError):
                        self.module.prepare(self.destination)
                    self.assertEqual(run.call_args_list, self.expected_calls()[:step + 1])
                self.assertEqual((self.destination / "failure-evidence").read_text(), "retained")
                (self.destination / "failure-evidence").unlink()
                self.destination.rmdir()


if __name__ == "__main__":
    unittest.main()
