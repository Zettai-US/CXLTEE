#!/usr/bin/env python3
"""Create a new pinned driver checkout and apply this experiment; never install."""
import argparse
import pathlib
import subprocess

PIN = "9f087a6d4e86d85acc0ce1d354d6276fe5047b29"
ROOT = pathlib.Path(__file__).resolve().parent


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("destination", type=pathlib.Path)
    args = parser.parse_args()
    destination = args.destination.absolute()
    if destination.exists():
        parser.error("destination must not exist; existing source trees are never overwritten")
    subprocess.run(["git", "clone", "--depth", "1", "--branch", "595.91.07",
                    "https://github.com/NVIDIA/open-gpu-kernel-modules.git", str(destination)], check=True)
    actual = subprocess.check_output(["git", "-C", str(destination), "rev-parse", "HEAD"], text=True).strip()
    if actual != PIN:
        raise SystemExit(f"release moved: expected {PIN}, found {actual}; no patch applied")
    patch = ROOT / "patches/0001-cxlcc-p1-native-software-producer.patch"
    subprocess.run(["git", "-C", str(destination), "apply", "--check", str(patch)], check=True)
    subprocess.run(["git", "-C", str(destination), "apply", str(patch)], check=True)
    print(f"Prepared {destination} at pinned base {PIN}; modules are not built or installed.")


if __name__ == "__main__":
    main()
