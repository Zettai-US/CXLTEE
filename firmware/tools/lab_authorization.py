#!/usr/bin/env python3
"""Operator approval format for the explicitly selected CXLTEE lab profile.

These signatures authorize an experiment; they do not attest TD measurements.
Keep the operator private key outside the repository and outside the TD/host.
The endpoint command runs inside the approved TD with its private signing key.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import struct
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec, utils

AUTH=b'CXLTEE operator lab authorization v1\0'
POSSESSION=b'CXLTEE operator lab endpoint v1\0'
MAX_VALIDITY=3600

def public_bytes(key):
    return key.public_bytes(serialization.Encoding.X962,serialization.PublicFormat.UncompressedPoint)

def public_key(path):
    raw=Path(path).read_bytes()
    key=(serialization.load_pem_public_key(raw) if raw.startswith(b'-----BEGIN')
         else ec.EllipticCurvePublicKey.from_encoded_point(ec.SECP384R1(),raw))
    if not isinstance(key,ec.EllipticCurvePublicKey) or not isinstance(key.curve,ec.SECP384R1):
        raise ValueError('P-384 public key required')
    return key

def private_key(path):
    p=Path(path)
    if p.stat().st_mode & 0o077:raise ValueError('private key must not have group/other permissions')
    key=serialization.load_pem_private_key(p.read_bytes(),None)
    if not isinstance(key,ec.EllipticCurvePrivateKey) or not isinstance(key.curve,ec.SECP384R1):
        raise ValueError('P-384 private key required')
    return key

def signature(key,message):
    r,s=utils.decode_dss_signature(key.sign(message,ec.ECDSA(hashes.SHA384())))
    return r.to_bytes(48,'big')+s.to_bytes(48,'big')

def verify_signature(key,raw,message):
    if len(raw)!=96:raise ValueError('noncanonical signature length')
    der=utils.encode_dss_signature(int.from_bytes(raw[:48],'big'),int.from_bytes(raw[48:],'big'))
    key.verify(der,message,ec.ECDSA(hashes.SHA384()))

def hex_bytes(value,length):
    if not isinstance(value,str) or len(value)!=2*length:raise ValueError('noncanonical hex length')
    raw=bytes.fromhex(value)
    if len(raw)!=length:raise ValueError('incorrect field length')
    return raw

def uint64(value):
    if type(value) is not int or not 0<value<2**64:raise ValueError('positive uint64 required')
    return value

def body_for(challenge,policy,identity,endpoint,before,after,epoch):
    if set(challenge)!={'schema','generation','nonce','policy_digest','fpga_identity','channel_binding','endpoint_public_key','reportdata'}:
        raise ValueError('unexpected or missing challenge field')
    if challenge['schema']!='CXLTEE_OPERATOR_LAB_CHALLENGE_V1':raise ValueError('not a lab challenge')
    generation=uint64(challenge['generation']);uint64(epoch);uint64(before);uint64(after)
    if after<=before or after-before>MAX_VALIDITY:raise ValueError('validity must be between 1 and 3600 seconds')
    if hex_bytes(challenge['policy_digest'],48)!=policy or hex_bytes(challenge['fpga_identity'],48)!=identity:
        raise ValueError('challenge differs from independently approved policy/device identity')
    if not any(policy) or not any(identity):raise ValueError('empty policy/device identity')
    if hex_bytes(challenge['endpoint_public_key'],97)!=endpoint:raise ValueError('endpoint does not match approved key')
    nonce=hex_bytes(challenge['nonce'],32);channel=hex_bytes(challenge['channel_binding'],48)
    if not any(nonce) or not any(channel):raise ValueError('empty challenge/channel')
    report=hashlib.sha512(b'CXLTEE TD channel quote v1\0'+policy+identity+channel+nonce+
                          struct.pack('<Q',generation)+endpoint).digest()
    if report!=hex_bytes(challenge['reportdata'],64):raise ValueError('session binding does not match challenge')
    return b'CTLAB001'+struct.pack('<Q',generation)+report+struct.pack('<QQQQ',before,after,epoch,0)

def verify_authorization(raw,key):
    if len(raw)!=208 or raw[:8]!=b'CTLAB001':raise ValueError('invalid lab authorization envelope')
    generation=uint64(struct.unpack_from('<Q',raw,8)[0])
    before,after,epoch,reserved=struct.unpack_from('<QQQQ',raw,80)
    uint64(before);uint64(after);uint64(epoch)
    if reserved or after<=before or after-before>MAX_VALIDITY:raise ValueError('invalid authorization lifetime/fields')
    verify_signature(key,raw[112:],AUTH+raw[:112])
    return {'trust_profile':'OPERATOR_APPROVED_LAB','generation':generation,
            'policy_epoch':epoch,'not_before':before,'not_after_exclusive':after,
            'intel_td_attestation':False,'gpu_authentication_proven':False}

def write_new(path,raw,mode=0o600):
    fd=os.open(path,os.O_WRONLY|os.O_CREAT|os.O_EXCL,mode)
    with os.fdopen(fd,'wb') as out:out.write(raw)

def main():
    parser=argparse.ArgumentParser(description=__doc__);sub=parser.add_subparsers(dest='command',required=True)
    root=sub.add_parser('root-source',help='emit immutable public key C source for a separate lab build')
    root.add_argument('--public-key',required=True,type=Path);root.add_argument('--output',required=True,type=Path)
    approve=sub.add_parser('approve',help='operator signs a fresh, independently checked challenge')
    approve.add_argument('--key',required=True,type=Path);approve.add_argument('--challenge',required=True,type=Path)
    approve.add_argument('--policy-digest',required=True);approve.add_argument('--fpga-identity',required=True)
    approve.add_argument('--endpoint-public-key',required=True,type=Path)
    approve.add_argument('--epoch',required=True,type=int);approve.add_argument('--not-before',required=True,type=int)
    approve.add_argument('--not-after',required=True,type=int);approve.add_argument('--output',required=True,type=Path)
    endpoint=sub.add_parser('endpoint',help='approved TD signs possession, verifying the complete local challenge')
    endpoint.add_argument('--key',required=True,type=Path);endpoint.add_argument('--operator-public-key',required=True,type=Path)
    endpoint.add_argument('--authorization',required=True,type=Path);endpoint.add_argument('--challenge',required=True,type=Path)
    endpoint.add_argument('--output',required=True,type=Path)
    inspect=sub.add_parser('verify',help='inspect signatures only; this does not establish live admission or GPU execution')
    inspect.add_argument('--operator-public-key',required=True,type=Path);inspect.add_argument('--commit',required=True,type=Path)
    inspect.add_argument('--endpoint-public-key',required=True,type=Path)
    args=parser.parse_args()
    if args.command=='root-source':
        key=public_bytes(public_key(args.public_key))
        source='#include <stdint.h>\n#ifndef CXLTEE_OPERATOR_LAB_PROFILE\n#error "Lab root requires an explicit lab build"\n#endif\n'
        source+='const uint8_t td_lab_operator_public_key[97]={'+','.join(map(str,key))+'};\n'
        write_new(args.output,source.encode(),0o644)
    elif args.command=='approve':
        body=body_for(json.loads(args.challenge.read_text()),hex_bytes(args.policy_digest,48),
                      hex_bytes(args.fpga_identity,48),public_bytes(public_key(args.endpoint_public_key)),
                      args.not_before,args.not_after,args.epoch)
        key=private_key(args.key);authorization=body+signature(key,AUTH+body)
        verify_authorization(authorization,key.public_key());write_new(args.output,authorization)
    elif args.command=='endpoint':
        key=private_key(args.key);raw=args.authorization.read_bytes()
        info=verify_authorization(raw,public_key(args.operator_public_key))
        challenge=json.loads(args.challenge.read_text())
        expected=body_for(challenge,hex_bytes(challenge['policy_digest'],48),
                           hex_bytes(challenge['fpga_identity'],48),public_bytes(key.public_key()),
                           info['not_before'],info['not_after_exclusive'],info['policy_epoch'])
        if raw[:112]!=expected:raise ValueError('authorization is for another locally authenticated session')
        write_new(args.output,raw+signature(key,POSSESSION+raw))
    else:
        raw=args.commit.read_bytes()
        if len(raw)!=304:raise ValueError('incorrect commit length')
        info=verify_authorization(raw[:208],public_key(args.operator_public_key))
        verify_signature(public_key(args.endpoint_public_key),raw[208:],POSSESSION+raw[:208])
        print(json.dumps({**info,'status':'SIGNATURES_VALID_ONLY'},indent=2))

if __name__=='__main__':main()
