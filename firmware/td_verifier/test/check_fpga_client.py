#!/usr/bin/env python3
"""Actual SPDM/chain verifier with generated TEST certificates and a modeled FPGA."""
import argparse
import datetime as dt
import json
import os
from pathlib import Path
import subprocess

from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.x509.oid import NameOID

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, default=HERE.parent / 'build-fpga-client')
    parser.add_argument('--sanitize', action='store_true')
    parser.add_argument('--bootstrap', action='store_true')
    parser.add_argument('--nvidia-source', type=Path,
                        help='also exercise the 590.48.01 RM registry and trusted TD adapter')
    args = parser.parse_args()
    if args.nvidia_source and not args.bootstrap:
        parser.error('--nvidia-source requires --bootstrap')
    out = args.output.resolve()
    out.mkdir(parents=True, exist_ok=True)
    start = dt.datetime(2026, 1, 1, tzinfo=dt.timezone.utc)
    stop = dt.datetime(2027, 1, 1, tzinfo=dt.timezone.utc)
    root_key, device_key, rogue_key = [ec.generate_private_key(ec.SECP384R1()) for _ in range(3)]
    root_name = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, 'TEST operator CA')])
    leaf_name = x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, 'TEST FPGA device')])

    def cert(subject, issuer, public, signer, ca):
        return (x509.CertificateBuilder().subject_name(subject).issuer_name(issuer)
                .public_key(public).serial_number(x509.random_serial_number())
                .not_valid_before(start).not_valid_after(stop)
                .add_extension(x509.BasicConstraints(ca=ca, path_length=0 if ca else None), True)
                .add_extension(x509.KeyUsage(not ca, False, False, False, False,
                                            ca, ca, False, False), True)
                .sign(signer, hashes.SHA384()).public_bytes(serialization.Encoding.DER))

    values = {
        'root_der': cert(root_name, root_name, root_key.public_key(), root_key, True),
        'leaf_der': cert(leaf_name, root_name, device_key.public_key(), root_key, False),
        'rogue_der': cert(leaf_name, root_name, device_key.public_key(), rogue_key, False),
        'device_scalar': device_key.private_numbers().private_value.to_bytes(48, 'big'),
        'wrong_scalar': rogue_key.private_numbers().private_value.to_bytes(48, 'big'),
    }
    for label in ('operator', 'time'):
        key = ec.generate_private_key(ec.SECP384R1())
        values[label + '_scalar'] = key.private_numbers().private_value.to_bytes(48, 'big')
        values[label + '_public'] = key.public_key().public_bytes(
            serialization.Encoding.X962, serialization.PublicFormat.UncompressedPoint)
    # Ephemeral fixture keys are public test inputs, never deployment identity.
    (out / 'TEST_fpga_identity.h').write_text('/* GENERATED TEST KEYS ONLY */\n' + ''.join(
        f'static const unsigned char {name}[]={{' + ','.join(map(str, data)) + '};\n'
        for name, data in values.items()))
    fw = ROOT / 'firmware'
    bear = fw / 'gpu_verifier/third_party/BearSSL'
    argv = [os.environ.get('CC_HOST', 'cc'), '-std=c11', '-O1', '-g', '-Wall', '-Wextra', '-Werror']
    if args.sanitize:
        argv += ['-fsanitize=address,undefined', '-fno-omit-frame-pointer']
    argv += ['-I' + str(p) for p in [out, fw / 'td_verifier/include', fw / 'cc_host/include',
                                    fw / 'runtime', fw / 'gpu_verifier/include', bear / 'inc']]
    argv += [str(p) for p in sorted((fw / 'cc_host/src').glob('*.c'))]
    argv += [str(fw / 'runtime/spdm_chain.c'), str(fw / 'gpu_verifier/src/gv_x509.c'),
             str(fw / 'td_verifier/client/td_fpga_client.c'), str(HERE / 'kat_fpga_client.c'),
             str(bear / 'build/libbearssl.a'), '-o', str(out / 'test')]
    subprocess.run(argv, check=True)
    result = subprocess.run([str(out / 'test')], check=True, text=True, capture_output=True)
    print(result.stdout, end='')
    (out / 'result.json').write_text(json.dumps({
        'status': 'HOSTED_PROTOCOL_PASS', 'sanitizers': args.sanitize,
        'output': result.stdout.strip(), 'physical_fpga': False,
        'factory_attestation': False, 'provisioning_complete': False,
    }, indent=2) + '\n')
    if args.bootstrap:
        (out / 'TEST_operator_root.c').write_text('const unsigned char td_lab_operator_public_key[97]={'
            + ','.join(map(str, values['operator_public'])) + '};\n')
        boot = argv[:argv.index(str(HERE / 'kat_fpga_client.c'))]
        boot += ['-DCXLTEE_OPERATOR_LAB_PROFILE=1', '-pthread', '-I' + str(fw / 'cc_host/test')]
        boot += [str(p) for p in sorted((fw / 'td_verifier/src').glob('*.c'))]
        boot += [str(fw / 'td_verifier/client/td_lab_bootstrap.c'),
                 str(fw / 'runtime/control_state.c'), str(fw / 'runtime/signed_clock.c'),
                 str(fw / 'cc_host/test/plat_loopback.c'), str(out / 'TEST_operator_root.c'),
                 str(HERE / 'kat_lab_bootstrap.c'), str(bear / 'build/libbearssl.a'),
                 '-o', str(out / 'bootstrap')]
        subprocess.run(boot, check=True)
        result = subprocess.run([str(out / 'bootstrap')], check=False, text=True,
                                capture_output=True, timeout=120)
        if result.returncode:
            print(result.stdout, end='')
            print(result.stderr, end='')
            result.check_returncode()
        print(result.stdout, end='')
        (out / 'bootstrap-result.json').write_text(json.dumps({
            'status': 'HOSTED_LAB_BOOTSTRAP_PASS', 'sanitizers': args.sanitize,
            'output': result.stdout.strip(), 'physical_fpga': False, 'physical_gpu': False,
            'intel_td_attestation': False, 'provisioning_complete': False,
        }, indent=2) + '\n')
        clock = [os.environ.get('CC_HOST', 'cc'), '-std=c11', '-O1', '-g', '-Wall', '-Wextra', '-Werror',
                 '-DCXLTEE_OPERATOR_LAB_PROFILE=1', '-I' + str(out),
                 '-I' + str(fw / 'td_verifier/include'), '-I' + str(bear / 'inc')]
        if args.sanitize:
            clock += ['-fsanitize=address,undefined', '-fno-omit-frame-pointer']
        clock += [str(fw / 'td_verifier/client/td_lab_time.c'), str(HERE / 'kat_lab_time.c'),
                  str(bear / 'build/libbearssl.a'), '-o', str(out / 'lab-time')]
        subprocess.run(clock, check=True)
        result = subprocess.run([str(out / 'lab-time')], capture_output=True, text=True, check=True)
        print(result.stdout, end='')
        (out / 'lab-time-result.json').write_text(json.dumps({
            'status': 'HOSTED_OPERATOR_LAB_TIME_PASS', 'sanitizers': args.sanitize,
            'output': result.stdout.strip(), 'operator_controls_vm_clock': True,
            'production_trusted_td_clock': False, 'physical_qualification': False,
        }, indent=2) + '\n')
        if args.nvidia_source:
            driver = args.nvidia_source.resolve()
            adapter = ROOT / 'kernel_driver/nvidia-590-cxltee'
            command = boot.copy()
            command[command.index(str(HERE / 'kat_lab_bootstrap.c'))] = str(adapter / 'test_td_adapter.c')
            command[-1] = str(out / 'adapter')
            command += ['-DNV_CXLTEE_FIRMWARE_KEYS=1', '-I' + str(adapter),
                        '-I' + str(driver / 'src/nvidia/inc/kernel'),
                        '-I' + str(driver / 'src/common/sdk/nvidia/inc'),
                        str(adapter / 'td_adapter.c'),
                        str(driver / 'src/nvidia/src/kernel/gpu/conf_compute/cxltee_provider.c')]
            subprocess.run(command, check=True)
            result = subprocess.run([str(out / 'adapter')], capture_output=True, text=True, timeout=120)
            print(result.stdout, end='')
            print(result.stderr, end='')
            result.check_returncode()
            (out / 'adapter-result.json').write_text(json.dumps({
                'status': 'HOSTED_NVIDIA_TD_ADAPTER_PASS', 'sanitizers': args.sanitize,
                'output': result.stdout.strip(), 'physical_fpga': False, 'physical_gpu': False,
                'live_nvidia_driver': False, 'provisioning_complete': False,
            }, indent=2) + '\n')


if __name__ == '__main__':
    main()
