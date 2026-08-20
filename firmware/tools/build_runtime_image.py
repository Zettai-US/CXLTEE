#!/usr/bin/env python3
"""Prepare and finalize externally signed CXLTEE Runtime slot images."""

from __future__ import annotations

import argparse
import hashlib
import pathlib
import struct
import subprocess
import sys
import tempfile
from typing import NoReturn

from cryptography.exceptions import InvalidSignature
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.asymmetric import ec, utils


MANIFEST_SIZE = 256
IMAGE_OFFSET = 256
MAX_IMAGE_SIZE = 256 * 1024
LOAD_ADDRESS = 0x80040000
SIGNATURE_OFFSET = 0x60
SIGNATURE_SIZE = 96
DOMAIN = b"CXLTEE-RUNTIME-V1"
CHECKER = pathlib.Path(__file__).with_name("check_runtime_elf.py")
OBJCOPY = "riscv64-linux-gnu-objcopy"


def fail(message: str) -> NoReturn:
    raise ValueError(message)


def uint32(text: str, field: str) -> int:
    try:
        value = int(text, 0)
    except ValueError as error:
        fail(f"{field} is not an integer: {error}")
    if value < 0 or value > 0xFFFFFFFF:
        fail(f"{field} is outside uint32 range")
    return value


def uint64(text: str, field: str) -> int:
    try:
        value = int(text, 0)
    except ValueError as error:
        fail(f"{field} is not an integer: {error}")
    if value < 0 or value > 0xFFFFFFFFFFFFFFFF:
        fail(f"{field} is outside uint64 range")
    return value


def make_manifest(image: bytes, image_version: int, security_version: int,
                  entry_point: int, key_id: int) -> bytes:
    if not 1 <= len(image) <= MAX_IMAGE_SIZE:
        fail("Runtime image size must be between 1 byte and 256 KiB")
    if security_version == 0:
        fail("security-version must be nonzero")
    if key_id >= 64:
        fail("key-id must be below 64")
    if entry_point != LOAD_ADDRESS:
        fail("entry-point must match the checked Runtime ELF entry")

    header = bytearray(MANIFEST_SIZE)
    header[0:4] = b"CXLT"
    struct.pack_into("<HHIIIIQQHHI", header, 4,
                     1, MANIFEST_SIZE, image_version, security_version,
                     len(image), IMAGE_OFFSET, LOAD_ADDRESS, entry_point,
                     1, key_id, 0)
    header[0x30:0x60] = hashlib.sha384(image).digest()
    return bytes(header)


def signing_digest(manifest: bytes, image: bytes) -> bytes:
    if len(manifest) != MANIFEST_SIZE:
        fail("manifest must be exactly 256 bytes")
    canonical = bytearray(manifest)
    canonical[SIGNATURE_OFFSET:SIGNATURE_OFFSET + SIGNATURE_SIZE] = b"\0" * SIGNATURE_SIZE
    return hashlib.sha384(DOMAIN + canonical + image).digest()


def validate_unsigned_manifest(manifest: bytes, image: bytes) -> None:
    if len(manifest) != MANIFEST_SIZE or manifest[0:4] != b"CXLT":
        fail("manifest has invalid size or magic")
    (version, header_size, _, security_version, image_size, image_offset,
     load_address, entry_point, algorithm, key_id, flags) = struct.unpack_from(
         "<HHIIIIQQHHI", manifest, 4)
    if version != 1 or header_size != MANIFEST_SIZE or image_offset != IMAGE_OFFSET:
        fail("manifest format, header size, or image offset changed")
    if image_size != len(image) or not 1 <= image_size <= MAX_IMAGE_SIZE:
        fail("manifest image size does not match the Runtime image")
    if security_version == 0 or load_address != LOAD_ADDRESS or algorithm != 1:
        fail("manifest security version, load address, or algorithm is invalid")
    if key_id >= 64 or flags != 0 or entry_point != LOAD_ADDRESS:
        fail("manifest key, flags, or entry point is invalid")
    if manifest[SIGNATURE_OFFSET:SIGNATURE_OFFSET + SIGNATURE_SIZE] != b"\0" * SIGNATURE_SIZE:
        fail("prepare manifest must contain a zero signature field")
    if any(manifest[0xC0:]) or manifest[0x30:0x60] != hashlib.sha384(image).digest():
        fail("manifest reserved bytes or image digest are invalid")


