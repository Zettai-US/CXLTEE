#!/usr/bin/env python3
"""Prepare pinned P1 plus the P2A provider patch; never build or install."""
import argparse
import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent


def prepare(destination):
    destination = pathlib.Path(destination).absolute()
    if destination.exists() or destination.is_symlink():
        raise ValueError("destination must not exist; existing paths are never overwritten")
    original = ROOT / "prepare_driver.py"
    first_patch = ROOT / "patches/0001-cxlcc-p1-native-software-producer.patch"
    second_patch = ROOT / "patches/0002-cxlcc-p2-buffer-provider.patch"
    for required in (original, first_patch, second_patch):
        if not required.is_file():
            raise ValueError(f"missing required input: {required}")
    # The unchanged P1 preparer checks the release pin before applying patch 1.
    # A failed preparation tree is retained for inspection, never deleted here.
    subprocess.run([sys.executable, str(original), str(destination)], check=True)
    subprocess.run(["git", "-C", str(destination), "apply", "--check", str(second_patch)], check=True)
    subprocess.run(["git", "-C", str(destination), "apply", str(second_patch)], check=True)
    print(f"Prepared P2_PROVIDER_SOFTWARE_ONLY source at {destination}; nothing installed.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("destination", type=pathlib.Path)
    args = parser.parse_args()
    try:
        prepare(args.destination)
    except ValueError as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
