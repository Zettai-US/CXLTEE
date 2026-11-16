#!/usr/bin/env python3
"""Independently sign TEST vectors, then execute the actual firmware verifier."""
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from cryptography.hazmat.primitives.asymmetric import ec
FW = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(FW / 'tools'))
from lab_authorization import public_bytes, signature
from td_deployment import configuration, DOMAIN

def main():
    out = FW / 'runtime/build/signed-clock'
    out.mkdir(parents=True, exist_ok=True)
    key = ec.derive_private_key(123456789, ec.SECP384R1())  # PUBLIC TEST scalar
    point = public_bytes(key.public_key())
    request = b'CTTIME01' + bytes(range(32)) + b'R'*48 + b'P'*48
    arrays = {'authority': point}
    for name, now in [('reply', 1800000000), ('overflow_reply', 2**64-1)]:
        body = request + struct.pack('<Q', now)
        arrays[name] = body + signature(key, DOMAIN + body)
    (out/'TEST_time_vectors.h').write_text(''.join(
        'static const unsigned char '+n+'[]={'+','.join(map(str,b))+'};\n'
        for n,b in arrays.items()))
    cmd = ['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-O1', '-g',
           '-fsanitize=address,undefined', '-fno-omit-frame-pointer',
           '-I'+str(FW/'runtime'), '-I'+str(out),
           '-I'+str(FW/'gpu_verifier/third_party/BearSSL/inc'),
           str(FW/'runtime/signed_clock.c'), str(FW/'runtime/test_signed_clock.c'),
           str(FW/'gpu_verifier/third_party/BearSSL/build/libbearssl.a'), '-o', str(out/'test')]
    subprocess.run(cmd, check=True)
    subprocess.run([str(out/'test')], check=True)
    # Generator must reject ambiguous trust, wildcards, attributes, overflows.
    with tempfile.TemporaryDirectory() as d:
        d=Path(d);(d/'time.pub').write_bytes(point)
        config={'schema':'CXLTEE_TD_DEPLOYMENT_V1','trust_profile':'OPERATOR_APPROVED_LAB',
                'tdinfo':(bytes(16)+b'\1'+bytes(383)).hex(),'epoch':7,
                'challenge_seconds':30,'lease_seconds':60,'minimum_evaluation':0,
                'quote_versions':0,'time_authority_public_key':'time.pub',
                'minimum_counter_hz':99,'maximum_counter_hz':101,
                'max_roundtrip_seconds':10,'max_age_seconds':100}
        def generate(c):
            (d/'config.json').write_text(json.dumps(c));return configuration(d/'config.json')
        source,digest=generate(config);assert '#ifndef CXLTEE_OPERATOR_LAB_PROFILE' in source
        assert len(digest)==96
        (out/'TEST_lab_profile.c').write_text(source)
        (out/'TEST_lab_root.c').write_text('#include <stdint.h>\nconst uint8_t td_lab_operator_public_key[97]={'+','.join(map(str,point))+'};\n')
        for k,v in [('trust_profile','unknown'),('minimum_evaluation',1),
                    ('quote_versions',0x30),('epoch',0),('tdinfo','00'*400),
                    ('maximum_counter_hz',98),('max_age_seconds',3601),
                    ('lease_seconds',True),('minimum_counter_hz',2**64-1)]:
            try:generate({**config,k:v})
            except (ValueError,OverflowError):pass
            else:raise AssertionError((k,v))
        # Exercise actual generated C, policy hashing and runtime clock wrapper.
        source,digest=generate({**config,'trust_profile':'INTEL_PRODUCTION',
                                'minimum_evaluation':20,'quote_versions':0x30})
        (out/'TEST_profile.c').write_text(source)
        body=b'CTTIME01'+bytes(range(32))+b'R'*48+bytes.fromhex(digest)+struct.pack('<Q',1800000000)
        response=body+signature(key,DOMAIN+body)
        (out/'TEST_profile_vectors.h').write_text('static const unsigned char response[]={'+','.join(map(str,response))+'};\n')
        inc=[FW/'runtime',out,FW/'td_verifier/include',FW/'cc_host/include',
             FW/'gpu_verifier/third_party/BearSSL/inc']
        sources=[FW/'runtime/test_td_profile.c',FW/'runtime/td_profile.c',FW/'runtime/signed_clock.c',
                 out/'TEST_profile.c',*sorted((FW/'td_verifier/src').glob('*.c')),
                 *sorted((FW/'cc_host/src').glob('*.c'))]
        subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-O1','-g',
                        '-fsanitize=address,undefined','-fno-omit-frame-pointer',
                        *['-I'+str(p) for p in inc],*map(str,sources),
                        str(FW/'gpu_verifier/third_party/BearSSL/build/libbearssl.a'),
                        '-o',str(out/'profile-test')],check=True)
        subprocess.run([str(out/'profile-test')],check=True)
    print('Deployment policy generator: explicit trust, bounds, measurement checks PASS')

if __name__=='__main__':main()
