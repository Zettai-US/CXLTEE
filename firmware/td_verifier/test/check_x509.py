#!/usr/bin/env python3
"""Independent signed test PKI; optional Intel QVL PCK-chain differential.

Private scalars below are public TEST values; no deployment identity is created.
The production root is exercised separately by the C KAT with authentic Intel
CA/CRLs. A passing generated chain here is never production attestation.
"""
import ctypes as ct
import datetime as dt
import hashlib
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization as ser
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.x509.oid import NameOID, ObjectIdentifier

ROOT = Path(__file__).resolve().parents[1]
NOW = dt.datetime(2026, 10, 26, 5, tzinfo=dt.timezone.utc)
EPOCH = int(NOW.timestamp())
DAY = dt.timedelta(days=1)
BASE = bytes.fromhex('2a864886f84d010d01')
SOURCE = ['td_der', 'td_cert', 'td_pck_extension', 'td_crl', 'td_x509', 'td_intel_root']


class Der(ct.Structure):
    _fields_ = [('data', ct.c_void_p), ('len', ct.c_size_t)]


class Identity(ct.Structure):
    _fields_ = [('point', ct.c_uint8 * 65), ('ppid', ct.c_uint8 * 16),
                ('cpu_svn', ct.c_uint8 * 16), ('component_svn', ct.c_uint8 * 16),
                ('fmspc', ct.c_uint8 * 6), ('pce_id', ct.c_uint8 * 2),
                ('pce_svn', ct.c_uint16), ('sgx_type', ct.c_uint8),
                ('platform_instance_id', ct.c_uint8 * 16),
                ('dynamic_platform', ct.c_uint8), ('cached_keys', ct.c_uint8),
                ('smt_enabled', ct.c_uint8), ('root_crl_number', ct.c_uint64),
                ('pck_crl_number', ct.c_uint64)]


