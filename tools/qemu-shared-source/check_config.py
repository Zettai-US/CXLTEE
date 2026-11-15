#!/usr/bin/env python3
"""Exercise the patched binary with temporary files and TCG, never hardware."""
import argparse
import contextlib
import json
from pathlib import Path
import socket
import subprocess
import tempfile
import time


@contextlib.contextmanager
def vm(binary, directory, properties):
    qmp = directory / 'qmp.sock'
    args = [binary, '-machine', 'none,accel=tcg', '-nodefaults', '-display',
            'none', '-S', '-qmp', f'unix:{qmp},server=on,wait=off',
            '-object', properties]
    with (directory / 'stderr.log').open('w+') as log:
        process = subprocess.Popen(args, stdout=subprocess.DEVNULL, stderr=log)
        connection = None
        try:
            deadline = time.monotonic() + 10
            while not qmp.exists():
                if process.poll() is not None or time.monotonic() >= deadline:
                    log.seek(0)
                    raise RuntimeError('QMP startup failed: ' + log.read())
                time.sleep(0.05)
            connection = socket.socket(socket.AF_UNIX)
            connection.settimeout(10)
            connection.connect(str(qmp))
            wire = connection.makefile('rwb', buffering=0)
            assert 'QMP' in json.loads(wire.readline())

            def command(name, arguments=None):
                request = {'execute': name}
                if arguments is not None:
                    request['arguments'] = arguments
                wire.write((json.dumps(request) + '\n').encode())
                while True:
                    reply = json.loads(wire.readline())
                    if 'return' in reply or 'error' in reply:
                        return reply

            assert 'return' in command('qmp_capabilities')
            yield command
            assert 'return' in command('quit')
            process.wait(timeout=5)
            assert process.returncode == 0
        finally:
            if connection:
                connection.close()
            if process.poll() is None:
                process.kill()
                process.wait(timeout=5)


def check(binary, output):
    checks = []
    with tempfile.TemporaryDirectory(prefix='cxltee-qemu-config-') as temporary:
        root = Path(temporary)
        backing = root / 'source.img'
        with backing.open('xb') as stream:
            stream.truncate(2 * 1024 * 1024)
        base = f'memory-backend-file,id=source,mem-path={backing},size=2M'
        enabled = ',share=on,readonly=on,x-cxltee-shared-source=on'

        for name, flags, expected in [
            ('explicit_shared_source', enabled, True),
            ('ordinary_shared_file', ',share=on,readonly=on', False),
        ]:
            directory = root / name
            directory.mkdir()
            with vm(binary, directory, base + flags) as command:
                assert command('qom-get', {'path': '/objects/source',
                    'property': 'x-cxltee-shared-source'}) == {'return': expected}
                assert command('qom-get', {'path': '/objects/source',
                    'property': 'readonly'}) == {'return': True}
                assert command('qom-get', {'path': '/objects/source',
                    'property': 'share'}) == {'return': True}
                assert command('qom-get', {'path': '/objects/source',
                    'property': 'rom'}) == {'return': 'on'}
                rejection = command('qom-set', {'path': '/objects/source',
                    'property': 'x-cxltee-shared-source', 'value': not expected})
                assert 'after allocation' in rejection['error']['desc']
                assert command('qom-get', {'path': '/objects/source',
                    'property': 'x-cxltee-shared-source'}) == {'return': expected}
            checks.append(name + '_immutable')

        for name, flags in [
            ('writable', ',share=on,readonly=off'),
            ('private_file', ',share=off,readonly=on'),
            ('preallocation', ',share=on,readonly=on,prealloc=on'),
            ('discard', ',share=on,readonly=on,discard-data=on'),
        ]:
            result = subprocess.run([binary, '-machine', 'none,accel=tcg',
                '-nodefaults', '-display', 'none', '-S', '-object',
                base + flags + ',x-cxltee-shared-source=on'],
                capture_output=True, text=True, timeout=10)
            assert result.returncode != 0
            assert 'x-cxltee-shared-source requires' in result.stderr
            checks.append(name + '_rejected')

        result = subprocess.run([binary, '-machine',
            'q35,accel=tcg,memory-backend=source', '-m', '2M', '-nodefaults',
            '-display', 'none', '-S', '-object', base + enabled],
            capture_output=True, text=True, timeout=10)
        assert result.returncode != 0
        assert 'shared device source cannot be used as system RAM' in result.stderr
        checks.append('source_as_system_ram_rejected')

    report = {'status': 'QEMU_CONFIGURATION_CHECKS_PASS', 'checks': checks,
              'scope': 'TCG and temporary ordinary files; no FPGA or GPU',
              'gpu_authentication_proven': False}
    output.write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--qemu', required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    check(args.qemu, args.output)
