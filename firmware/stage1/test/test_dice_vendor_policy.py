#!/usr/bin/env python3
"""Host regression: official test corpus and explicitly synthetic signed chains.
No test root/key is ever written into a board provisioning profile.
"""
import argparse, hashlib, json, struct, subprocess, tempfile
from datetime import datetime, timezone
from pathlib import Path
from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.x509.oid import ObjectIdentifier, NameOID

TCB=ObjectIdentifier('2.23.133.5.4.5')
def tlv(tag,body):
 n=len(body);l=bytes([n]) if n<128 else bytes([0x80+(n.bit_length()+7)//8])+n.to_bytes((n.bit_length()+7)//8,'big')
 return bytes([tag])+l+body
def tcb(layer,flags=b'\0'):
 f=tlv(0x80,b'intel.com')+tlv(0x84,bytes([layer]))
 f+=tlv(0xa6,tlv(0x30,tlv(6,bytes.fromhex('608648016503040202'))+tlv(4,b'T'*48)))
 if layer==1 and flags is not None:f+=tlv(0x87,flags)
 return tlv(0x30,tlv(0x30,f))
def pack(root,certs):
 raw=b''.join(certs);return struct.pack('<HH',52+len(raw),0)+hashlib.sha384(root).digest()+raw

def main():
 a=argparse.ArgumentParser();a.add_argument('--checker',required=True);a.add_argument('--fixtures',type=Path,required=True);a.add_argument('--out',type=Path,required=True);args=a.parse_args();results=[]
 with tempfile.TemporaryDirectory(prefix='stage1-dice-test-') as tmp:
  tmp=Path(tmp)
  def check(name,root,chain,want):
   (tmp/'root.der').write_bytes(root);(tmp/'chain.bin').write_bytes(chain)
   r=subprocess.run([args.checker,str(tmp/'root.der'),str(tmp/'chain.bin')],text=True,capture_output=True,check=True)
   status,key=map(int,r.stdout.split());ok=status==want and ((key!=0) if not status else key==0)
   results.append({'case':name,'status':status,'expected':want,'key_cleared_on_failure':not status or key==0,'pass':ok});print(('PASS' if ok else 'FAIL')+': '+name)
  f=args.fixtures
  names=['pre-DICE_RootCA.cer','pre-IPCS_agilex.cer','deviceId_01458210996be470_spdm.cer','firmware_01458210996be470_spdm.cer','alias_01458210996be470_spdm.cer']
  certs=[(f/n).read_bytes() for n in names];root=certs[0]
  check('official preproduction test chain, original signed bytes',root,pack(root,certs),0)
  prod=(f/'DICE_RootCA.cer').read_bytes()
  check('preproduction chain cannot authenticate to production root',prod,pack(prod,[prod]+certs[1:]),5)
  keys=[ec.generate_private_key(ec.SECP384R1()) for _ in range(4)]
  dns=[x509.Name([x509.NameAttribute(NameOID.COMMON_NAME,'SYNTHETIC TEST ONLY '+str(i))]) for i in range(4)]
  def chain(flags=b'\0',unknown=False,bad_eku=False,missing_dice=False):
   cert=[]
   for i in range(4):
    ca=i<3
    b=x509.CertificateBuilder().subject_name(dns[i]).issuer_name(dns[max(0,i-1)]).public_key(keys[i].public_key()).serial_number(i+1).not_valid_before(datetime(2020,1,1,tzinfo=timezone.utc)).not_valid_after(datetime(2035,1,1,tzinfo=timezone.utc))
    b=b.add_extension(x509.BasicConstraints(ca=ca,path_length=3-i if ca else None),True)
    b=b.add_extension(x509.KeyUsage(digital_signature=not ca,content_commitment=False,key_encipherment=False,data_encipherment=False,key_agreement=False,key_cert_sign=ca,crl_sign=False,encipher_only=False,decipher_only=False),True)
    if i:
     layer=i-1
     if not(missing_dice and i==2):b=b.add_extension(x509.UnrecognizedExtension(TCB,tcb(layer,flags)),True)
     usages={0:['2.23.133.5.4.100.6','2.23.133.5.4.100.12'],1:['2.23.133.5.4.100.12'],2:['1.3.6.1.4.1.412.274.3','2.23.133.5.4.100.8']}[layer]
     if bad_eku and i==3:usages=['1.3.6.1.5.5.7.3.1']
     b=b.add_extension(x509.ExtendedKeyUsage([ObjectIdentifier(s) for s in usages]),True)
     if unknown and i==3:b=b.add_extension(x509.UnrecognizedExtension(ObjectIdentifier('1.2.3.4.5.99'),b'\x05\x00'),True)
    cert.append(b.sign(keys[max(0,i-1)],hashes.SHA384()).public_bytes(serialization.Encoding.DER))
   return cert
  for name,kwargs,want in [('synthetic normal DICE chain',{},0),('notConfigured rejected',{'flags':b'\x07\x80'},7),('notSecure rejected',{'flags':b'\x06\x40'},7),('recovery rejected',{'flags':b'\x05\x20'},7),('debug rejected',{'flags':b'\x04\x10'},7),('missing firmware flags rejected',{'flags':None},7),('noncanonical flags rejected',{'flags':b'\x00\x00'},7),('reserved flags rejected',{'flags':b'\x03\x08'},7),('wrong leaf EKU rejected',{'bad_eku':True},7),('missing firmware DICE rejected',{'missing_dice':True},7),('unknown critical extension rejected',{'unknown':True},5)]:
   c=chain(**kwargs);check(name,c[0],pack(c[0],c),want)
  c=chain();buf=pack(c[0],c);mut=bytearray(buf);mut[-1]^=1;check('tampered signed certificate rejected',c[0],mut,5)
  mut=bytearray(buf);mut[4]^=1;check('tampered root digest rejected',c[0],mut,3)
  check('L0 alone cannot grant production state',c[0],pack(c[0],c[:2]),7)
  check('chain without firmware rejected',c[0],pack(c[0],[c[0],c[1],c[3]]),7)
  short=buf[:-1];short=struct.pack('<H',len(short))+short[2:];check('truncated DER rejected',c[0],short,4)
 args.out.write_text(json.dumps({'test_only':True,'hardware_provisioning_pass':False,'results':results},indent=2)+'\n')
 if not all(r['pass'] for r in results):raise SystemExit(1)
if __name__=='__main__':main()
