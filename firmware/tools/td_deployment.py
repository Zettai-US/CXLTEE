#!/usr/bin/env python3
"""Generate signed-runtime TD policy and answer a fresh public time challenge.

Run time-response on the independent operator machine with an accurate UTC
clock. The FPGA host may relay public bytes; it must never hold this private
key. A response is a time assertion, not Intel attestation or GPU approval.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import time
from lab_authorization import (hex_bytes, private_key, public_key, public_bytes,
                               signature, uint64, write_new)

DOMAIN = b'CXLTEE signed boot time v1\0'


def configuration(path):
    c = json.loads(path.read_text())
    required = {'schema', 'trust_profile', 'tdinfo', 'epoch', 'challenge_seconds',
                'lease_seconds', 'minimum_evaluation', 'quote_versions',
                'time_authority_public_key', 'minimum_counter_hz',
                'maximum_counter_hz', 'max_roundtrip_seconds', 'max_age_seconds'}
    if set(c) != required or c['schema'] != 'CXLTEE_TD_DEPLOYMENT_V1':
        raise ValueError('unexpected/missing deployment fields or schema')
    lab = c['trust_profile'] == 'OPERATOR_APPROVED_LAB'
    if not lab and c['trust_profile'] != 'INTEL_PRODUCTION':
        raise ValueError('explicit trust profile required')
    tdinfo = hex_bytes(c['tdinfo'], 400)
    if struct.unpack_from('<Q', tdinfo)[0] & ~0xd8000000 or not any(tdinfo[16:64]):
        raise ValueError('unsupported TD attributes or empty MRTD')
    epoch = uint64(c['epoch'])
    low, high = (uint64(c[x]) for x in ('minimum_counter_hz', 'maximum_counter_hz'))
    if high < low:
        raise ValueError('inverted fitted-counter bounds')
    times = [uint64(c[x]) for x in ('challenge_seconds', 'lease_seconds',
                                   'max_roundtrip_seconds', 'max_age_seconds')]
    if max(times) > 3600 or max(times[:3]) > times[3]:
        raise ValueError('lifetimes must fit a boot-time anchor of at most one hour')
    challenge, lease, rtt, age = [uint64(v * low) for v in times]
    evaluation, versions = c['minimum_evaluation'], c['quote_versions']
    if type(evaluation) is not int or type(versions) is not int:
        raise ValueError('integer production policy fields required')
    if lab:
        if evaluation or versions:
            raise ValueError('lab policy cannot claim Intel evaluation or quote verification')
    elif not (0 < evaluation < 2**32 and versions and not versions & ~0x30):
        raise ValueError('production policy requires evaluation and quote v4/v5')
    key_path = path.parent / c['time_authority_public_key']
    point = public_bytes(public_key(key_path))
    version = 2 if lab else 1
    header = struct.pack('<IIIIQQQ', version, evaluation, versions, 0, epoch, challenge, lease)
    label = b'CXLTEE operator lab policy v1\0' if lab else b'CXLTEE TD policy v1\0'
    digest = hashlib.sha384(label + header + tdinfo).hexdigest()
    def array(b):
        return '{' + ','.join(str(x) for x in b) + '}'
    source = '#include "td_profile.h"\n'
    source += ('#ifndef CXLTEE_OPERATOR_LAB_PROFILE\n#error "Explicit lab build required"\n#endif\n'
               if lab else '#ifdef CXLTEE_OPERATOR_LAB_PROFILE\n#error "Production profile in lab build"\n#endif\n')
    source += 'const cxltee_td_deployment_t cxltee_td_deployment = {\n'
    source += f' .policy = {{.version={version},.minimum_evaluation={evaluation},.quote_versions={versions},\n'
    source += f'  .epoch=UINT64_C({epoch}),.challenge_ticks=UINT64_C({challenge}),.lease_ticks=UINT64_C({lease}),\n'
    source += f'  .tdinfo={array(tdinfo)}}},\n'
    source += f' .clock = {{.authority={array(point)},.minimum_hz=UINT64_C({low}),.maximum_hz=UINT64_C({high}),\n'
    source += f'  .max_roundtrip_ticks=UINT64_C({rtt}),.max_age_ticks=UINT64_C({age})}}\n}};\n'
    return source, digest


def time_response(request, key, runtime, policy):
    if len(request) != 136 or request[:8] != b'CTTIME01' or not any(request[8:40]):
        raise ValueError('invalid boot-time challenge')
    if request[40:88] != runtime or request[88:] != policy:
        raise ValueError('runtime/policy differs from independently approved deployment')
    body = request + struct.pack('<Q', uint64(int(time.time())))
    return body + signature(key, DOMAIN + body)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest='command', required=True)
    g = sub.add_parser('profile')
    g.add_argument('--config', type=Path, required=True)
    g.add_argument('--output', type=Path, required=True)
    t = sub.add_parser('time-response')
    t.add_argument('--request', type=Path, required=True)
    t.add_argument('--key', type=Path, required=True)
    t.add_argument('--runtime-sha384', required=True)
    t.add_argument('--policy-sha384', required=True)
    t.add_argument('--output', type=Path, required=True)
    a = p.parse_args()
    if a.command == 'profile':
        source, digest = configuration(a.config)
        write_new(a.output, source.encode(), 0o644)
        print(json.dumps({'policy_sha384': digest, 'source': str(a.output),
                          'physical_qualification': False}))
    else:
        response = time_response(a.request.read_bytes(), private_key(a.key),
                                 hex_bytes(a.runtime_sha384, 48), hex_bytes(a.policy_sha384, 48))
        write_new(a.output, response, 0o644)


if __name__ == '__main__':
    main()