def tlv(tag, value):
    n = len(value)
    length = bytes([n]) if n < 128 else bytes([128 + (n.bit_length()+7)//8]) + n.to_bytes((n.bit_length()+7)//8, 'big')
    return bytes([tag]) + length + value


def integer(n):
    b = n.to_bytes(max(1, (n.bit_length()+7)//8), 'big')
    return tlv(2, (b'\0' if b[0] & 128 else b'') + b)


def item(path, value):
    return tlv(0x30, tlv(6, BASE + bytes(path)) + value)


def sgx(platform=False, defect=None):
    parts = [item([2, i+1], integer(i + 1)) for i in range(16)]
    if defect == 'duplicate_component':
        parts[15] = parts[0]
    if defect == 'oversized_component':
        parts[0] = item([2, 1], integer(256))
    if defect == 'negative_component':
        parts[0] = item([2, 1], tlv(2, b'\xff'))
    if defect == 'noncanonical_component':
        parts[0] = item([2, 1], tlv(2, b'\x00\x01'))
    parts += [item([2, 17], integer(513 if defect != 'oversized_pce' else 65536)),
              item([2, 18], tlv(4, bytes(range(16))))]
    outer = [item([1], tlv(4, b'P' * 16)), item([2], tlv(0x30, b''.join(parts))),
             item([3], tlv(4, b'\x00\x01')), item([4], tlv(4, b'FMSPC1')),
             item([5], tlv(10, bytes([int(platform)])))]
    if defect == 'duplicate_fmspc':
        outer.append(outer[3])
    if defect == 'missing_fmspc':
        del outer[3]
    if platform:
        outer += [item([6], tlv(4, b'I' * 16)),
                  item([7], tlv(0x30, b''.join(item([7, i], tlv(1, bytes([v])))
                                                for i, v in [(1, 255), (2, 0), (3, 255)])))]
    return tlv(0x30, b''.join(outer))


def name(cn):
    return x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, cn),
                      x509.NameAttribute(NameOID.ORGANIZATION_NAME, 'Intel Corporation'),
                      x509.NameAttribute(NameOID.LOCALITY_NAME, 'Santa Clara'),
                      x509.NameAttribute(NameOID.STATE_OR_PROVINCE_NAME, 'CA'),
                      x509.NameAttribute(NameOID.COUNTRY_NAME, 'US')])


def key(n):
    return ec.derive_private_key(n, ec.SECP256R1())


def cert(cn, issuer, subject_key, issuer_key, serial, ca=False, path=None,
         sgx_data=None, not_before=None, not_after=None, wrong_aki=False,
         bad_usage=False, unknown=None, crldp_der=None):
    b = x509.CertificateBuilder().subject_name(name(cn)).issuer_name(name(issuer))
    b = b.public_key(subject_key.public_key()).serial_number(serial)
    b = b.not_valid_before(not_before or NOW - 365*DAY).not_valid_after(not_after or NOW + 365*DAY)
    aki_key = key(999) if wrong_aki else issuer_key
    b = b.add_extension(x509.AuthorityKeyIdentifier.from_issuer_public_key(aki_key.public_key()), False)
    if crldp_der is None:
        b = b.add_extension(x509.CRLDistributionPoints([x509.DistributionPoint(
            full_name=[x509.UniformResourceIdentifier('https://test.invalid/full.crl')],
            relative_name=None, reasons=None, crl_issuer=None)]), False)
    else:
        b = b.add_extension(x509.UnrecognizedExtension(ObjectIdentifier('2.5.29.31'), crldp_der), False)
    b = b.add_extension(x509.SubjectKeyIdentifier.from_public_key(subject_key.public_key()), False)
    b = b.add_extension(x509.KeyUsage(digital_signature=not ca, content_commitment=not ca,
        key_encipherment=bad_usage, data_encipherment=False, key_agreement=False,
        key_cert_sign=ca, crl_sign=ca, encipher_only=False, decipher_only=False), True)
    b = b.add_extension(x509.BasicConstraints(ca=ca, path_length=path), True)
    if sgx_data is not None:
        b = b.add_extension(x509.UnrecognizedExtension(ObjectIdentifier('1.2.840.113741.1.13.1'), sgx_data), False)
    if unknown is not None:
        b = b.add_extension(x509.UnrecognizedExtension(ObjectIdentifier('1.2.3.4'), b'\x05\x00'), unknown)
    return b.sign(issuer_key, hashes.SHA256())


def crl(issuer, issuer_key, revoked=(), before=None, after=None, number=10,
        wrong_aki=False, delta=False, reason=None):
    before = before or NOW - DAY
    b = x509.CertificateRevocationListBuilder().issuer_name(name(issuer))
    b = b.last_update(before).next_update(after or NOW + 30*DAY)
    if number is not None:
        b = b.add_extension(x509.CRLNumber(number), False)
    aki_key = key(998) if wrong_aki else issuer_key
    b = b.add_extension(x509.AuthorityKeyIdentifier.from_issuer_public_key(aki_key.public_key()), False)
    if delta:
        b = b.add_extension(x509.DeltaCRLIndicator(1), True)
    for serial in revoked:
        e = x509.RevokedCertificateBuilder().serial_number(serial).revocation_date(before - DAY)
        if reason is not None:
            e = e.add_extension(x509.CRLReason(reason), False)
        b = b.add_revoked_certificate(e.build())
    return b.sign(issuer_key, hashes.SHA256())


def wire(obj):
    return obj if isinstance(obj, bytes) else obj.public_bytes(ser.Encoding.DER)


def pem(obj, certificate=True):
    if isinstance(obj, bytes):
        obj = x509.load_der_x509_certificate(obj) if certificate else x509.load_der_x509_crl(obj)
    return obj.public_bytes(ser.Encoding.PEM)


def main():
    root_name = 'Intel SGX Root CA'
    root_key, ca_key, leaf_key, signer_key = [key(n) for n in range(201, 205)]
    root = cert(root_name, root_name, root_key, root_key, 1, ca=True, path=1)
    root_crl = crl(root_name, root_key)
    checks = 0
    qvl_checks = 0
    qvl = None
    if os.environ.get('TD_QVL_CHECKOUT'):
        ref = Path(os.environ['TD_QVL_CHECKOUT'])
        assert subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ref, text=True).strip() == 'd12717e3f1f2ab81313f88001fd902b5ef5f9c8c'
        subprocess.run(['git', 'diff', '--exit-code', 'HEAD', '--', 'Src'], cwd=ref, check=True)
        qvl = ct.CDLL(str(ref / 'Src/Build/Release/out/lib/libQuoteVerification.so'))
        qvl.sgxAttestationVerifyPCKCertificate.argtypes = [ct.c_char_p, ct.POINTER(ct.c_char_p), ct.c_char_p, ct.POINTER(ct.c_int64)]
        qvl.sgxAttestationVerifyPCKCertificate.restype = ct.c_int

    with tempfile.TemporaryDirectory(prefix='td-x509-') as tmp:
        libpath = Path(tmp) / 'x509.so'
        bear = Path(os.environ.get('BEARSSL', '../gpu_verifier/third_party/BearSSL'))
        cmd = shlex.split(os.environ.get('CC_HOST', 'cc')) + ['-std=c11', '-Wall', '-Wextra', '-Werror',
            '-O2', '-shared', '-fPIC', '-DTD_X509_TEST_ROOT', '-Iinclude', '-I' + str(bear / 'inc')]
        cmd += ['src/' + s + '.c' for s in SOURCE] + [str(bear / 'build/libbearssl.a'), '-o', str(libpath)]
        subprocess.run(cmd, cwd=ROOT, check=True)
        lib = ct.CDLL(str(libpath))
        lib.td_x509_test_pck.argtypes = [Der]*5 + [ct.c_uint64, ct.POINTER(Identity)]
        lib.td_x509_test_pck.restype = ct.c_int
        lib.td_x509_verify_pck.argtypes = [Der]*4 + [ct.c_uint64, ct.POINTER(Identity)]
        lib.td_x509_verify_pck.restype = ct.c_int
        lib.td_x509_test_signer.argtypes = [Der]*3 + [ct.c_uint64, ct.c_void_p]
        lib.td_x509_test_signer.restype = ct.c_int
        lib.td_x509_verify_tcb_signer.argtypes = [Der]*2 + [ct.c_uint64, ct.c_void_p]
        lib.td_x509_verify_tcb_signer.restype = ct.c_int
        lib.td_der_time.argtypes = [ct.POINTER(Der), ct.POINTER(ct.c_uint64)]
        lib.td_der_time.restype = ct.c_int

        def check(label, objects, expected=0, compare=False, when=EPOCH):
            nonlocal checks, qvl_checks
            raw = [wire(o) for o in objects]
            bufs = [ct.create_string_buffer(b) for b in raw]
            args = [Der(ct.addressof(b), len(r)) for b, r in zip(bufs, raw)]
            out = Identity()
            ct.memset(ct.byref(out), 0xa5, ct.sizeof(out))
            result = lib.td_x509_test_pck(*args, when, ct.byref(out))
            assert (result == 0) == (expected == 0), (label, result, expected)
            if result:
                assert bytes(out) == bytes(ct.sizeof(out)), label
            else:
                assert bytes(out.fmspc) == b'FMSPC1' and out.pce_svn == 513
                assert bytes(out.component_svn) == bytes(range(1, 17))
                assert bytes(out.cpu_svn) == bytes(range(16))
                assert bytes(out.ppid) == b'P'*16 and bytes(out.pce_id) == b'\0\1'
                assert bytes(out.point) == leaf_key.public_key().public_bytes(ser.Encoding.X962, ser.PublicFormat.UncompressedPoint)
                assert out.root_crl_number == 10 and out.pck_crl_number == 10
            checks += 1
            if compare and qvl is not None:
                root_, leaf_, ca_, rc, cc = objects
                chain_pem = pem(leaf_) + pem(ca_) + pem(root_)
                crls = (ct.c_char_p*2)(pem(rc, False), pem(cc, False))
                date = ct.c_int64(when)
                status = qvl.sgxAttestationVerifyPCKCertificate(chain_pem, crls, pem(root_), ct.byref(date))
                assert (status == 0) == (expected == 0), (label, 'QVL', status, expected)
                qvl_checks += 1
            return out, args, bufs

        for platform in [False, True]:
            ca_name = 'Intel SGX PCK Platform CA' if platform else 'Intel SGX PCK Processor CA'
            ca = cert(ca_name, root_name, ca_key, root_key, 2, ca=True, path=0)
            leaf = cert('Intel SGX PCK Certificate', ca_name, leaf_key, ca_key, 3, sgx_data=sgx(platform))
            ca_crl = crl(ca_name, ca_key)
            objects = [root, leaf, ca, root_crl, ca_crl]
            out, args, bufs = check('valid', objects, compare=True)
            assert out.sgx_type == platform
            if platform:
                assert bytes(out.platform_instance_id) == b'I'*16
                assert (out.dynamic_platform, out.cached_keys, out.smt_enabled) == (1, 0, 1)
            else:
                assert bytes(out.platform_instance_id) == bytes(16)
            # Normal build entry point still uses production anchor in this test build.
            assert lib.td_x509_verify_pck(*args[1:], EPOCH, ct.byref(out)) != 0
            assert bytes(out) == bytes(ct.sizeof(out))
            checks += 1
            before = bytes(bufs[1])
            assert lib.td_x509_test_pck(*args, EPOCH, ct.cast(bufs[1], ct.POINTER(Identity))) == 8
            assert bytes(bufs[1]) == before
            checks += 1
            for field, cr in [(3, crl(root_name, root_key, revoked=[2])),
                              (4, crl(ca_name, ca_key, revoked=[3]))]:
                changed = objects.copy(); changed[field] = cr
                check('revoked', changed, 6, compare=True)
            for when in [0, EPOCH - 400*86400, EPOCH + 400*86400, 2**64-1]:
                check('invalid time', objects, 3, when=when)
            for field in [0, 1, 2, 3, 4]:
                bad = bytearray(wire(objects[field])); bad[-1] ^= 1
                changed = objects.copy(); changed[field] = bytes(bad)
                check('signature tamper', changed, 5, compare=True)
                for size in [0, 1, len(bad)//2, len(bad)-1]:
                    changed[field] = wire(objects[field])[:size]
                    check('truncated', changed, 2)
                changed[field] = wire(objects[field]) + b'\0'
                check('trailing byte', changed, 2)
            for defect in ['duplicate_component', 'oversized_component', 'negative_component',
                           'noncanonical_component', 'oversized_pce', 'duplicate_fmspc', 'missing_fmspc']:
                changed = objects.copy()
                changed[1] = cert('Intel SGX PCK Certificate', ca_name, leaf_key, ca_key, 3, sgx_data=sgx(platform, defect))
                check(defect, changed, 7)
            for options in [dict(wrong_aki=True), dict(bad_usage=True), dict(unknown=True),
                            dict(unknown=False), dict(not_before=NOW+DAY), dict(not_after=NOW-DAY)]:
                changed = objects.copy()
                changed[1] = cert('Intel SGX PCK Certificate', ca_name, leaf_key, ca_key, 3,
                                  sgx_data=sgx(platform), **options)
                check('invalid leaf profile/date', changed, 7)
            for field, replacement in [
                (0, cert(root_name, root_name, root_key, root_key, 1, ca=True, path=0)),
                (2, cert(ca_name, root_name, ca_key, root_key, 2, ca=False)),
                (2, cert(ca_name, root_name, ca_key, root_key, 2, ca=True, path=0, bad_usage=True)),
                (1, cert('Other PCK Certificate', ca_name, leaf_key, ca_key, 3, sgx_data=sgx(platform))),
                (1, cert('Intel SGX PCK Certificate', ca_name, leaf_key, ca_key, 3)),
                (1, cert('Intel SGX PCK Certificate', ca_name, leaf_key, ca_key, 3, ca=True, path=0, sgx_data=sgx(platform))),
                (4, crl('Different CRL Issuer', ca_key))]:
                changed = objects.copy(); changed[field] = replacement
                check('invalid role/path/issuer', changed, 7)
            # Revocation of an unrelated serial does not revoke this leaf.
            changed = objects.copy()
            changed[4] = crl(ca_name, ca_key, revoked=[9], reason=x509.ReasonFlags.key_compromise)
            check('unrelated serial/reason', changed, compare=True)
            uri = tlv(0x86, b'https://test.invalid/full.crl')
            distribution = tlv(0xa0, tlv(0xa0, uri))
            for bad_dp in [b'\x30\x01\xff',
                           tlv(0x30, tlv(0x30, distribution + tlv(0xa2, uri))),
                           tlv(0x30, tlv(0x30, distribution + tlv(0x81, b'\x06\x40'))),
                           tlv(0x30, tlv(0x30, tlv(0xa0, tlv(0xa1, b'\x31\x00')))),
                           tlv(0x30, tlv(0x30, tlv(0xa0, tlv(0xa0, tlv(0x82, b'test.invalid')))))]:
                changed = objects.copy()
                changed[1] = cert('Intel SGX PCK Certificate', ca_name, leaf_key, ca_key, 3,
                                  sgx_data=sgx(platform), crldp_der=bad_dp)
                check('unsupported/malformed CRL distribution scope', changed, 7)
            for options in [dict(wrong_aki=True), dict(delta=True), dict(number=None),
                            dict(before=NOW+DAY), dict(before=NOW-10*DAY, after=NOW-DAY),
                            dict(after=NOW), dict(revoked=[3], reason=x509.ReasonFlags.remove_from_crl)]:
                changed = objects.copy(); changed[4] = crl(ca_name, ca_key, **options)
                check('invalid CRL profile/date', changed, 7)

        signing = cert('Intel SGX TCB Signing', root_name, signer_key, root_key, 4)
        for revoked in [False, True]:
            objects = [root, signing, crl(root_name, root_key, revoked=[4] if revoked else [])]
            raw = [wire(o) for o in objects]
            bufs = [ct.create_string_buffer(b) for b in raw]
            args = [Der(ct.addressof(b), len(r)) for b, r in zip(bufs, raw)]
            out = ct.create_string_buffer(b'\xa5'*65, 65)
            status = lib.td_x509_test_signer(*args, EPOCH, out)
            assert (status == 0) == (not revoked)
            expected = bytes(65) if revoked else signer_key.public_key().public_bytes(ser.Encoding.X962, ser.PublicFormat.UncompressedPoint)
            assert out.raw == expected
            checks += 1
        fixtures = ROOT / 'test/fixtures/certs'
        import json
        for f, digest in json.loads((fixtures/'provenance.json').read_text())['files'].items():
            assert hashlib.sha256((fixtures/f).read_bytes()).hexdigest() == digest
        # Authenticate real Intel TCB signer, then independently compare its point.
        real = [(fixtures/f).read_bytes() for f in ['production-tcb-signer.der', 'production-root-crl.der']]
        bufs = [ct.create_string_buffer(b) for b in real]
        args = [Der(ct.addressof(b), len(r)) for b, r in zip(bufs, real)]
        out = ct.create_string_buffer(65)
        assert lib.td_x509_verify_tcb_signer(*args, EPOCH, out) == 0
        assert out.raw == x509.load_der_x509_certificate(real[0]).public_key().public_bytes(ser.Encoding.X962, ser.PublicFormat.UncompressedPoint)
        checks += 1
        # Gregorian/UTC calculations are compared with Python's independent date implementation.
        for year in [1970, 1999, 2000, 2024, 2026, 2049, 2050, 2100, 2400, 9999]:
            for month in [1, 2, 3, 12]:
                date = dt.datetime(year, month, 1, 23, 59, 59, tzinfo=dt.timezone.utc)
                tag = 0x17 if year < 2050 else 0x18
                text = date.strftime('%y%m%d%H%M%SZ' if tag == 0x17 else '%Y%m%d%H%M%SZ').encode()
                encoded = tlv(tag, text)
                buf = ct.create_string_buffer(encoded); reader = Der(ct.addressof(buf), len(encoded))
                value = ct.c_uint64()
                assert lib.td_der_time(ct.byref(reader), ct.byref(value)) == 1
                assert reader.len == 0 and value.value == int(date.timestamp())
                checks += 1
        for text in [b'260229000000Z', b'261332000000Z', b'261026240000Z', b'261026006000Z',
                     b'261026000060Z', b'261026000000+0000', b'2610260000Z', b'261026000000z']:
            encoded = tlv(0x17, text); buf = ct.create_string_buffer(encoded)
            reader = Der(ct.addressof(buf), len(encoded)); value = ct.c_uint64()
            assert lib.td_der_time(ct.byref(reader), ct.byref(value)) == 0
            checks += 1
        print(f'Independent generated PKI: {checks} checks PASS; TEST roots only')
        if qvl is not None:
            print(f'Intel QVL PCK certificate/CRL differential: {qvl_checks} checks PASS')


if __name__ == '__main__':
    main()
