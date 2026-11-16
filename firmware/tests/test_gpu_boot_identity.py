#!/usr/bin/env python3
"""Run the certificate-pin negative test with public physical-GPU fixtures."""
import datetime
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
FIRMWARE = ROOT / "firmware"
FIXTURES = ROOT / "docs/evidence/gpu-boot-window-20261116/public-certificates"
BEARSSL = FIRMWARE / "gpu_verifier/third_party/BearSSL"


def main():
    library = BEARSSL / "build/libbearssl.a"
    if not library.is_file():
        subprocess.run(["make", "-C", str(BEARSSL), "lib"], check=True)
    with tempfile.TemporaryDirectory(prefix="gpu-boot-identity-") as directory:
        binary = Path(directory) / "test"
        subprocess.run([
            "cc", "-std=c11", "-O1", "-g", "-Wall", "-Wextra", "-Werror",
            "-fsanitize=address,undefined", "-fno-omit-frame-pointer",
            "-I" + str(FIRMWARE / "gpu_verifier/include"),
            "-I" + str(BEARSSL / "inc"),
            str(FIRMWARE / "runtime/test_gpu_boot_identity.c"),
            str(FIRMWARE / "gpu_verifier/src/gv_x509.c"), str(library),
            "-o", str(binary),
        ], check=True)
        days = (datetime.date(2026, 11, 16) - datetime.date(1970, 1, 1)).days + 719528
        subprocess.run([str(binary), *[str(FIXTURES / name) for name in
            ("ak-before.der", "ik.der", "l3.der", "l2.der", "root.der", "ak-after.der")],
            str(days)], check=True)


if __name__ == "__main__":
    main()
