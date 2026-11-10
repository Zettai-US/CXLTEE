#!/usr/bin/env python3
"""Hosted SPDM handshake -> binding -> complete synthetic TD proof admission.

Known TEST FPGA identity, modeled certificate chain, deterministic entropy and
synthetic Intel root/quote only. No actual TD, SDM identity, wire enrollment
dispatcher, trusted clocks or key release. The HKDF and REPORTDATA encodings
are independently computed with Python; ECDSA signatures use OpenSSL.
"""
import copy
import ctypes as ct
import hashlib
import hmac
import os
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from cryptography.hazmat.primitives.asymmetric import ec
from check_admission import Policy,Services,RNG,CLOCK,State,Challenge,policy_digest,report_data,possession_digest,point,signature
from check_x509 import Der,SOURCE,cert,crl,key,sgx,wire,pem
from check_collateral import TCB,QE,KEYS,NOW,signed
from check_proof import Input,Workspace,FIELDS,make_quote

ROOT=Path(__file__).resolve().parents[1]
OK,NULL,ALIAS,POLICY,STATE,CLOCK_ERROR,RANDOM,TIMEOUT,BINDING,PROOF,MEASUREMENT,POSSESSION,OVERFLOW,TRANSPORT=range(14)

def load(path):
    lib=ct.CDLL(str(path))
    for name,n in [('td_admission_init',4),('td_control_begin',4),('td_control_finish',5),('td_control_check',2),
                   ('cc_session_td_binding',2),('cc_responder_td_binding',2),('td_test_export_inputs',3)]:
        getattr(lib,name).argtypes=[ct.c_void_p]*n;getattr(lib,name).restype=ct.c_int
    lib.td_control_test_finish.argtypes=[Der]+[ct.c_void_p]*5;lib.td_control_test_finish.restype=ct.c_int
    lib.td_test_open.argtypes=[ct.c_int,ct.c_int];lib.td_test_open.restype=ct.c_int
    for n in ['td_test_requester','td_test_responder']:
        getattr(lib,n).argtypes=[];getattr(lib,n).restype=ct.c_void_p
    lib.td_test_close.argtypes=[];lib.td_test_close.restype=None
    return lib

