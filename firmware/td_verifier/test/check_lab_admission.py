#!/usr/bin/env python3
"""Actual encrypted lab enrollment with independently signed TEST approvals.

No board, production identities, GPU, or deployable private key is involved.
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

from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec, utils

ROOT=Path(__file__).resolve().parents[1]
FW=ROOT.parent
NOW=1800000000
AUTH=b'CXLTEE operator lab authorization v1\0'
POSSESSION=b'CXLTEE operator lab endpoint v1\0'

def point(key):
    return key.public_key().public_bytes(serialization.Encoding.X962,
                                        serialization.PublicFormat.UncompressedPoint)

def sign(key,data):
    r,s=utils.decode_dss_signature(key.sign(data,ec.ECDSA(hashes.SHA384())))
    return r.to_bytes(48,'big')+s.to_bytes(48,'big')

def bind(path):
    lib=ct.CDLL(str(path.resolve()))
    lib.lab_begin.argtypes=[ct.c_uint,ct.c_void_p,ct.c_void_p,ct.c_void_p]
    lib.lab_commit.argtypes=[ct.c_void_p,ct.c_size_t,ct.c_int]
    lib.lab_clock.argtypes=[ct.c_uint64,ct.c_uint64,ct.c_int]
    lib.lab_uncertainty.argtypes=[ct.c_uint64]
    return lib

def run(out):
    # Public deterministic TEST scalars, never provisioning credentials.
    operator=ec.derive_private_key(123456789,ec.SECP384R1())
    endpoint=ec.derive_private_key(987654321,ec.SECP384R1())
    wrong=ec.derive_private_key(55555,ec.SECP384R1())
    lab=bind(out/'lab.so'); production=bind(out/'production.so')
    checks=[]
    def begin(lib=lab,version=2):
        reply=ct.create_string_buffer(208);channel=ct.create_string_buffer(48)
        assert lib.lab_begin(version,point(endpoint),reply,channel)==0
        wire=reply.raw;generation=struct.unpack_from('<Q',wire,8)[0]
        policy=hashlib.sha384(b'CXLTEE operator lab policy v1\0'+
            struct.pack('<IIIIQQQ',2,0,0,0,7,100,50)+bytes(16)+b'\1'+bytes(383)).digest()
        if version==2:assert wire[48:96]==policy
        expected=hashlib.sha512(b'CXLTEE TD channel quote v1\0'+wire[48:96]+wire[96:144]+
            channel.raw+wire[16:48]+struct.pack('<Q',generation)+point(endpoint)).digest()
        assert wire[144:208]==expected
        return b'CTLAB001'+struct.pack('<Q',generation)+expected+struct.pack('<QQQQ',NOW,NOW+100,7,0)
    def token(body,owner=operator,peer=endpoint):
        authorization=body+sign(owner,AUTH+body)
        return authorization+sign(peer,POSSESSION+authorization)
    def commit(lib,value,corrupt=0):return lib.lab_commit(value,len(value),corrupt)
    valid=token(begin());assert commit(lab,valid)==0 and lab.lab_poll()==0
    # First-session wire token is replayed by the independently compiled RV64
    # fixture with the same explicitly TEST-only entropy/clock inputs.
    (out/'TEST_rv64_vectors.h').write_text(
        'static const unsigned char test_endpoint[97]={'+','.join(map(str,point(endpoint)))+'};\n'+
        'static const unsigned char test_commit[304]={'+','.join(map(str,valid))+'};\n')
    assert lab.lab_move()==0 and lab.lab_moved_profile()==2
    checks.append('encrypted lab admission and marked-profile handoff')
    lab.lab_clock(NOW,60,1);assert lab.lab_moved_check()!=0
    bounded=token(begin());lab.lab_uncertainty(100)
    assert commit(lab,bounded)!=0 and lab.lab_failed_closed()
    checks.append('lab token rejected when uncertainty reaches expiry')
    checks.append('monotonic lease exclusive deadline')
    assert commit(lab,token(begin()))==0
    lab.lab_clock(NOW+100,11,1);assert lab.lab_poll()!=0 and lab.lab_failed_closed()
    checks.append('wall-clock exclusive deadline')
    twice=token(begin());assert commit(lab,twice)==0
    assert commit(lab,twice)!=0 and lab.lab_failed_closed()
    checks.append('authorization consumed once within the same session')
    for mode in ['signature','possession','wrong_operator','wrong_endpoint','replay','channel',
                 'expired','future','too_long','reserved','epoch','generation','binding',
                 'length','transport','clock_failure','wall_rollback','tick_rollback','challenge_deadline']:
        body=begin();value=token(body)
        if mode=='signature':value=value[:112]+bytes([value[112]^1])+value[113:]
        elif mode=='possession':value=value[:-1]+bytes([value[-1]^1])
        elif mode=='wrong_operator':value=token(body,owner=wrong)
        elif mode=='wrong_endpoint':value=token(body,peer=wrong)
        elif mode=='replay':value=valid
        elif mode=='channel':lab.lab_replace_channel()
        elif mode in ['expired','future','too_long']:
            before,after={'expired':(NOW-100,NOW),'future':(NOW+1,NOW+100),'too_long':(NOW,NOW+3601)}[mode]
            value=token(body[:80]+struct.pack('<QQ',before,after)+body[96:])
        elif mode in ['reserved','epoch','generation','binding']:
            offset={'reserved':104,'epoch':96,'generation':8,'binding':16}[mode]
            b=bytearray(body);b[offset]^=1;value=token(bytes(b))
        elif mode=='length':value=value[:-1]
        elif mode=='clock_failure':lab.lab_clock(NOW,11,0)
        elif mode=='wall_rollback':lab.lab_clock(NOW-1,11,1)
        elif mode=='tick_rollback':lab.lab_clock(NOW,9,1)
        elif mode=='challenge_deadline':lab.lab_clock(NOW,110,1)
        assert commit(lab,value,mode=='transport')!=0,mode
        assert lab.lab_failed_closed(),mode
        checks.append('reject '+mode)
    # A production policy in a lab-enabled binary still requires an Intel proof.
    assert commit(lab,token(begin(version=1)))!=0 and lab.lab_failed_closed()
    checks.append('lab command cannot authorize production policy')
    reply=ct.create_string_buffer(208);channel=ct.create_string_buffer(48)
    assert production.lab_begin(2,point(endpoint),reply,channel)!=0
    checks.append('ordinary build rejects lab policy')
    assert commit(production,token(begin(production,1)))!=0 and production.lab_failed_closed()
    checks.append('ordinary build rejects lab opcode')
    symbols=subprocess.check_output(['nm','-D',str(out/'production.so')],text=True)
    assert 'td_admission_finish_lab' not in symbols and 'td_lab_operator_public_key' not in symbols
    checks.append('ordinary binary contains no lab verifier or trust anchor')
    # A new authorized session succeeds after failures, without recovering an old lease.
    assert commit(lab,token(begin()))==0 and lab.lab_poll()==0
    checks.append('fresh positive recovery')
    sources=[*sorted((ROOT/'src').glob('*.c')),*sorted((FW/'cc_host/src').glob('*.c')),
             ROOT/'test/lab_fixture.c',Path(__file__),FW/'cc_host/test/td_spdm_fixture.c',
             *sorted((ROOT/'include').glob('*.h'))]
    result={'status':'HOSTED_OPERATOR_LAB_ENROLLMENT_PASS','checks':checks,
            'physical_execution':False,'gpu_authentication_proven':False,
            'intel_td_attestation':False,'sanitizers':'ASan/UBSan on project C; BearSSL archive uninstrumented',
            'source_sha256':{str(p.relative_to(FW)):hashlib.sha256(p.read_bytes()).hexdigest() for p in sources},
            'binary_sha256':{p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in [out/'lab.so',out/'production.so']}}
    (out/'result.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps({'status':result['status'],'checks':len(checks),'physical_execution':False}))

def rv64(out,sources,includes):
    start=out/'rv64_start.S'
    start.write_text('.section .text.start\n.globl _start\n_start:\n.option push\n.option norelax\nla gp, __global_pointer$\n.option pop\ncall lab_rv64_main\nli a7,93\necall\n')
    driver=out/'rv64_main.c'
    driver.write_text('''#include <stdint.h>
#include <stddef.h>
#include "TEST_rv64_vectors.h"
extern int lab_begin(unsigned,const uint8_t *,uint8_t *,uint8_t *);
extern int lab_commit(const uint8_t *,size_t,int);
extern int lab_poll(void),lab_move(void),lab_moved_profile(void),lab_moved_check(void);
extern void lab_clock(uint64_t,uint64_t,int);
int lab_rv64_main(void) {
    uint8_t reply[208],binding[48];
    if(lab_begin(2,test_endpoint,reply,binding))return 1;
    if(lab_commit(test_commit,sizeof test_commit,0)||lab_poll())return 2;
    if(lab_move()||lab_moved_profile()!=2)return 3;
    lab_clock(1800000000,60,1);
    if(!lab_moved_check())return 4;
    if(lab_begin(2,test_endpoint,reply,binding))return 5;
    if(!lab_commit(test_commit,sizeof test_commit,0))return 6;
    return 0;
}
''')
    elf=out/'lab-rv64.elf'
    command=['riscv64-linux-gnu-gcc','-march=rv64imac_zicsr_zifencei','-mabi=lp64',
        '-mcmodel=medany','-Os','-Wall','-Wextra','-Werror','-nostdlib','-nostartfiles',
        '-static','-no-pie','-ffreestanding','-fno-stack-protector','-fno-builtin',
        '-ffunction-sections','-fdata-sections','-Wl,--gc-sections','-Wl,-e,_start',
        '-DCXLTEE_OPERATOR_LAB_PROFILE',*includes,'-I'+str(out),'-I'+str(FW/'baremetal/include'),
        *map(str,sources),str(out/'TEST_operator_root.c'),str(driver),str(start),
        str(FW/'baremetal/src/bm_string.c'),str(FW/'cc_host/build-rv64/libbearssl.a'),'-o',str(elf)]
    subprocess.run(command,check=True)
    subprocess.run(['qemu-riscv64',str(elf)],check=True,timeout=120)
    result=json.loads((out/'result.json').read_text())
    result['rv64']={'status':'RV64_LAB_ENROLLMENT_PASS','elf_sha256':hashlib.sha256(elf.read_bytes()).hexdigest(),
                   'checks':['encrypted authorization','marked-profile handoff','lease expiry','fresh-session replay rejection'],
                   'physical_execution':False,'runtime_main_executed':False}
    (out/'result.json').write_text(json.dumps(result,indent=2)+'\n')
    print('RV64_LAB_ENROLLMENT_PASS (QEMU user-mode; no physical FPGA/GPU)')

def main():
    parser=argparse.ArgumentParser();parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--run',action='store_true');args=parser.parse_args()
    out=args.output.resolve();out.mkdir(parents=True,exist_ok=True)
    if args.run:run(out);return
    operator=ec.derive_private_key(123456789,ec.SECP384R1())
    root=out/'TEST_operator_root.c'
    root.write_text('#include <stdint.h>\nconst uint8_t td_lab_operator_public_key[97]={'+','.join(map(str,point(operator)))+'};\n')
    sources=[*sorted((ROOT/'src').glob('*.c')),*sorted((FW/'cc_host/src').glob('*.c')),
             ROOT/'test/lab_fixture.c',FW/'cc_host/test/td_spdm_fixture.c']
    flags=['-std=c11','-Wall','-Wextra','-Werror','-O1','-g','-fPIC','-shared',
           '-fsanitize=address,undefined','-fno-sanitize-recover=all','-fno-omit-frame-pointer']
    includes=['-I'+str(p) for p in [ROOT/'include',FW/'cc_host/include',FW/'cc_host/test',
                                   FW/'gpu_verifier/third_party/BearSSL/inc']]
    for name,extra in [('production',[]),('lab',['-DCXLTEE_OPERATOR_LAB_PROFILE',str(root)])]:
        subprocess.run(['cc',*flags,*includes,*map(str,sources),*extra,
            str(FW/'gpu_verifier/third_party/BearSSL/build/libbearssl.a'),'-o',str(out/(name+'.so'))],check=True)
    env=os.environ.copy();env['LD_PRELOAD']=subprocess.check_output(['cc','-print-file-name=libasan.so'],text=True).strip()
    env.update(ASAN_OPTIONS='detect_leaks=0:abort_on_error=1',UBSAN_OPTIONS='halt_on_error=1',PYTHONMALLOC='malloc')
    subprocess.run([sys.executable,__file__,'--output',str(out),'--run'],env=env,check=True)
    rv64(out,sources,includes)

if __name__=='__main__':main()
