#!/usr/bin/env python3
"""Build the frozen 350 MHz Stage1 repair, with timing gates and no flashing."""
import datetime
import fcntl
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
SUPPORT = ROOT / 'scripts/stage1_dice'
PROJECT = ROOT / 'hardware_test_design'
REVISION = 'cxltyp2_ed_native_mmio'
OUT = ROOT / 'build/stage1-dice-6787p-20261110'
QUARTUS = Path(os.environ.get('QUARTUS_ROOTDIR_OVERRIDE', '/opt/altera_pro/25.1/quartus'))


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    manifest = json.loads((SUPPORT / 'source-manifest.json').read_text())

    def check_inputs():
        for name, expected in manifest.items():
            if digest(ROOT / name) != expected:
                raise RuntimeError('BUILD_INPUT_DRIFT ' + name)

    check_inputs()
    if '--check' in sys.argv:
        print(f'PASS: {len(manifest)} frozen inputs; revision {REVISION}')
        return 0

    lock = (ROOT / 'build/stage1-dice-build.lock').open('a')
    fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    OUT.mkdir(parents=True, exist_ok=False)
    scratch = Path(os.environ.get('CXLTEE_BUILD_TMP', '/tmp/cxltee-stage1-dice-20261110'))
    scratch.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, QUARTUS_ROOTDIR_OVERRIDE=str(QUARTUS), TMPDIR=str(scratch),
               CLOSURE_AUDIT_DIR=str(OUT / 'fitted-audit'))
    if 'LM_LICENSE_FILE' not in env:
        license_path = QUARTUS.parent / 'lic_qsim_24_any.dat'
        if license_path.is_file():
            env['LM_LICENSE_FILE'] = str(license_path)
    state = dict(status='RUNNING', pid=os.getpid(), source_root=str(ROOT),
                 revision=REVISION, started_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),
                 source_manifest_sha256=digest(SUPPORT / 'source-manifest.json'),
                 git_head=subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip(),
                 stages=[], auto_flash=False, board_stage1_verified=False, provisioning_complete=False)

    def save():
        state['updated_utc'] = datetime.datetime.now(datetime.timezone.utc).isoformat()
        tmp = OUT / 'state.tmp'
        tmp.write_text(json.dumps(state, indent=2) + '\n')
        tmp.replace(OUT / 'state.json')

    def run(name, argv):
        check_inputs()
        if shutil.disk_usage(ROOT).free < 2 * 1024**3:
            raise RuntimeError('Less than 2 GiB free for persistent build results')
        state['stage'] = name
        entry = dict(name=name, argv=list(map(str, argv)))
        state['stages'].append(entry)
        save()
        print('START ' + name, flush=True)
        with (OUT / (name + '.log')).open('w') as log:
            process = subprocess.Popen(entry['argv'], cwd=PROJECT, env=env, stdout=log,
                                       stderr=subprocess.STDOUT)
            entry['pid'] = process.pid
            save()
            entry['exit_code'] = process.wait()
        save()
        if entry['exit_code']:
            raise RuntimeError(f'{name} failed: exit {entry["exit_code"]}')
        check_inputs()
        print('PASS ' + name, flush=True)

    try:
        for stage in ['syn', 'fit', 'sta']:
            flags = [] if stage == 'sta' else ['--read_settings_files=on', '--write_settings_files=off']
            run(stage, [QUARTUS / 'bin' / ('quartus_' + stage), *flags, 'cxltyp2_ed', '-c', REVISION])
        spec = importlib.util.spec_from_file_location('stage1_timing', SUPPORT / 'timing.py')
        timing = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(timing)
        state['timing'] = timing.parse_timing(PROJECT / 'output_files/native_mmio' / (REVISION + '.sta.summary'))
        save()
        if not state['timing']['timing_met']:
            raise RuntimeError('Timing violations: assembly blocked')
        run('fitted-audit', [QUARTUS / 'bin/quartus_sta', '-t', SUPPORT / 'audit_fitted_dice_skew.tcl'])
        run('asm', [QUARTUS / 'bin/quartus_asm', '--read_settings_files=on', '--write_settings_files=off',
                    'cxltyp2_ed', '-c', REVISION])
        artifacts = OUT / 'artifacts'
        artifacts.mkdir()
        sof = artifacts / 'r5_350_stage1_dice.sof'
        rbf = sof.with_suffix('.rbf')
        shutil.copy2(PROJECT / 'output_files/native_mmio' / (REVISION + '.sof'), sof)
        run('convert', [QUARTUS / 'bin/quartus_pfg', '-c', sof, rbf])
        state['artifacts'] = {p.name: dict(size=p.stat().st_size, sha256=digest(p)) for p in [sof, rbf]}
        state['status'] = 'TIMING_CLOSED_PROVISIONING_PENDING'
    except Exception as error:
        state['status'] = 'FAILED'
        state['error'] = str(error)
    finally:
        save()
    print(json.dumps({k: v for k, v in state.items() if k in ['status', 'stage', 'error', 'artifacts']}), flush=True)
    return 0 if state['status'] == 'TIMING_CLOSED_PROVISIONING_PENDING' else 1


if __name__ == '__main__':
    sys.exit(main())
