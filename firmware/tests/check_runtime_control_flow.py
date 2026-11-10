#!/usr/bin/env python3
"""Real enrollment + runtime phase union + modeled GPU, hosted software only."""
import argparse
import ctypes as ct
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
FIRMWARE=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(FIRMWARE/'td_verifier/test'))
sys.path.insert(0,str(FIRMWARE/'cc_host/test'))
from check_rv64_enroll import generate,build_capture
from check_rm_kdf import LABELS,expand
SOURCES=[FIRMWARE/'runtime/control_state.c',FIRMWARE/'runtime/kat_control_flow.c',FIRMWARE/'cc_host/test/plat_loopback.c']
FLAGS=['-DTD_RUNTIME_TEST_STORAGE','-I'+str(FIRMWARE/'runtime'),'-I'+str(FIRMWARE/'cc_host/test')]
def run(out,library=None,after_scenario=None):
    cases=[];vectors=[]
    def hook(lib,version,body):
        records=[]
        TRACE=ct.CFUNCTYPE(None,ct.c_void_p,ct.c_size_t,ct.c_void_p,ct.c_size_t,ct.c_int)
        def record(req,n,rsp,m,status):
            assert status==0
            records.append((ct.string_at(req,n),ct.string_at(rsp,m)))
        callback=TRACE(record);lib.runtime_control_trace.argtypes=[TRACE];lib.runtime_control_trace(callback)
        count=lib.runtime_control_test_run();assert count>0
        master=ct.create_string_buffer(32);ids=(ct.c_uint32*13)();keys=ct.create_string_buffer(13*32);public=ct.create_string_buffer(97)
        lib.runtime_control_material.argtypes=[ct.c_void_p,ct.c_void_p,ct.c_void_p,ct.c_void_p]
        lib.runtime_control_material(master,ids,keys,public)
        assert len(records)>5 and set(ids)==set(LABELS)
        for i,ident in enumerate(ids):assert keys.raw[32*i:32*(i+1)]==expand(master.raw,LABELS[ident])
        vectors.append((records,tuple(ids),keys.raw,public.raw))
        cases.append({'version':version,'body':body,'assertions':count})
        if after_scenario:after_scenario(lib,version,body)
    generate(out,hook,SOURCES,FLAGS,library)
    arrays={};declarations=[]
    def array(data):
        if data not in arrays:
            name='gpu_vector_'+str(len(arrays));arrays[data]=name
            declarations.append('static const uint8_t '+name+'[]={'+','.join(str(x) for x in data)+'};\n')
        return arrays[data]
    tables=[];entries=[]
    for i,(records,ids,keys,public) in enumerate(vectors):
        rows=['{'+f'{array(a)},{array(b)},{len(a)},{len(b)}'+'}' for a,b in records]
        tables.append(f'static const gpu_message_t gpu_messages_{i}[]={{'+','.join(rows)+'};\n')
        tables.append(f'static const uint32_t gpu_ids_{i}[]={{'+','.join(str(x) for x in ids)+'};\n')
        entries.append('{'+f'gpu_messages_{i},{len(records)},gpu_ids_{i},{array(keys)},{array(public)}'+'}')
    header='/* TEST ONLY: synthetic encrypted relay and independently checked TEST keys. */\n'+''.join(declarations)+''.join(tables)
    header+='static const gpu_scenario_t GPU_SCENARIOS[]={'+','.join(entries)+'};\n';(out/'gpu_vectors.h').write_text(header)
    result={'scope':'HOSTED_RUNTIME_STORAGE_AND_CONTROL','cases':cases,'independent_global_key_checks':39,
            'gpu_records':[len(x[0]) for x in vectors],'gpu_vectors_sha256':hashlib.sha256(header.encode()).hexdigest(),
            'production_identity':False,'gpu_measurement_policy_tested':False,'physical_execution':False}
    (out/'result.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result),flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--output',type=Path,required=True);p.add_argument('--sanitize',action='store_true');p.add_argument('--library',type=Path)
    args=p.parse_args();out=args.output.resolve();out.mkdir(parents=True,exist_ok=True)
    if args.sanitize:
        lib=build_capture(out,SOURCES,FLAGS+['-fsanitize=address,undefined','-fno-sanitize-recover=all','-fno-omit-frame-pointer'])
        env=os.environ.copy();env['LD_PRELOAD']=subprocess.check_output(['cc','-print-file-name=libasan.so'],text=True).strip()
        env['ASAN_OPTIONS']='detect_leaks=0:abort_on_error=1';env['UBSAN_OPTIONS']='halt_on_error=1';env['PYTHONMALLOC']='malloc'
        subprocess.run([sys.executable,__file__,'--output',str(out),'--library',str(lib)],env=env,check=True)
    else:run(out,args.library)
