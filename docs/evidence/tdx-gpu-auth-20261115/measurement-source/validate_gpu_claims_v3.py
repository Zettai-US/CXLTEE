#!/usr/bin/env python3
"""Fail-closed, one-time development admission check; not a TD quote verifier."""
import base64
import re
import json
import pathlib
import subprocess
import sys

result_path, expected_nonce, expected_boot, evidence_path = sys.argv[1:]
if pathlib.Path('/proc/sys/kernel/random/boot_id').read_text().strip() != expected_boot:
    raise SystemExit('Guest boot changed')
if subprocess.check_output(['systemd-detect-virt', '--cvm'], text=True).strip() != 'tdx':
    raise SystemExit('Not a TD')
if subprocess.check_output(['mokutil', '--sb-state'], text=True).strip() != 'SecureBoot enabled':
    raise SystemExit('Secure Boot not enabled')
uuid = subprocess.check_output(['nvidia-smi', '--query-gpu=uuid', '--format=csv,noheader'], text=True).strip()
if uuid != 'GPU-f07ea2df-1b6f-9a02-b534-5090abf3c174':
    raise SystemExit('Unexpected GPU identity/count')
mode = subprocess.check_output(['nvidia-smi', 'conf-compute', '-q'], text=True)
fields = dict(line.strip().split(':', 1) for line in mode.splitlines() if ':' in line)
fields = {k.strip(): v.strip() for k, v in fields.items()}
if fields.get('CC State') != 'ON' or fields.get('Multi-GPU Mode') != 'None':
    raise SystemExit('Unexpected GPU CC scope')
with open(result_path) as handle:
    result = json.load(handle)
if result.get('result_code') != 0 or result.get('result_message') != 'Ok':
    raise SystemExit('Native verifier failed')
claims = result.get('claims', [])
if len(claims) != 1:
    raise SystemExit('Expected one GPU claim')
claim = claims[0]
# UEID is the attestation leaf certificate serial, not the NVML UUID.
# Check it against fresh NVML evidence from the sole assigned GPU. The native
# verifier separately authenticates the certificate chain and report signature.
evidence = json.loads(pathlib.Path(evidence_path).read_text())
assert evidence['result_code'] == 0 and len(evidence['evidences']) == 1
e = evidence['evidences'][0]
assert e['arch'] == 'BLACKWELL' and e['nonce'] == expected_nonce
serial = subprocess.check_output(['openssl', 'x509', '-noout', '-serial'],
                                 input=base64.b64decode(e['certificate'], validate=True)).decode().strip()
assert re.fullmatch(r'serial=[0-9A-F]+', serial)
expected_ueid = str(int(serial.split('=', 1)[1], 16))
expected = {
    'eat_nonce': expected_nonce,
    'dbgstat': 'disabled',
    'hwmodel': 'GB20X A01 GSP BROM',
    'measres': 'success',
    'secboot': True,
    'ueid': expected_ueid,
    'x-nvidia-device-type': 'gpu',
    'x-nvidia-gpu-claims-version': '3.0',
    'x-nvidia-gpu-driver-version': '590.48.01',
    'x-nvidia-gpu-vbios-version': '98.02.8D.00.01',
    'x-nvidia-mismatch-measurement-records': None,
    # The pinned 590 driver / NVAT 1.2 claims-v3 schema predates this v4 field.
}
checks = [
    'arch-check', 'attestation-report-cert-chain-fwid-match',
    'attestation-report-nonce-match', 'attestation-report-parsed',
    'attestation-report-signature-verified',
    'driver-rim-fetched', 'driver-rim-measurements-available',
    'driver-rim-signature-verified', 'driver-rim-version-match',
    'vbios-index-no-conflict', 'vbios-rim-fetched',
    'vbios-rim-measurements-available', 'vbios-rim-signature-verified',
    'vbios-rim-version-match',
]
expected.update({'x-nvidia-gpu-' + check: True for check in checks})
for key, value in expected.items():
    if key not in claim or type(claim[key]) is not type(value) or claim[key] != value:
        raise SystemExit('Claim rejected: ' + key)
for chain in ('attestation-report', 'driver-rim', 'vbios-rim'):
    cert = claim.get('x-nvidia-gpu-' + chain + '-cert-chain', {})
    required = {
        'x-nvidia-cert-status': 'valid',
        'x-nvidia-cert-ocsp-status': 'good',
        'x-nvidia-cert-ocsp-response-valid': True,
        'x-nvidia-cert-ocsp-nonce-matches': True,
        'x-nvidia-cert-revocation-reason': None,
    }
    for key, value in required.items():
        if key not in cert or type(cert[key]) is not type(value) or cert[key] != value:
            raise SystemExit('Certificate rejected: ' + chain + '/' + key)
print(json.dumps({'result': 'ATTESTATION_POLICY_PASS', 'gpu_uuid': uuid,
                  'guest_boot_id': expected_boot, 'nonce': expected_nonce,
                  'attestation_leaf_serial_decimal': expected_ueid, 'required_true_checks': len(checks), 'certificate_chains': 3,
                  'boundary': 'Development GPU admission; TD quote/workload policy not established'}))
