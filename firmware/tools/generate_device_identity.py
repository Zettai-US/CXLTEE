#!/usr/bin/env python3
"""Generate an SPDM device chain plus an SDM-wrapped signing-key profile."""

from __future__ import annotations

import argparse
import hashlib
import json
import pathlib
import struct
import sys
from typing import Any, NoReturn

from cryptography import x509
from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import ec


PROFILE_FORMAT = "altera-fcs-exported-key-object-v1"
MAX_CHAIN = 8192
MAX_CERTS = 8
MAX_KEY_OBJECT = 364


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
    if not 0 < result <= 0xFFFFFFFF:
        fail(f"{field} must be a nonzero uint32")
    return result


def resolve(config: pathlib.Path, value: Any, field: str) -> pathlib.Path:
    if not isinstance(value, str) or not value:
        fail(f"{field} must name a file")
    path = pathlib.Path(value)
    return path if path.is_absolute() else config.parent / path


def load_certs(config: pathlib.Path, values: Any) -> \
        tuple[list[pathlib.Path], list[x509.Certificate], list[bytes]]:
    if not isinstance(values, list) or not 2 <= len(values) <= MAX_CERTS:
        fail("certificates_der must contain 2 to 8 root-to-leaf DER certificates")
    paths: list[pathlib.Path] = []
    certs: list[x509.Certificate] = []
    ders: list[bytes] = []
    for index, value in enumerate(values):
        path = resolve(config, value, f"certificates_der[{index}]")
        try:
            der = path.read_bytes()
            cert = x509.load_der_x509_certificate(der)
        except (OSError, ValueError) as error:
            fail(f"certificates_der[{index}] is not readable DER: {error}")
        paths.append(path)
        certs.append(cert)
        ders.append(der)

    for index, cert in enumerate(certs[:-1]):
        try:
            constraints = cert.extensions.get_extension_for_class(
                x509.BasicConstraints).value
        except x509.ExtensionNotFound:
            fail(f"certificate {index} must carry CA basic constraints")
        if not constraints.ca:
            fail(f"certificate {index} must be a CA")

    for index in range(1, len(certs)):
        child = certs[index]
        issuer = certs[index - 1]
        if child.issuer != issuer.subject:
            fail(f"certificate {index} issuer does not match certificate {index - 1}")
        public = issuer.public_key()
        if not isinstance(public, ec.EllipticCurvePublicKey):
            fail("all issuing certificates must use EC keys")
        try:
            public.verify(child.signature, child.tbs_certificate_bytes,
                          ec.ECDSA(child.signature_hash_algorithm))
        except Exception as error:
            fail(f"certificate {index} signature does not verify: {error}")

    root_public = certs[0].public_key()
    if not isinstance(root_public, ec.EllipticCurvePublicKey):
        fail("root certificate must use an EC key")
    try:
        root_public.verify(certs[0].signature, certs[0].tbs_certificate_bytes,
                           ec.ECDSA(certs[0].signature_hash_algorithm))
    except Exception as error:
        fail(f"root certificate must be self-signed: {error}")

    leaf_public = certs[-1].public_key()
    if not isinstance(leaf_public, ec.EllipticCurvePublicKey) or \
            not isinstance(leaf_public.curve, ec.SECP384R1):
        fail("leaf certificate must contain an EC P-384 public key")
    try:
        usage = certs[-1].extensions.get_extension_for_class(x509.KeyUsage).value
        if not usage.digital_signature:
            fail("leaf certificate must permit digital signatures")
    except x509.ExtensionNotFound:
        pass
    return paths, certs, ders


