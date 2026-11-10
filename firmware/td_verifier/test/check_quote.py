#!/usr/bin/env python3
"""Independent OpenSSL-backed synthetic quotes; no device identity or admission."""
import ctypes as ct
import hashlib
import os
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec, utils

ROOT = Path(__file__).resolve().parents[1]
VENDOR = bytes.fromhex('939a7233f79c4ca9940a0db3957f0607')
FIELDS = [('version', ct.c_uint16), ('body_type', ct.c_uint16),
          ('signed_data', ct.c_void_p), ('signed_len', ct.c_size_t),
          ('report', ct.c_void_p), ('report_len', ct.c_size_t),
          ('quote_signature', ct.c_void_p), ('attestation_key', ct.c_void_p),
          ('qe_report', ct.c_void_p), ('qe_report_signature', ct.c_void_p),
          ('qe_auth_data', ct.c_void_p), ('qe_auth_len', ct.c_size_t),
          ('pck_chain', ct.c_void_p), ('pck_chain_len', ct.c_size_t)]


class View(ct.Structure):
    _fields_ = FIELDS


def point(key):
    return key.public_key().public_bytes(serialization.Encoding.X962,
                                         serialization.PublicFormat.UncompressedPoint)


def sign(key, msg):
    sig = key.sign(msg, ec.ECDSA(hashes.SHA256()))
    key.public_key().verify(sig, msg, ec.ECDSA(hashes.SHA256()))
    r, s = utils.decode_dss_signature(sig)
    return r.to_bytes(32, 'big') + s.to_bytes(32, 'big')


def vector(seed, version, body, auth_len=32, chain_len=41, bad_binding=False,
           bad_reserved=False):
    # Fixed TEST private keys, never used or provisioned as a production identity.
    pck = ec.derive_private_key(1000 + seed * 2, ec.SECP256R1())
    att = ec.derive_private_key(1001 + seed * 2, ec.SECP256R1())
    report_len = {2: 584, 3: 648}[body]
    report = hashlib.shake_256(b'td-test-report' + bytes([seed])).digest(report_len)
    header = struct.pack('<HHII', version, 2, 0x81, 0) + VENDOR + bytes(20)
    if version == 5:
        header += struct.pack('<HI', body, report_len)
    signed = header + report
    auth = hashlib.shake_256(b'auth' + bytes([seed])).digest(auth_len)
    ak = point(att)[1:]
    binding = bytearray(hashlib.sha256(ak + auth).digest() + bytes(32))
    if bad_binding:
        binding[0] ^= 1
    if bad_reserved:
        binding[32] = 1
    qe = hashlib.shake_256(b'qe' + bytes([seed])).digest(320) + binding
    # Deliberately NOT certificates: signature-only success cannot mean trust.
    chain = b'X' * chain_len
    inner = qe + sign(pck, qe) + struct.pack('<H', len(auth)) + auth
    inner += struct.pack('<HI', 5, len(chain)) + chain
    signature_data = sign(att, signed) + ak + struct.pack('<HI', 6, len(inner)) + inner
    return signed + struct.pack('<I', len(signature_data)) + signature_data, point(pck)


