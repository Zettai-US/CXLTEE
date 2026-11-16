#!/usr/bin/env python3
"""Executable native MMIO protocol and actual RV64-wrapper hook acceptance.

No hardware/device/network operations. DigitalTop is a pin-compatible stub;
coherent trusted-admission proof states are modeled in the hook test. This is
not Rocket instruction execution, secure provisioning, vendor-IP or FPGA proof.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import time

ROOT = Path(__file__).resolve().parents[1]
RTL = ROOT / 'hardware_test_design/common/rv64'


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--jobs', type=int, default=2)
    args = parser.parse_args()
    out = args.output.resolve()
    if out.exists() or not 1 <= args.jobs <= 8:
        parser.error('output must be new and jobs in 1..8')
    out.mkdir(parents=True)
    sources = sorted(set(RTL.glob('*.sv')) | {
        RTL / 'tb/tb_cxltee_native_mmio_axi.sv', RTL / 'tb/tb_rv64_native_mmio_hook.sv',
        RTL / 'tb/digital_top_blackbox_stub.sv', RTL / 'stage0.hex',
        ROOT / 'scripts/check_native_board_wiring.py',
        ROOT / 'scripts/run_cxltee_security_rtl_tests.py', Path(__file__).resolve()})
    receipt = {'status': 'RUNNING', 'scope': 'AXI_PROTOCOL_AND_ACTUAL_RV64_MMIO_HOOK_SIMULATION',
               'models': ['DigitalTop AXI master stimulus', 'runtime/root/GPU authorization prerequisites'],
               'retained': ['actual RV64 decoder and AXI response mux', 'real native CSR controller',
                            'real trust/evidence module assertions enabled'],
               'absent': ['Rocket instruction execution', 'production attestation/key delegation',
                          'vendor CXL/DDR runtime', 'physical FPGA/fit/timing'],
               'fixture_boundary': 'Hook models coherent locked measurement/debug evidence and valid epoch; '
                   'runtime_evidence_current is derived, not forced. Required invariant at '
                   'cxltee_stage1_evidence.sv:183 retains validity/error/epoch checks.',
               'started_utc': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
               'sources': {str(p.relative_to(ROOT)): digest(p) for p in sources}, 'commands': []}
    def save():
        (out / 'rtl-receipt.json').write_text(json.dumps(receipt, indent=2) + '\n')
    def run(name, command, expected=0, marker=None, cwd=ROOT):
        env = dict(os.environ, CCACHE_DISABLE='1')
        log = out / (name + '.log')
        with log.open('w') as handle:
            result = subprocess.run(command, cwd=cwd, env=env, stdout=handle,
                                    stderr=subprocess.STDOUT, timeout=300)
        receipt['commands'].append({'name': name, 'argv': list(map(str, command)),
                                    'cwd': str(cwd), 'returncode': result.returncode})
        save()
        content = log.read_text()
        if result.returncode != expected or marker and marker not in content:
            raise RuntimeError(f'{name}: returncode={result.returncode}; see {log}')
        print(f'{name}: PASS', flush=True)
    def build(top, name, overrides=()):
        build_dir = out / 'build' / name
        build_dir.mkdir(parents=True)
        command = ['verilator', '--binary', '--timing', '--assert', '-Wno-fatal', '-j', str(args.jobs),
                   '--top-module', top, '--Mdir', str(build_dir), '-y', str(RTL)]
        if top == 'tb_rv64_native_mmio_hook':
            command += [str(RTL / 'cxltee_rocket_security_island.sv'),
                        str(RTL / 'tb/digital_top_blackbox_stub.sv')]
            if not overrides:
                command += [str(RTL / 'rv64_cxl_top.sv')]
        command += list(map(str, overrides)) + [str(RTL / 'tb' / (top + '.sv'))]
        run(name + '-build', command)
        return str(build_dir / ('V' + top))
    save()
    try:
        run('tool-verilator', ['verilator', '--version'])
        run('wiring', ['python3', str(ROOT / 'scripts/check_native_board_wiring.py'), '--self-test'])
        run('reset-audit', ['python3', str(ROOT / 'tests/gpu_native_board_sim/test_reset_audit.py')])
        exe = build('tb_cxltee_native_mmio_axi', 'adapter')
        run('adapter-run', [exe], marker='NATIVE_MMIO_AXI_PASS')
        exe = build('tb_cxltee_native_mmio_axi', 'adapter-default-off', ['-GTEST_ENABLE=0'])
        run('adapter-default-off-run', [exe], marker='NATIVE_MMIO_DISABLED_PASS')
        exe = build('tb_rv64_native_mmio_hook', 'hook')
        run('hook-run', [exe], marker='RV64_NATIVE_MMIO_HOOK_PASS', cwd=RTL.parent)
        # Disable only the copied wrapper hook. A named executable checker
        # failure is mandatory: build failure is never mutation evidence.
        mutation = out / 'rv64_cxl_top.sv'
        source = (RTL / 'rv64_cxl_top.sv').read_text()
        anchor = 'cxltee_native_mmio_axi #(.ENABLE(NATIVE_MMIO_ENABLE))'
        if source.count(anchor) != 1:
            raise RuntimeError('native wrapper mutation anchor changed')
        mutation.write_text(source.replace(anchor, 'cxltee_native_mmio_axi #(.ENABLE(1\'b0))'))
        exe = build('tb_rv64_native_mmio_hook', 'hook-disabled-mutation', [mutation])
        run('hook-disabled-mutation-run', [exe], expected=-6,
            marker='write response/id mismatch', cwd=RTL.parent)
        lease_mutation = out / 'writer-blocks-lease.sv'
        anchor = 'keys_ready && lease_ready && command_word[2]'
        if source.count(anchor) != 1:
            raise RuntimeError('lease readiness mutation anchor changed')
        lease_mutation.write_text(source.replace(anchor,
            'keys_ready && commit_ready && command_word[2]'))
        exe = build('tb_rv64_native_mmio_hook', 'writer-blocks-lease', [lease_mutation])
        run('writer-blocks-lease-run', [exe], expected=-6,
            marker='busy data writer suppressed available lease control', cwd=RTL.parent)
        if any(digest(p) != receipt['sources'][str(p.relative_to(ROOT))] for p in sources):
            raise RuntimeError('source identity changed during acceptance')
        receipt['status'] = 'PASS'
    except Exception as error:
        receipt['status'] = 'FAIL'
        receipt['error'] = str(error)
        raise
    finally:
        receipt['finished_utc'] = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
        save()
    print(out / 'rtl-receipt.json')


if __name__ == '__main__':
    main()
