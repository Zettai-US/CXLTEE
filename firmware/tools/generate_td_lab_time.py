#!/usr/bin/env python3
"""Emit the explicit operator-trusted VM clock policy, never production time."""
import argparse
import hashlib
import json
from pathlib import Path
from td_deployment import configuration
from lab_authorization import public_bytes, public_key, write_new


def generate(deployment, clock_path):
    _, policy_digest = configuration(deployment)
    config = json.loads(deployment.read_text())
    clock = json.loads(clock_path.read_text())
    fields = {'schema', 'operator_controls_vm_clock', 'minimum_counter_hz',
              'maximum_counter_hz', 'max_roundtrip_ms', 'max_age_seconds'}
    if set(clock) != fields or clock['schema'] != 'CXLTEE_OPERATOR_VM_CLOCK_V1':
        raise ValueError('explicit, complete operator VM clock policy required')
    if config['trust_profile'] != 'OPERATOR_APPROVED_LAB' or clock['operator_controls_vm_clock'] is not True:
        raise ValueError('operator trust of VM clock must be explicitly approved; not production time')
    lo, hi, rtt, age = [clock[x] for x in ('minimum_counter_hz', 'maximum_counter_hz',
                                          'max_roundtrip_ms', 'max_age_seconds')]
    if any(type(v) is not int for v in (lo, hi, rtt, age)):
        raise ValueError('clock bounds must be integers')
    if not 500000000 <= lo <= hi <= 2000000000 or not 0 < rtt <= 10000 or not 0 < age <= 3600:
        raise ValueError('clock bounds out of range')
    if rtt > config['max_roundtrip_seconds'] * 1000 or age > config['max_age_seconds'] or rtt > age * 1000:
        raise ValueError('TD time limits exceed the signed FPGA policy')
    if not 0 < config['minimum_counter_hz'] <= 1000000000:
        raise ValueError('unsupported admission tick unit')
    authority = public_bytes(public_key(deployment.parent / config['time_authority_public_key']))
    source = '#include "td_lab_time.h"\nconst td_lab_time_policy_t cxltee_td_lab_time_policy={\n'
    source += ' .authority={' + ','.join(map(str, authority)) + '},\n'
    source += f' .minimum_hz=UINT64_C({lo}),.maximum_hz=UINT64_C({hi}),\n'
    source += f' .admission_tick_hz=UINT64_C({config["minimum_counter_hz"]}),\n'
    source += f' .max_roundtrip_ms={rtt},.max_age_seconds={age},.operator_controls_vm_clock=1\n}};\n'
    receipt = {'status': 'LAB_VM_CLOCK_POLICY_PREPARED_NOT_QUALIFIED',
        'operator_controls_vm_clock': True, 'intel_td_attestation': False,
        'production_trusted_td_clock': False, 'td_policy_sha384': policy_digest,
        'source_sha256': hashlib.sha256(source.encode()).hexdigest(),
        'assumptions': ['operator controls guest monotonic clock configuration/rate',
                        'no malicious rate changes or VM suspension during a session',
                        'independent operator UTC assertion accurate within one second',
                        'FPGA enforces expiry independently with its private hardware counter']}
    return source, receipt


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--deployment', type=Path, required=True)
    parser.add_argument('--vm-clock', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    source, receipt = generate(args.deployment, args.vm_clock)
    write_new(args.output, source.encode(), 0o644)
    print(json.dumps(receipt, indent=2))


if __name__ == '__main__':
    main()
