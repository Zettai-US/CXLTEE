#!/usr/bin/env python3
"""Encrypted enrollment with complete synthetic Intel-profile proofs.

Hosted actual C SPDM engines, public TEST keys/entropy and modeled FPGA chain;
Python independently forms every application frame, REPORTDATA and signature.
Neither these proofs nor trusted-service callbacks are production identities.
"""
import copy
import ctypes as ct
import hashlib
import os
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from cryptography.hazmat.primitives.asymmetric import ec
from check_admission import Policy,Services,RNG,CLOCK,policy_digest,report_data,possession_digest,point,signature
from check_x509 import Der,SOURCE,cert,crl,key,sgx,wire,pem
from check_collateral import TCB,QE,KEYS,NOW,signed
from check_proof import Workspace,FIELDS,make_quote

ROOT=Path(__file__).resolve().parents[1]
OK,NULL,ALIAS,CONFIG,STATE,TRANSPORT,FORMAT,SIZE,ORDER,ADMISSION=range(10)
BEGIN,PREPARE,DATA,COMMIT,CHECK=range(1,6)

def frame(op,generation=0,payload=b''):
    return b'CTDE'+bytes([1,op])+bytes(2)+struct.pack('<Q',generation)+payload

def load(path):
    lib=ct.CDLL(str(path))
    lib.td_enroll_init.argtypes=[ct.c_void_p]*6+[ct.c_size_t,ct.c_void_p]
    lib.td_enroll_handle.argtypes=[ct.c_void_p,ct.c_void_p,ct.c_size_t,ct.c_void_p,ct.POINTER(ct.c_size_t)]
    lib.td_enroll_test_handle.argtypes=[Der]+lib.td_enroll_handle.argtypes
    lib.td_enroll_poll.argtypes=lib.td_enroll_close.argtypes=[ct.c_void_p]
    lib.td_enroll_close.restype=None
    lib.td_test_open.argtypes=[ct.c_int,ct.c_int]
    for name in ['td_test_requester','td_test_responder','td_wire_test_root','td_wire_test_platform','td_wire_test_chain']:
        getattr(lib,name).argtypes=[];getattr(lib,name).restype=ct.c_void_p
    for name in ['td_wire_test_context_size','td_wire_test_responder_size']:
        getattr(lib,name).argtypes=[];getattr(lib,name).restype=ct.c_size_t
    for name in ['td_wire_test_phase','td_wire_test_admission','td_wire_test_deadline','td_wire_test_erased']:
        getattr(lib,name).argtypes=[ct.c_void_p]
    lib.td_wire_test_deadline.restype=ct.c_uint64
    for name in ['td_wire_test_seal','td_wire_test_open']:
        getattr(lib,name).argtypes=[ct.c_void_p,ct.c_size_t,ct.c_void_p,ct.POINTER(ct.c_size_t)]
    lib.cc_session_td_binding.argtypes=[ct.c_void_p,ct.c_void_p]
    return lib

