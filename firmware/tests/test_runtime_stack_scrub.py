#!/usr/bin/env python3
"""Compile/run real RV64 C key derivation and its retired-stack scrub boundary."""
import argparse
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser()
parser.add_argument("--noop", action="store_true", help="negative control: omit scrub")
args = parser.parse_args()
with tempfile.TemporaryDirectory(prefix="cxltee-stack-scrub-") as tmp:
    elf = Path(tmp) / "test.elf"
    cmd = ["riscv64-linux-gnu-gcc", "-march=rv64imac_zicsr_zifencei", "-mabi=lp64",
           "-mcmodel=medany", "-std=c11", "-Os", "-Wall", "-Wextra", "-Werror",
           "-ffreestanding", "-fno-pie", "-fno-stack-protector", "-nostdlib",
           "-nostartfiles", "-static", "-no-pie", "-ffunction-sections", "-fdata-sections",
           "-Wl,--gc-sections", "-Wl,-e,_start", "-DCC_BAREMETAL",
           "-Ibaremetal/include", "-Icc_host/include", "-Igpu_verifier/third_party/BearSSL/inc",
           "runtime/test_stack_scrub.S", "runtime/test_stack_scrub.c",
           *[str(p.relative_to(root)) for p in sorted((root / "cc_host/src").glob("*.c"))],
           "baremetal/src/bm_string.c", "cc_host/build-rv64/libbearssl.a", "-o", str(elf)]
    cmd += ["-DTEST_SCRUB_NOOP"] if args.noop else ["runtime/scrub_stack.S"]
    subprocess.run(cmd, cwd=root, check=True, timeout=120)
    run = subprocess.run(["qemu-riscv64", str(elf)], check=False, timeout=30)
    labels = {0: "PASS: real key residue control; success/failure stack erasure; live frame and bounds preserved",
              10: "FAIL: derivation control", 11: "FAIL: expected real secret residue not observed",
              12: "FAIL: derivation result changed", 13: "FAIL: retired stack still contains bytes",
              14: "FAIL: out-of-bounds scrub", 15: "FAIL: live frame overwritten"}
    print(labels.get(run.returncode, f"FAIL: QEMU exit {run.returncode}"), flush=True)
    raise SystemExit(run.returncode)
