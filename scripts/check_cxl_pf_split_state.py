#!/usr/bin/env python3
"""Fail-closed PF0 CXL.mem / PF1 VFIO ownership preflight.

This command is intentionally read-only.  It proves that PF0 remains owned by
the host Type-2 driver and resolves to one committed devdax instance before a
caller is allowed to mutate PF1's driver binding.
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path
import re
import stat
import sys
from typing import Iterable


IDENTITY = ("8086", "0ddb")
PF0_DRIVER = "cxl_type2_accel"
BDF_RE = re.compile(r"^(?P<domain>[0-9a-fA-F]{4}):(?P<bus>[0-9a-fA-F]{2}):(?P<slot>[0-9a-fA-F]{2})\.(?P<fn>[0-7])$")


class CheckError(RuntimeError):
    pass


def read_text(path: Path, label: str) -> str:
    try:
        return path.read_text(encoding="ascii").strip()
    except OSError as exc:
        raise CheckError(f"{label} is missing or unreadable: {path}: {exc}") from exc


def read_int(path: Path, label: str) -> int:
    value = read_text(path, label)
    try:
        return int(value, 0)
    except ValueError as exc:
        raise CheckError(f"{label} is not an integer: {path}: {value!r}") from exc


def resolve_link(path: Path, label: str) -> Path:
    if not path.is_symlink():
        raise CheckError(f"{label} is missing: {path}")
    target = path.resolve(strict=False)
    if not target.exists():
        raise CheckError(f"{label} is a broken link: {path} -> {target}")
    return target


def identity(dev: Path, label: str) -> tuple[str, str]:
    vendor = read_text(dev / "vendor", f"{label} vendor").lower().removeprefix("0x")
    device = read_text(dev / "device", f"{label} device").lower().removeprefix("0x")
    vendor = vendor.zfill(4)
    device = device.zfill(4)
    if (vendor, device) != IDENTITY:
        raise CheckError(
            f"{label} identity must be {IDENTITY[0]}:{IDENTITY[1]}, got {vendor}:{device}"
        )
    return vendor, device


def driver_name(dev: Path) -> str | None:
    link = dev / "driver"
    return link.resolve(strict=False).name if link.is_symlink() else None


def iommu_group(dev: Path, label: str) -> str:
    target = resolve_link(dev / "iommu_group", f"{label} IOMMU group")
    return target.name


def is_descendant(path: Path, parent: Path) -> bool:
    try:
        path.resolve().relative_to(parent.resolve())
        return True
    except (OSError, ValueError):
        return False


def unique(label: str, paths: Iterable[Path]) -> Path:
    resolved: dict[str, Path] = {}
    for path in paths:
        try:
            target = path.resolve(strict=True)
        except OSError:
            continue
        resolved[str(target)] = target
    if not resolved:
        raise CheckError(f"{label} is missing")
    if len(resolved) != 1:
        names = ", ".join(sorted(resolved))
        raise CheckError(f"{label} is ambiguous: {names}")
    return next(iter(resolved.values()))


def linked_candidates(parent: Path, names: Iterable[str]) -> list[Path]:
    return [parent / name for name in names if (parent / name).is_symlink()]


def find_memdev(sysfs: Path, pf0: Path) -> Path:
    candidates = linked_candidates(pf0, ("cxl_memdev", "memdev"))
    for item in (sysfs / "bus/cxl/devices").glob("mem*"):
        try:
            target = item.resolve(strict=True)
        except OSError:
            continue
        device_link = target / "device"
        owns_pf0 = is_descendant(target, pf0)
        if device_link.is_symlink():
            owns_pf0 = owns_pf0 or device_link.resolve(strict=False) == pf0.resolve()
        if owns_pf0:
            candidates.append(item)
    return unique("PF0 CXL memdev", candidates)


def find_region(sysfs: Path, memdev: Path) -> Path:
    candidates = linked_candidates(memdev, ("region", "cxl_region"))
    cxl_bus = sysfs / "bus/cxl/devices"
    for decoder in cxl_bus.glob("decoder*"):
        target = decoder.resolve(strict=False)
        relation = target / "target0"
        uport = target / "uport"
        attached = any(
            link.is_symlink() and link.resolve(strict=False) == memdev.resolve()
            for link in (relation, uport)
        )
        region_link = target / "region"
        if attached and region_link.is_symlink():
            candidates.append(region_link)
    for region in cxl_bus.glob("region*"):
        target = region.resolve(strict=False)
        if is_descendant(target, memdev):
            candidates.append(region)
    found = unique("committed CXL region", candidates)
    state_value = read_text(found / "state", "CXL region state").lower()
    if state_value not in {"commit", "committed"}:
        raise CheckError(f"committed CXL region required, got state {state_value!r}")
    return found


def find_dax_region(sysfs: Path, region: Path) -> Path:
    candidates = linked_candidates(region, ("dax_region",))
    for item in (sysfs / "bus/cxl/devices").glob("dax_region*"):
        target = item.resolve(strict=False)
        region_link = target / "region"
        if is_descendant(target, region) or (
            region_link.is_symlink() and region_link.resolve(strict=False) == region.resolve()
        ):
            candidates.append(item)
    return unique("DAX region for committed CXL region", candidates)


def find_dax_device(sysfs: Path, dax_region: Path) -> Path:
    candidates = linked_candidates(dax_region, ("dax_device", "dax"))
    for item in (sysfs / "bus/dax/devices").glob("dax*.*"):
        target = item.resolve(strict=False)
        region_link = target / "region"
        if is_descendant(target, dax_region) or (
            region_link.is_symlink()
            and region_link.resolve(strict=False) == dax_region.resolve()
        ):
            candidates.append(item)
    return unique("devdax device for DAX region", candidates)


def check(args: argparse.Namespace) -> dict[str, object]:
    match = BDF_RE.fullmatch(args.pf1)
    if not match or match.group("fn") != "1":
        raise CheckError("PF1 BDF must end in function .1 (dddd:bb:ss.1)")
    pf1_bdf = args.pf1.lower()
    pf0_bdf = pf1_bdf[:-1] + "0"
    sysfs = args.sysfs_root.resolve()
    pf0 = sysfs / "bus/pci/devices" / pf0_bdf
    pf1 = sysfs / "bus/pci/devices" / pf1_bdf
    if not pf0.exists():
        raise CheckError(f"PF0 is missing: {pf0_bdf}")
    if not pf1.exists():
        raise CheckError(f"PF1 is missing: {pf1_bdf}")

    identity(pf0, "PF0")
    identity(pf1, "PF1")
    pf0_driver = driver_name(pf0)
    if pf0_driver != PF0_DRIVER:
        raise CheckError(
            f"PF0 driver must be {PF0_DRIVER}, got {pf0_driver or 'unbound'}"
        )
    pf1_driver = driver_name(pf1)
    if args.require_pf1_vfio and pf1_driver != "vfio-pci":
        raise CheckError(f"PF1 driver must be vfio-pci, got {pf1_driver or 'unbound'}")

    pf0_group = iommu_group(pf0, "PF0")
    pf1_group = iommu_group(pf1, "PF1")
    if pf0_group == pf1_group:
        raise CheckError(
            f"PF0 and PF1 must have distinct IOMMU groups, both resolve to {pf0_group}"
        )

    memdev = find_memdev(sysfs, pf0.resolve())
    region = find_region(sysfs, memdev)
    dax_region = find_dax_region(sysfs, region)
    dax = find_dax_device(sysfs, dax_region)
    size = read_int(dax / "size", "devdax size")
    base = read_int(dax / "resource", "devdax resource base")
    region_size = read_int(region / "size", "CXL region size")
    region_base = read_int(region / "resource", "CXL region resource base")
    if size != args.expected_bytes or region_size != args.expected_bytes:
        raise CheckError(
            "devdax/CXL region size mismatch: "
            f"expected 0x{args.expected_bytes:x}, region=0x{region_size:x}, devdax=0x{size:x}"
        )
    if base != region_base:
        raise CheckError(
            f"devdax base 0x{base:x} does not match CXL region base 0x{region_base:x}"
        )
    devnode = args.dev_root / dax.name
    if not devnode.exists():
        raise CheckError(f"devdax device node is missing: {devnode}")
    if args.dev_root.resolve() == Path("/dev") and not stat.S_ISCHR(devnode.stat().st_mode):
        raise CheckError(f"devdax device node is not a character device: {devnode}")

    return {
        "pf0": {"bdf": pf0_bdf, "driver": pf0_driver, "iommu_group": pf0_group},
        "pf1": {"bdf": pf1_bdf, "driver": pf1_driver, "iommu_group": pf1_group},
        "cxl": {"memdev": memdev.name, "region": region.name},
        "devdax": {
            "name": dax.name,
            "base": base,
            "size": size,
            "path": str(devnode),
        },
    }


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pf1", required=True, help="PF1 BDF (dddd:bb:ss.1)")
    parser.add_argument("--expected-bytes", type=lambda value: int(value, 0), default=0x800000000)
    parser.add_argument("--sysfs-root", type=Path, default=Path("/sys"))
    parser.add_argument("--dev-root", type=Path, default=Path("/dev"))
    parser.add_argument("--require-pf1-vfio", action="store_true")
    return parser.parse_args()


def main() -> int:
    try:
        state = check(parse_args())
    except CheckError as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        return 1
    print(json.dumps(state, sort_keys=True, separators=(",", ":")))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
