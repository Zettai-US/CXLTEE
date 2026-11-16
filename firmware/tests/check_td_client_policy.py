#!/usr/bin/env python3
"""Public configuration binding tests; generated TEST credentials only."""
import datetime as dt
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec, utils
from cryptography.x509.oid import NameOID

FW = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(FW / 'tools'))
from generate_td_client_policy import generate, signed_runtime, certificates
from build_runtime_image import make_manifest, signing_digest
from generate_td_lab_time import generate as generate_clock

checks = 0
def rejects(fn):
    global checks
    try:
        fn()
    except (ValueError, x509.ExtensionNotFound):
        checks += 1
    except Exception as error:
        from cryptography.exceptions import InvalidSignature
        if not isinstance(error, InvalidSignature):
            raise
        checks += 1
    else:
        raise AssertionError('invalid deployment accepted')


def main():
    global checks
    now = dt.datetime.now(dt.timezone.utc)
    keys = [ec.generate_private_key(ec.SECP384R1()) for _ in range(4)]
    ca, device, runtime, time_key = keys
    ca_name = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, 'TEST deployment CA')])
    device_name = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, 'TEST FPGA')])
    uid = '0123456789abcdef'
    def certificate(is_ca):
        key = ca if is_ca else device
        builder = (x509.CertificateBuilder().subject_name(ca_name if is_ca else device_name)
            .issuer_name(ca_name).public_key(key.public_key()).serial_number(x509.random_serial_number())
            .not_valid_before(now-dt.timedelta(days=1)).not_valid_after(now+dt.timedelta(days=1))
            .add_extension(x509.BasicConstraints(ca=is_ca, path_length=0 if is_ca else None), True)
            .add_extension(x509.KeyUsage(not is_ca, False, False, False, False,
                                        is_ca, is_ca, False, False), True))
        if not is_ca:
            builder = builder.add_extension(x509.SubjectAlternativeName([
                x509.UniformResourceIdentifier('urn:cxltee:device:sdos:'+uid),
                x509.UniformResourceIdentifier('urn:cxltee:sdos-root:managed-cache')]), False)
        return builder.sign(ca, hashes.SHA384()).public_bytes(serialization.Encoding.DER)
    root, leaf = certificate(True), certificate(False)
    image = b'TEST synthetic runtime payload, never executable\0' * 9
    manifest = make_manifest(image, 1, 1, 0x80040000, 0)
    r, s = utils.decode_dss_signature(runtime.sign(signing_digest(manifest, image),
                                                   ec.ECDSA(utils.Prehashed(hashes.SHA384()))))
    slot = manifest[:96] + r.to_bytes(48, 'big') + s.to_bytes(48, 'big') + manifest[192:] + image
    assert signed_runtime(slot, runtime.public_key()) == hashlib.sha384(image).digest()
    padded = slot + b'\xff' * (0x20000-len(slot))
    assert signed_runtime(padded, runtime.public_key()) == hashlib.sha384(image).digest()
    checks += 2
    for offset in (0, 4, 6, 8, 12, 16, 20, 24, 32, 40, 44, 48, 96, 191, 192, 255, 256):
        changed = bytearray(slot); changed[offset] ^= 1
        rejects(lambda changed=changed: signed_runtime(bytes(changed), runtime.public_key()))
    for changed in (slot[:-1], slot+b'\0', padded+b'\xff', slot[:255], slot[:256]):
        rejects(lambda changed=changed: signed_runtime(changed, runtime.public_key()))
    rejects(lambda: signed_runtime(slot, device.public_key()))
    assert certificates(root, leaf, uid, 'managed-cache') == hashlib.sha256(leaf).digest()
    checks += 1
    rejects(lambda: certificates(root, leaf, '0123456789abcdee', 'managed-cache'))
    rejects(lambda: certificates(root, leaf, uid, 'persistent'))
    rejects(lambda: certificates(root, leaf, uid, 'managed-cache', now+dt.timedelta(days=2)))
    rejects(lambda: certificates(root[:-1]+bytes([root[-1]^1]), leaf, uid, 'managed-cache'))
    rejects(lambda: certificates(root, leaf[:-1]+bytes([leaf[-1]^1]), uid, 'managed-cache'))
    with tempfile.TemporaryDirectory() as directory:
        out = Path(directory)
        (out/'time.pem').write_bytes(time_key.public_key().public_bytes(
            serialization.Encoding.PEM, serialization.PublicFormat.SubjectPublicKeyInfo))
        config = dict(schema='CXLTEE_TD_DEPLOYMENT_V1', trust_profile='OPERATOR_APPROVED_LAB',
            tdinfo=(bytes(16)+b'X'*48+bytes(336)).hex(), epoch=3,
            challenge_seconds=10, lease_seconds=30, minimum_evaluation=0, quote_versions=0,
            time_authority_public_key='time.pem', minimum_counter_hz=90000000,
            maximum_counter_hz=110000000, max_roundtrip_seconds=10, max_age_seconds=300)
        path = out/'config.json'; path.write_text(json.dumps(config))
        clock = dict(schema='CXLTEE_OPERATOR_VM_CLOCK_V1', operator_controls_vm_clock=True,
            minimum_counter_hz=990000000, maximum_counter_hz=1010000000,
            max_roundtrip_ms=10000, max_age_seconds=300)
        clock_path = out/'vm-clock.json'; clock_path.write_text(json.dumps(clock))
        clock_source, clock_receipt = generate_clock(path, clock_path)
        assert not clock_receipt['production_trusted_td_clock']
        assert clock_receipt['operator_controls_vm_clock']
        assert '.admission_tick_hz=UINT64_C(90000000)' in clock_source
        checks += 3
        for field, value in [('operator_controls_vm_clock', False), ('operator_controls_vm_clock', 1),
                             ('minimum_counter_hz', 0), ('maximum_counter_hz', 500000000),
                             ('max_roundtrip_ms', 10001), ('max_age_seconds', 301),
                             ('max_age_seconds', 0), ('minimum_counter_hz', True),
                             ('unknown_field', 1)]:
            changed = dict(clock); changed[field] = value
            clock_path.write_text(json.dumps(changed))
            rejects(lambda: generate_clock(path, clock_path))
        clock_path.write_text(json.dumps(clock))
        source, receipt = generate(path, root, leaf, uid, 'managed-cache', slot, runtime.public_key())
        assert receipt['runtime_sha384'] == hashlib.sha384(image).hexdigest()
        assert not receipt['fresh_physical_root_lifetime_verified'] and not receipt['provisioning_complete']
        (out/'policy.c').write_text(source)
        (out/'main.c').write_text('''#include "td_lab_bootstrap.h"
#include <stdio.h>
extern const td_lab_bootstrap_policy_t cxltee_td_client_policy;
int main(void) {
    unsigned char hash[48];
    if (td_admission_policy_digest(&cxltee_td_client_policy.admission, hash)) return 1;
    for (unsigned i=0;i<48;i++) printf("%02x", hash[i]);
    return 0;
}
''')
        bear = FW/'gpu_verifier/third_party/BearSSL'
        subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-ffunction-sections',
            '-fdata-sections','-DCXLTEE_OPERATOR_LAB_PROFILE=1',
            *['-I'+str(p) for p in (FW/'td_verifier/include',FW/'cc_host/include',bear/'inc')],
            str(out/'main.c'),str(out/'policy.c'),str(FW/'td_verifier/src/td_admission.c'),
            str(FW/'td_verifier/src/td_der.c'),str(bear/'build/libbearssl.a'),
            '-Wl,--gc-sections','-o',str(out/'test')],check=True)
        assert subprocess.check_output([str(out/'test')],text=True) == receipt['td_policy_sha384']
        checks += 3
        config['trust_profile']='INTEL_PRODUCTION';config['minimum_evaluation']=1;config['quote_versions']=0x30
        path.write_text(json.dumps(config))
        rejects(lambda: generate(path,root,leaf,uid,'managed-cache',slot,runtime.public_key()))
        rejects(lambda: generate_clock(path, clock_path))
    print(f'TD client deployment: {checks} checks PASS; signed-slot, CA/device/lifetime pins, compiled policy digest')


if __name__ == '__main__':
    main()
