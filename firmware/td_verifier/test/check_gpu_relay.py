#!/usr/bin/env python3
"""Full synthetic enrollment followed by actual encrypted relay endpoints.

TEST contexts are snapshotted/restored to isolate faults efficiently. Such
nonce/key reuse is confined to this test and must never enter deployment.
"""
import argparse
import json
import os
import subprocess
import sys
from pathlib import Path
from check_rv64_enroll import generate,build_capture,ROOT,FIRMWARE,INCLUDES

SOURCES=[ROOT/'test/relay_fixture.c',FIRMWARE/'cc_host/test/plat_loopback.c']
FLAGS=['-I'+str(FIRMWARE/'cc_host/test')]

def run(out,library=None):
    results=[]
    def hook(lib,version,body):
        count=lib.relay_test_run()
        assert count>0
        results.append({'quote_version':version,'body_type':body,'assertions':count})
    generate(out,hook,SOURCES,FLAGS,library)
    result={'scope':'HOSTED_SYNTHETIC_ENROLLMENT_AND_MODELED_GPU', 'cases':results,
            'production_identity':False,'live_rm':False,'physical_zero_bounce':False}
    (out/'relay-results.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result),flush=True)

def configuration_checks(out):
    results=[]
    for macro,expected in [('CC_SESSION_MAX_MSG=8192','GPU payload exceeds descriptor storage'),
                           ('CC_SESSION_MAX_MSG=1024','Requester scratch too small'),
                           ('CC_RESPONDER_MAX_MSG=1024','Responder scratch too small')]:
        check=subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror',*INCLUDES,'-D'+macro,
                              '-fsyntax-only',str(ROOT/'src/td_gpu_relay.c')],text=True,capture_output=True)
        assert check.returncode and expected in check.stderr
        results.append({'macro':macro,'status':'REJECTED_AT_COMPILE_TIME','diagnostic':expected})
    (out/'configuration-checks.json').write_text(json.dumps(results,indent=2)+'\n')

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--output',type=Path,default=ROOT/'build-relay')
    parser.add_argument('--sanitize',action='store_true');parser.add_argument('--library',type=Path)
    args=parser.parse_args();out=args.output.resolve();out.mkdir(parents=True,exist_ok=True)
    if not args.library:configuration_checks(out)
    if args.sanitize:
        lib=build_capture(out,SOURCES,FLAGS+['-fsanitize=address,undefined','-fno-sanitize-recover=all','-fno-omit-frame-pointer'])
        env=os.environ.copy();env['LD_PRELOAD']=subprocess.check_output(['cc','-print-file-name=libasan.so'],text=True).strip()
        env['ASAN_OPTIONS']='detect_leaks=0:abort_on_error=1';env['UBSAN_OPTIONS']='halt_on_error=1';env['PYTHONMALLOC']='malloc'
        subprocess.run([sys.executable,str(Path(__file__).resolve()),'--output',str(out),'--library',str(lib)],env=env,check=True)
    else:run(out,args.library)
