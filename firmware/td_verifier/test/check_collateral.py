#!/usr/bin/env python3
"""OpenSSL-signed synthetic collateral and modeled claims, never TD admission.

The test-only direct signer API is absent from ordinary firmware objects.
Optional pinned Intel QVL adapter compares TCB/QE decisions; its C API also
authenticates the genuine public collateral. Neither checks a real TD here.
"""
import copy
import ctypes as ct
import datetime as dt
import json
import os
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from cryptography.hazmat.primitives.asymmetric import ec
from check_quote import point, sign, VENDOR
from check_x509 import Der, Identity, SOURCE, pem

ROOT = Path(__file__).resolve().parents[1]
NOW = 1792992600
FIX = ROOT / 'test/fixtures/collateral'
TCB = json.loads((FIX / 'tcb-info.json').read_bytes())['tcbInfo']
QE = json.loads((FIX / 'qe-identity.json').read_bytes())['enclaveIdentity']
# Public TEST scalars. No private device/production identity is generated.
KEYS = [ec.derive_private_key(x, ec.SECP256R1()) for x in (901, 902)]
POINTS = [point(k) for k in KEYS]


class Result(ct.Structure):
    _fields_ = [('tcb_evaluation_number', ct.c_uint32),
                ('qe_evaluation_number', ct.c_uint32), ('next_update', ct.c_uint64)]


def compact(value):
    return json.dumps(value, separators=(',', ':')).encode()


def signed(body, qe=False, canonical=False):
    body = body if isinstance(body, bytes) else compact(body)
    field = b'enclaveIdentity' if qe else b'tcbInfo'
    digest_input = compact(json.loads(body)) if canonical else body
    return b'{"' + field + b'":' + body + b',"signature":"' + sign(KEYS[int(qe)], digest_input).hex().encode() + b'"}'


def claims():
    p = Identity()
    p.fmspc[:] = bytes.fromhex(TCB['fmspc'])
    p.pce_id[:] = bytes.fromhex(TCB['pceId'])
    top = TCB['tcbLevels'][0]['tcb']
    p.component_svn[:] = [c['svn'] for c in top['sgxtcbcomponents']]
    p.pce_svn = top['pcesvn']
    return p


def quote(version=4, body_type=2, launch=None, current=None):
    # Unsigned quote and fake PCK PEM: only structural/collateral evaluation.
    launch = launch or bytes([5, 3, 4] + [0]*13)
    td = bytearray(648 if body_type == 3 else 584)
    td[:16] = launch
    if body_type == 3:
        td[584:600] = current or launch
    qe = bytearray(384)
    qe[16:20] = bytes.fromhex(QE['miscselect'])
    qe[48:64] = bytes.fromhex(QE['attributes'])
    qe[128:160] = bytes.fromhex(QE['mrsigner'])
    struct.pack_into('<HH', qe, 256, QE['isvprodid'], 4)
    h = struct.pack('<HHII', version, 2, 0x81, 0) + VENDOR + bytes(20)
    if version == 5:
        h += struct.pack('<HI', body_type, len(td))
    nested = qe + bytes(64) + struct.pack('<HHI', 0, 5, 1) + b'X'
    sig = bytes(128) + struct.pack('<HI', 6, len(nested)) + nested
    return h + td + struct.pack('<I', len(sig)) + sig


def replace_bytes(q, offset, data):
    return q[:offset] + data + q[offset+len(data):]


def build(out):
    bear = ROOT.parent / 'gpu_verifier/third_party/BearSSL'
    cmd = shlex.split(os.environ.get('CC_HOST', 'cc'))
    cmd += ['-shared', '-fPIC', '-std=c11', '-Wall', '-Wextra', '-Werror', '-O2',
            '-DTD_COLLATERAL_TEST_KEY', '-I' + str(ROOT/'include'), '-I'+str(bear/'inc')]
    cmd += [str(ROOT/'src'/(s+'.c')) for s in SOURCE + ['td_quote', 'td_quote_crypto', 'td_json', 'td_collateral']]
    cmd += [str(bear/'build/libbearssl.a'), '-o', str(out)]
    subprocess.run(cmd, check=True)
    lib = ct.CDLL(str(out))
    fn = lib.td_collateral_test_verify
    fn.argtypes = [Der, Der, ct.c_void_p, ct.c_void_p, ct.c_uint64, ct.c_uint32,
                   ct.POINTER(Identity), ct.c_void_p, ct.c_size_t, ct.POINTER(Result)]
    fn.restype = ct.c_int
    return lib, fn


