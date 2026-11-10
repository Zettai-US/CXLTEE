#!/usr/bin/env python3
"""Validate a signed runtime and emit the fixed private boot ROM contents."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import build_runtime_image as runtime

CAPACITY = 0x20000

def validate(slot, public_key, elf):
    if not runtime.MANIFEST_SIZE < len(slot) <= CAPACITY:
        raise ValueError("signed runtime does not fit the 128 KiB boot ROM")
    manifest = slot[:runtime.MANIFEST_SIZE]
    size = struct.unpack_from("<I", manifest, 16)[0]
    if size + runtime.MANIFEST_SIZE != len(slot):
        raise ValueError("input must be the exact signed slot without trailing bytes")
    image = slot[runtime.MANIFEST_SIZE:]
    unsigned = bytearray(manifest)
    signature = bytes(unsigned[0x60:0xc0])
    unsigned[0x60:0xc0] = bytes(96)
    runtime.validate_unsigned_manifest(bytes(unsigned), image)
    runtime.validate_elf_image(elf, image)
    runtime.verify_signature(public_key, runtime.signing_digest(manifest, image), signature)
    return slot + b'\xff' * (CAPACITY - len(slot))

def main():
    p = argparse.ArgumentParser()
    p.add_argument('--slot', type=Path, required=True)
    p.add_argument('--elf', type=Path, required=True)
    p.add_argument('--public-key', type=Path, required=True)
    p.add_argument('--output', type=Path, required=True)
    a = p.parse_args()
    slot = a.slot.read_bytes()
    packed = validate(slot, runtime.load_public_key(a.public_key), a.elf)
    a.output.parent.mkdir(parents=True, exist_ok=True)
    # $readmemh word zero is the least-significant byte of the first 64-bit beat.
    a.output.write_text('@00000000\n' + '\n'.join(
        f'{int.from_bytes(packed[i:i+8], "little"):016x}'
        for i in range(0, CAPACITY, 8)) + '\n')
    receipt = {'source_base': '0x800a0000', 'capacity': CAPACITY,
               'signed_slot_bytes': len(slot), 'signature_verified': True,
               'runtime_elf_policy_verified': True,
               'slot_sha256': hashlib.sha256(slot).hexdigest(),
               'hex_sha256': hashlib.sha256(a.output.read_bytes()).hexdigest(),
               'stage1_trust_policy_configured': False, 'hardware_qualified': False}
    a.output.with_suffix('.receipt.json').write_text(json.dumps(receipt, indent=2)+'\n')
    print(json.dumps(receipt))

if __name__ == '__main__':
    main()
