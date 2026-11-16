#!/usr/bin/env python3
"""Pin an approved SDOS identity and signed runtime into the laboratory TD client.

Public inputs only. This neither enrolls a device nor restores a lost cache root.
Use the freshly issued certificate from the retained physical root lifetime.
"""
import argparse
import datetime as dt
import hashlib
import json
from pathlib import Path
import struct

from cryptography import x509
from cryptography.hazmat.primitives.asymmetric import ec
from build_runtime_image import (MANIFEST_SIZE, SIGNATURE_OFFSET, SIGNATURE_SIZE,
    validate_unsigned_manifest, signing_digest, verify_signature, load_public_key)
from td_deployment import configuration
from lab_authorization import public_bytes, public_key, write_new


def signed_runtime(slot, key):
    if not MANIFEST_SIZE < len(slot) <= 0x20000:
        raise ValueError('signed runtime must fit the embedded 128 KiB slot')
    size = struct.unpack_from('<I', slot, 16)[0]
    if not size or MANIFEST_SIZE + size > len(slot):
        raise ValueError('truncated runtime payload')
    image = slot[MANIFEST_SIZE:MANIFEST_SIZE + size]
    if any(value != 255 for value in slot[MANIFEST_SIZE + size:]):
        raise ValueError('noncanonical slot padding')
    manifest = bytearray(slot[:MANIFEST_SIZE])
    signature = bytes(manifest[SIGNATURE_OFFSET:SIGNATURE_OFFSET + SIGNATURE_SIZE])
    manifest[SIGNATURE_OFFSET:SIGNATURE_OFFSET + SIGNATURE_SIZE] = bytes(SIGNATURE_SIZE)
    validate_unsigned_manifest(bytes(manifest), image)
    verify_signature(key, signing_digest(bytes(manifest), image), signature)
    return hashlib.sha384(image).digest()


def certificates(root_der, leaf_der, uid, lifetime, now=None):
    if len(root_der) > 4096 or len(leaf_der) > 4096:
        raise ValueError('certificate exceeds the bounded client profile')
    if len(uid) != 16 or bytes.fromhex(uid).hex() != uid:
        raise ValueError('device UID must be 16 lowercase hexadecimal characters')
    if lifetime not in ('managed-cache', 'persistent'):
        raise ValueError('explicit SDOS root lifetime required')
    root, leaf = (x509.load_der_x509_certificate(raw) for raw in (root_der, leaf_der))
    now = now or dt.datetime.now(dt.timezone.utc)
    for cert in (root, leaf):
        if not isinstance(cert.public_key(), ec.EllipticCurvePublicKey) or not isinstance(
                cert.public_key().curve, ec.SECP384R1):
            raise ValueError('P-384 certificate required')
        if not cert.not_valid_before_utc <= now <= cert.not_valid_after_utc:
            raise ValueError('certificate outside validity')
    if (root.issuer != root.subject or leaf.issuer != root.subject or
            not root.extensions.get_extension_for_class(x509.BasicConstraints).value.ca or
            leaf.extensions.get_extension_for_class(x509.BasicConstraints).value.ca or
            not root.extensions.get_extension_for_class(x509.KeyUsage).value.key_cert_sign or
            not leaf.extensions.get_extension_for_class(x509.KeyUsage).value.digital_signature):
        raise ValueError('invalid CA, issuer or signing purpose')
    root.public_key().verify(root.signature, root.tbs_certificate_bytes,
                             ec.ECDSA(root.signature_hash_algorithm))
    root.public_key().verify(leaf.signature, leaf.tbs_certificate_bytes,
                             ec.ECDSA(leaf.signature_hash_algorithm))
    names = leaf.extensions.get_extension_for_class(x509.SubjectAlternativeName).value
    uris = names.get_values_for_type(x509.UniformResourceIdentifier)
    if 'urn:cxltee:device:sdos:' + uid not in uris or 'urn:cxltee:sdos-root:' + lifetime not in uris:
        raise ValueError('certificate does not bind the requested device/root lifetime')
    return hashlib.sha256(leaf_der).digest()


def generate(config_path, root_der, leaf_der, uid, lifetime, slot, runtime_key):
    _, digest = configuration(config_path)  # Reuse strict runtime policy validation.
    config = json.loads(config_path.read_text())
    if config['trust_profile'] != 'OPERATOR_APPROVED_LAB':
        raise ValueError('this bootstrap requires the explicitly selected lab profile')
    leaf_pin = certificates(root_der, leaf_der, uid, lifetime)
    runtime = signed_runtime(slot, runtime_key)
    authority = public_bytes(public_key(config_path.parent / config['time_authority_public_key']))
    def array(data):
        return '{' + ','.join(str(value) for value in data) + '}'
    low = config['minimum_counter_hz']
    source = '#include "td_lab_bootstrap.h"\n#ifndef CXLTEE_OPERATOR_LAB_PROFILE\n#error "Explicit lab build required"\n#endif\n'
    source += 'static const uint8_t device_root[] = ' + array(root_der) + ';\n'
    source += 'const td_lab_bootstrap_policy_t cxltee_td_client_policy = {\n'
    source += ' .device={.root_der=device_root,.root_der_length=sizeof(device_root),\n'
    source += '  .leaf_sha256=' + array(leaf_pin) + '},\n'
    source += f' .admission={{.version=2,.epoch=UINT64_C({config["epoch"]}),\n'
    source += f'  .challenge_ticks=UINT64_C({low * config["challenge_seconds"]}),\n'
    source += f'  .lease_ticks=UINT64_C({low * config["lease_seconds"]}),\n'
    source += '  .tdinfo=' + array(bytes.fromhex(config['tdinfo'])) + '},\n'
    source += ' .runtime_sha384=' + array(runtime) + ',\n'
    source += ' .time_authority=' + array(authority) + '\n};\n'
    receipt = dict(status='PUBLIC_CLIENT_POLICY_PREPARED_NOT_DEPLOYED',
        trust_profile='OPERATOR_APPROVED_LAB', device_uid=uid, root_lifetime=lifetime,
        root_sha384=hashlib.sha384(root_der).hexdigest(), leaf_sha256=leaf_pin.hex(),
        runtime_sha384=runtime.hex(), td_policy_sha384=digest,
        source_sha256=hashlib.sha256(source.encode()).hexdigest(),
        fresh_physical_root_lifetime_verified=False, factory_attestation=False,
        intel_td_attestation=False, provisioning_complete=False)
    return source, receipt


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('td-config', 'root-der', 'leaf-der', 'runtime-slot', 'runtime-public-key', 'output'):
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--device-uid', required=True)
    parser.add_argument('--root-lifetime', choices=['managed-cache', 'persistent'], required=True)
    args = parser.parse_args()
    source, receipt = generate(args.td_config, args.root_der.read_bytes(), args.leaf_der.read_bytes(),
        args.device_uid, args.root_lifetime, args.runtime_slot.read_bytes(),
        load_public_key(args.runtime_public_key))
    write_new(args.output, source.encode(), 0o644)
    print(json.dumps(receipt, indent=2))


if __name__ == '__main__':
    main()
