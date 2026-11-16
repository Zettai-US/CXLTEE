#!/usr/bin/env python3
"""Independent operator service for one explicitly approved lab TD bootstrap.

Private time/operator keys stay on this machine. The relay command must use
the operator's pinned, controlled TD guest connection. It is NOT Intel quote
verification. Runtime/policy are independently approved, never learned from
the requesting host. Only two fresh public challenges are signed per process.
The connection stays open afterward until the operator ends the experiment.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import selectors
import signal
import struct
import subprocess
import time

from lab_authorization import body_for, hex_bytes, private_key, signature, AUTH
from td_deployment import configuration, time_response


def decode(packet, kind, sequence):
    expected = 136 if kind == 1 else 345
    if len(packet) != 24 + expected or packet[:8] != b'CTAU0001':
        raise ValueError('invalid public challenge envelope')
    k, n, seq = struct.unpack_from('<IIQ', packet, 8)
    if (k, n) != (kind, expected) or not seq or (sequence is not None and seq != sequence + 1):
        raise ValueError('unexpected challenge order, kind, sequence or length')
    return seq, packet[24:]


def td_challenge(body):
    if len(body) != 345:
        raise ValueError('invalid TD challenge length')
    from cryptography.hazmat.primitives.asymmetric import ec
    ec.EllipticCurvePublicKey.from_encoded_point(ec.SECP384R1(), bytes(body[248:345]))
    return {'schema': 'CXLTEE_OPERATOR_LAB_CHALLENGE_V1',
        'generation': struct.unpack_from('<Q', body)[0],
        'nonce': body[8:40].hex(), 'policy_digest': body[40:88].hex(),
        'fpga_identity': body[88:136].hex(), 'reportdata': body[136:200].hex(),
        'channel_binding': body[200:248].hex(), 'endpoint_public_key': body[248:345].hex()}


def answer(packet, kind, previous, runtime, policy, config, time_key, operator_key):
    seq, body = decode(packet, kind, previous)
    if kind == 1:
        payload = time_response(body, time_key, runtime, policy)
    elif kind == 2:
        now = int(time.time())
        c = td_challenge(body)
        payload = body_for(c, policy, runtime, bytes.fromhex(c['endpoint_public_key']),
                           now - 30, now + min(1800, config['lease_seconds']), config['epoch'])
        payload += signature(operator_key, AUTH + payload)
    else:
        raise ValueError('unknown authorization kind')
    return seq, b'CTAU0001' + struct.pack('<IIQ', kind, len(payload), seq) + payload


def exact(fd, count, timeout):
    result = bytearray()
    deadline = time.monotonic() + timeout
    with selectors.DefaultSelector() as wait:
        wait.register(fd, selectors.EVENT_READ)
        while len(result) < count:
            remaining = deadline - time.monotonic()
            if remaining <= 0 or not wait.select(remaining):
                raise TimeoutError('public challenge relay timed out')
            data = os.read(fd, count - len(result))
            if not data:
                raise EOFError('public relay closed')
            result += data
    return bytes(result)


def main():
    def stop(signum, frame):
        raise SystemExit(128 + signum)
    signal.signal(signal.SIGTERM, stop)
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--deployment', type=Path, required=True)
    parser.add_argument('--runtime-sha384', required=True)
    parser.add_argument('--time-key', type=Path, required=True)
    parser.add_argument('--operator-key', type=Path, required=True)
    parser.add_argument('--relay-command', type=Path, required=True, help='JSON argv, executed without a shell')
    parser.add_argument('--audit', type=Path, required=True)
    parser.add_argument('--operator-controls-guest', action='store_true', required=True)
    args = parser.parse_args()
    _, digest = configuration(args.deployment)
    config = json.loads(args.deployment.read_text())
    if config['trust_profile'] != 'OPERATOR_APPROVED_LAB':
        parser.error('lab trust profile required')
    runtime, policy = hex_bytes(args.runtime_sha384, 48), bytes.fromhex(digest)
    time_key, operator_key = private_key(args.time_key), private_key(args.operator_key)
    # Catch a misconfigured signing service before opening the guest channel.
    from lab_authorization import public_bytes, public_key
    authority = public_key(args.deployment.parent / config['time_authority_public_key'])
    if public_bytes(authority) != public_bytes(time_key.public_key()):
        parser.error('time key differs from signed deployment')
    command = json.loads(args.relay_command.read_text())
    if not isinstance(command, list) or not command or any(not isinstance(s, str) or '\0' in s for s in command):
        parser.error('relay command must be a nonempty argv array')
    audit = os.open(args.audit, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
    process = subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    try:
        with os.fdopen(audit, 'w', buffering=1) as log:
            log.write(json.dumps({'event': 'LAB_AUTHORITY_STARTED', 'intel_td_attestation': False,
                'operator_controls_guest': True, 'runtime_sha384': runtime.hex(),
                'td_policy_sha384': policy.hex(), 'provisioning_complete': False}) + '\n')
            sequence = None
            for kind in (1, 2):
                size, = struct.unpack('<I', exact(process.stdout.fileno(), 4, 600))
                if size != (160 if kind == 1 else 369):
                    raise ValueError('unexpected public request size')
                request = exact(process.stdout.fileno(), size, 10)
                sequence, reply = answer(request, kind, sequence, runtime, policy, config, time_key, operator_key)
                process.stdin.write(struct.pack('<I', len(reply)) + reply)
                process.stdin.flush()
                log.write(json.dumps({'event': 'PUBLIC_CHALLENGE_SIGNED', 'kind': kind, 'sequence': sequence,
                    'request_sha384': hashlib.sha384(request).hexdigest(),
                    'reply_sha384': hashlib.sha384(reply).hexdigest(),
                    'physical_acceptance_proven': False}) + '\n')
            # Keep the operator descriptor alive; unexpected third request is
            # terminal rather than signing an unapproved replacement session.
            extra = exact(process.stdout.fileno(), 1, 3600)
            if extra:
                raise ValueError('unexpected additional authorization request')
    finally:
        process.stdin.close()
        process.terminate()
        try:
            process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()


if __name__ == '__main__':
    main()
