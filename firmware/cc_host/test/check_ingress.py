#!/usr/bin/env python3
"""Independent HKDF/AES-GCM oracle over synthetic C handshake output only."""
import json
from pathlib import Path
import struct
import sys
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.ciphers.aead import AESGCM
from cryptography.hazmat.primitives.kdf.hkdf import HKDFExpand

p = Path(sys.argv[1])
v = p.read_bytes()
assert len(v) == 48 + 4 + 32 + 4352 + 4096
exporter, sid, key = v[:48], v[48:52], v[52:84]
record, plain = v[84:4436], v[4436:]
header = record[:128]
info = b'CXLTEE native ingress record v1\0' + sid + struct.pack('<Q', 1) + header
expected = HKDFExpand(hashes.SHA384(), 32, info).derive(exporter)
assert expected == key
assert AESGCM(expected).encrypt(header[60:72], plain, header) == record[128:4240]
assert record[4240:] == bytes(112)
assert AESGCM(expected).decrypt(header[60:72], record[128:4240], header) == plain
print(json.dumps({'status': 'INDEPENDENT_HKDF_AESGCM_MATCH', 'synthetic_identity': True,
                  'physical_fpga': False, 'physical_gpu': False}))
