#!/usr/bin/env python3
"""Synthetic TD admission lifecycle; public TEST keys/clocks/entropy only.

Independent Python encodings and OpenSSL signatures exercise the complete C
proof verifier. These are neither genuine TD quotes nor a transport/runtime
integration. The ordinary API must reject the synthetic root. --sanitize
repeats this suite against instrumented verifier C in a preloaded ASan process;
the linked BearSSL archive and Python dependencies are not instrumented.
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

from cryptography.hazmat.primitives import hashes, serialization as ser
from cryptography.hazmat.primitives.asymmetric import ec, utils
from check_x509 import Der, SOURCE, cert, crl, key, sgx, wire, pem
from check_collateral import TCB, QE, KEYS, NOW, signed
from check_proof import Input, Workspace, FIELDS, make_quote

ROOT=Path(__file__).resolve().parents[1]
U8=ct.c_uint8; U64=ct.c_uint64
RNG=ct.CFUNCTYPE(ct.c_int,ct.c_void_p,ct.c_void_p,ct.c_size_t)
CLOCK=ct.CFUNCTYPE(ct.c_int,ct.c_void_p,ct.POINTER(U64),ct.POINTER(U64))
CLOCK_WINDOW=ct.CFUNCTYPE(ct.c_int,ct.c_void_p,ct.POINTER(U64),ct.POINTER(U64),ct.POINTER(U64))
OK,NULL,ALIAS,POLICY,STATE,CLOCK_ERROR,RANDOM,TIMEOUT,BINDING,PROOF,MEASUREMENT,POSSESSION,OVERFLOW=range(13)

class Policy(ct.Structure):
    _fields_=[('version',ct.c_uint32),('minimum_evaluation',ct.c_uint32),
              ('quote_versions',ct.c_uint32),('reserved',ct.c_uint32),
              ('epoch',U64),('challenge_ticks',U64),('lease_ticks',U64),('tdinfo',U8*400)]

class Services(ct.Structure):
    _fields_=[('random',RNG),('clock',CLOCK),('ctx',ct.c_void_p),('clock_window',ct.c_void_p)]

class Challenge(ct.Structure):
    _fields_=[('generation',U64),('nonce',U8*32),('policy_digest',U8*48),
              ('fpga_identity',U8*48),('reportdata',U8*64)]

class State(ct.Structure):
    _fields_=[('policy',Policy),('services',Services),('fpga_identity',U8*48),
              ('policy_digest',U8*48),('channel',U8*48),('endpoint',U8*97),
              ('nonce',U8*32),('reportdata',U8*64)]+[(n,U64) for n in
              ['generation','issued_unix','issued_ticks','last_unix','last_ticks','deadline_ticks','valid_until','last_unix_upper']]+[
              ('magic',ct.c_uint32),('state',ct.c_uint32)]

def policy_digest(p):
    return hashlib.sha384(b'CXLTEE TD policy v1\0'+struct.pack('<IIIIQQQ',
        p.version,p.minimum_evaluation,p.quote_versions,p.reserved,p.epoch,p.challenge_ticks,p.lease_ticks)
        +bytes(p.tdinfo)).digest()

def report_data(policy,identity,channel,nonce,generation,endpoint):
    return hashlib.sha512(b'CXLTEE TD channel quote v1\0'+policy+identity+channel+nonce+
        struct.pack('<Q',generation)+endpoint).digest()

def possession_digest(report,quote):
    return hashlib.sha384(b'CXLTEE TD endpoint possession v1\0'+report+hashlib.sha384(quote).digest()).digest()

def point(k):
    return k.public_key().public_bytes(ser.Encoding.X962,ser.PublicFormat.UncompressedPoint)

def signature(k,digest):
    r,s=utils.decode_dss_signature(k.sign(digest,ec.ECDSA(utils.Prehashed(hashes.SHA384()))))
    return r.to_bytes(48,'big')+s.to_bytes(48,'big')

def load(path):
    lib=ct.CDLL(str(path))
    arities={'init':4,'policy_digest':2,'reportdata':7,'possession_digest':3,
             'begin':4,'finish':5,'check':2,'revoke':1,'close':1}
    for name,n in arities.items():
        f=getattr(lib,'td_admission_'+name);f.argtypes=[ct.c_void_p]*n;f.restype=ct.c_int
    lib.td_admission_reportdata.argtypes=[ct.c_void_p]*4+[U64]+[ct.c_void_p]*2
    lib.td_admission_possession_digest.argtypes=[ct.c_void_p,Der,ct.c_void_p]
    lib.td_admission_test_finish.argtypes=[Der]+[ct.c_void_p]*5
    lib.td_admission_test_finish.restype=ct.c_int
    lib.td_admission_close.restype=lib.td_admission_revoke.restype=None
    return lib

def run(lib):
    checks=0
    def eq(label,actual,expected):
        nonlocal checks
        assert actual==expected,(label,actual,expected)
        checks+=1

    root_name='Intel SGX Root CA';ca_name='Intel SGX PCK Processor CA'
    root_key,ca_key,pck_key=[key(n) for n in (501,502,503)]
    root=cert(root_name,root_name,root_key,root_key,1,ca=True,path=1)
    ca=cert(ca_name,root_name,ca_key,root_key,2,ca=True,path=0)
    leaf=cert('Intel SGX PCK Certificate',ca_name,pck_key,ca_key,3,sgx_data=sgx())
    chain=pem(leaf)+pem(ca)+pem(root)
    signers=[cert('Intel SGX TCB Signing',root_name,k,root_key,n) for k,n in zip(KEYS,(4,5))]
    tcb=copy.deepcopy(TCB);tcb['fmspc']=b'FMSPC1'.hex();tcb['pceId']='0001'
    tcb['tcbLevels']=[tcb['tcbLevels'][0]]
    tcb['tcbLevels'][0]['tcb']['sgxtcbcomponents']=[{'svn':i+1} for i in range(16)]
    tcb['tcbLevels'][0]['tcb']['pcesvn']=513
    base={'root_crl':wire(crl(root_name,root_key)),'pck_crl':wire(crl(ca_name,ca_key)),
          'tcb_info':signed(tcb),'qe_identity':signed(QE,True),
          'tcb_signer':wire(signers[0]),'qe_signer':wire(signers[1])}
    tdinfo=bytes(16)+hashlib.sha384(b'TEST measured TD').digest()+bytes(336)
    identity=hashlib.sha384(b'TEST FPGA identity').digest()
    channel=hashlib.sha384(b'TEST private SPDM session binding').digest()
    endpoint_key=ec.derive_private_key(701,ec.SECP384R1());endpoint=point(endpoint_key)
    other_key=ec.derive_private_key(702,ec.SECP384R1())
    rootbuf=ct.create_string_buffer(wire(root));rootder=Der(ct.addressof(rootbuf),len(wire(root)))
    def policy():
        p=Policy(1,20,0x30,0,1,100,200);p.tdinfo[:]=tdinfo;return p

    class Fixture:
        def __init__(self,p=None,window=None):
            self.p=p or policy();self.wall=NOW;self.ticks=10;self.clock_ok=1;self.random_ok=1
            self.random_byte=0x42;self.sequence=[];self.a=State();self.challenge=Challenge()
            def clock_cb(_,wall,ticks):
                w,t,ok=self.sequence.pop(0) if self.sequence else (self.wall,self.ticks,self.clock_ok)
                wall[0]=w;ticks[0]=t;return ok
            def random_cb(_,out,n):
                ct.memset(out,self.random_byte,n);return self.random_ok
            self.rng=RNG(random_cb);self.clock=CLOCK(clock_cb);self.services=Services(self.rng,self.clock,None)
            if window is not None:
                self.window=window
                def window_cb(_,lo,hi,ticks):
                    lo[0]=self.wall;hi[0]=self.wall+self.window;ticks[0]=self.ticks
                    return self.clock_ok
                self.bounds=CLOCK_WINDOW(window_cb)
                self.services.clock_window=ct.cast(self.bounds,ct.c_void_p)
            eq('initialize',lib.td_admission_init(ct.byref(self.a),ct.byref(self.p),ct.byref(self.services),identity),OK)

        def begin(self,expected=OK,channel_=channel,endpoint_=endpoint):
            rc=lib.td_admission_begin(ct.byref(self.a),channel_,endpoint_,ct.byref(self.challenge))
            eq('begin',rc,expected)
            if rc==OK:
                eq('independent policy digest',bytes(self.challenge.policy_digest),policy_digest(self.p))
                eq('independent FPGA identity',bytes(self.challenge.fpga_identity),identity)
                eq('independent REPORTDATA',bytes(self.challenge.reportdata),self.report())
            else:
                eq('failed challenge zero',bytes(self.challenge),bytes(ct.sizeof(Challenge)))
                self.denied()
            return self

        def report(self,**change):
            values=dict(policy=policy_digest(self.p),identity=identity,channel=channel,
                        nonce=bytes(self.challenge.nonce),generation=self.challenge.generation,endpoint=endpoint)
            values.update(change);return report_data(**values)

        def proof(self,**options):
            options.setdefault('tdinfo',bytes(self.p.tdinfo));options.setdefault('reportdata',self.report())
            if options.get('body')==3:options.setdefault('service_td',bytes(48))
            return base|{'quote':make_quote(pck_key,chain,**options)}

        def finish(self,expected=OK,data=None,sig=None,channel_=channel,production=False):
            data=data or self.proof()
            sig=sig if sig is not None else signature(endpoint_key,possession_digest(self.report(),data['quote']))
            bufs=[ct.create_string_buffer(data[x]) for x in FIELDS]
            inp=Input(*[Der(ct.addressof(b),len(data[x])) for x,b in zip(FIELDS,bufs)])
            ws=Workspace();ct.memset(ct.byref(ws),0xa5,ct.sizeof(ws))
            args=(ct.byref(self.a),channel_,ct.byref(inp),ct.byref(ws),sig)
            rc=lib.td_admission_finish(*args) if production else lib.td_admission_test_finish(rootder,*args)
            eq('finish',rc,expected);eq('finish clears workspace',bytes(ws),bytes(ct.sizeof(ws)))
            if rc:self.denied()
            else:
                eq('private authorization',self.a.state,4)
                eq('consume nonce',bytes(self.a.nonce),bytes(32))
                eq('consume REPORTDATA',bytes(self.a.reportdata),bytes(64))
            return self

        def denied(self):
            eq('authorization revoked',self.a.state,1)
            for n in ['channel','endpoint','nonce','reportdata']:
                eq('revoked '+n,bytes(getattr(self.a,n)),bytes(len(getattr(self.a,n))))
            eq('revoked deadlines',(self.a.deadline_ticks,self.a.valid_until),(0,0))

        def check(self,expected=OK,channel_=channel):
            eq('check',lib.td_admission_check(ct.byref(self.a),channel_),expected)
            if expected:self.denied()
            return self

    # Independent encoding and successful v4/v5 full TEST proof authentication.
    for version,body in [(4,2),(5,2),(5,3)]:
        f=Fixture().begin();data=f.proof(version=version,body=body)
        out=ct.create_string_buffer(64)
        eq('policy helper',lib.td_admission_policy_digest(ct.byref(f.p),out),OK)
        eq('policy helper digest',out.raw[:48],policy_digest(f.p))
        eq('binding helper',lib.td_admission_reportdata(policy_digest(f.p),identity,channel,
            bytes(f.challenge.nonce),f.challenge.generation,endpoint,out),OK)
        eq('binding helper digest',out.raw,f.report())
        qbuf=ct.create_string_buffer(data['quote'])
        eq('possession helper',lib.td_admission_possession_digest(f.report(),Der(ct.addressof(qbuf),len(data['quote'])),out),OK)
        eq('possession helper digest',out.raw[:48],possession_digest(f.report(),data['quote']))
        f.finish(data=data).check()
        f.finish(STATE,data=data).check(STATE) # Consumed authorization cannot replay finish.
    Fixture().begin().finish(PROOF,production=True)

    # A valid quote with any mismatched exact TDINFO byte must be denied.
    for i in range(400):
        f=Fixture().begin();info=bytearray(tdinfo);info[i]^=1
        f.finish(MEASUREMENT,data=f.proof(tdinfo=bytes(info)))
    for field,value in [('version',0),('minimum_evaluation',0),('quote_versions',0),
                        ('quote_versions',0x31),('reserved',1),('epoch',0),('challenge_ticks',0),('lease_ticks',0)]:
        f=Fixture();setattr(f.p,field,value)
        eq('invalid policy '+field,lib.td_admission_init(ct.byref(f.a),ct.byref(f.p),ct.byref(f.services),identity),POLICY)
        eq('invalid init clears context',bytes(f.a),bytes(ct.sizeof(State)))
    for bit in range(64):
        p=policy();p.tdinfo[:8]=struct.pack('<Q',1<<bit)
        if bit in [27,28,30,31]:Fixture(p).begin().finish().check()
        else:
            f=Fixture()
            eq('unsupported/debug/migration attribute',lib.td_admission_init(ct.byref(f.a),ct.byref(p),ct.byref(f.services),identity),POLICY)
    p=policy();p.tdinfo[:]=bytes(400);f=Fixture()
    eq('empty MRTD',lib.td_admission_init(ct.byref(f.a),ct.byref(p),ct.byref(f.services),identity),POLICY)
    f=Fixture().begin();f.finish(MEASUREMENT,data=f.proof(version=5,body=3,service_td=b'X'*48))
    p=policy();p.quote_versions=1<<4;f=Fixture(p).begin();f.finish(MEASUREMENT,data=f.proof(version=5))
    p=policy();p.minimum_evaluation=21;Fixture(p).begin().finish(PROOF)

    # Fresh challenge binds every identity/session field independently.
    for field,value in [('policy',b'P'*48),('identity',b'I'*48),('channel',b'C'*48),
                        ('nonce',b'N'*32),('generation',2),('endpoint',point(other_key))]:
        f=Fixture().begin();f.finish(BINDING,data=f.proof(reportdata=f.report(**{field:value})))
    Fixture().begin().finish(BINDING,channel_=b'C'*48)
    f=Fixture().begin();data=f.proof()
    f.finish(POSSESSION,data=data,sig=signature(other_key,possession_digest(f.report(),data['quote'])))
    Fixture().begin().finish(POSSESSION,sig=bytes(96))
    f=Fixture().begin();data=f.proof();sig=signature(endpoint_key,possession_digest(f.report(),data['quote']))
    different=f.proof(seed=2);f.finish(POSSESSION,data=different,sig=sig)
    f=Fixture().begin();data=f.proof();f.begin();f.finish(BINDING,data=data) # Same test RNG; generation still binds.
    f=Fixture().begin();data=f.proof();bad=data.copy();bad['quote']=data['quote'][:-1]
    f.finish(PROOF,data=bad).finish(STATE,data=data)
    for field in FIELDS:
        f=Fixture().begin();data=f.proof();b=bytearray(data[field]);b[-1]^=1;data[field]=bytes(b)
        f.finish(PROOF,data=data)
    for ep in [bytes(97),b'\x04'+bytes(96),b'\x04'+b'\xff'*96,b'\x02'+endpoint[1:]]:
        Fixture().begin(BINDING,endpoint_=ep)
    Fixture().begin(BINDING,channel_=bytes(48))
    Fixture().begin(NULL,channel_=None);Fixture().begin(NULL,endpoint_=None)

    # Credential validity must cover the WHOLE bounded-time interval.
    Fixture(window=2).begin().finish().check()
    f=Fixture().begin().finish();expiry=f.a.valid_until
    f=Fixture(window=expiry-NOW).begin();f.finish(TIMEOUT)
    f=Fixture(window=2).begin().finish();f.wall=f.a.valid_until-1;f.check(TIMEOUT)
    Fixture(window=-1).begin(CLOCK_ERROR)
    f=Fixture(window=3).begin();f.window=2;f.finish(CLOCK_ERROR)
    # Trusted callback faults, both clocks, exact boundary expiry, overflow.
    for mode in ['failure','zero']:
        f=Fixture();f.random_ok=0 if mode=='failure' else 1;f.random_byte=0 if mode=='zero' else 0x42
        f.begin(RANDOM)
    for wall,ticks,ok in [(0,10,1),(NOW,10,0)]:
        f=Fixture();f.sequence=[(wall,ticks,ok)];f.begin(CLOCK_ERROR)
    for after in [(NOW,110,1),(NOW-1,11,1),(NOW,9,1),(NOW,11,0)]:
        f=Fixture().begin();f.sequence=[after];f.finish(TIMEOUT if after[1]==110 else CLOCK_ERROR)
    for after in [(NOW,110,1),(NOW-1,11,1),(NOW,9,1),(NOW,11,0)]:
        f=Fixture().begin();f.sequence=[(NOW,10,1),after];f.finish(TIMEOUT if after[1]==110 else CLOCK_ERROR)
    f=Fixture().begin().finish();deadline=f.a.valid_until;f.wall=deadline;f.check(TIMEOUT)
    for wall,ticks,ok,expected in [(NOW,210,1,TIMEOUT),(NOW-1,11,1,CLOCK_ERROR),
                                 (NOW,9,1,CLOCK_ERROR),(NOW,11,0,CLOCK_ERROR)]:
        f=Fixture().begin().finish();f.sequence=[(wall,ticks,ok)];f.check(expected)
    f=Fixture().begin().finish();f.ticks=209;f.check();f.ticks=210;f.check(TIMEOUT)
    f=Fixture().begin().finish();deadline=f.a.valid_until
    f=Fixture().begin();f.sequence=[(NOW,10,1),(deadline,11,1)];f.finish(TIMEOUT)
    f=Fixture();f.a.generation=2**64-1;f.begin(OVERFLOW)
    f=Fixture();f.ticks=2**64-100;f.begin(OVERFLOW)
    p=policy();p.lease_ticks=2**64-1;Fixture(p).begin().finish(OVERFLOW)
    f=Fixture().begin().finish();f.check(BINDING,channel_=b'B'*48)
    Fixture().begin().finish().check(NULL,channel_=None)
    f=Fixture().begin().finish();f.begin();f.check(STATE)
    f=Fixture().begin().finish();generation=f.a.generation
    lib.td_admission_revoke(ct.byref(f.a));f.denied();eq('generation retained',f.a.generation,generation)
    f.wall=NOW-1;f.begin(CLOCK_ERROR) # Revoke does not reset clock high-water.
    f=Fixture().begin().finish();f.p.epoch+=1
    eq('policy replace',lib.td_admission_init(ct.byref(f.a),ct.byref(f.p),ct.byref(f.services),identity),OK)
    f.check(STATE);lib.td_admission_close(ct.byref(f.a));eq('close wipes all',bytes(f.a),bytes(ct.sizeof(State)))

    # Invalid pointers that are representable as API NULL and valid-storage aliases.
    f=Fixture().begin();before=bytes(f.a)
    eq('null challenge',lib.td_admission_begin(ct.byref(f.a),channel,endpoint,None),NULL)
    eq('null challenge no write',bytes(f.a),before)
    for fcall in [lambda:lib.td_admission_init(None,ct.byref(f.p),ct.byref(f.services),identity),
                  lambda:lib.td_admission_begin(None,channel,endpoint,ct.byref(f.challenge)),
                  lambda:lib.td_admission_finish(None,channel,None,None,None),
                  lambda:lib.td_admission_check(None,channel)]:eq('NULL context',fcall(),NULL)
    for arg in range(4):
        f=Fixture().begin();data=f.proof();bufs=[ct.create_string_buffer(data[x]) for x in FIELDS]
        inp=Input(*[Der(ct.addressof(b),len(data[x])) for x,b in zip(FIELDS,bufs)]);ws=Workspace()
        args=[channel,ct.byref(inp),ct.byref(ws),bytes(96)];args[arg]=None
        eq('finish NULL consumes',lib.td_admission_test_finish(rootder,ct.byref(f.a),*args),NULL);f.denied()
    f=Fixture().begin();ws=Workspace();inp=Input();sig=ct.create_string_buffer(96)
    for i in range(3):
        args=[ct.byref(f.p),ct.byref(f.services),identity];args[i]=ct.byref(f.a)
        before=bytes(f.a);eq('init alias',lib.td_admission_init(ct.byref(f.a),*args),ALIAS)
        eq('init alias unchanged',bytes(f.a),before)
    for args in [(ct.byref(f.a),endpoint,ct.byref(f.challenge)),(channel,ct.byref(f.a),ct.byref(f.challenge)),
                 (channel,endpoint,ct.byref(f.a)),(ct.byref(f.challenge),endpoint,ct.byref(f.challenge)),
                 (channel,ct.byref(f.challenge),ct.byref(f.challenge))]:
        before=(bytes(f.a),bytes(f.challenge))
        eq('begin alias',lib.td_admission_begin(ct.byref(f.a),*args),ALIAS)
        eq('begin alias unchanged',(bytes(f.a),bytes(f.challenge)),before)
    before=bytes(f.a);eq('check alias',lib.td_admission_check(ct.byref(f.a),ct.byref(f.a)),ALIAS)
    eq('check alias unchanged',bytes(f.a),before)
    # Alias each fixed input and each blob with each writable region.
    for target in [f.a,ws]:
        for which in ['channel','signature','descriptor','root']+FIELDS:
            inp=Input();ct.memset(ct.byref(ws),0xa5,ct.sizeof(ws))
            args=[ct.byref(f.a),channel,ct.byref(inp),ct.byref(ws),sig];rootarg=rootder
            address=ct.addressof(target)
            if which=='channel':args[1]=address
            elif which=='signature':args[4]=address
            elif which=='descriptor':args[2]=address
            elif which=='root':rootarg=Der(address,1)
            else:setattr(inp,which,Der(address,1))
            before=(bytes(f.a),bytes(ws),bytes(inp))
            eq('finish alias '+which,lib.td_admission_test_finish(rootarg,*args),ALIAS)
            eq('finish alias unchanged',(bytes(f.a),bytes(ws),bytes(inp)),before)
    before=bytes(f.a)
    eq('workspace/context alias',lib.td_admission_finish(ct.byref(f.a),channel,ct.byref(inp),ct.byref(f.a),sig),ALIAS)
    eq('workspace/context unchanged',bytes(f.a),before)
    for which in ['policy','reportdata','possession']:
        b=ct.create_string_buffer(512);ct.memset(b,0xa5,512);before=b.raw
        if which=='policy':rc=lib.td_admission_policy_digest(b,b)
        elif which=='reportdata':rc=lib.td_admission_reportdata(b,identity,channel,b'X'*32,1,endpoint,b)
        else:rc=lib.td_admission_possession_digest(b,Der(ct.addressof(b),100),b)
        eq('helper alias',rc,ALIAS);eq('helper alias unchanged',b.raw,before)
    print(f'TD admission independent synthetic lifecycle/alias assertions: {checks} PASS',flush=True)

def main():
    if os.environ.get('TD_ADMISSION_LIBRARY'):
        run(load(os.environ['TD_ADMISSION_LIBRARY']));return
    with tempfile.TemporaryDirectory(prefix='td-admission-') as folder:
        tmp=Path(folder);bear=ROOT.parent/'gpu_verifier/third_party/BearSSL'
        compiler=shlex.split(os.environ.get('CC_HOST','cc'))
        flags=['-std=c11','-Wall','-Wextra','-Werror','-O1','-g','-shared','-fPIC',
               '-I'+str(ROOT/'include'),'-I'+str(ROOT/'src'),'-I'+str(ROOT/'test'),'-I'+str(bear/'inc')]
        flags += ['-D'+s for s in ['TD_ADMISSION_TEST_ROOT','TD_PROOF_TEST_ROOT','TD_X509_TEST_ROOT','TD_COLLATERAL_TEST_KEY']]
        sources=[str(ROOT/'src'/(s+'.c')) for s in SOURCE+
                 ['td_quote','td_quote_crypto','td_json','td_collateral','td_pem','td_proof','td_admission']]
        out=tmp/'admission.so'
        if '--sanitize' in sys.argv:flags+=['-fsanitize=address,undefined','-fno-sanitize-recover=all','-fno-omit-frame-pointer']
        subprocess.run(compiler+flags+sources+[str(bear/'build/libbearssl.a'),'-o',str(out)],check=True)
        if '--sanitize' not in sys.argv:run(load(out));return
        env=os.environ.copy();env['TD_ADMISSION_LIBRARY']=str(out)
        env['LD_PRELOAD']=subprocess.check_output(compiler+['-print-file-name=libasan.so'],text=True).strip()
        env['ASAN_OPTIONS']='detect_leaks=0:abort_on_error=1';env['UBSAN_OPTIONS']='halt_on_error=1'
        env['PYTHONMALLOC']='malloc'
        subprocess.run([sys.executable,str(Path(__file__).resolve())],env=env,check=True)

if __name__=='__main__':main()