def run(lib):
    checks=proof_calls=0
    def eq(label,got,want):
        nonlocal checks
        assert got==want,(label,got,want);checks+=1
    root_name='Intel SGX Root CA';ca_name='Intel SGX PCK Processor CA'
    root_key,ca_key,pck_key=[key(n) for n in (601,602,603)]
    root=cert(root_name,root_name,root_key,root_key,1,ca=True,path=1)
    ca=cert(ca_name,root_name,ca_key,root_key,2,ca=True,path=0)
    leaf=cert('Intel SGX PCK Certificate',ca_name,pck_key,ca_key,3,sgx_data=sgx())
    chain=pem(leaf)+pem(ca)+pem(root)
    signers=[cert('Intel SGX TCB Signing',root_name,k,root_key,n) for k,n in zip(KEYS,(4,5))]
    tcb=copy.deepcopy(TCB);tcb['fmspc']=b'FMSPC1'.hex();tcb['pceId']='0001';tcb['tcbLevels']=[tcb['tcbLevels'][0]]
    tcb['tcbLevels'][0]['tcb']['sgxtcbcomponents']=[{'svn':i+1} for i in range(16)]
    tcb['tcbLevels'][0]['tcb']['pcesvn']=513
    base={'root_crl':wire(crl(root_name,root_key)),'pck_crl':wire(crl(ca_name,ca_key)),
          'tcb_info':signed(tcb),'qe_identity':signed(QE,True),
          'tcb_signer':wire(signers[0]),'qe_signer':wire(signers[1])}
    rootbuf=ct.create_string_buffer(wire(root));rootder=Der(ct.addressof(rootbuf),len(wire(root)))
    tdinfo=bytes(16)+hashlib.sha384(b'TEST measured TD control endpoint').digest()+bytes(336)
    identity=hashlib.sha384(b'TEST FPGA identity digest').digest()
    endpoint_key=ec.derive_private_key(711,ec.SECP384R1());endpoint=point(endpoint_key)
    other_key=ec.derive_private_key(712,ec.SECP384R1())

    def bindings():
        a=ct.create_string_buffer(48);b=ct.create_string_buffer(48)
        eq('requester binding',lib.cc_session_td_binding(lib.td_test_requester(),a),0)
        eq('responder binding',lib.cc_responder_td_binding(lib.td_test_responder(),b),0)
        eq('two private endpoints agree',a.raw,b.raw)
        exporter=ct.create_string_buffer(48);th2=ct.create_string_buffer(48);sid=ct.c_uint32()
        eq('TEST oracle inputs',lib.td_test_export_inputs(exporter,th2,ct.byref(sid)),0)
        info=b'CXLTEE TD SPDM binding v1\0'+struct.pack('<HHII',48,0x1100,2,sid.value)+th2.raw
        expected=hmac.new(exporter.raw,info+b'\x01',hashlib.sha384).digest()
        eq('independent complete-exporter HKDF',a.raw,expected)
        assert a.raw!=exporter.raw and a.raw!=hmac.new(exporter.raw[:32],info+b'\x01',hashlib.sha384).digest()
        return a.raw

    eq('unauthenticated TEST link opens',lib.td_test_open(0,0),0)
    out=ct.create_string_buffer(b'X'*48,48)
    eq('requester identity gate',lib.cc_session_td_binding(lib.td_test_requester(),out),10)
    eq('denied output cleared',out.raw,bytes(48))
    eq('known TEST leaf signature verified',lib.td_test_authenticate(),0);bindings()

    class Fixture:
        def __init__(self):
            eq('fresh software handshake',lib.td_test_open(1,0),0)
            self.channel=bindings();self.a=State();self.challenge=Challenge();self.wall=NOW;self.ticks=10
            self.policy=Policy(1,20,0x30,0,1,100,200);self.policy.tdinfo[:]=tdinfo
            def random_cb(_,out,n):ct.memset(out,0x42,n);return 1
            def clock_cb(_,w,t):w[0]=self.wall;t[0]=self.ticks;return 1
            self.rng=RNG(random_cb);self.clock=CLOCK(clock_cb);self.services=Services(self.rng,self.clock,None)
            eq('policy init',lib.td_admission_init(ct.byref(self.a),ct.byref(self.policy),ct.byref(self.services),identity),OK)
        def report(self,**change):
            args=dict(policy=policy_digest(self.policy),identity=identity,channel=self.channel,
                      nonce=bytes(self.challenge.nonce),generation=self.challenge.generation,endpoint=endpoint)
            return report_data(**(args|change))
        def begin(self,expected=OK):
            eq('responder bound begin',lib.td_control_begin(ct.byref(self.a),lib.td_test_responder(),endpoint,ct.byref(self.challenge)),expected)
            if expected==OK:eq('TD computes REPORTDATA from OWN channel',bytes(self.challenge.reportdata),self.report())
            else:
                eq('failed challenge cleared',bytes(self.challenge),bytes(ct.sizeof(Challenge)));self.denied()
            return self
        def proof(self,**change):
            opts=dict(tdinfo=tdinfo,reportdata=self.report())|change
            if opts.get('body')==3:opts.setdefault('service_td',bytes(48))
            return base|{'quote':make_quote(pck_key,chain,**opts)}
        def finish(self,expected=OK,data=None,sig=None,production=False):
            nonlocal proof_calls
            data=data or self.proof()
            sig=sig if sig is not None else signature(endpoint_key,possession_digest(self.report(),data['quote']))
            bufs=[ct.create_string_buffer(data[x]) for x in FIELDS]
            inp=Input(*[Der(ct.addressof(b),len(data[x])) for x,b in zip(FIELDS,bufs)])
            work=Workspace();ct.memset(ct.byref(work),0xa5,ct.sizeof(work))
            args=(ct.byref(self.a),lib.td_test_responder(),ct.byref(inp),ct.byref(work),sig)
            rc=lib.td_control_finish(*args) if production else lib.td_control_test_finish(rootder,*args)
            eq('complete bound finish',rc,expected);proof_calls+=1
            eq('proof workspace cleared',bytes(work),bytes(ct.sizeof(work)))
            if expected:self.denied()
            else:eq('private authorized state',self.a.state,4)
            return self
        def denied(self):
            eq('revoked state',self.a.state,1)
            for n in ['channel','endpoint','nonce','reportdata']:eq('revoked '+n,bytes(getattr(self.a,n)),bytes(len(getattr(self.a,n))))
            eq('no lease',(self.a.deadline_ticks,self.a.valid_until),(0,0))
        def check(self,expected=OK):
            eq('check actual CURRENT responder',lib.td_control_check(ct.byref(self.a),lib.td_test_responder()),expected)
            if expected:self.denied()
            return self

    for version,body in [(4,2),(5,2),(5,3)]:
        f=Fixture();f.check(STATE);f.begin();data=f.proof(version=version,body=body)
        f.finish(data=data).check();f.finish(STATE,data=data)
    Fixture().begin().finish(PROOF,production=True)
    for field,value in [('policy',b'P'*48),('identity',b'I'*48),('channel',b'C'*48),
                        ('nonce',b'N'*32),('generation',2),('endpoint',point(other_key))]:
        f=Fixture().begin();f.finish(BINDING,data=f.proof(reportdata=f.report(**{field:value})))
    f=Fixture().begin();data=f.proof()
    f.finish(POSSESSION,data=data,sig=signature(other_key,possession_digest(f.report(),data['quote'])))
    f=Fixture().begin();changed=bytearray(tdinfo);changed[16]^=1
    f.finish(MEASUREMENT,data=f.proof(tdinfo=bytes(changed)))
    f=Fixture().begin();data=f.proof();data['quote']=data['quote'][:-1];f.finish(PROOF,data=data)
    f=Fixture().begin();data=f.proof();f.begin();f.finish(BINDING,data=data)
    f=Fixture().begin().finish();old=f.channel
    eq('replace actual established session',lib.td_test_open(1,0),0);new=bindings();assert new!=old
    f.check(BINDING)
    f=Fixture().begin();data=f.proof();eq('replace pending transport',lib.td_test_open(1,0),0)
    f.finish(BINDING,data=data)
    f=Fixture().begin().finish();lib.td_test_close();f.check(TRANSPORT)
    f=Fixture().begin();data=f.proof();lib.td_test_close();f.finish(TRANSPORT,data=data)
    f=Fixture().begin().finish();lib.td_test_close();f.begin(TRANSPORT)
    f=Fixture().begin().finish();f.ticks=210;f.check(TIMEOUT)
    f=Fixture().begin();before=bytes(f.a);lib.td_test_close();inp=Input()
    eq('alias during transport failure',lib.td_control_test_finish(rootder,ct.byref(f.a),lib.td_test_responder(),ct.byref(inp),ct.byref(f.a),bytes(96)),ALIAS)
    eq('alias preserves state',bytes(f.a),before)
    work=Workspace();ct.memset(ct.byref(work),0xa5,ct.sizeof(work))
    eq('NULL context no workspace write',lib.td_control_finish(None,lib.td_test_responder(),ct.byref(inp),ct.byref(work),bytes(96)),NULL)
    eq('NULL context leaves workspace',bytes(work),b'\xa5'*ct.sizeof(work))
    eq('NULL challenge no state write',lib.td_control_begin(ct.byref(f.a),lib.td_test_responder(),endpoint,None),NULL)
    eq('NULL challenge preserves state',bytes(f.a),before)
    f=Fixture().begin();eq('NULL responder check',lib.td_control_check(ct.byref(f.a),None),TRANSPORT);f.denied()
    eq('key installs never invoked',lib.td_test_key_installs(),0);lib.td_test_close()
    print(f'SPDM -> complete synthetic TD proof: {checks} independent assertions; {proof_calls} finish attempts PASS',flush=True)
    print('Hosted protocol engines and TEST identities only; no live enrollment/key release/physical proof.',flush=True)

