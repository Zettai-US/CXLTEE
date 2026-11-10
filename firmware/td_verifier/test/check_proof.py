#!/usr/bin/env python3
"""Complete synthetic Intel-profile proof composition; NOT a genuine TD.

All private scalars are public TEST values. The ordinary production API must
reject these roots. Optional QVL checks run every PKI/collateral/quote stage.
"""
import copy
import ctypes as ct
import datetime as dt
import hashlib
import json
import os
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from cryptography import x509
from check_quote import point, sign, VENDOR
from check_x509 import Der, SOURCE, cert, crl, key, sgx, wire, pem, NOW as CERT_NOW, DAY
from check_collateral import TCB, QE, KEYS, NOW, Result as CollateralResult, signed, quote as unsigned_quote

ROOT = Path(__file__).resolve().parents[1]
FIELDS = ['quote','root_crl','pck_crl','tcb_info','qe_identity','tcb_signer','qe_signer']


class Input(ct.Structure):
    _fields_ = [(x,Der) for x in FIELDS]


class Workspace(ct.Structure):
    _fields_ = [('der',ct.c_uint8*9216)]


class Result(ct.Structure):
    _fields_ = [('quote_version',ct.c_uint16),('body_type',ct.c_uint16),
                ('report_len',ct.c_uint16),('reserved',ct.c_uint16),('report',ct.c_uint8*648),
                ('fmspc',ct.c_uint8*6),('pce_id',ct.c_uint8*2),('verified_at',ct.c_uint64),
                ('valid_until',ct.c_uint64),
                ('root_crl_number',ct.c_uint64),('pck_crl_number',ct.c_uint64),
                ('collateral',CollateralResult)]


def make_quote(pck_key, chain, version=4, body=2, seed=1, corrupt_binding=False, launch=None, current=None,
               tdinfo=None, reportdata=None, service_td=None):
    att = key(3000+seed)
    template = unsigned_quote(version,body,launch,current)
    offset = 48 if version==4 else 54
    size = 584 if body==2 else 648
    report = bytearray(template[offset:offset+size])
    report[136:184] = hashlib.sha384(b'TEST-MRTD'+bytes([seed])).digest()
    report[520:584] = hashlib.sha512(b'TEST-REPORTDATA'+bytes([seed])).digest()
    if body==3: report[600:648] = hashlib.sha384(b'TEST-MRSERVICETD').digest()
    if tdinfo is not None:
        assert len(tdinfo)==400
        report[120:520]=tdinfo
    if reportdata is not None:
        assert len(reportdata)==64
        report[520:584]=reportdata
    if service_td is not None:
        assert body==3 and len(service_td)==48
        report[600:648]=service_td
    header = template[:offset]
    td = header+report
    auth = hashlib.sha256(b'TEST-AUTH'+bytes([seed])).digest()
    ak = point(att)[1:]
    qeoff=offset+size+4+128+6
    qe=bytearray(template[qeoff:qeoff+384])
    qe[320:384]=hashlib.sha256(ak+auth).digest()+bytes(32)
    if corrupt_binding: qe[320]^=1
    inner=qe+sign(pck_key,qe)+struct.pack('<H',len(auth))+auth+struct.pack('<HI',5,len(chain))+chain
    signatures=sign(att,td)+ak+struct.pack('<HI',6,len(inner))+inner
    return td+struct.pack('<I',len(signatures))+signatures


def chain_in_quote(q):
    version=struct.unpack_from('<H',q)[0]
    offset=48 if version==4 else 54
    size=584 if version==4 else struct.unpack_from('<I',q,50)[0]
    authlenoff=offset+size+4+128+6+384+64
    authlen=struct.unpack_from('<H',q,authlenoff)[0]
    start=authlenoff+2+authlen+6
    return q[start:]


