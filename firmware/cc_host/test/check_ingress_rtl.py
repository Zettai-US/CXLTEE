#!/usr/bin/env python3
"""Feed the actual C TD ingress record into the existing FPGA RTL testbench.

All keys/identities are synthetic test data. Existing lifecycle tests replay
the same immutable fixture under explicit test resets; this is not live nonce
allocation, board execution, or a GPU authentication receipt.
"""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import shutil
from cryptography.hazmat.primitives.ciphers.aead import AESGCM

ROOT = Path(__file__).resolve().parents[3]

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--vector', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    args = parser.parse_args()
    out = args.output.resolve()
    out.mkdir(parents=True, exist_ok=False)
    data = args.vector.read_bytes()
    assert len(data) == 8532
    key, record, plain = data[52:84], data[84:4436], data[4436:]
    assert AESGCM(key).decrypt(record[60:72], record[128:4240], record[:128]) == plain
    fixtures = out / 'fixtures'
    expected = {}
    for label, index in [('', 0), ('case0', 0), ('case1', 1), ('case2', 2)]:
        dest = fixtures / label
        dest.mkdir(parents=True, exist_ok=True)
        # Explicit public TEST GPU key/nonce. No actual RM/CE allocation here.
        k2 = bytes(range(32))
        nonce = bytes.fromhex('c0c1c2c3c4c5c6c7') + (index + 1).to_bytes(4, 'big')
        native = AESGCM(k2).encrypt(nonce, plain, None)
        (dest / 'record.hex').write_text(''.join(f'{int.from_bytes(record[i:i+8], "little"):016x}\n' for i in range(0, 4352, 8)))
        words = [int.from_bytes(native[i+j:i+j+8], 'big') for i in range(0, len(native), 16) for j in (8, 0)]
        (dest / 'expected.hex').write_text(''.join(f'{v:016x}\n' for v in words))
        (dest / 'config.hex').write_text('\n'.join([record[:128].hex(), key.hex(), k2.hex(), nonce.hex()])+'\n')
        expected[label] = native
    spec = importlib.util.spec_from_file_location('native_acceptance', ROOT / 'scripts/run_gpu_native_sim.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    checks = module.Acceptance(out, 2)
    top = 'tb_cxltee_cxltc001_native'
    executable = checks.build_bench(shutil.which('verilator'), top, module.BENCHES[top])
    log = checks.run('td-ingress-through-rtl', [str(executable), f'+FIXTURES={fixtures}',
                     f'+OUTPUT={out}', '+SEED=42'], timeout=120)
    assert 'PASS CXLTC001' in log
    for label, filename in [('', 'actual_cxltc.bin')] + [(f'case{i}', f'actual_cxltc_{i}.bin') for i in range(3)]:
        assert (out / filename).read_bytes() == expected[label]
    inputs = [args.vector, Path(__file__), ROOT / 'scripts/run_gpu_native_sim.py']
    inputs += [module.RTL / p for p in module.BENCHES[top]]
    inputs += [module.RTL / 'tb' / (top + '.sv')]
    result = {'status': 'C_TD_INGRESS_THROUGH_RTL_MATCHES_AESGCM',
              'physical_fpga': False, 'physical_gpu': False, 'synthetic_identity': True,
              'same_immutable_test_record_replayed': True,
              'source_sha256': {str(p): hashlib.sha256(p.read_bytes()).hexdigest() for p in inputs}}
    (out / 'result.json').write_text(json.dumps(result, indent=2)+'\n')
    print(json.dumps({k:v for k,v in result.items() if k!='source_sha256'}))

if __name__ == '__main__':
    main()
