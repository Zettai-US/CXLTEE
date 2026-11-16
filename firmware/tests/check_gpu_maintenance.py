#!/usr/bin/env python3
"""Real C maintenance endpoints, synthetic admission/GPU, bounded socket transport."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys
from check_runtime_control_flow import SOURCES, FLAGS, FIRMWARE, run
from check_rv64_enroll import build_capture

EXTRA = [*SOURCES, FIRMWARE / 'runtime/kat_gpu_maintenance.c']
OPTIONS = [*FLAGS, '-DTD_RUNTIME_MAINTENANCE_TEST', '-pthread']

def execute(out, library):
    cases = []
    def inspect(lib, version, body):
        count = lib.runtime_maintenance_assertions()
        assert count > 4000
        cases.append({'quote_version': version, 'body_type': body, 'assertions': count})
    library = library or build_capture(out, EXTRA, OPTIONS)
    run(out, library, inspect)
    result = {'scope': 'AUTHENTICATED_SOFTWARE_MAINTENANCE_RELAY', 'cases': cases,
              'physical_fpga': False, 'physical_gpu': False, 'full_cc_on_e2e': False}
    (out / 'maintenance-result.json').write_text(json.dumps(result, indent=2)+'\n')
    print(json.dumps(result), flush=True)

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--sanitize', action='store_true')
    parser.add_argument('--library', type=Path)
    args = parser.parse_args()
    out = args.output.resolve(); out.mkdir(parents=True, exist_ok=True)
    if args.sanitize:
        lib = build_capture(out, EXTRA, OPTIONS+['-fsanitize=address,undefined',
            '-fno-sanitize-recover=all', '-fno-omit-frame-pointer'])
        env = os.environ.copy()
        env['LD_PRELOAD'] = subprocess.check_output(['cc','-print-file-name=libasan.so'],text=True).strip()
        env['ASAN_OPTIONS']='detect_leaks=0:abort_on_error=1'
        env['UBSAN_OPTIONS']='halt_on_error=1'
        env['PYTHONMALLOC']='malloc'
        subprocess.run([sys.executable,__file__,'--output',str(out),'--library',str(lib)],env=env,check=True,timeout=120)
    else:
        execute(out,args.library)
