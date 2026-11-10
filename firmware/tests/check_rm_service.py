#!/usr/bin/env python3
"""Complete synthetic TD admission, modeled GPU, real encrypted RM endpoints."""
import argparse
import ctypes as ct
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
from check_runtime_control_flow import SOURCES, FLAGS, FIRMWARE, run as control_run
from check_rv64_enroll import build_capture
from check_rm_kdf import LABELS, expand
EXTRA=[*SOURCES,FIRMWARE/'runtime/kat_rm_service.c',
       FIRMWARE/'runtime/native_rm_binding.c',FIRMWARE/'runtime/native_control.c',
       FIRMWARE/'runtime/producer_key.c',FIRMWARE/'runtime/native_rm_reservation.c']
OPTIONS=[*FLAGS,'-DTD_RUNTIME_RM_TEST']
def run(out,library):
    cases=[];vectors=[]
    def hook(lib,version,body):
        count=lib.runtime_rm_assertions();assert count>100
        master=ct.create_string_buffer(32);ids=(ct.c_uint32*13)();keys=ct.create_string_buffer(416);pub=ct.create_string_buffer(97)
        lib.runtime_control_material.argtypes=[ct.c_void_p]*4;lib.runtime_control_material(master,ids,keys,pub)
        material=ct.create_string_buffer(640);lib.runtime_rm_material.argtypes=[ct.c_void_p];lib.runtime_rm_material(material)
        expected=b''.join(expand(master.raw,LABELS[i]) for i in ids)
        expected+=expand(hashlib.sha256(expand(master.raw,LABELS[0])).digest(),LABELS[0])
        seed=expand(master.raw,b'ce_channel')
        for _ in range(3):
            expected+=expand(seed,b'update_key1')+expand(seed,b'update_key2')
            seed=expand(seed,b'update_keyseeed')
        assert material.raw==expected
        lib.runtime_rm_vectors.argtypes=[ct.c_uint,ct.c_void_p,ct.c_void_p]
        request=ct.create_string_buffer(264);reply=ct.create_string_buffer(152)
        lib.runtime_rm_vector_request_length.argtypes=[ct.c_uint]
        lib.runtime_rm_vector_request_length.restype=ct.c_size_t
        total=lib.runtime_rm_vectors(32,request,reply);assert total==27
        messages=[]
        for i in range(total):
            assert lib.runtime_rm_vectors(i,request,reply)==total
            size=lib.runtime_rm_vector_request_length(i)
            assert size in (88,120,264)
            messages.append((request.raw[:size],reply.raw))
        assert [len(request) for request,_ in messages]==[88]*22+[120,264,88,88,88]
        vectors.append(messages)
        cases.append({'quote_version':version,'body_type':body,'assertions':count,'independent_delivered_key_checks':20})
    library=library or build_capture(out,EXTRA,OPTIONS)
    control_run(out,library,hook)
    declarations=[];tables=[];scenarios=[]
    for i,messages in enumerate(vectors):
        rows=[]
        for j,(request,reply) in enumerate(messages):
            names=[]
            for suffix,data in [('request',request),('reply',reply)]:
                name=f'rm_{i}_{j}_{suffix}';names.append(name)
                declarations.append('static const uint8_t '+name+'[]={'+','.join(str(x) for x in data)+'};\n')
            rows.append('{'+','.join(names)+f',{len(request)}'+'}')
        tables.append(f'static const rm_message_t rm_messages_{i}[]={{'+','.join(rows)+'};\n')
        scenarios.append('{'+f'rm_messages_{i},{len(messages)}'+'}')
    header='/* TEST ONLY: authenticated synthetic RM records. */\n'+''.join(declarations)+''.join(tables)
    header+='static const rm_scenario_t RM_SCENARIOS[]={'+','.join(scenarios)+'};\n'
    (out/'rm_vectors.h').write_text(header)
    result={'scope':'HOSTED_AUTHENTICATED_RM_SERVICE','cases':cases,'production_identity':False,'live_rm':False,'physical_zero_bounce':False}
    (out/'rm-result.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result),flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--output',type=Path,required=True);p.add_argument('--sanitize',action='store_true');p.add_argument('--library',type=Path)
    a=p.parse_args();out=a.output.resolve();out.mkdir(parents=True,exist_ok=True)
    if a.sanitize:
        lib=build_capture(out,EXTRA,OPTIONS+['-fsanitize=address,undefined','-fno-sanitize-recover=all','-fno-omit-frame-pointer'])
        env=os.environ.copy();env['LD_PRELOAD']=subprocess.check_output(['cc','-print-file-name=libasan.so'],text=True).strip()
        env['ASAN_OPTIONS']='detect_leaks=0:abort_on_error=1';env['UBSAN_OPTIONS']='halt_on_error=1';env['PYTHONMALLOC']='malloc'
        subprocess.run([sys.executable,__file__,'--output',str(out),'--library',str(lib)],env=env,check=True)
    else:run(out,a.library)