def main():
    checks = comparisons = signature_comparisons = 0
    oracle = signature_oracle = None
    if os.environ.get('TD_QVL_COLLATERAL_ORACLE'):
        qvl_lib = ct.CDLL(os.environ['TD_QVL_COLLATERAL_ORACLE'])
        oracle = qvl_lib.td_qvl_tcb_qe
        oracle.argtypes = [ct.c_char_p, ct.c_char_p, ct.c_void_p, ct.c_uint32,
                           ct.c_void_p, ct.c_size_t]
        oracle.restype = ct.c_int
        signature_oracle = qvl_lib.td_qvl_collateral_signature
        signature_oracle.argtypes = [ct.c_char_p,ct.c_int,ct.c_void_p]
        signature_oracle.restype = ct.c_int
    with tempfile.TemporaryDirectory(prefix='td-collateral-') as tmp:
        lib, fn = build(Path(tmp)/'collateral.so')
        basic_t, basic_e = signed(TCB), signed(QE, True)
        basic_q = quote()

        def run(name, ok, *, t=basic_t, e=basic_e, q=basic_q, p=None,
                now=NOW, floor=20, keys=POINTS, compare=False, auth=None):
            nonlocal checks, comparisons, signature_comparisons
            p = p or claims()
            bufs = [ct.create_string_buffer(x) for x in (t, e, *keys, q)]
            out = Result()
            ct.memset(ct.byref(out), 0xa5, ct.sizeof(out))
            rc = fn(Der(ct.addressof(bufs[0]), len(t)), Der(ct.addressof(bufs[1]), len(e)),
                    bufs[2], bufs[3], now, floor, ct.byref(p), bufs[4], len(q), ct.byref(out))
            assert (rc == 0) == ok, (name, rc, ok)
            if rc:
                assert bytes(out) == bytes(ct.sizeof(out)), (name, 'failure did not wipe output')
            else:
                assert out.tcb_evaluation_number >= floor and out.qe_evaluation_number >= floor
                assert out.next_update > now
            checks += 1
            if compare and oracle:
                qr = oracle(t, e, p.component_svn, p.pce_svn, bufs[4], len(q))
                assert (qr == 0) == ok, (name, 'QVL differs', rc, qr)
                comparisons += 1
            if auth is not None and signature_oracle:
                outcomes = [signature_oracle(data, is_qe, bufs[2+is_qe]) for is_qe,data in enumerate((t,e))]
                assert all(x == 0 for x in outcomes) == auth, (name,'QVL signature differs',outcomes,auth)
                signature_comparisons += 2

        run('separate signers', True, compare=True, auth=True)
        run('swapped signers', False, keys=POINTS[::-1], auth=False)
        run('substituted QE signer', False, keys=[POINTS[0], POINTS[0]], auth=False)
        run('invalid SEC1 prefix', False, keys=[b'\x03'+POINTS[0][1:], POINTS[1]])
        for version, body in [(5, 2), (5, 3)]:
            run('v5 positive', True, q=quote(version, body), compare=True)
        for floor, ok in [(0, True), (20, True), (21, False), (0xffffffff, False)]:
            run('evaluation floor', ok, floor=floor)
        for document, is_qe in [(TCB, False), (QE, True)]:
            def doccase(name, doc, ok=False, **kw):
                run(name, ok, **({'e': signed(doc, True)} if is_qe else {'t': signed(doc)}), **kw)
            expired = int(dt.datetime.fromisoformat(document['nextUpdate']).timestamp())
            for when in [0, NOW - 86400, expired, 0xffffffffffffffff]:
                run('invalid time', False, now=when)
            for field, val in [('version', 99), ('id', 'SGX'), ('issueDate', '2027-01-01T00:00:00Z'),
                               ('nextUpdate', '2026-10-25T00:00:00Z'), ('tcbEvaluationDataNumber', 19),
                               ('tcbEvaluationDataNumber', 4294967296), ('issueDate', '2026-02-30T00:00:00Z'),
                               ('nextUpdate', '2026-10-26T05:30:00Z')]:
                d = copy.deepcopy(document); d[field] = val
                doccase(field, d)
            for field in document:
                if field == 'tdxModuleIdentities':
                    continue
                d = copy.deepcopy(document); del d[field]
                doccase('missing '+field, d)
            for field in ['id', 'version', 'tcbLevels']:
                raw = compact(document)
                dup = raw[:-1] + b',"'+field.encode()+b'":'+compact(document[field])+b'}'
                doccase('duplicate '+field, dup)
                escaped = raw.replace(b'"'+field.encode()+b'":', b'"\\u0069'+field.encode()[1:]+b'":', 1)
                doccase('escaped key '+field, escaped)
            raw = compact(document)
            for tail in [b'\0', b'{}', b',', b'\xff']:
                doccase('trailing signed body', raw+tail)
            for bad in [b'"version":02', b'"version":-1', b'"version":2.0', b'"version":2e0',
                        b'"version":true', b'"version":null', b'"version":999999999999999999999']:
                field = b'"version":'+str(document['version']).encode()
                doccase('noncanonical number', raw.replace(field, bad, 1))
            d = copy.deepcopy(document); d['unrecognized'] = 1
            doccase('unknown field', d)
            d = copy.deepcopy(document); d['tcbLevels'][0]['tcbDate'] = '2027-01-01T00:00:00Z'
            doccase('level date after issue', d)
            for size in (0, 65):
                d = copy.deepcopy(document); d['tcbLevels'] = [d['tcbLevels'][0]]*size
                doccase('empty/too many levels', d)
            for state in ['OutOfDate', 'Revoked', 'ConfigurationNeeded', 'OutOfDateConfigurationNeeded',
                          'SWHardeningNeeded', 'ConfigurationAndSWHardeningNeeded', 'NewStatus']:
                d = copy.deepcopy(document); d['tcbLevels'][0]['tcbStatus'] = state
                doccase('bad selected status '+state, d, compare=state != 'NewStatus')
            d = copy.deepcopy(document); d['tcbLevels'].append(copy.deepcopy(d['tcbLevels'][0]))
            doccase('duplicate level', d)
            d = copy.deepcopy(document); d['tcbLevels'][0]['advisoryIDs'] = ['A']*33
            doccase('too many advisories', d)
            d = copy.deepcopy(document); d['tcbLevels'][0]['advisoryIDs'] = ['A']*32
            doccase('bounded advisory metadata', d, True)
            # Intel QVL reserializes the signed object; whitespace is insignificant.
            good = signed(document, is_qe)
            args = {'e': good} if is_qe else {'t': good}
            run('outer whitespace', True, auth=True, **{k: b' \n'+v+b'\t ' for k,v in args.items()})
            altered = good.replace(b'"version":', b'"version" :', 1)
            run('normalized body whitespace', True, auth=True, **({'e': altered} if is_qe else {'t': altered}))
            tampered = good.replace(b'"tcbEvaluationDataNumber":20', b'"tcbEvaluationDataNumber":21', 1)
            run('signed semantic change', False, auth=False, **({'e': tampered} if is_qe else {'t': tampered}))
            spaced = json.dumps(document, indent=2).encode()
            doccase('signature over raw pretty body rejected', spaced, False, auth=False)
            normalized = signed(spaced, is_qe, canonical=True)
            run('signature over normalized pretty body', True, auth=True, **({'e':normalized} if is_qe else {'t':normalized}))
            for text in ['quote"back\\line\nreturn\rtab\tback\bform\f/slash', '"', '\\', '\b', '\f', '\n', '\r', '\t', '/', '\\" tail', '{} [] 1 2']:
                d = copy.deepcopy(document); d['tcbLevels'][0]['advisoryIDs'] = [text]
                doccase('canonical ASCII string escapes', d, True, auth=True)
            for metadata in ['escaped slash \\/', 'escaped unicode \\u0041']:
                raw = compact(document).replace(b'"tcbStatus":"UpToDate"', b'"advisoryIDs":["'+metadata.encode()+b'"],"tcbStatus":"UpToDate"',1)
                doccase('unsupported noncanonical string escapes', raw)
                normal = signed(raw,is_qe,canonical=True)
                run('QVL valid escape outside strict firmware subset',False,auth=True,**({'e':normal} if is_qe else {'t':normal}))
            for off in range(len(good)-130, len(good)-2, 7):
                bad = good[:off] + (b'0' if good[off] != 48 else b'1') + good[off+1:]
                run('signature mutation', False, **({'e':bad} if is_qe else {'t':bad}))
            for cut in sorted(set([0, 1, 2, len(good)-1] + list(range(0, len(good), 47)))):
                run('truncation', False, **({'e':good[:cut]} if is_qe else {'t':good[:cut]}))
            run('oversized JSON', False, **({'e':good+b' '*32769} if is_qe else {'t':good+b' '*32769}))

        # Every one of the 16 SGX components gates acceptance.
        single = copy.deepcopy(TCB); single['tcbLevels'] = [single['tcbLevels'][0]]
        for i in range(16):
            d = copy.deepcopy(single); d['tcbLevels'][0]['tcb']['sgxtcbcomponents'][i]['svn'] = 1
            p = claims(); p.component_svn[i] = 0
            run('SGX component threshold', False, t=signed(d), p=p, compare=True)
            p.component_svn[i] = 1
            run('SGX component equality', True, t=signed(d), p=p, compare=True)
        for v, ok in [(12, False), (13, True), (65535, True)]:
            p = claims(); p.pce_svn = v
            run('PCE SVN', ok, t=signed(single), p=p, compare=True)
        for field in ['fmspc', 'pce_id']:
            p = claims(); getattr(p, field)[0] ^= 1
            run('PCK binding '+field, False, p=p)
        for family in ['sgxtcbcomponents', 'tdxtcbcomponents']:
            for v in [-1, 256, 1.5, '1']:
                d = copy.deepcopy(TCB); d['tcbLevels'][0]['tcb'][family][0]['svn'] = v
                run('component range', False, t=signed(d))
            for size in [0, 15, 17]:
                d = copy.deepcopy(TCB); d['tcbLevels'][0]['tcb'][family] = [{'svn':0}]*size
                run('component count', False, t=signed(d))
        d = copy.deepcopy(TCB); d['tcbLevels'].reverse()
        run('strict published order', False, t=signed(d))
        d = copy.deepcopy(single)
        low = copy.deepcopy(d['tcbLevels'][0]); low['tcb']['pcesvn'] -= 1
        d['tcbLevels'][0]['tcbStatus'] = 'Revoked'; d['tcbLevels'].append(low)
        run('no fallback past revoked match', False, t=signed(d), compare=True)

        # Nonzero major version skips only TDX components 0 and 1 in platform matching.
        for i in range(16):
            d = copy.deepcopy(single); d['tcbLevels'][0]['tcb']['tdxtcbcomponents'][i]['svn'] = 255
            run('TDX platform comparison index', i < 2, t=signed(d), compare=True)
        vzero = bytes([5, 0, 4] + [0]*13)
        d = copy.deepcopy(single); d['tcbLevels'][0]['tcb']['tdxtcbcomponents'][0]['svn'] = 5
        d['tcbLevels'][0]['tcb']['tdxtcbcomponents'][1]['svn'] = 0
        d.pop('tdxModuleIdentities')
        run('base module', True, t=signed(d), q=quote(launch=vzero), compare=True)
        empty_modules = copy.deepcopy(d); empty_modules['tdxModuleIdentities'] = []
        run('present empty module array', False, t=signed(empty_modules), q=quote(launch=vzero), compare=True)
        d['tcbLevels'][0]['tcb']['tdxtcbcomponents'][0]['svn'] = 6
        run('base module compares minor', False, t=signed(d), q=quote(launch=vzero), compare=True)
        for minor, major, ok in [(4,3,False),(5,3,True),(255,3,True),(5,255,False)]:
            svn = bytes([minor, major, 4] + [0]*13)
            run('module selection', ok, q=quote(launch=svn), compare=True)
            run('TDX1.5 current module selection', ok, q=quote(5,3,current=svn), compare=True)
        for which in ['launch','current']:
            run('TDX1.5 both platform SVNs', False, q=quote(5,3,**{which:bytes([5,3,0]+[0]*13)}), compare=True)
        for change in ['missing', 'duplicate', 'case_duplicate', 'unknown', 'empty', 'outdated', 'nonzero_attrs']:
            d = copy.deepcopy(TCB)
            mods = d['tdxModuleIdentities']
            if change == 'missing': d.pop('tdxModuleIdentities')
            elif change == 'duplicate': mods.append(copy.deepcopy(mods[0]))
            elif change == 'case_duplicate':
                m = copy.deepcopy(mods[0]); m['id'] = m['id'].lower(); mods.append(m)
            elif change == 'unknown': mods[0]['id'] = 'TDX_FF'
            elif change == 'empty': mods[0]['tcbLevels'] = []
            elif change == 'outdated': mods[0]['tcbLevels'][0]['tcbStatus'] = 'OutOfDate'
            else: mods[0]['attributes'] = '0100000000000000'
            run('module '+change, False, t=signed(d))
        d = copy.deepcopy(TCB); d['tdxModuleIdentities'][0]['id'] = 'tdx_03'
        run('case-insensitive module', True, t=signed(d), compare=True)
        for offset in [48+64,48+112]:
            run('module signer/attributes mismatch', False, q=replace_bytes(basic_q,offset,b'\x01'))

        qeoff = 48+584+4+128+6
        for state in ['ConfigurationNeeded', 'OutOfDateConfigurationNeeded']:
            d = copy.deepcopy(QE); high = copy.deepcopy(d['tcbLevels'][0])
            high['tcb']['isvsvn'] = 5; high['tcbStatus'] = state
            d['tcbLevels'].insert(0, high)
            run('unsupported unmatched QE status', False, e=signed(d, True), compare=True)
        for offset in [16,48,128,256]:
            run('QE identity mismatch', False, q=replace_bytes(basic_q,qeoff+offset,bytes([basic_q[qeoff+offset]^1])), compare=True)
        for svn, ok in [(0,False),(3,False),(4,True),(65535,True)]:
            run('QE SVN',ok,q=replace_bytes(basic_q,qeoff+258,struct.pack('<H',svn)),compare=True)
        for i in range(16):
            # Include every ignored attribute bit and every required attribute bit.
            mask = bytes.fromhex(QE['attributesMask'])[i]
            for bit in range(8):
                val = bytes([basic_q[qeoff+48+i]^(1<<bit)])
                run('QE attribute mask', not (mask & (1<<bit)),q=replace_bytes(basic_q,qeoff+48+i,val),compare=True)
        d = copy.deepcopy(QE); d['miscselect']='12340078'; d['miscselectMask']='ffff00ff'
        for misc, ok in [('12340078',True),('1234ff78',True),('78340012',False),('12350078',False)]:
            run('MISCSELECT wire endian and mask',ok,e=signed(d,True),q=replace_bytes(basic_q,qeoff+16,bytes.fromhex(misc)),compare=True)
        d = copy.deepcopy(QE); d['miscselect']='00000000'; d['miscselectMask']='01000000'
        run('MISCSELECT required low bit cannot be masked away',False,e=signed(d,True),
            q=replace_bytes(basic_q,qeoff+16,b'\x01\x00\x00\x00'),compare=True)

        # JSON grammar and depth boundaries, independent of signature handling.
        valid = lib.td_json_valid; valid.argtypes=[Der]; valid.restype=ct.c_int
        cases = [(b'{"a":[1,"\\uD834\\uDD1E"]}',True), (b'"\\uDC00"',False),
                 (b'"\\uD800"',False), (b'"\\x20"',False), (b'"\x00"',False),
                 (b'"\xc2\xa3"',False), (b'[1,]',False), (b'{"a":1,}',False),
                 (b'1 2',False), (b'[01]',False), (b'[1e2]',False),
                 (b'['*11+b'0'+b']'*11,True), (b'['*12+b'0'+b']'*12,False)]
        for value, ok in cases:
            buf=ct.create_string_buffer(value)
            assert bool(valid(Der(ct.addressof(buf),len(value)))) == ok, (value,ok)
            checks += 1
        # Output/input overlap must return before changing either byte sequence.
        p = claims(); bufs=[ct.create_string_buffer(x) for x in (basic_t,basic_e,*POINTS,basic_q)]
        for index in range(5):
            before=bytes(bufs[index]); out=ct.cast(bufs[index],ct.POINTER(Result))
            rc=fn(Der(ct.addressof(bufs[0]),len(basic_t)),Der(ct.addressof(bufs[1]),len(basic_e)),
                  bufs[2],bufs[3],NOW,20,ct.byref(p),bufs[4],len(basic_q),out)
            assert rc==2 and bytes(bufs[index])==before
            checks+=1
        out=Result(); ct.memset(ct.byref(out),0xa5,ct.sizeof(out))
        rc=fn(Der(),Der(),None,None,NOW,20,None,None,0,ct.byref(out))
        assert rc==1 and bytes(out)==bytes(ct.sizeof(out)); checks+=1
    print(f'{checks} independent signed/grammar/boundary collateral checks: PASS')
    print(f'{comparisons} Intel QVL partial TCB/QE decision comparisons: '+('PASS' if oracle else 'NOT RUN (optional)'))
    print(f'{signature_comparisons} Intel QVL canonical-body/signature comparisons: '+('PASS' if signature_oracle else 'NOT RUN (optional)'))
    production_qvl(lib)


