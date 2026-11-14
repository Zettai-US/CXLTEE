#!/usr/bin/env python3
"""Public, reproducible AES-256-GCM primitive vectors; never deployment keys."""
import argparse
import hashlib
import json
from pathlib import Path
from cryptography.hazmat.primitives.ciphers.aead import AESGCM

p = argparse.ArgumentParser()
p.add_argument('output', type=Path)
a = p.parse_args()
a.output.mkdir(parents=True, exist_ok=False)
key = bytes(range(32))
manifest = []
for index, n in enumerate((256, 1024, 4096, 16384, 65536)):
    for aad_len in (0, 128):
        case = a.output / f'n{n}-a{aad_len}'
        case.mkdir()
        iv = b'BENCHGCM' + (index * 2 + bool(aad_len)).to_bytes(4, 'big')
        plain = bytes((i * 13 + 7) % 256 for i in range(n))
        aad = bytes((i * 11 + 3) % 256 for i in range(aad_len))
        sealed = AESGCM(key).encrypt(iv, plain, aad)
        contents = dict(key=key, iv=iv, plain=plain, aad=aad, cipher=sealed[:-16], tag=sealed[-16:])
        for name, data in contents.items():
            (case / (name + '.bin')).write_bytes(data)
        manifest.append(dict(case=case.name, bytes=n, aad_bytes=aad_len,
                             sha256={k: hashlib.sha256(v).hexdigest() for k, v in contents.items()}))
(a.output / 'manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')
