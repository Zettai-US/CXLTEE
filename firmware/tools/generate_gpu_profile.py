#!/usr/bin/env python3
"""Generate the fail-closed NVIDIA GPU root and RIM policy for Runtime."""

from __future__ import annotations

import argparse
import hashlib
import json
import pathlib
import sys
from typing import Any, NoReturn

from cryptography import x509
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.exceptions import InvalidSignature


MAX_GOLDENS = 64
MAX_ALTS = 4
MAX_MEAS = 64


def fail(message: str) -> NoReturn:
    raise ValueError(message)


def integer(value: Any, field: str) -> int:
    if isinstance(value, bool):
        fail(f"{field} must be an integer")
    if isinstance(value, int):
        result = value
    elif isinstance(value, str):
        try:
            result = int(value, 0)
        except ValueError as error:
            fail(f"{field} is not an integer: {error}")
    else:
        fail(f"{field} must be an integer")
    if result < 0 or result > 0xFFFFFFFF:
        fail(f"{field} is outside uint32 range")
    return result


def load_root(config_path: pathlib.Path, value: Any) -> tuple[pathlib.Path, bytes]:
    if not isinstance(value, str) or not value:
        fail("root_der must name a DER certificate")
    path = pathlib.Path(value)
    if not path.is_absolute():
        path = config_path.parent / path
    try:
        der = path.read_bytes()
        cert = x509.load_der_x509_certificate(der)
    except (OSError, ValueError) as error:
        fail(f"root_der is not a readable DER certificate: {error}")
    public = cert.public_key()
    if not isinstance(public, ec.EllipticCurvePublicKey) or \
            not isinstance(public.curve, ec.SECP384R1):
        fail("root_der must contain an EC P-384 public key")
    try:
        constraints = cert.extensions.get_extension_for_class(
            x509.BasicConstraints).value
    except x509.ExtensionNotFound:
        fail("root_der must be a CA certificate")
    if not constraints.ca:
        fail("root_der must be a CA certificate")
    return path, der


def normalize(config_path: pathlib.Path, raw: Any) -> dict[str, Any]:
    if not isinstance(raw, dict):
        fail("profile must be a JSON object")
    root_path, root_der = load_root(config_path, raw.get("root_der"))
    issuer_paths = raw.get("issuer_der", [])
    if not isinstance(issuer_paths, list) or len(issuer_paths) > 6:
        fail("issuer_der must be a leaf-first list of at most six missing CAs")
    issuers = [load_root(config_path, name)[1] for name in issuer_paths]
    if len(set(issuers + [root_der])) != len(issuers) + 1:
        fail("issuer_der must not repeat certificates or contain the root")
    # Pin only a contiguous NVIDIA issuer path to the configured root. These
    # are intermediates, not new trust anchors; Runtime revalidates the chain.
    for der, parent_der in zip(issuers, issuers[1:] + [root_der]):
        cert = x509.load_der_x509_certificate(der)
        parent = x509.load_der_x509_certificate(parent_der)
        if cert.issuer != parent.subject:
            fail("issuer_der must form an ordered path to root_der")
        try:
            parent.public_key().verify(cert.signature, cert.tbs_certificate_bytes,
                                       ec.ECDSA(cert.signature_hash_algorithm))
        except InvalidSignature:
            fail("issuer_der contains an invalid CA signature")
    boot_paths = raw.get("boot_identity_der", [])
    if not isinstance(boot_paths, list) or len(boot_paths) not in (0, 2):
        fail("boot_identity_der must contain leaf-first AK and IK certificates")
    boot_certs = []
    for name in boot_paths:
        if not isinstance(name, str) or not name:
            fail("boot_identity_der entries must name DER certificates")
        path = pathlib.Path(name)
        if not path.is_absolute():
            path = config_path.parent / path
        der = path.read_bytes()
        cert = x509.load_der_x509_certificate(der)
        public = cert.public_key()
        if not isinstance(public, ec.EllipticCurvePublicKey) or \
                not isinstance(public.curve, ec.SECP384R1):
            fail("boot_identity_der must contain P-384 certificates")
        boot_certs.append(der)
    if boot_certs:
        chain = boot_certs + issuers + [root_der]
        if len(set(chain)) != len(chain):
            fail("boot_identity_der must not duplicate certificates")
        for der, parent_der in zip(chain, chain[1:]):
            cert = x509.load_der_x509_certificate(der)
            parent = x509.load_der_x509_certificate(parent_der)
            if cert.issuer != parent.subject:
                fail("boot_identity_der must form an ordered path to root_der")
            try:
                parent.public_key().verify(cert.signature, cert.tbs_certificate_bytes,
                                           ec.ECDSA(cert.signature_hash_algorithm))
            except InvalidSignature:
                fail("boot_identity_der contains an invalid signature")
    validation = raw.get("validation")
    goldens = raw.get("goldens")
    if not isinstance(validation, dict):
        fail("validation must be an object")
    days = integer(validation.get("days"), "validation.days")
    seconds = integer(validation.get("seconds"), "validation.seconds")
    if days == 0 or seconds > 86400:
        fail("validation time must be a nonzero BearSSL day and seconds <= 86400")
    if not isinstance(goldens, list) or not 1 <= len(goldens) <= MAX_GOLDENS:
        fail("goldens must contain at least one and at most 64 measurements")

    seen: set[int] = set()
    normalized = []
    for position, item in enumerate(goldens):
        field = f"goldens[{position}]"
        if not isinstance(item, dict):
            fail(f"{field} must be an object")
        index = integer(item.get("index"), f"{field}.index")
        size = integer(item.get("size"), f"{field}.size")
        alternatives = item.get("alternatives_hex")
        if index >= MAX_GOLDENS or index in seen:
            fail("golden indices must be unique values below 64")
        if not 1 <= size <= MAX_MEAS:
            fail(f"{field}.size must be between 1 and 64")
        if not isinstance(alternatives, list) or not 1 <= len(alternatives) <= MAX_ALTS:
            fail(f"{field}.alternatives_hex must contain between one and four digests")
        decoded = []
        for alt_index, alternative in enumerate(alternatives):
            if not isinstance(alternative, str):
                fail(f"{field}.alternatives_hex[{alt_index}] must be hexadecimal")
            try:
                digest = bytes.fromhex(alternative)
            except ValueError as error:
                fail(f"{field}.alternatives_hex[{alt_index}] is not hexadecimal: {error}")
            if len(digest) != size:
                fail(f"{field}.alternatives_hex[{alt_index}] must be exactly {size} bytes")
            decoded.append(digest)
        seen.add(index)
        normalized.append({"index": index, "size": size, "alternatives": decoded})
    return {
        "root_path": root_path,
        "root_der": root_der,
        "issuers": issuers,
        "boot_certs": boot_certs,
        "days": days,
        "seconds": seconds,
        "goldens": normalized,
    }