def build(tmp):
    bear=ROOT.parent/'gpu_verifier/third_party/BearSSL'
    flags=['-std=c11','-Wall','-Wextra','-Werror','-O2','-I'+str(ROOT/'include'),
           '-I'+str(ROOT/'src'),'-I'+str(ROOT/'test'),'-I'+str(bear/'inc'),
           '-DTD_PROOF_TEST_ROOT','-DTD_X509_TEST_ROOT','-DTD_COLLATERAL_TEST_KEY']
    sources=[str(ROOT/'src'/(s+'.c')) for s in SOURCE+['td_quote','td_quote_crypto','td_json','td_collateral','td_pem','td_proof']]
    cmd=shlex.split(os.environ.get('CC_HOST','cc'))+flags+['-shared','-fPIC']+sources
    cmd += [str(bear/'build/libbearssl.a'),'-o',str(tmp/'proof.so')]
    subprocess.run(cmd,check=True)
    lib=ct.CDLL(str(tmp/'proof.so'))
    arg=[ct.POINTER(Input),ct.c_uint64,ct.c_uint32,ct.POINTER(Workspace),ct.POINTER(Result)]
    lib.td_proof_verify.argtypes=arg;lib.td_proof_verify.restype=ct.c_int
    lib.td_proof_test_verify.argtypes=[Der]+arg;lib.td_proof_test_verify.restype=ct.c_int
    return lib,flags,sources,bear


