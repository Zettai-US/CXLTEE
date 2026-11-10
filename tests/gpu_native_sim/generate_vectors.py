#!/usr/bin/env python3
"""Independent public AESGCM fixtures. Each AES 128-bit block is big endian;
RTL streams its low 64-bit word first, then its high word. This mapping also
applies to each header AAD block and the tag. Native .bin files use ordinary
AESGCM byte order (ciphertext followed by 16-byte tag), not bus lane order.
"""
import argparse,json
from pathlib import Path
from cryptography.hazmat.primitives.ciphers.aead import AESGCM
K1=bytes.fromhex('37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f')
K2=bytes(range(32))
def words(data):
    assert len(data)%16==0
    return [int.from_bytes(b[j:j+8],'big') for i in range(0,len(data),16) for b in [data[i:i+16]] for j in (8,0)]
def packed_aad(ws):
    return b''.join(ws[i+1].to_bytes(8,'big')+ws[i].to_bytes(8,'big') for i in range(0,len(ws),2))
def mem(path,ws): path.write_text(''.join(f'{v:016x}\n' for v in ws))
def generate(out,k2=K2):
    if len(k2)!=32: raise ValueError('K2 must be exactly 32 bytes')
    out.mkdir(parents=True,exist_ok=True)
    records=[]
    for n in range(3):
        seq=5+n; epoch=0x01020304
        header=[0x0000080143584c54,0x1122334455667788,0x0000246801020304,seq,4096,seq,epoch,0]
        plain=bytes(((i*29+i//31+n*73)&255) for i in range(4096))
        nonce=bytes.fromhex('a0a1a2a3a4a5a6a7')+n.to_bytes(4,'big')
        storage_nonce=epoch.to_bytes(4,'big')+seq.to_bytes(8,'big')
        src=AESGCM(K1).encrypt(storage_nonce,plain,packed_aad(header))
        native=AESGCM(k2).encrypt(nonce,plain,None)
        mem(out/f'input_{n}.mem',header+words(src)); mem(out/f'expected_{n}.mem',words(native))
        (out/f'plain_{n}.bin').write_bytes(plain); (out/f'expected_{n}.bin').write_bytes(native)
        records.append(dict(index=n,storage_nonce=storage_nonce.hex(),native_nonce=nonce.hex(),sequence=seq,native_words=514,input_words=522))
    header=[0x0000080143584c54,0x1122334455667788,0x0000246801020304,5,64,5,0x01020304,0]
    short=AESGCM(K1).encrypt(bytes.fromhex('010203040000000000000005'),bytes(range(64)),packed_aad(header))
    mem(out/'input_short.mem',header+words(short))
    (out/'manifest.json').write_text(json.dumps(dict(k1=K1.hex(),k2=k2.hex(),aad='empty',mapping='128-bit big-endian AES block, low 64-bit bus word first',records=records),indent=2)+'\n')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--output',type=Path,required=True)
    p.add_argument('--k2-hex',help='public synthetic 32-byte native key in hex')
    args=p.parse_args()
    if args.k2_hex is None: k2=K2
    else:
        try: k2=bytes.fromhex(args.k2_hex)
        except ValueError: p.error('--k2-hex must be 64 hex digits')
        if len(args.k2_hex)!=64 or len(k2)!=32: p.error('--k2-hex must be 64 hex digits')
    generate(args.output,k2)
