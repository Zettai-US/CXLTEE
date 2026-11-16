#!/usr/bin/env python3
"""Independent HKDF/AES-GCM check of actual requester wire records.

Inputs contain only deterministic loopback fixture secrets, never live keys.
DSP0274 1.1.4 sections 10.20, 10.21; DSP0277 secured-message layout.
"""
import hashlib
import hmac
import json
import struct
import sys
from cryptography.hazmat.primitives.ciphers.aead import AESGCM


def expand(secret, label, length, digest):
    info = struct.pack("<H", length) + b"spdm1.1 " + label
    block = result = b""
    for i in range(1, (length + len(secret) - 1) // len(secret) + 1):
        block = hmac.new(secret, block + info + bytes([i]), digest).digest()
        result += block
    return result[:length]


def decode(record, secret, seq, sid, digest):
    assert len(record) >= 24
    assert record[:4] == struct.pack("<I", sid)
    assert struct.unpack_from("<H", record, 4)[0] == len(record) - 6
    key = expand(secret, b"key", 32, digest)
    salt = bytearray(expand(secret, b"iv", 12, digest))
    for i, value in enumerate(seq.to_bytes(8, "little")):
        salt[i] ^= value
    plain = AESGCM(key).decrypt(bytes(salt), record[6:], record[:6])
    size = struct.unpack_from("<H", plain)[0]
    assert size == 4 and len(plain) == 6
    return plain[2:]


def main(path):
    records = sessions = updates = 0
    pending = False
    for line in open(path, encoding="utf-8"):
        row = json.loads(line)
        if row.get("init"):
            assert not pending
            sid, tx, rx = row["session"], bytes.fromhex(row["tx"]), bytes.fromhex(row["rx"])
            digest = getattr(hashlib, "sha" + str(row["hash"]))
            txseq = rxseq = 0
            sessions += 1
            continue
        req = decode(bytes.fromhex(row["request"]), tx, txseq, sid, digest)
        txseq += 1
        version, code, op, tag = req
        assert version == 0x11
        if code == 0xe8:
            assert not pending and op == tag == 0
        else:
            assert code == 0xe9 and op in (1, 2, 3)
            assert pending == (op == 3)
            if op == 2:
                rx = expand(rx, b"traffic upd", len(rx), digest)
                rxseq = 0
        rsp = decode(bytes.fromhex(row["response"]), rx, rxseq, sid, digest)
        rxseq += 1
        assert rsp == bytes([version, code & 0x7f, op, tag])
        if code == 0xe9:
            pending = op != 3
            if pending:
                tx = expand(tx, b"traffic upd", len(tx), digest)
                txseq = 0
                updates += 1
        records += 2
    assert not pending and sessions == 2 and updates == 12 and records == 76
    print(f"Independent SHA256/SHA384 + AES-GCM oracle: {records} wire records, {updates} updates passed")


if __name__ == "__main__":
    main(sys.argv[1])