def load_wrapped_object(config: pathlib.Path, value: Any, key_uid: int) -> \
        tuple[pathlib.Path, bytes]:
    path = resolve(config, value, "wrapped_key_object")
    try:
        blob = path.read_bytes()
    except OSError as error:
        fail(f"wrapped_key_object is not readable: {error}")
    if b"-----BEGIN" in blob:
        fail("wrapped_key_object must not contain a PEM private key")
    try:
        serialization.load_der_private_key(blob, password=None)
    except (ValueError, TypeError):
        pass
    else:
        fail("wrapped_key_object must not contain a DER private key")
    if not blob or len(blob) > MAX_KEY_OBJECT or len(blob) % 4:
        fail("wrapped_key_object must be 4-byte aligned and at most 364 bytes")
    if len(blob) < 160:
        fail("wrapped_key_object is shorter than a protected P-384 FCS object")
    def word(offset: int) -> int:
        return struct.unpack_from("<I", blob, offset)[0]
    conditions = word(28)
    if (word(0) != 0x43736B4F or int.from_bytes(blob[4:6], "little") != len(blob)
            or blob[6:8] != b"\0\0" or word(8) != key_uid
            or word(12) != 0 or word(16) != 0 or blob[21] != 0
            or blob[22:24] != b"\x03\x03" or word(24) not in (4, 12)
            or conditions % 8 or conditions != len(blob) - 160):
        fail("wrapped_key_object must be a version-0 FCS P-384 signing object "
             "with matching UID, valid lengths and zero reserved fields")
    if blob[20] not in (1, 2):
        fail("wrapped_key_object must use SDM device-UDS or user-PUF protection")
    if word(44 + conditions) != 0x43736B64 or not any(blob[-48:]):
        fail("wrapped_key_object requires the FCS data marker and a populated MAC")
    # Syntax cannot authenticate ciphertext or MAC. Runtime must import into
    # the real SDM and verify a signature against the supplied leaf public key.
    return path, blob


def normalize(config_path: pathlib.Path, raw: Any) -> dict[str, Any]:
    if not isinstance(raw, dict):
        fail("profile must be a JSON object")
    if raw.get("format") != PROFILE_FORMAT:
        fail(f"format must be {PROFILE_FORMAT}")
    cert_paths, certs, ders = load_certs(config_path,
                                         raw.get("certificates_der"))
    key_uid = integer(raw.get("key_uid"), "key_uid")
    key_path, key_blob = load_wrapped_object(config_path,
                                             raw.get("wrapped_key_object"), key_uid)
    context_id = integer(raw.get("first_context_id"), "first_context_id")
    body = hashlib.sha384(ders[0]).digest() + b"".join(ders)
    chain_len = 4 + len(body)
    if chain_len > MAX_CHAIN or chain_len > 0xFFFF:
        fail("SPDM certificate chain exceeds the 8192-byte runtime bound")
    chain = chain_len.to_bytes(2, "little") + b"\0\0" + body
    leaf_public = certs[-1].public_key().public_bytes(
        serialization.Encoding.X962,
        serialization.PublicFormat.UncompressedPoint)
    return {
        "cert_paths": cert_paths,
        "key_path": key_path,
        "chain": chain,
        "key_blob": key_blob,
        "leaf_public": leaf_public,
        "key_uid": key_uid,
        "context_id": context_id,
    }


def c_bytes(value: bytes) -> str:
    return ", ".join(f"0x{byte:02x}" for byte in value)


def render(profile: dict[str, Any], source: str, digest: str) -> str:
    return f'''/* Auto-generated by tools/generate_device_identity.py.
 * Source: {source}
 * Wrapped profile SHA-384: {digest}
 * The key object passed protected-envelope syntax checks only. Real SDM import
 * and a public-key signature challenge must authenticate it before use.
 */
#include "device_identity.h"

static const uint8_t device_spdm_chain[] = {{ {c_bytes(profile["chain"])} }};
static const uint8_t device_wrapped_key[] = {{ {c_bytes(profile["key_blob"])} }};
static const uint8_t device_leaf_public_key[] = {{ {c_bytes(profile["leaf_public"])} }};

int cxltee_device_identity_load(cxltee_device_identity_t *identity)
{{
    if (identity == NULL)
        return 0;
    *identity = (cxltee_device_identity_t){{
        .spdm_cert_chain = device_spdm_chain,
        .spdm_cert_chain_len = sizeof device_spdm_chain,
        .wrapped_key_object = device_wrapped_key,
        .wrapped_key_object_len = sizeof device_wrapped_key,
        .leaf_public_key = device_leaf_public_key,
        .leaf_public_key_len = sizeof device_leaf_public_key,
        .key_uid = UINT32_C({profile["key_uid"]}),
        .first_context_id = UINT32_C({profile["context_id"]})
    }};
    return cxltee_device_identity_validate(identity);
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
        digest = hashlib.sha384(canonical + profile["chain"] +
                                profile["key_blob"]).hexdigest()
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(render(profile, args.config.name, digest),
                               encoding="utf-8")
    except (OSError, ValueError, json.JSONDecodeError) as error:
        print(f"generate_device_identity: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
