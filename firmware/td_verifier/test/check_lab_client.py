#!/usr/bin/env python3
"""Hosted TD laboratory client against real encrypted firmware enrollment.

TEST identities/entropy/time only. No deployed FPGA, driver, GPU or Intel quote.
"""
import argparse
import ctypes as ct
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import sys
from cryptography.hazmat.primitives.asymmetric import ec
from check_lab_admission import point,sign,AUTH,POSSESSION,NOW

ROOT=Path(__file__).resolve().parents[1]
FW=ROOT.parent

def run(out):
    lib=ct.CDLL(str(out/'client.so'))
    lib.lc_start.argtypes=[ct.c_void_p,ct.c_void_p,ct.c_uint]
    lib.lc_commit.argtypes=[ct.c_void_p,ct.c_size_t]
    lib.lc_clock.argtypes=[ct.c_uint64,ct.c_uint64,ct.c_int]
    operator=ec.derive_private_key(123456789,ec.SECP384R1())
    endpoint=ec.derive_private_key(987654321,ec.SECP384R1())
    wrong=ec.derive_private_key(55555,ec.SECP384R1())
    checks=[]
    def begin(config_fault=0):
        buf=ct.create_string_buffer(345)
        result=lib.lc_start(point(endpoint),buf,config_fault)
        if config_fault:
            assert result!=0
            return
        assert result==0,result
        v=buf.raw;generation=struct.unpack_from('<Q',v)[0]
        assert v[248:]==point(endpoint)
        expected=hashlib.sha512(b'CXLTEE TD channel quote v1\0'+v[40:88]+v[88:136]+
            v[200:248]+v[8:40]+v[:8]+v[248:]).digest()
        assert expected==v[136:200]
        assert lib.lc_alias() and lib.lc_calls()==1
        return b'CTLAB001'+struct.pack('<Q',generation)+expected+struct.pack('<QQQQ',NOW,NOW+100,7,0)
    def token(body,owner=operator,peer=endpoint):
        a=body+sign(owner,AUTH+body)
        return a+sign(peer,POSSESSION+a)
    def commit(value):return lib.lc_commit(value,len(value))
    first=token(begin());assert commit(first)==0 and lib.lc_calls()==2
    assert lib.lc_release()==0 and lib.lc_handoff()
    checks.append('real encrypted BEGIN/COMMIT and counter-preserving handoff')
    for mode in ['wrong_operator','wrong_endpoint','operator_signature','endpoint_signature',
                 'generation','binding','epoch','reserved','expired','future','too_long','short',
                 'replay','clock_failure','wall_rollback','tick_rollback','challenge_deadline']:
        body=begin();value=token(body)
        if mode=='wrong_operator':value=token(body,owner=wrong)
        elif mode=='wrong_endpoint':value=token(body,peer=wrong)
        elif mode in ['operator_signature','endpoint_signature']:
            at=112 if mode=='operator_signature' else 208
            v=bytearray(value);v[at]^=1;value=bytes(v)
        elif mode in ['generation','binding','epoch','reserved']:
            at={'generation':8,'binding':16,'epoch':96,'reserved':104}[mode]
            v=bytearray(body);v[at]^=1;value=token(bytes(v))
        elif mode in ['expired','future','too_long']:
            before,after={'expired':(NOW-100,NOW),'future':(NOW+1,NOW+100),'too_long':(NOW,NOW+3601)}[mode]
            value=token(body[:80]+struct.pack('<QQ',before,after)+body[96:])
        elif mode=='short':value=value[:-1]
        elif mode=='replay':value=first
        elif mode=='clock_failure':lib.lc_clock(NOW,10,0)
        elif mode=='wall_rollback':lib.lc_clock(NOW-1,10,1)
        elif mode=='tick_rollback':lib.lc_clock(NOW,9,1)
        elif mode=='challenge_deadline':lib.lc_clock(NOW,110,1)
        assert commit(value)!=0 and lib.lc_failed(),mode
        assert lib.lc_calls()==1,mode  # No COMMIT for a locally rejected token.
        checks.append('reject before send: '+mode)
    for fault,name in [(1,'damaged request'),(2,'damaged ACK'),(3,'lost ACK'),(4,'expiry during exchange'),(5,'replayed challenge as ACK')]:
        value=token(begin());lib.lc_fault(fault)
        assert commit(value)!=0 and lib.lc_failed(),name
        calls=lib.lc_calls();assert calls==2 and commit(value)!=0 and lib.lc_calls()==calls
        checks.append('terminal, no retry: '+name)
    for n,name in [(1,'wrong approved policy'),(2,'wrong approved FPGA identity'),(3,'production policy')]:
        begin(n);checks.append('deny '+name)
    value=token(begin());assert commit(value)==0
    lib.lc_clock(NOW,60,1);assert lib.lc_release()!=0 and lib.lc_failed()
    checks.append('exclusive local lease checked before handoff')
    value=token(begin());assert commit(value)==0
    assert commit(value)!=0 and lib.lc_failed() and lib.lc_calls()==2
    checks.append('duplicate COMMIT cannot reauthorize')
    begin();assert lib.lc_release()!=0 and lib.lc_failed()
    checks.append('no handoff before authenticated ACK')
    assert commit(token(begin()))==0 and lib.lc_release()==0 and lib.lc_handoff()
    checks.append('fresh recovery after terminal failures')
    production=subprocess.check_output(['nm',str(out/'production-client.o')],text=True)
    assert 'td_lab_client_' not in production
    checks.append('ordinary build contains no laboratory client')
    inputs=[*sorted((ROOT/'src').glob('*.c')),*sorted((ROOT/'include').glob('*.h')),
            *sorted((FW/'cc_host/src').glob('*.c')),*sorted((FW/'cc_host/include').glob('*.h')),
            ROOT/'test/lab_client_fixture.c',Path(__file__),
            ROOT/'test/check_lab_admission.py',FW/'cc_host/test/td_spdm_fixture.c']
    (out/'result.json').write_text(json.dumps({'status':'HOSTED_TD_LAB_CLIENT_PASS','checks':checks,
        'physical_execution':False,'gpu_authentication_proven':False,'intel_td_attestation':False,
        'sanitizers':'ASan/UBSan on project C; linked BearSSL archive uninstrumented',
        'source_sha256':{str(x.relative_to(FW)):hashlib.sha256(x.read_bytes()).hexdigest() for x in inputs},
        'bearssl_archive_sha256':hashlib.sha256((FW/'gpu_verifier/third_party/BearSSL/build/libbearssl.a').read_bytes()).hexdigest(),
        'test_only_root_sha256':hashlib.sha256((out/'TEST_operator_root.c').read_bytes()).hexdigest(),
        'binary_sha256':hashlib.sha256((out/'client.so').read_bytes()).hexdigest()},indent=2)+'\n')
    print('HOSTED_TD_LAB_CLIENT_PASS',len(checks),'checks; no physical FPGA/GPU')

