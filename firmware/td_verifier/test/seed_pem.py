#!/usr/bin/env python3
"""Public test certificate encodings and base64 boundary seeds; no identity."""
import base64
from pathlib import Path
import sys
from check_x509 import pem

out=Path(sys.argv[1]);out.mkdir(exist_ok=True)
fix=Path(__file__).parent/'fixtures/certs'
chain=b''.join(pem((fix/name).read_bytes()) for name in ['intel-test-pck.der','intel-test-ca.der','intel-test-root.der'])
(out/'test-chain.pem').write_bytes(chain)
(out/'test-chain-nul.pem').write_bytes(chain+b'\0')
(out/'test-chain-crlf.pem').write_bytes(chain.replace(b'\n',b'\r\n'))
for n in [1,2,3,4,5,4095,4096,4097]:
    body=base64.encodebytes(bytes([0x30])*n)
    cert=b'-----BEGIN CERTIFICATE-----\n'+body+b'-----END CERTIFICATE-----\n'
    tiny=b'-----BEGIN CERTIFICATE-----\nMA==\n-----END CERTIFICATE-----\n'
    (out/f'base64-{n}.pem').write_bytes(cert+tiny+tiny)
