#!/usr/bin/env python3
"""Independent public relay framing/binding/signature regression (TEST keys)."""
import hashlib
from pathlib import Path
import struct
import sys
import time
from cryptography.hazmat.primitives.asymmetric import ec
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from td_authority_service import answer, decode, td_challenge
from lab_authorization import public_bytes, verify_authorization, verify_signature
from td_deployment import DOMAIN

checks = 0
def rejects(fn):
    global checks
    try:
        fn()
    except ValueError:
        checks += 1
    else:
        raise AssertionError('malformed public request was accepted')


def main():
    global checks
    time_key, operator, endpoint = [ec.generate_private_key(ec.SECP384R1()) for _ in range(3)]
    runtime, policy, channel, nonce = b'R' * 48, b'P' * 48, b'C' * 48, b'N' * 32
    point = public_bytes(endpoint.public_key())
    report = hashlib.sha512(b'CXLTEE TD channel quote v1\0' + policy + runtime + channel + nonce +
                            struct.pack('<Q', 7) + point).digest()
    request = b'CTTIME01' + nonce + runtime + policy
    packet = b'CTAU0001' + struct.pack('<IIQ', 1, 136, 13) + request
    config = {'lease_seconds': 30, 'epoch': 4}
    seq, reply = answer(packet, 1, None, runtime, policy, config, time_key, operator)
    assert seq == 13 and len(reply) == 264 and reply[24:160] == request
    assert abs(struct.unpack_from('<Q', reply, 160)[0] - int(time.time())) < 2
    verify_signature(time_key.public_key(), reply[168:], DOMAIN + reply[24:168])
    checks += 3
    body = struct.pack('<Q', 7) + nonce + policy + runtime + report + channel + point
    td = b'CTAU0001' + struct.pack('<IIQ', 2, 345, 14) + body
    seq, reply = answer(td, 2, seq, runtime, policy, config, time_key, operator)
    assert seq == 14 and len(reply) == 232 and reply[40:104] == report
    verdict = verify_authorization(reply[24:], operator.public_key())
    assert not verdict['intel_td_attestation'] and verdict['policy_epoch'] == 4
    checks += 2
    for length in range(len(td)):
        rejects(lambda length=length: decode(td[:length], 2, 13))
    for offset in range(24):
        changed = bytearray(td); changed[offset] ^= 1
        rejects(lambda changed=changed: decode(changed, 2, 13))
    for offset in (24, 32, 64, 112, 160, 224, 272, 300):
        changed = bytearray(td); changed[offset] ^= 1
        rejects(lambda changed=changed: answer(changed, 2, 13, runtime, policy, config, time_key, operator))
    rejects(lambda: answer(td, 2, 14, runtime, policy, config, time_key, operator))
    rejects(lambda: answer(packet, 1, None, b'X' * 48, policy, config, time_key, operator))
    rejects(lambda: answer(packet, 1, None, runtime, b'X' * 48, config, time_key, operator))
    rejects(lambda: td_challenge(body[:-1]))
    print(f'Public authority service: {checks} checks PASS; TEST signatures/bindings, no hardware acceptance claim')


if __name__ == '__main__':
    main()