def run(lib):
    checks=records=commits=0
    def eq(label,got,want):
        nonlocal checks
        assert got==want,(label,got,want);checks+=1
    root_name='Intel SGX Root CA';ca_name='Intel SGX PCK Processor CA'
    root_key,ca_key,pck_key=[key(n) for n in (801,802,803)]
    root=cert(root_name,root_name,root_key,root_key,1,ca=True,path=1)
    ca=cert(ca_name,root_name,ca_key,root_key,2,ca=True,path=0)
    leaf=cert('Intel SGX PCK Certificate',ca_name,pck_key,ca_key,3,sgx_data=sgx())
    chain=pem(leaf)+pem(ca)+pem(root)
    signers=[cert('Intel SGX TCB Signing',root_name,k,root_key,n) for k,n in zip(KEYS,(4,5))]
    tcb=copy.deepcopy(TCB);tcb['fmspc']=b'FMSPC1'.hex();tcb['pceId']='0001';tcb['tcbLevels']=[tcb['tcbLevels'][0]]
    tcb['tcbLevels'][0]['tcb']['sgxtcbcomponents']=[{'svn':i+1} for i in range(16)];tcb['tcbLevels'][0]['tcb']['pcesvn']=513
    base={'root_crl':wire(crl(root_name,root_key)),'pck_crl':wire(crl(ca_name,ca_key)),
          'tcb_info':signed(tcb),'qe_identity':signed(QE,True),'tcb_signer':wire(signers[0]),'qe_signer':wire(signers[1])}
    rootbuf=ct.create_string_buffer(wire(root));rootder=Der(ct.addressof(rootbuf),len(wire(root)))
    tdinfo=bytes(16)+hashlib.sha384(b'TEST encrypted enrollment TD').digest()+bytes(336)
    identity=hashlib.sha384(b'TEST FPGA identity').digest()
    endpoint_key=ec.derive_private_key(811,ec.SECP384R1());endpoint=point(endpoint_key)
    other_key=ec.derive_private_key(812,ec.SECP384R1())

    class Fixture:
        def __init__(self,capacity=32768,production=False):
            eq('fresh TEST handshake',lib.td_test_open(1,0),0)
            self.context=ct.create_string_buffer(lib.td_wire_test_context_size())
            self.arena=ct.create_string_buffer(capacity);self.work=Workspace();self.capacity=capacity
            self.wall=NOW;self.ticks=10;self.clock_ok=self.random_ok=1;self.production=production;self.generation=0
            self.policy=Policy(1,20,0x30,0,1,100,200);self.policy.tdinfo[:]=tdinfo
            def random_cb(_,out,n):ct.memset(out,0x42,n);return self.random_ok
            def clock_cb(_,w,t):w[0]=self.wall;t[0]=self.ticks;return self.clock_ok
            self.rng=RNG(random_cb);self.clock=CLOCK(clock_cb);self.services=Services(self.rng,self.clock,None)
            self.args=[self.context,lib.td_test_responder(),ct.byref(self.policy),ct.byref(self.services),identity,
                       self.arena,capacity,ct.byref(self.work)]
            eq('private arena/context initialized',lib.td_enroll_init(*self.args),OK)
            self.binding=ct.create_string_buffer(48)
            eq('trusted TD derives own transport binding',lib.cc_session_td_binding(lib.td_test_requester(),self.binding),0)
        def sealed(self,plain):
            out=ct.create_string_buffer(4160);n=ct.c_size_t(len(out))
            eq('client seals data record',lib.td_wire_test_seal(plain,len(plain),out,ct.byref(n)),0)
            return out.raw[:n.value]
        def handle(self,record,expected=OK,capacity=232):
            nonlocal records
            buf=ct.create_string_buffer(record);out=ct.create_string_buffer(b'X'*232,232);n=ct.c_size_t(capacity)
            args=(self.context,buf,len(record),out,ct.byref(n))
            rc=lib.td_enroll_handle(*args) if self.production else lib.td_enroll_test_handle(rootder,*args)
            eq('server handle',rc,expected);records+=1
            if expected:
                eq('failed response unpublished',n.value,0)
                eq('failed response wiped',out.raw[:min(capacity,232)],bytes(min(capacity,232)))
                self.denied();return None
            assert 24<n.value<=232
            plain=ct.create_string_buffer(512);m=ct.c_size_t(len(plain))
            eq('client authenticates encrypted response',lib.td_wire_test_open(out,n.value,plain,ct.byref(m)),0)
            return plain.raw[:m.value]
        def send(self,op,payload=b'',expected=OK,generation=None,capacity=232):
            generation=self.generation if generation is None else generation
            reply=self.handle(self.sealed(frame(op,generation,payload)),expected,capacity)
            if expected==OK:
                eq('response frame prefix',reply[:8],b'CTDE'+bytes([1,op|0x80])+bytes(2))
                if op!=BEGIN:eq('response generation',struct.unpack_from('<Q',reply,8)[0],self.generation)
            return reply
        def begin(self):
            reply=self.send(BEGIN,endpoint);self.generation=struct.unpack_from('<Q',reply,8)[0]
            eq('challenge size',len(reply),208);eq('policy digest',reply[48:96],policy_digest(self.policy))
            eq('authenticated FPGA identity',reply[96:144],identity)
            self.report=report_data(policy_digest(self.policy),identity,self.binding.raw,reply[16:48],self.generation,endpoint)
            eq('independent TD REPORTDATA',reply[144:208],self.report)
            eq('pending is not admitted',lib.td_wire_test_admission(self.context),2)
            return self
        def proof(self,**opts):
            options=dict(tdinfo=tdinfo,reportdata=self.report)|opts
            if options.get('body')==3:options.setdefault('service_td',bytes(48))
            return base|{'quote':make_quote(pck_key,chain,**options)}
        def prepare(self,data=None,sig=None):
            self.data=data or self.proof();self.blob=b''.join(self.data[x] for x in FIELDS);self.offset=0
            self.sig=sig if sig is not None else signature(endpoint_key,possession_digest(self.report,self.data['quote']))
            self.lengths=[len(self.data[x]) for x in FIELDS]
            reply=self.send(PREPARE,struct.pack('<7I',*self.lengths)+self.sig);eq('prepare ack',len(reply),16)
            return self
        def upload(self,widths=(2048,)):
            i=0
            while self.offset<len(self.blob):
                data=self.blob[self.offset:self.offset+widths[i%len(widths)]];i+=1
                reply=self.send(DATA,struct.pack('<I',self.offset)+data)
                self.offset+=len(data);eq('exact sequential ack',reply[16:],struct.pack('<I',self.offset))
            return self
        def commit(self,expected=OK):
            nonlocal commits
            reply=self.send(COMMIT,expected=expected);commits+=1
            if expected==OK:
                eq('commit ack',len(reply),16);eq('private ADMITTED',lib.td_wire_test_phase(self.context),4)
                eq('private authorization exists',lib.td_wire_test_admission(self.context),4)
                self.clean_proof()
            return self
        def clean_proof(self):
            eq('private arena wiped',self.arena.raw,bytes(self.capacity))
            eq('DER workspace wiped',bytes(self.work),bytes(ct.sizeof(self.work)))
        def denied(self):
            eq('terminal enrollment',lib.td_wire_test_phase(self.context),5)
            eq('terminal SPDM',lib.td_wire_test_responder_state(),4)
            eq('admission/signature/record keys/scratch erased',lib.td_wire_test_erased(self.context),1)
            self.clean_proof()
        def poll(self,expected=OK):
            eq('periodic liveness',lib.td_enroll_poll(self.context),expected)
            if expected:self.denied()
            return self
        def close(self):
            lib.td_enroll_close(self.context);eq('close clears context',self.context.raw,bytes(len(self.context)))
            self.clean_proof()

    # Positive complete proofs cross arbitrary field/chunk boundaries; only
    # private buffers survive transfer and all proof bytes disappear on commit.
    for version,body,widths in [(4,2,(2048,)),(5,2,(1,2048,3,127)),(5,3,(257,2048))]:
        f=Fixture().begin();f.prepare(f.proof(version=version,body=body)).upload(widths).commit().poll()
        eq('encrypted lease check ack',len(f.send(CHECK)),16);f.close()
    Fixture(production=True).begin().prepare().upload().commit(ADMISSION)
    for field in FIELDS:
        f=Fixture().begin();data=f.proof();bad=bytearray(data[field]);bad[-1]^=1;data[field]=bytes(bad)
        f.prepare(data).upload().commit(ADMISSION)
    f=Fixture().begin();bad=bytearray(tdinfo);bad[16]^=1
    f.prepare(f.proof(tdinfo=bytes(bad))).upload().commit(ADMISSION)
    f=Fixture().begin();f.prepare(f.proof(reportdata=b'X'*64)).upload().commit(ADMISSION)
    f=Fixture().begin();data=f.proof()
    f.prepare(data,signature(other_key,possession_digest(f.report,data['quote']))).upload().commit(ADMISSION)

    # Authenticated but malformed application messages cannot reach verification.
    for mutate in [lambda p:b'XTDE'+p[4:],lambda p:p[:4]+b'\x02'+p[5:],
                   lambda p:p[:6]+b'\x01\0'+p[8:],lambda p:p[:15],lambda p:p[:1]]:
        f=Fixture();f.handle(f.sealed(mutate(frame(BEGIN,0,endpoint))),FORMAT)
    for payload in [endpoint[:-1],endpoint+b'X']:
        Fixture().send(BEGIN,payload,expected=SIZE)
    Fixture().send(BEGIN,b'\x04'+bytes(96),expected=ADMISSION)
    Fixture().send(BEGIN,endpoint,expected=ORDER,generation=1)
    f=Fixture().begin();f.send(BEGIN,endpoint,expected=ORDER,generation=0)
    for op in [PREPARE,DATA,COMMIT,CHECK]:
        Fixture().send(op,expected=ORDER)
    f=Fixture().begin();f.send(99,expected=FORMAT)
    for op in [PREPARE,DATA,COMMIT,CHECK]:
        f=Fixture().begin();f.send(op,expected=ORDER,generation=2**64-1)
    for payload in [bytes(123),bytes(125)]:
        f=Fixture().begin();f.send(PREPARE,payload,expected=SIZE)
    limits=[16384,16384,16384,32768,32768,4096,4096]
    for field in range(7):
        for value in [0,limits[field]+1,2**32-1]:
            f=Fixture().begin();lengths=[1]*7;lengths[field]=value
            f.send(PREPARE,struct.pack('<7I',*lengths)+bytes(96),expected=SIZE)
    f=Fixture().begin();f.send(PREPARE,struct.pack('<7I',*limits)+bytes(96),expected=SIZE)
    f=Fixture(capacity=1).begin();f.send(PREPARE,struct.pack('<7I',*([1]*7))+bytes(96),expected=SIZE)
    f=Fixture().begin();f.send(DATA,struct.pack('<I',0)+b'X',expected=ORDER)
    f=Fixture().begin().prepare();f.send(PREPARE,bytes(124),expected=ORDER)
    f=Fixture().begin().prepare();f.send(COMMIT,expected=ORDER)
    for count in [0,2049]:
        f=Fixture().begin().prepare();f.send(DATA,struct.pack('<I',0)+b'X'*count,expected=SIZE)
    for offset in [1,2**32-1]:
        f=Fixture().begin().prepare();f.send(DATA,struct.pack('<I',offset)+b'X',expected=ORDER)
    f=Fixture().begin().prepare();f.send(DATA,struct.pack('<I',0)+f.blob[:1])
    f.send(DATA,struct.pack('<I',0)+f.blob[:1],expected=ORDER)
    f=Fixture().begin();f.send(PREPARE,struct.pack('<7I',*([1]*7))+bytes(96))
    f.send(DATA,struct.pack('<I',0)+bytes(8),expected=SIZE)
    f=Fixture().begin().prepare().upload();f.send(COMMIT,b'X',expected=SIZE)
    f=Fixture().begin();f.send(CHECK,expected=ORDER)
    f=Fixture().begin().prepare().upload().commit();f.send(COMMIT,expected=ORDER)
    f=Fixture().begin().prepare().upload().commit();f.send(CHECK,b'X',expected=SIZE)

    # MAC/replay failures are terminal, including on an already admitted session.
    f=Fixture();record=f.sealed(frame(BEGIN,0,endpoint));f.handle(record);f.handle(record,TRANSPORT)
    for index in [0,4,5,6,7,-1,-16]:
        f=Fixture();record=bytearray(f.sealed(frame(BEGIN,0,endpoint)));record[index]^=1
        f.handle(bytes(record),TRANSPORT)
    for cut in [0,1,5,6,22,23,50]:
        f=Fixture();record=f.sealed(frame(BEGIN,0,endpoint));f.handle(record[:cut],SIZE if not cut else TRANSPORT)
    f=Fixture();record=f.sealed(frame(BEGIN,0,endpoint));f.handle(record+b'X',TRANSPORT)
    f=Fixture();f.handle(bytes(4161),SIZE)
    f=Fixture().begin().prepare().upload().commit();record=bytearray(f.sealed(frame(CHECK,f.generation)));record[-1]^=1
    f.handle(bytes(record),TRANSPORT)
    for capacity in [0,1,231]:
        f=Fixture();f.handle(f.sealed(frame(BEGIN,0,endpoint)),SIZE,capacity)
    f=Fixture();lib.td_wire_test_tx_overflow();f.send(BEGIN,endpoint,expected=TRANSPORT)
    f=Fixture().begin().prepare().upload();lib.td_wire_test_tx_overflow();f.commit(TRANSPORT)
    f=Fixture().begin();lib.td_wire_test_rx_overflow();f.send(PREPARE,bytes(124),expected=TRANSPORT)

    # Enforce time throughout reception and without incoming traffic.
    for phase in ['challenge','upload','admitted']:
        f=Fixture().begin()
        if phase!='challenge':f.prepare()
        if phase=='admitted':f.upload().commit()
        f.ticks=210 if phase=='admitted' else 110;f.poll(ADMISSION)
    for fault in ['wall rollback','ticks rollback','clock failure']:
        f=Fixture().begin().prepare()
        if fault=='wall rollback':f.wall=NOW-1
        elif fault=='ticks rollback':f.ticks=9
        else:f.clock_ok=0
        f.send(DATA,struct.pack('<I',0)+b'X',expected=ADMISSION)
    f=Fixture();f.random_ok=0;f.send(BEGIN,endpoint,expected=ADMISSION)
    f=Fixture().begin().prepare().upload().commit();f.wall=lib.td_wire_test_deadline(f.context);f.poll(ADMISSION)
    f=Fixture().begin().prepare();eq('replace real SPDM session',lib.td_test_open(1,0),0);f.poll(TRANSPORT)
    f=Fixture().begin().prepare();lib.td_test_close();f.poll(TRANSPORT)
    f=Fixture().begin().prepare();f.send(DATA,struct.pack('<I',0)+f.blob[:100]);f.close()

    # Context/arena/workspace/response descriptors and implicit roots stay
    # immutable on alias errors, even while useful pending proof bytes exist.
    f=Fixture().begin().prepare();f.send(DATA,struct.pack('<I',0)+f.blob[:100])
    record=ct.create_string_buffer(f.sealed(frame(DATA,f.generation,struct.pack('<I',100)+b'X')))
    response=ct.create_string_buffer(232);n=ct.c_size_t(232)
    rsp=lib.td_test_responder();rsp_size=lib.td_wire_test_responder_size()
    def snapshot():return (f.context.raw,f.arena.raw,bytes(f.work),ct.string_at(rsp,rsp_size),record.raw,response.raw,n.value)
    writable=[ct.addressof(f.context),ct.addressof(f.arena),ct.addressof(f.work),rsp]
    borrowed=[lib.td_wire_test_root(),lib.td_wire_test_platform(),lib.td_wire_test_chain()]
    for capacity in [0,1,231,232]:
        n.value=capacity
        for pointer in writable+borrowed:
            before=snapshot();args=(f.context,record,len(record)-1,pointer,ct.byref(n))
            eq('response alias',lib.td_enroll_handle(*args),ALIAS);eq('response alias no write',snapshot(),before)
    n.value=232
    for pointer in writable+borrowed+[ct.addressof(record),ct.addressof(response)]:
        before=snapshot()
        eq('length alias',lib.td_enroll_handle(f.context,record,len(record)-1,response,ct.cast(pointer,ct.POINTER(ct.c_size_t))),ALIAS)
        eq('length alias no write',snapshot(),before)
    for pointer in writable:
        before=snapshot();eq('record aliases owned memory',lib.td_enroll_handle(f.context,pointer,1,response,ct.byref(n)),ALIAS)
        eq('record alias no write',snapshot(),before)
    before=snapshot()
    eq('record/response alias',lib.td_enroll_handle(f.context,record,len(record)-1,record,ct.byref(n)),ALIAS)
    eq('record/response unchanged',snapshot(),before)
    for slot in [0,3,4]:
        args=[f.context,record,len(record)-1,response,ct.byref(n)];args[slot]=None;before=snapshot()
        eq('NULL no-write exception',lib.td_enroll_handle(*args),NULL);eq('NULL unchanged',snapshot(),before)
    # Root supplied only in TEST mode must protect all owned memory too.
    for pointer in writable:
        before=snapshot();eq('test root aliases owned memory',lib.td_enroll_test_handle(Der(pointer,1),f.context,record,len(record)-1,response,ct.byref(n)),ALIAS)
        eq('test root unchanged',snapshot(),before)
    f.close()

    # Initialization never destroys a live context or borrowed input.
    f=Fixture();before=(f.context.raw,f.arena.raw,bytes(f.work),ct.string_at(rsp,rsp_size))
    eq('reinit denied',lib.td_enroll_init(*f.args),STATE)
    eq('reinit no writes',(f.context.raw,f.arena.raw,bytes(f.work),ct.string_at(rsp,rsp_size)),before)
    f.close();eq('reopen TEST SPDM',lib.td_test_open(1,0),0)
    for slot,pointer in [(0,lib.td_wire_test_root()),(1,lib.td_wire_test_root()),
                         (5,lib.td_wire_test_root()),(7,lib.td_wire_test_root()),
                         (0,rsp),(5,ct.addressof(f.context)),(7,ct.addressof(f.arena)),
                         (2,ct.addressof(f.arena)),(3,ct.addressof(f.arena)),(4,ct.addressof(f.arena))]:
        args=f.args.copy();args[slot]=pointer;before=(f.context.raw,f.arena.raw,bytes(f.work),ct.string_at(rsp,rsp_size))
        eq('init alias',lib.td_enroll_init(*args),ALIAS)
        eq('init alias no write',(f.context.raw,f.arena.raw,bytes(f.work),ct.string_at(rsp,rsp_size)),before)
    for cap in [0,122881]:
        args=f.args.copy();args[6]=cap
        eq('invalid private capacity',lib.td_enroll_init(*args),SIZE)
        eq('no half context',f.context.raw,bytes(len(f.context)))
    f.policy.version=0;eq('invalid local policy',lib.td_enroll_init(*f.args),CONFIG)
    eq('invalid policy clears context',f.context.raw,bytes(len(f.context)))
    eq('no data key installation',lib.td_test_key_installs(),0);lib.td_test_close()
    print(f'Encrypted enrollment: {checks} assertions, {records} delivered records, {commits} complete-proof commit attempts PASS',flush=True)
    print('Hosted TEST identities/services; no actual TD/FPGA, runtime dispatcher integration or GPU key release.',flush=True)

