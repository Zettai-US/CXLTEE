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


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--nvidia-source', type=Path, required=True)
    run(parser.parse_args().nvidia_source)