def c_bytes(value: bytes) -> str:
    return ", ".join(f"0x{byte:02x}" for byte in value)


def golden_initializer(golden: dict[str, Any]) -> str:
    rows = ",\n".join("        { " + c_bytes(value) + " }"
                       for value in golden["alternatives"])
    return f'''    {{
        .index = {golden["index"]}u, .active = 1u,
        .size = {golden["size"]}u, .n_alts = {len(golden["alternatives"])}u,
        .alt = {{
{rows}
        }}
    }}'''


def render(profile: dict[str, Any], source: str, digest: str) -> str:
    root = c_bytes(profile["root_der"])
    goldens = ",\n".join(golden_initializer(item) for item in profile["goldens"])
    issuers = profile["issuers"]
    issuer_arrays = "\n".join(
        f"static const uint8_t gpu_issuer_{i}[] = {{ {c_bytes(der)} }};"
        for i, der in enumerate(issuers))
    if issuers:
        issuer_arrays += "\nstatic const uint8_t *const gpu_issuers[] = { " + ", ".join(
            f"gpu_issuer_{i}" for i in range(len(issuers))) + " };"
        issuer_arrays += "\nstatic const size_t gpu_issuer_lens[] = { " + ", ".join(
            f"sizeof gpu_issuer_{i}" for i in range(len(issuers))) + " };"
    boot_certs = profile["boot_certs"]
    boot_arrays = "\n".join(
        f"static const uint8_t gpu_boot_cert_{i}[] = {{ {c_bytes(der)} }};"
        for i, der in enumerate(boot_certs))
    if boot_certs:
        boot_arrays += "\nstatic const uint8_t *const gpu_boot_certs[] = { " + ", ".join(
            f"gpu_boot_cert_{i}" for i in range(len(boot_certs))) + " };"
        boot_arrays += "\nstatic const size_t gpu_boot_cert_lens[] = { " + ", ".join(
            f"sizeof gpu_boot_cert_{i}" for i in range(len(boot_certs))) + " };"
    return f'''/* Auto-generated by tools/generate_gpu_profile.py.
 * Source: {source}
 * Root: {profile["root_path"].name}
 * Canonical policy and root SHA-384: {digest}
 */
#include "gpu_profile.h"

#include <stddef.h>

static const uint8_t gpu_root_der[] = {{ {root} }};
{issuer_arrays}
{boot_arrays}
static const gv_golden_t gpu_goldens[] = {{
{goldens}
}};

int cxltee_gpu_profile_load(cxltee_gpu_profile_t *profile)
{{
    if (profile == NULL)
        return 0;
    *profile = (cxltee_gpu_profile_t){{
        .root_der = gpu_root_der,
        .root_der_len = sizeof gpu_root_der,
        .issuers = {"gpu_issuers" if issuers else "NULL"},
        .issuer_lens = {"gpu_issuer_lens" if issuers else "NULL"},
        .issuer_count = {len(issuers)}u,
        .boot_certs = {"gpu_boot_certs" if boot_certs else "NULL"},
        .boot_cert_lens = {"gpu_boot_cert_lens" if boot_certs else "NULL"},
        .boot_cert_count = {len(boot_certs)}u,
        .goldens = gpu_goldens,
        .golden_count = {len(profile["goldens"])}u,
        .validation_days = UINT32_C({profile["days"]}),
        .validation_seconds = UINT32_C({profile["seconds"]})
    }};
    return cxltee_gpu_profile_validate(profile);
}}
'''


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--config", required=True, type=pathlib.Path)
    parser.add_argument("--output", required=True, type=pathlib.Path)
    args = parser.parse_args()
    try:
        raw_bytes = args.config.read_bytes()
        raw = json.loads(raw_bytes)
        profile = normalize(args.config, raw)
        canonical = json.dumps(raw, sort_keys=True,
                               separators=(",", ":")).encode()
        digest = hashlib.sha384(canonical + profile["root_der"] +
                                b"".join(profile["issuers"] + profile["boot_certs"])).hexdigest()
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(render(profile, args.config.name, digest),
                               encoding="utf-8")
    except (OSError, ValueError, json.JSONDecodeError) as error:
        print(f"generate_gpu_profile: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