def main():
    with tempfile.TemporaryDirectory(prefix='cxltee-td-quote-') as tmp:
        libpath = Path(tmp) / 'libquote.so'
        bear = Path(os.environ.get('BEARSSL', '../gpu_verifier/third_party/BearSSL'))
        cmd = shlex.split(os.environ.get('CC_HOST', 'cc')) + [
            '-std=c11', '-Wall', '-Wextra', '-Werror', '-O2', '-shared', '-fPIC',
            '-Iinclude', '-I' + str(bear / 'inc'), 'src/td_quote.c',
            'src/td_quote_crypto.c', str(bear / 'build/libbearssl.a'), '-o', str(libpath)]
        subprocess.run(cmd, cwd=ROOT, check=True)
        lib = ct.CDLL(str(libpath))
        lib.td_quote_parse.argtypes = [ct.c_void_p, ct.c_size_t, ct.POINTER(View)]
        lib.td_quote_parse.restype = ct.c_int
        lib.td_quote_check_signature_links.argtypes = [ct.c_void_p, ct.c_size_t, ct.c_void_p]
        lib.td_quote_check_signature_links.restype = ct.c_int
        checks = 0
        oracle_checks = 0
        oracle = None
        if os.environ.get('TD_QVL_LINK_ORACLE'):
            oracle = ct.CDLL(os.environ['TD_QVL_LINK_ORACLE'])
            oracle.td_qvl_signature_links.argtypes = [ct.c_void_p, ct.c_size_t, ct.c_void_p]
            oracle.td_qvl_signature_links.restype = ct.c_int

        def parse(raw):
            wire = ct.create_string_buffer(bytes(raw))
            view = View()
            ct.memset(ct.byref(view), 0xa5, ct.sizeof(view))
            code = lib.td_quote_parse(wire, len(raw), ct.byref(view))
            if code:
                assert bytes(view) == bytes(ct.sizeof(view))
            return code, view, wire

        def verify(raw, key, expected, oracle_expected=None):
            nonlocal checks, oracle_checks
            wire = ct.create_string_buffer(bytes(raw))
            pk = ct.create_string_buffer(key)
            code = lib.td_quote_check_signature_links(wire, len(raw), pk)
            assert code == expected, (code, expected)
            checks += 1
            if oracle is not None and expected in [0, 6, 7]:
                got = oracle.td_qvl_signature_links(wire, len(raw), pk)
                want = expected if oracle_expected is None else oracle_expected
                assert got == want, ('Intel QVL partial oracle', got, want)
                oracle_checks += 1

        for seed in range(1, 9):
            for version, body in [(4, 2), (5, 2), (5, 3)]:
                q, pk = vector(seed, version, body)
                code, view, wire = parse(q)
                assert code == 0 and view.version == version and view.body_type == body
                assert ct.string_at(view.signed_data, view.signed_len) == q[:view.signed_len]
                assert view.report_len == (584 if body == 2 else 648)
                assert view.qe_auth_len == 32 and view.pck_chain_len == 41
                verify(q, pk, 0)
                # TD report data, header user data, and the TDX1.5 tail are signed.
                for offset in [28, view.signed_len - 1, view.signed_len - 64]:
                    bad = bytearray(q)
                    bad[offset] ^= 1
                    verify(bad, pk, 6)
                for key in [b'\x04' + bytes(64), b'\x03' + pk[1:]]:
                    verify(q, key, 6)
                for mode in ['bad_binding', 'bad_reserved']:
                    bad, key = vector(seed, version, body, **{mode: True})
                    # Our strict profile also requires the reserved 32 bytes
                    # zero. Intel QVL checks only the first 32 binding bytes.
                    verify(bad, key, 7, 0 if mode == 'bad_reserved' else 7)
                # No pretend certificate validation: changing the unvalidated
                # PEM bytes still passes this deliberately partial component.
                bad = bytearray(q)
                bad[-1] ^= 1
                verify(bad, pk, 0)

                base = ct.addressof(wire)
                auth_len_offset = view.qe_auth_data - base - 2
                pck_len_offset = view.pck_chain - base - 4
                for offset, width in [(view.signed_len, 4),
                                      (view.signed_len + 134, 4),
                                      (auth_len_offset, 2), (pck_len_offset, 4)]:
                    old = int.from_bytes(q[offset:offset + width], 'little')
                    for value in [0, old - 1, old + 1, (1 << (width * 8)) - 1]:
                        bad = bytearray(q)
                        bad[offset:offset + width] = value.to_bytes(width, 'little')
                        assert parse(bad)[0] != 0
                        checks += 1
                assert parse(q + b'\x00')[0] != 0
                if version == 5:
                    for typ, size in [(1, 384), (4, 885), (3, 584), (2, 648)]:
                        bad = bytearray(q)
                        bad[48:54] = struct.pack('<HI', typ, size)
                        assert parse(bad)[0] != 0
                        checks += 1

        for auth_len, chain_len, expected in [(0, 1, 0), (1024, 12288, 0),
                                               (1025, 41, 2), (32, 12289, 2),
                                               (32, 0, 2)]:
            q, pk = vector(1, 5, 3, auth_len=auth_len, chain_len=chain_len)
            verify(q, pk, expected)
        print(f'Independent OpenSSL/BearSSL: {checks} checks PASS; synthetic v4/v5 only')
        if oracle is not None:
            print(f'Intel QVL partial signature-links differential: {oracle_checks} checks PASS')


if __name__ == '__main__':
    main()