def main():
    if os.environ.get('TD_CONTROL_LIBRARY'):run(load(os.environ['TD_CONTROL_LIBRARY']));return
    with tempfile.TemporaryDirectory(prefix='td-control-') as folder:
        out=Path(folder)/'control.so';bear=ROOT.parent/'gpu_verifier/third_party/BearSSL';ccroot=ROOT.parent/'cc_host'
        compiler=shlex.split(os.environ.get('CC_HOST','cc'))
        flags=['-std=c11','-Wall','-Wextra','-Werror','-O1','-g','-shared','-fPIC']
        flags+=['-I'+str(p) for p in [ROOT/'include',ROOT/'src',ROOT/'test',ccroot/'include',ccroot/'test',bear/'inc']]
        flags+=['-D'+s for s in ['TD_CONTROL_TEST_ROOT','TD_ADMISSION_TEST_ROOT','TD_PROOF_TEST_ROOT','TD_X509_TEST_ROOT','TD_COLLATERAL_TEST_KEY']]
        sources=[str(ROOT/'src'/(s+'.c')) for s in SOURCE+['td_quote','td_quote_crypto','td_json','td_collateral','td_pem','td_proof','td_admission','td_control']]
        sources+=[str(p) for p in sorted((ccroot/'src').glob('*.c'))]+[str(ccroot/'test/td_spdm_fixture.c')]
        if '--sanitize' in sys.argv:flags+=['-fsanitize=address,undefined','-fno-sanitize-recover=all','-fno-omit-frame-pointer']
        subprocess.run(compiler+flags+sources+[str(bear/'build/libbearssl.a'),'-o',str(out)],check=True)
        if '--sanitize' not in sys.argv:run(load(out));return
        env=os.environ.copy();env['TD_CONTROL_LIBRARY']=str(out)
        env['LD_PRELOAD']=subprocess.check_output(compiler+['-print-file-name=libasan.so'],text=True).strip()
        env['ASAN_OPTIONS']='detect_leaks=0:abort_on_error=1';env['UBSAN_OPTIONS']='halt_on_error=1';env['PYTHONMALLOC']='malloc'
        subprocess.run([sys.executable,str(Path(__file__).resolve())],env=env,check=True)

if __name__=='__main__':main()