def validate_elf_image(elf: pathlib.Path, image: bytes) -> None:
    checker = subprocess.run(
        [sys.executable, str(CHECKER), str(elf)],
        text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
    )
    if checker.returncode != 0:
        detail = checker.stderr.strip() or checker.stdout.strip()
        fail(f"Runtime ELF violates the RX/RW/NX policy: {detail}")
    with tempfile.TemporaryDirectory() as directory:
        extracted = pathlib.Path(directory) / "runtime.bin"
        try:
            subprocess.run(
                [OBJCOPY, "-O", "binary", str(elf), str(extracted)],
                check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
            )
        except subprocess.CalledProcessError as error:
            fail(f"cannot extract checked Runtime ELF: {error.stderr.decode().strip()}")
        if extracted.read_bytes() != image:
            fail("Runtime image is not byte-exact with the checked ELF")


def load_public_key(path: pathlib.Path) -> ec.EllipticCurvePublicKey:
    raw = path.read_bytes()
    if len(raw) != 97:
        try:
            raw = bytes.fromhex(raw.decode("ascii").strip())
        except (UnicodeDecodeError, ValueError) as error:
            fail(f"public key must be raw bytes or hexadecimal: {error}")
    if len(raw) != 97 or raw[0] != 0x04:
        fail("public key must be one 97-byte uncompressed P-384 point")
    try:
        return ec.EllipticCurvePublicKey.from_encoded_point(ec.SECP384R1(), raw)
    except ValueError as error:
        fail(f"public key is not on secp384r1: {error}")


def verify_signature(public_key: ec.EllipticCurvePublicKey,
                     digest: bytes, signature: bytes) -> None:
    if len(signature) != SIGNATURE_SIZE:
        fail("signature must be raw P-384 r||s (96 bytes)")
    r = int.from_bytes(signature[:48], "big")
    s = int.from_bytes(signature[48:], "big")
    if r == 0 or s == 0:
        fail("signature r and s must be nonzero")
    der = utils.encode_dss_signature(r, s)
    try:
        public_key.verify(der, digest,
                          ec.ECDSA(utils.Prehashed(hashes.SHA384())))
    except InvalidSignature:
        fail("external Runtime signature does not verify")


def prepare(args: argparse.Namespace) -> None:
    image = args.image.read_bytes()
    validate_elf_image(args.elf, image)
    manifest = make_manifest(
        image, uint32(args.image_version, "image-version"),
        uint32(args.security_version, "security-version"),
        uint64(args.entry_point, "entry-point"),
        uint32(args.key_id, "key-id"),
    )
    args.manifest.parent.mkdir(parents=True, exist_ok=True)
    args.digest.parent.mkdir(parents=True, exist_ok=True)
    args.manifest.write_bytes(manifest)
    args.digest.write_bytes(signing_digest(manifest, image))


def finalize(args: argparse.Namespace) -> None:
    manifest = args.manifest.read_bytes()
    image = args.image.read_bytes()
    signature = args.signature.read_bytes()
    validate_elf_image(args.elf, image)
    validate_unsigned_manifest(manifest, image)
    digest = signing_digest(manifest, image)
    verify_signature(load_public_key(args.public_key), digest, signature)
    final_manifest = bytearray(manifest)
    final_manifest[SIGNATURE_OFFSET:SIGNATURE_OFFSET + SIGNATURE_SIZE] = signature
    slot = bytes(final_manifest) + image
    if args.slot_size is not None:
        slot_size = uint32(args.slot_size, "slot-size")
        if len(slot) > slot_size:
            fail("final Runtime image exceeds the requested flash slot size")
        slot += b"\xff" * (slot_size - len(slot))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(slot)


def main() -> int:
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest="command", required=True)
    prep = commands.add_parser("prepare")
    prep.add_argument("--elf", required=True, type=pathlib.Path)
    prep.add_argument("--image", required=True, type=pathlib.Path)
    prep.add_argument("--image-version", required=True)
    prep.add_argument("--security-version", required=True)
    prep.add_argument("--entry-point", required=True)
    prep.add_argument("--key-id", required=True)
    prep.add_argument("--manifest", required=True, type=pathlib.Path)
    prep.add_argument("--digest", required=True, type=pathlib.Path)
    prep.set_defaults(function=prepare)
    finish = commands.add_parser("finalize")
    finish.add_argument("--elf", required=True, type=pathlib.Path)
    finish.add_argument("--image", required=True, type=pathlib.Path)
    finish.add_argument("--manifest", required=True, type=pathlib.Path)
    finish.add_argument("--signature", required=True, type=pathlib.Path)
    finish.add_argument("--public-key", required=True, type=pathlib.Path)
    finish.add_argument("--slot-size")
    finish.add_argument("--output", required=True, type=pathlib.Path)
    finish.set_defaults(function=finalize)
    args = parser.parse_args()
    try:
        args.function(args)
    except (OSError, ValueError) as error:
        print(f"build_runtime_image: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