def main():
    p=argparse.ArgumentParser();p.add_argument('--output',required=True,type=Path);p.add_argument('--run',action='store_true')
    a=p.parse_args();out=a.output.resolve();out.mkdir(parents=True,exist_ok=True)
    if a.run:run(out);return
    operator=ec.derive_private_key(123456789,ec.SECP384R1())
    root=out/'TEST_operator_root.c';root.write_text('#include <stdint.h>\nconst uint8_t td_lab_operator_public_key[97]={'+','.join(map(str,point(operator)))+'};\n')
    includes=['-I'+str(x) for x in [ROOT/'include',FW/'cc_host/include',FW/'cc_host/test',FW/'gpu_verifier/third_party/BearSSL/inc']]
    sources=[*sorted((ROOT/'src').glob('*.c')),*sorted((FW/'cc_host/src').glob('*.c')),ROOT/'test/lab_client_fixture.c',FW/'cc_host/test/td_spdm_fixture.c']
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-O1','-g','-fPIC','-shared',
        '-fsanitize=address,undefined','-fno-sanitize-recover=all','-fno-omit-frame-pointer',
        '-DCXLTEE_OPERATOR_LAB_PROFILE=1',*includes,*map(str,sources),str(root),
        str(FW/'gpu_verifier/third_party/BearSSL/build/libbearssl.a'),'-o',str(out/'client.so')],check=True)
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror',*includes,'-c',str(ROOT/'src/td_lab_client.c'),'-o',str(out/'production-client.o')],check=True)
    env=os.environ.copy();env['LD_PRELOAD']=subprocess.check_output(['cc','-print-file-name=libasan.so'],text=True).strip()
    env.update(ASAN_OPTIONS='detect_leaks=0:abort_on_error=1',UBSAN_OPTIONS='halt_on_error=1',PYTHONMALLOC='malloc')
    subprocess.run([sys.executable,__file__,'--output',str(out),'--run'],env=env,check=True)

if __name__=='__main__':main()