def main():
    if os.environ.get('TD_ENROLL_LIBRARY'):run(load(os.environ['TD_ENROLL_LIBRARY']));return
    with tempfile.TemporaryDirectory(prefix='td-enrollment-') as folder:
        out=Path(folder)/'enrollment.so';bear=ROOT.parent/'gpu_verifier/third_party/BearSSL';ccroot=ROOT.parent/'cc_host'
        compiler=shlex.split(os.environ.get('CC_HOST','cc'))
        flags=['-std=c11','-Wall','-Wextra','-Werror','-O1','-g','-shared','-fPIC']
        flags+=['-I'+str(p) for p in [ROOT/'include',ROOT/'src',ROOT/'test',ccroot/'include',ccroot/'test',bear/'inc']]
        flags+=['-D'+s for s in ['TD_ENROLL_TEST_ROOT','TD_CONTROL_TEST_ROOT','TD_ADMISSION_TEST_ROOT','TD_PROOF_TEST_ROOT','TD_X509_TEST_ROOT','TD_COLLATERAL_TEST_KEY']]
        sources=[str(p) for p in sorted((ROOT/'src').glob('*.c'))]+[str(p) for p in sorted((ccroot/'src').glob('*.c'))]
        sources+=[str(ccroot/'test/td_spdm_fixture.c'),str(ROOT/'test/enroll_bridge.c')]
        if '--sanitize' in sys.argv:flags+=['-fsanitize=address,undefined','-fno-sanitize-recover=all','-fno-omit-frame-pointer']
        subprocess.run(compiler+flags+sources+[str(bear/'build/libbearssl.a'),'-o',str(out)],check=True)
        if '--sanitize' not in sys.argv:run(load(out));return
        env=os.environ.copy();env['TD_ENROLL_LIBRARY']=str(out)
        env['LD_PRELOAD']=subprocess.check_output(compiler+['-print-file-name=libasan.so'],text=True).strip()
        env['ASAN_OPTIONS']='detect_leaks=0:abort_on_error=1';env['UBSAN_OPTIONS']='halt_on_error=1';env['PYTHONMALLOC']='malloc'
        subprocess.run([sys.executable,str(Path(__file__).resolve())],env=env,check=True)

if __name__=='__main__':main()
