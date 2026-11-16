#!/usr/bin/env python3
"""Control-flow boundary tests; no device access or hardware qualification."""
import argparse
from pathlib import Path
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent


def run(tree):
    tree = tree.resolve()
    with tempfile.TemporaryDirectory(prefix='cxltee-native-tests-') as directory:
        out = Path(directory)
        flags = ['gcc', '-std=c11', '-O1', '-g', '-Wall', '-Wextra', '-Werror',
                 '-fsanitize=address,undefined', '-fno-omit-frame-pointer',
                 '-DNV_CXLTEE_FIRMWARE_KEYS=1', '-I'+str(HERE),
                 '-I'+str(tree/'src/common/sdk/nvidia/inc'),
                 '-I'+str(tree/'kernel-open/common/inc'),
                 '-I'+str(tree/'src/nvidia/inc/kernel')]
        subprocess.run(flags + [str(HERE/'test_native_ops.c'), '-o', str(out/'rm')], check=True)
        subprocess.run([str(out/'rm')], check=True)
        # Execute the actual worker/helpers, with only external boundaries
        # modeled. The ioctl's user-copy/privilege checks are compiled against
        # the real target kernel separately; these cases do not qualify them.
        source = (HERE/'uvm_probe.c').read_text()
        worker = source[source.index('typedef struct {'):source.index('long uvm_cxltee_native_probe_ioctl')]
        (out/'worker.c').write_text((HERE/'test_probe_prefix.h').read_text() + '\n' + worker +
                                    '\n' + (HERE/'test_probe_cases.c').read_text())
        subprocess.run(flags + [str(out/'worker.c'), '-o', str(out/'worker')], check=True)
        cases = [(mode, 0, 0) for mode in range(17)]
        cases += [(0, allocation, 0) for allocation in range(1, 8)]
        cases += [(0, 0, 1), (0, 0, 100)]
        for args in cases:
            subprocess.run([str(out/'worker'), *map(str, args)], check=True)
        print(f'PASS: {len(cases)} actual probe worker cases with modeled boundaries; no GPU/FPGA measurement')
        (out/'stream.c').write_text((HERE/'test_probe_prefix.h').read_text() + '\n' + worker +
                                   '\n' + (HERE/'test_stream_cases.c').read_text())
        subprocess.run(flags + [str(out/'stream.c'), '-o', str(out/'stream')], check=True)
        # BIND is not repeated; test failure boundaries on the next record and
        # eight consecutive successes, stale IDs, one retained module reference,
        # key-version changes, and rejection after quarantine.
        repeated = [(mode, 0) for mode in range(18) if mode != 2]
        repeated += [(0, allocation) for allocation in range(1, 4)]
        for args in repeated:
            subprocess.run([str(out/'stream'), *map(str, args)], check=True)
        print(f'PASS: {len(repeated)} repeated-worker cases; no physical throughput claim')
        ioctl_source = source[source.index('long uvm_cxltee_native_stream_ioctl'):]
        reset = (HERE/'test_stream_cases.c').read_text().split('int main(')[0]
        (out/'ioctl.c').write_text((HERE/'test_probe_prefix.h').read_text() + '\n' +
                                  (HERE/'test_stream_ioctl_prefix.h').read_text() + '\n' +
                                  worker + '\n' + ioctl_source + '\n' + reset + '\n' +
                                  (HERE/'test_stream_ioctl_cases.c').read_text())
        subprocess.run(flags + [str(out/'ioctl.c'), '-o', str(out/'ioctl')], check=True)
        subprocess.run([str(out/'ioctl')], check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--nvidia-source', type=Path, required=True)
    run(parser.parse_args().nvidia_source)