def main():
    root_name='Intel SGX Root CA'; ca_name='Intel SGX PCK Processor CA'
    root_key,ca_key,pck_key=[key(n) for n in (201,202,203)]
    root=cert(root_name,root_name,root_key,root_key,1,ca=True,path=1)
    ca=cert(ca_name,root_name,ca_key,root_key,2,ca=True,path=0)
    leaf=cert('Intel SGX PCK Certificate',ca_name,pck_key,ca_key,3,sgx_data=sgx())
    signers=[cert('Intel SGX TCB Signing',root_name,k,root_key,n) for k,n in zip(KEYS,(4,5))]
    chain=pem(leaf)+pem(ca)+pem(root)
    tcb=copy.deepcopy(TCB);tcb['fmspc']=b'FMSPC1'.hex();tcb['pceId']='0001'
    tcb['tcbLevels']=[tcb['tcbLevels'][0]]
    tcb['tcbLevels'][0]['tcb']['sgxtcbcomponents']=[{'svn':i+1} for i in range(16)]
    tcb['tcbLevels'][0]['tcb']['pcesvn']=513
    base={'quote':make_quote(pck_key,chain),'root_crl':wire(crl(root_name,root_key)),
          'pck_crl':wire(crl(ca_name,ca_key)),'tcb_info':signed(tcb),'qe_identity':signed(QE,True),
          'tcb_signer':wire(signers[0]),'qe_signer':wire(signers[1])}
    qvl=None; comparisons=checks=strict_differences=0
    if os.environ.get('TD_QVL_CHECKOUT'):
        ref=Path(os.environ['TD_QVL_CHECKOUT'])
        assert subprocess.check_output(['git','rev-parse','HEAD'],cwd=ref,text=True).strip()=='d12717e3f1f2ab81313f88001fd902b5ef5f9c8c'
        subprocess.run(['git','diff','--exit-code','HEAD','--','Src'],cwd=ref,check=True)
        qvl=ct.CDLL(str(ref/'Src/Build/Release/out/lib/libQuoteVerification.so'))
        qvl.sgxAttestationVerifyPCKCertificate.argtypes=[ct.c_char_p,ct.POINTER(ct.c_char_p),ct.c_char_p,ct.POINTER(ct.c_long)]
        for name in ['sgxAttestationVerifyTCBInfo','sgxAttestationVerifyEnclaveIdentity']:
            getattr(qvl,name).argtypes=[ct.c_char_p]*4+[ct.POINTER(ct.c_long)]
        qvl.sgxAttestationVerifyQuote.argtypes=[ct.c_void_p,ct.c_uint32]+[ct.c_char_p]*4

    def oracle(data,when):
        date=ct.c_long(when)
        embedded=chain_in_quote(data['quote']).rstrip(b'\0')
        leaf_pem=embedded[:embedded.index(b'-----END CERTIFICATE-----')+len(b'-----END CERTIFICATE-----')]+b'\n'
        revocations=(ct.c_char_p*2)(pem(data['root_crl'],False),pem(data['pck_crl'],False))
        statuses=[qvl.sgxAttestationVerifyPCKCertificate(embedded,revocations,pem(root),ct.byref(date)),
            qvl.sgxAttestationVerifyTCBInfo(data['tcb_info'],pem(data['tcb_signer'])+pem(root),revocations[0],pem(root),ct.byref(date)),
            qvl.sgxAttestationVerifyEnclaveIdentity(data['qe_identity'],pem(data['qe_signer'])+pem(root),revocations[0],pem(root),ct.byref(date)),
            qvl.sgxAttestationVerifyQuote(data['quote'],len(data['quote']),leaf_pem,revocations[1],data['tcb_info'],data['qe_identity'])]
        return statuses

    with tempfile.TemporaryDirectory(prefix='td-proof-') as folder:
        tmp=Path(folder);lib,flags,sources,bear=build(tmp)
        vectors=(tmp/'vectors.dat').open('wb');vectors.write(b'TDPROOF2')
        def run(name,ok,delta=None,*,when=NOW,floor=20,production=False,compare=False,qvl_expected=None):
            nonlocal checks,comparisons,strict_differences
            data=base| (delta or {})
            rootbuf=ct.create_string_buffer(wire(root))
            bufs=[ct.create_string_buffer(data[x]) for x in FIELDS]
            inp=Input(*[Der(ct.addressof(b),len(data[x])) for x,b in zip(FIELDS,bufs)])
            ws=Workspace();out=Result()
            ct.memset(ct.byref(ws),0xa5,ct.sizeof(ws));ct.memset(ct.byref(out),0xa5,ct.sizeof(out))
            args=(ct.byref(inp),when,floor,ct.byref(ws),ct.byref(out))
            rc=lib.td_proof_verify(*args) if production else lib.td_proof_test_verify(Der(ct.addressof(rootbuf),len(wire(root))),*args)
            assert (rc==0)==ok,(name,rc,ok)
            assert bytes(ws)==bytes(ct.sizeof(ws)),(name,'scratch not cleared')
            if rc: assert bytes(out)==bytes(ct.sizeof(out)),(name,'failed output not zero')
            else:
                version=struct.unpack_from('<H',data['quote'])[0];offset=48 if version==4 else 54
                size=584 if version==4 else struct.unpack_from('<I',data['quote'],50)[0]
                assert out.quote_version==version and out.body_type==(2 if size==584 else 3) and out.report_len==size
                assert bytes(out.report)==data['quote'][offset:offset+size]+bytes(648-size)
                assert bytes(out.fmspc)==b'FMSPC1' and bytes(out.pce_id)==b'\0\1' and out.verified_at==when
                assert out.valid_until>when,(name,'missing complete proof validity horizon',out.valid_until)
                expected_certs=x509.load_pem_x509_certificates(chain_in_quote(data['quote']).rstrip(b'\0'))
                expected_certs += [x509.load_der_x509_certificate(data[x]) for x in ['tcb_signer','qe_signer']]
                deadlines=[int(c.not_valid_after_utc.timestamp())+1 for c in expected_certs]
                deadlines += [int(x509.load_der_x509_crl(data[x]).next_update_utc.timestamp()) for x in ['root_crl','pck_crl']]
                deadlines += [int(dt.datetime.fromisoformat(next(iter(json.loads(data[x]).values()))['nextUpdate']).timestamp()) for x in ['tcb_info','qe_identity']]
                assert out.valid_until==min(deadlines),(name,'full horizon mismatch',out.valid_until,deadlines)
                assert out.root_crl_number==10 and out.pck_crl_number==10
                assert out.collateral.tcb_evaluation_number==20 and out.collateral.qe_evaluation_number==20
            vectors.write(struct.pack('<IQII',int(ok),when,floor,int(production)))
            for blob in [wire(root)]+[data[x] for x in FIELDS]:vectors.write(struct.pack('<I',len(blob))+blob)
            vectors.write(bytes(out));checks+=1
            if compare and qvl:
                statuses=oracle(data,when)
                expected=ok if qvl_expected is None else qvl_expected
                assert all(x==0 for x in statuses)==expected,(name,'QVL',statuses,expected)
                if qvl_expected is None: comparisons+=1
                else:
                    assert not ok and qvl_expected,'only explicit stricter denial may differ'
                    strict_differences+=1

        run('complete synthetic proof',True,compare=True)
        short_after=dt.datetime.fromtimestamp(NOW+5,dt.timezone.utc)
        short_leaf=cert('Intel SGX PCK Certificate',ca_name,pck_key,ca_key,3,sgx_data=sgx(),not_after=short_after)
        run('leaf inclusive expiry horizon',True,{'quote':make_quote(pck_key,pem(short_leaf)+pem(ca)+pem(root))},compare=True)
        short_ca=cert(ca_name,root_name,ca_key,root_key,2,ca=True,path=0,not_after=short_after)
        run('CA inclusive expiry horizon',True,{'quote':make_quote(pck_key,pem(leaf)+pem(short_ca)+pem(root))},compare=True)
        for i,field in enumerate(['tcb_signer','qe_signer']):
            short_signer=cert('Intel SGX TCB Signing',root_name,KEYS[i],root_key,4+i,not_after=short_after)
            run('signer inclusive expiry horizon',True,{field:wire(short_signer)},compare=True)
        for field,issuer,issuer_key in [('root_crl',root_name,root_key),('pck_crl',ca_name,ca_key)]:
            run('CRL exclusive expiry horizon',True,{field:wire(crl(issuer,issuer_key,after=short_after))},compare=True)
        run('production anchor rejects test identity',False,production=True)
        for version,body in [(5,2),(5,3)]:run('v5 complete proof',True,{'quote':make_quote(pck_key,chain,version,body)},compare=True)
        for which in ['launch','current']:
            for svn in [bytes([4,3,4]+[0]*13),bytes([5,3,0]+[0]*13),bytes([5,255,4]+[0]*13)]:
                run('signed TDX1.5 '+which+' SVN rejection',False,
                    {'quote':make_quote(pck_key,chain,5,3,**{which:svn})},compare=True,
                    # QVL checkForRelaunch preserves UpToDate launch status when
                    # current module is OutOfDate. Our policy requires BOTH OK.
                    qvl_expected=True if which=='current' and svn[0]==4 else None)
        for seed in [2,3]:run('different authenticated TD report',True,{'quote':make_quote(pck_key,chain,seed=seed)},compare=True)
        for rev in [3]:run('PCK revoked',False,{'pck_crl':wire(crl(ca_name,ca_key,[rev]))},compare=True)
        for rev in [2,4,5]:run('CA or signer revoked',False,{'root_crl':wire(crl(root_name,root_key,[rev]))},compare=True)
        run('expired CRL',False,{'root_crl':wire(crl(root_name,root_key,before=CERT_NOW-2*DAY,after=CERT_NOW-DAY))},compare=True)
        run('future verification time',False,when=NOW+400*86400,compare=True)
        run('zero verification time',False,when=0)
        run('evaluation floor rollback',False,floor=21)
        wrong_leaf=cert('Intel SGX PCK Certificate',ca_name,key(888),ca_key,9,sgx_data=sgx())
        wrong_chain=pem(wrong_leaf)+pem(ca)+pem(root)
        # Keep QE signature from the original key, embed another valid certificate.
        run('authenticated PCK substitution',False,{'quote':make_quote(pck_key,wrong_chain)},compare=True)
        run('signed but wrong QE binding',False,{'quote':make_quote(pck_key,chain,corrupt_binding=True)},compare=True)
        run('signer swap',False,{'tcb_signer':base['qe_signer'],'qe_signer':base['tcb_signer']},compare=True)
        d=copy.deepcopy(tcb);d['fmspc']='001122334455'
        run('independently valid mismatched TCB',False,{'tcb_info':signed(d)},compare=True)
        d=copy.deepcopy(QE);d['mrsigner']='11'*32
        run('independently valid mismatched QE',False,{'qe_identity':signed(d,True)},compare=True)
        d=copy.deepcopy(tcb);d['tcbLevels'][0]['tcbStatus']='Revoked'
        run('platform revoked',False,{'tcb_info':signed(d)},compare=True)
        for field in ['tcb_info','qe_identity']:
            value=base[field].replace(b'"tcbEvaluationDataNumber":20',b'"tcbEvaluationDataNumber":21',1)
            run('collateral semantic tamper',False,{field:value},compare=True)
        q=base['quote']
        for offset in [12,48,48+64,48+136,48+520,48+584+4,48+584+4+64,770+128,770+384,770+384+64+2]:
            altered=bytearray(q);altered[offset]^=1
            run('authenticated quote/link mutation',False,{'quote':bytes(altered)},compare=True)
        # PEM parser strictness tested independently; these are complete-call controls.
        for pem_chain in [chain+b'X',chain+chain,chain.replace(b'CERTIFICATE',b'PUBLIC KEY',1),
                          pem(ca)+pem(leaf)+pem(root),pem(leaf)+pem(ca),pem(leaf)+pem(ca)+pem(ca)]:
            run('embedded chain shape/root/order',False,{'quote':make_quote(pck_key,pem_chain)})
        for pem_chain in [chain+b'\0',b' \n'+chain+b'\t',chain.replace(b'\n',b'\r\n')]:
            run('supported PEM representation',True,{'quote':make_quote(pck_key,pem_chain)})
        for field in FIELDS:
            run('empty '+field,False,{field:b''})
            run('truncated '+field,False,{field:base[field][:-7]})
            limit=16384 if field in ['quote','root_crl','pck_crl'] else 32768 if field in ['tcb_info','qe_identity'] else 4096
            run('oversized '+field,False,{field:bytes(limit+1)})
        for cut in [1,47,48,631,632,635,len(q)-1]:run('quote framing truncation',False,{'quote':q[:cut]})

        # All writable ranges are checked before modifying either aliased area.
        buffers=[ct.create_string_buffer(base[x]) for x in FIELDS]
        inp=Input(*[Der(ct.addressof(b),len(base[x])) for x,b in zip(FIELDS,buffers)])
        ws=Workspace();out=Result()
        for address in [ct.addressof(inp),ct.addressof(ws)]+[ct.addressof(b) for b in buffers]:
            before=[bytes(inp),bytes(ws),*[bytes(b) for b in buffers]]
            rc=lib.td_proof_verify(ct.byref(inp),NOW,20,ct.byref(ws),ct.cast(address,ct.POINTER(Result)))
            assert rc==2 and before==[bytes(inp),bytes(ws),*[bytes(b) for b in buffers]],'output alias'
            checks+=1
        for address in [ct.addressof(inp),ct.addressof(out)]+[ct.addressof(b) for b in buffers]:
            before=[bytes(inp),bytes(out),*[bytes(b) for b in buffers]]
            rc=lib.td_proof_verify(ct.byref(inp),NOW,20,ct.cast(address,ct.POINTER(Workspace)),ct.byref(out))
            assert rc==2 and before==[bytes(inp),bytes(out),*[bytes(b) for b in buffers]],'scratch alias'
            checks+=1
        for field in FIELDS:
            bad=Input.from_buffer_copy(inp);getattr(bad,field).data=None
            ct.memset(ct.byref(ws),0xa5,ct.sizeof(ws));ct.memset(ct.byref(out),0xa5,ct.sizeof(out))
            rc=lib.td_proof_verify(ct.byref(bad),NOW,20,ct.byref(ws),ct.byref(out))
            assert rc==1 and bytes(ws)==bytes(ct.sizeof(ws)) and bytes(out)==bytes(ct.sizeof(out))
            checks+=1
        ct.memset(ct.byref(ws),0xa5,ct.sizeof(ws))
        assert lib.td_proof_verify(ct.byref(inp),NOW,20,ct.byref(ws),None)==1
        assert bytes(ws)==b'\xa5'*ct.sizeof(ws);checks+=1
        ct.memset(ct.byref(out),0xa5,ct.sizeof(out))
        assert lib.td_proof_verify(ct.byref(inp),NOW,20,None,ct.byref(out))==1
        assert bytes(out)==bytes(ct.sizeof(out));checks+=1
        assert lib.td_proof_verify(None,NOW,20,ct.byref(ws),ct.byref(out))==1
        assert bytes(ws)==bytes(ct.sizeof(ws)) and bytes(out)==bytes(ct.sizeof(out));checks+=1
        vectors.close()
        runner=tmp/'replay'
        cmd=shlex.split(os.environ.get('CC_HOST','cc'))+flags+['-O1','-g','-fsanitize=address,undefined','-fno-sanitize-recover=all']+sources
        cmd += [str(ROOT/'test/replay_proof.c'),str(bear/'build/libbearssl.a'),'-o',str(runner)]
        subprocess.run(cmd,check=True)
        subprocess.run([str(runner),str(tmp/'vectors.dat')],check=True)
        if os.environ.get('TD_PROOF_VECTOR_FILE'):
            Path(os.environ['TD_PROOF_VECTOR_FILE']).write_bytes((tmp/'vectors.dat').read_bytes())
    print(f'{checks} independent complete synthetic proof/alias checks: PASS')
    print(f'{comparisons} Intel QVL multi-stage proof comparisons: '+('PASS' if qvl else 'NOT RUN (optional)'))
    print(f'{strict_differences} explicitly stricter current-SVN policy differences checked')
    print('No production TD, measurement policy, trusted-clock provider or admission established.')


if __name__=='__main__':main()
