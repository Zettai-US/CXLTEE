import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import ec

TOOL=Path(__file__).resolve().parents[1]/'tools/lab_authorization.py'
spec=importlib.util.spec_from_file_location('lab_authorization',TOOL)
lab=importlib.util.module_from_spec(spec);spec.loader.exec_module(lab)

class AuthorizationTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name)
        self.operator=ec.generate_private_key(ec.SECP384R1())
        self.endpoint=ec.generate_private_key(ec.SECP384R1())
        for name,key in [('operator',self.operator),('endpoint',self.endpoint)]:
            private=self.root/(name+'.pem')
            private.write_bytes(key.private_bytes(serialization.Encoding.PEM,
                serialization.PrivateFormat.PKCS8,serialization.NoEncryption()));private.chmod(0o600)
            (self.root/(name+'.pub')).write_bytes(lab.public_bytes(key.public_key()))
        self.policy=bytes([1])*48;self.identity=bytes([2])*48
        nonce=bytes([3])*32;channel=bytes([4])*48;endpoint=lab.public_bytes(self.endpoint.public_key())
        report=hashlib.sha512(b'CXLTEE TD channel quote v1\0'+self.policy+self.identity+channel+
                              nonce+struct.pack('<Q',9)+endpoint).digest()
        self.challenge={'schema':'CXLTEE_OPERATOR_LAB_CHALLENGE_V1','generation':9,
            'nonce':nonce.hex(),'policy_digest':self.policy.hex(),'fpga_identity':self.identity.hex(),
            'channel_binding':channel.hex(),'endpoint_public_key':endpoint.hex(),'reportdata':report.hex()}
        (self.root/'challenge.json').write_text(json.dumps(self.challenge))

    def body(self,challenge=None,before=1000,after=1100):
        return lab.body_for(challenge or self.challenge,self.policy,self.identity,
                            lab.public_bytes(self.endpoint.public_key()),before,after,7)

    def command(self,*args,success=True):
        result=subprocess.run([sys.executable,str(TOOL),*map(str,args)],capture_output=True,text=True)
        self.assertEqual(result.returncode==0,success,result.stderr)
        return result

    def test_cli_round_trip_and_immutable_root(self):
        self.command('root-source','--public-key',self.root/'operator.pub','--output',self.root/'root.c')
        self.assertIn('CXLTEE_OPERATOR_LAB_PROFILE',(self.root/'root.c').read_text())
        self.command('root-source','--public-key',self.root/'operator.pub','--output',self.root/'root.c',success=False)
        self.command('approve','--key',self.root/'operator.pem','--challenge',self.root/'challenge.json',
            '--policy-digest',self.policy.hex(),'--fpga-identity',self.identity.hex(),
            '--endpoint-public-key',self.root/'endpoint.pub','--epoch',7,'--not-before',1000,
            '--not-after',1100,'--output',self.root/'authorization.bin')
        self.command('endpoint','--key',self.root/'endpoint.pem','--operator-public-key',self.root/'operator.pub',
            '--authorization',self.root/'authorization.bin','--challenge',self.root/'challenge.json',
            '--output',self.root/'commit.bin')
        result=self.command('verify','--operator-public-key',self.root/'operator.pub',
            '--endpoint-public-key',self.root/'endpoint.pub','--commit',self.root/'commit.bin')
        self.assertEqual(json.loads(result.stdout)['status'],'SIGNATURES_VALID_ONLY')
        self.assertEqual(len((self.root/'commit.bin').read_bytes()),304)

    def test_binding_and_policy_mutations(self):
        for name in ['nonce','policy_digest','fpga_identity','channel_binding','endpoint_public_key','reportdata']:
            challenge=dict(self.challenge);raw=bytearray.fromhex(challenge[name]);raw[-1]^=1;challenge[name]=raw.hex()
            with self.subTest(name=name),self.assertRaises(ValueError):self.body(challenge)
        for change in [{'generation':0},{'generation':True},{'generation':2**64},
                       {'schema':'TD_QUOTE'},{'verdict':True}]:
            with self.subTest(change=change),self.assertRaises(ValueError):self.body(dict(self.challenge,**change))

    def test_lifetime_bounds(self):
        for before,after in [(0,100),(1100,1100),(1100,1000),(1000,4601),(1000,2**64)]:
            with self.subTest(before=before,after=after),self.assertRaises(ValueError):self.body(before=before,after=after)
        self.assertEqual(len(self.body(before=1000,after=4600)),112)

    def test_wrong_operator_and_corruption(self):
        body=self.body();authorization=body+lab.signature(self.operator,lab.AUTH+body)
        self.assertFalse(lab.verify_authorization(authorization,self.operator.public_key())['intel_td_attestation'])
        with self.assertRaises(Exception):lab.verify_authorization(authorization,self.endpoint.public_key())
        for offset in [0,8,16,80,88,96,104,112,207]:
            raw=bytearray(authorization);raw[offset]^=1
            with self.subTest(offset=offset),self.assertRaises(Exception):
                lab.verify_authorization(bytes(raw),self.operator.public_key())

    def test_no_private_key_with_broad_permissions(self):
        path=self.root/'operator.pem';path.chmod(0o644)
        with self.assertRaises(ValueError):lab.private_key(path)

    def test_endpoint_refuses_another_session(self):
        body=self.body();(self.root/'authorization.bin').write_bytes(body+lab.signature(self.operator,lab.AUTH+body))
        altered=dict(self.challenge,generation=10)
        (self.root/'challenge.json').write_text(json.dumps(altered))
        self.command('endpoint','--key',self.root/'endpoint.pem','--operator-public-key',self.root/'operator.pub',
            '--authorization',self.root/'authorization.bin','--challenge',self.root/'challenge.json',
            '--output',self.root/'commit.bin',success=False)
        self.assertFalse((self.root/'commit.bin').exists())

if __name__=='__main__':unittest.main()
