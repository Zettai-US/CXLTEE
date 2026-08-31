#!/usr/bin/env python3
"""Fixture tests for the PF0-host/PF1-VFIO ownership preflight."""

from __future__ import annotations

import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest


REPO = Path(__file__).resolve().parents[2]
CHECKER = REPO / "scripts" / "check_cxl_pf_split_state.py"
PF0 = "0000:15:00.0"
PF1 = "0000:15:00.1"
EXPECTED_BYTES = 0x800000000
BASE = 0x2080000000


class PfSplitFixture(unittest.TestCase):
    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        self.sys = self.root / "sys"
        self.dev = self.root / "dev"
        self.dev.mkdir()

        for path in (
            self.sys / "bus/pci/devices",
            self.sys / "bus/pci/drivers/cxl_type2_accel",
            self.sys / "bus/pci/drivers/vfio-pci",
            self.sys / "bus/cxl/devices",
            self.sys / "bus/dax/devices",
            self.sys / "kernel/iommu_groups/40",
            self.sys / "kernel/iommu_groups/41",
            self.sys / "devices/pci0000:00" / PF0,
            self.sys / "devices/pci0000:00" / PF1,
        ):
            path.mkdir(parents=True, exist_ok=True)

        self.pf0 = self.sys / "devices/pci0000:00" / PF0
        self.pf1 = self.sys / "devices/pci0000:00" / PF1
        self._link(self.pf0, self.sys / "bus/pci/devices" / PF0)
        self._link(self.pf1, self.sys / "bus/pci/devices" / PF1)
        self._link(
            self.sys / "bus/pci/drivers/cxl_type2_accel", self.pf0 / "driver"
        )
        self._link(self.sys / "kernel/iommu_groups/40", self.pf0 / "iommu_group")
        self._link(self.sys / "kernel/iommu_groups/41", self.pf1 / "iommu_group")

        for function in (self.pf0, self.pf1):
            (function / "vendor").write_text("0x8086\n", encoding="ascii")
            (function / "device").write_text("0x0ddb\n", encoding="ascii")
            (function / "driver_override").write_text("(null)\n", encoding="ascii")

        self.mem = self.pf0 / "mem0"
        self.region = self.pf0 / "region0"
        self.dax_region = self.region / "dax_region0"
        self.dax = self.dax_region / "dax0.0"
        for path in (self.mem, self.region, self.dax_region, self.dax):
            path.mkdir(parents=True)

        self._link(self.mem, self.pf0 / "cxl_memdev")
        self._link(self.mem, self.sys / "bus/cxl/devices/mem0")
        self._link(self.region, self.mem / "region")
        self._link(self.dax_region, self.region / "dax_region")
        self._link(self.dax, self.dax_region / "dax_device")
        self._link(self.dax, self.sys / "bus/dax/devices/dax0.0")

        (self.region / "state").write_text("commit\n", encoding="ascii")
        (self.region / "resource").write_text(f"0x{BASE:x}\n", encoding="ascii")
        (self.region / "size").write_text(
            f"0x{EXPECTED_BYTES:x}\n", encoding="ascii"
        )
        (self.dax / "resource").write_text(f"0x{BASE:x}\n", encoding="ascii")
        (self.dax / "size").write_text(
            f"0x{EXPECTED_BYTES:x}\n", encoding="ascii"
        )
        (self.dev / "dax0.0").touch()

    def tearDown(self) -> None:
        self.tmp.cleanup()

    @staticmethod
    def _link(target: Path, link: Path) -> None:
        link.parent.mkdir(parents=True, exist_ok=True)
        link.symlink_to(os.path.relpath(target, link.parent))

    def run_check(self, pf1: str = PF1, *extra: str) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            [
                "python3",
                str(CHECKER),
                "--pf1",
                pf1,
                "--expected-bytes",
                hex(EXPECTED_BYTES),
                "--sysfs-root",
                str(self.sys),
                "--dev-root",
                str(self.dev),
                *extra,
            ],
            text=True,
            capture_output=True,
            check=False,
        )

    def assert_rejected(self, result: subprocess.CompletedProcess[str], text: str) -> None:
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn(text, result.stderr)
        self.assertEqual(result.stdout, "")

    def test_accepts_pf0_driver_devdax_and_unbound_pf1(self) -> None:
        result = self.run_check()
        self.assertEqual(result.returncode, 0, result.stderr)
        state = json.loads(result.stdout)
        self.assertEqual(state["pf0"]["bdf"], PF0)
        self.assertEqual(state["pf1"]["bdf"], PF1)
        self.assertEqual(state["pf0"]["iommu_group"], "40")
        self.assertEqual(state["pf1"]["iommu_group"], "41")
        self.assertIsNone(state["pf1"]["driver"])
        self.assertEqual(state["devdax"]["name"], "dax0.0")
        self.assertEqual(state["devdax"]["base"], BASE)
        self.assertEqual(state["devdax"]["size"], EXPECTED_BYTES)

    def test_rejects_pf0_not_bound_to_type2_driver(self) -> None:
        (self.pf0 / "driver").unlink()
        self._link(self.sys / "bus/pci/drivers/vfio-pci", self.pf0 / "driver")
        self.assert_rejected(self.run_check(), "PF0 driver must be cxl_type2_accel")

    def test_rejects_missing_pf0_memdev_region_or_dax(self) -> None:
        cases = (
            (
                (self.pf0 / "cxl_memdev", self.sys / "bus/cxl/devices/mem0"),
                "PF0 CXL memdev",
            ),
            ((self.mem / "region",), "committed CXL region"),
            ((self.region / "dax_region",), "DAX region"),
            (
                (self.dax_region / "dax_device", self.sys / "bus/dax/devices/dax0.0"),
                "devdax device",
            ),
        )
        for paths, message in cases:
            with self.subTest(path=paths[0].name):
                targets = [path.readlink() for path in paths]
                for path in paths:
                    path.unlink()
                self.assert_rejected(self.run_check(), message)
                for path, target in zip(paths, targets, strict=True):
                    path.symlink_to(target)

    def test_rejects_pf1_function_number_zero(self) -> None:
        self.assert_rejected(self.run_check(PF0), "PF1 BDF must end in function .1")

    def test_rejects_identity_mismatch(self) -> None:
        (self.pf1 / "device").write_text("0x1234\n", encoding="ascii")
        self.assert_rejected(self.run_check(), "PF1 identity must be 8086:0ddb")

    def test_rejects_missing_pf1_iommu_group(self) -> None:
        (self.pf1 / "iommu_group").unlink()
        self.assert_rejected(self.run_check(), "PF1 IOMMU group")

    def test_rejects_pf0_and_pf1_in_same_iommu_group(self) -> None:
        (self.pf1 / "iommu_group").unlink()
        self._link(self.sys / "kernel/iommu_groups/40", self.pf1 / "iommu_group")
        self.assert_rejected(self.run_check(), "distinct IOMMU groups")

    def test_require_pf1_vfio(self) -> None:
        self.assert_rejected(self.run_check(PF1, "--require-pf1-vfio"), "PF1 driver must be vfio-pci")
        self._link(self.sys / "bus/pci/drivers/vfio-pci", self.pf1 / "driver")
        result = self.run_check(PF1, "--require-pf1-vfio")
        self.assertEqual(result.returncode, 0, result.stderr)


if __name__ == "__main__":
    unittest.main()