def production_qvl(lib):
    checkout=os.environ.get('TD_QVL_CHECKOUT')
    if not checkout:
        print('Intel QVL public production collateral authentication: NOT RUN (optional)')
        return
    checkout=Path(checkout)
    commit=subprocess.check_output(['git','rev-parse','HEAD'],cwd=checkout,text=True).strip()
    assert commit=='d12717e3f1f2ab81313f88001fd902b5ef5f9c8c'
    subprocess.run(['git','diff','--exit-code','HEAD','--','Src'],cwd=checkout,check=True)
    qvl=ct.CDLL(str(checkout/'Src/Build/Release/out/lib/libQuoteVerification.so'))
    certs=ROOT/'test/fixtures/certs'
    root_len=ct.c_size_t.in_dll(lib,'td_intel_root_der_len').value
    root=pem(bytes((ct.c_uint8*root_len).in_dll(lib,'td_intel_root_der')))
    signer=pem((certs/'production-tcb-signer.der').read_bytes())
    crl=pem((certs/'production-root-crl.der').read_bytes(),False)
    now=ct.c_long(NOW)
    for name,file in [('sgxAttestationVerifyTCBInfo','tcb-info.json'),
                      ('sgxAttestationVerifyEnclaveIdentity','qe-identity.json')]:
        fn=getattr(qvl,name); fn.argtypes=[ct.c_char_p]*4+[ct.POINTER(ct.c_long)]; fn.restype=ct.c_int
        data=(FIX/file).read_bytes()
        assert fn(data,signer+root,crl,root,ct.byref(now))==0, name
        spaced=data.replace(b'"version":',b'"version" :',1)
        assert fn(spaced,signer+root,crl,root,ct.byref(now))==0, name+' normalized whitespace'
        bad=data.replace(b'"tcbEvaluationDataNumber":20',b'"tcbEvaluationDataNumber":21',1)
        assert fn(bad,signer+root,crl,root,ct.byref(now))!=0, name+' semantic tamper'
    print('6 Intel QVL public production collateral authentication checks: PASS')


if __name__ == '__main__':
    main()
