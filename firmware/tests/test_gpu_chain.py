#!/usr/bin/env python3
"""Exercise the real chain verifier with ephemeral P-384 certificate chains.

These fixtures test rejection behavior; they are not deployment certificates.
The C runner also accepts captured public GPU certificates for interoperability.
"""
import datetime
import pathlib
import subprocess
import tempfile

from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.x509.oid import NameOID

FW = pathlib.Path(__file__).resolve().parents[1]


def main():
    with tempfile.TemporaryDirectory(prefix="gpu-chain-") as directory:
        out = pathlib.Path(directory)
        keys = [ec.generate_private_key(ec.SECP384R1()) for _ in range(5)]
        names = [x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, name)])
                 for name in ("test AK", "test IK", "test L3", "test L2", "test L1")]
        for i in range(5):
            parent = min(i+1, 4)
            cert = (x509.CertificateBuilder().subject_name(names[i])
                    .issuer_name(names[parent]).public_key(keys[i].public_key())
                    .serial_number(i+1).not_valid_before(datetime.datetime(2020, 1, 1))
                    .not_valid_after(datetime.datetime(2040, 1, 1))
                    .add_extension(x509.BasicConstraints(ca=i>0, path_length=None), True)
                    .sign(keys[parent], hashes.SHA384()))
            (out/f"{i}.der").write_bytes(cert.public_bytes(serialization.Encoding.DER))
        bear = FW/"gpu_verifier/third_party/BearSSL"
        binary = out/"test"
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-O1", "-g",
                        "-fsanitize=address,undefined", "-fno-pie", "-no-pie",
                        "-I"+str(FW/"runtime"), "-I"+str(FW/"gpu_verifier/include"),
                        "-I"+str(bear/"inc"), str(FW/"runtime/test_gpu_chain.c"),
                        str(FW/"runtime/spdm_chain.c"), str(FW/"gpu_verifier/src/gv_x509.c"),
                        str(bear/"build/libbearssl.a"), "-o", str(binary)], check=True)
        subprocess.run([str(binary), *[str(out/f"{i}.der") for i in range(5)]], check=True)


if __name__ == "__main__":
    main()
