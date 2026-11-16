#!/usr/bin/env python3
"""Add the native record API to an isolated, already prepared 590.48.01 tree.

This opt-in overlay does not change the default bootstrap build. It installs
no module and makes no hardware call. Qualification still requires a trusted
UVM submit/drain owner and an actual GPU-authenticated FPGA record.
"""
import argparse
import hashlib
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent


def sha(data):
    return hashlib.sha256(data).hexdigest()


def prepare(tree):
    tree = tree.resolve()
    assert 'NVIDIA_VERSION = 590.48.01\n' in (tree / 'version.mk').read_text()
    integration = json.loads((tree / 'cxltee-integration.json').read_text())
    assert integration['status'] in ('PREPARED_NOT_QUALIFIED', 'BUILD_ONLY_NOT_DEPLOYABLE')
    receipt = tree / 'cxltee-native-integration.json'
    assert not receipt.exists(), 'native overlay already staged'
    writes = {}
    before = {}

    def new(relative, source):
        assert not (tree / relative).exists(), relative
        writes[relative] = (HERE / 'native' / source).read_bytes()

    def edit(relative, anchor, replacement):
        data = (tree / relative).read_bytes()
        assert data.count(anchor.encode()) == 1, relative
        before[relative] = sha(data)
        writes[relative] = data.replace(anchor.encode(), replacement.encode())

    def append(relative, content):
        data = (tree / relative).read_bytes()
        assert b'CxlteeNative' not in data and b'cxltee_native' not in data, relative
        before[relative] = sha(data)
        writes[relative] = data + content.encode()

    for prefix in ('src/common/sdk/nvidia/inc', 'kernel-open/common/inc'):
        new(prefix + '/nv-cxltee-native.h', 'nv-cxltee-native.h')
    for directory, filename in (
        ('src/nvidia/src/kernel/rmapi', 'cxltee_native_ops.inc'),
        ('src/nvidia/arch/nvalloc/unix/src', 'rm_native.inc'),
        ('kernel-open/nvidia', 'linux_native.inc'),
        ('kernel-open/nvidia-uvm', 'uvm_native.inc'),
        ('kernel-open/nvidia-uvm', 'uvm_probe.c'),
        ('kernel-open/nvidia-uvm', 'probe_api.h'),
        ('kernel-open/nvidia-uvm', 'stream_api.h'),
    ):
        new(directory + '/' + filename, filename)
    append('src/nvidia/src/kernel/rmapi/nv_gpu_ops.c', '\n#include "cxltee_native_ops.inc"\n')
    append('src/nvidia/arch/nvalloc/unix/src/rm-gpu-ops.c', '\n#include "rm_native.inc"\n')
    append('src/nvidia/exports_link_command.txt', '\n--undefined=rm_gpu_ops_cxltee_native\n')
    edit('kernel-open/nvidia/nv_uvm_interface.c', '#else // NV_UVM_ENABLE',
         '#include "linux_native.inc"\n\n#else // NV_UVM_ENABLE')
    edit('kernel-open/common/inc/rm-gpu-ops.h', '\n#endif\n',
         '\n#include "nv-cxltee-native.h"\n'
         'NV_STATUS NV_API_CALL rm_gpu_ops_cxltee_native(nvidia_stack_t *, '
         'struct ccslContext_t *, NV_CXLTEE_NATIVE_REQUEST *, const NvU8 *, NvU8 *);\n\n#endif\n')
    edit('kernel-open/common/inc/nv_uvm_interface.h', '#endif // _NV_UVM_INTERFACE_H_',
         '#include "nv-cxltee-native.h"\n'
         'NV_STATUS nvUvmInterfaceCxlteeNative(UvmCslContext *, '
         'NV_CXLTEE_NATIVE_REQUEST *, const NvU8 *, NvU8 *);\n'
         '#endif // _NV_UVM_INTERFACE_H_')
    append('kernel-open/nvidia-uvm/uvm_conf_computing.c', '\n#include "uvm_native.inc"\n')
    append('kernel-open/nvidia-uvm/uvm_conf_computing.h',
           '\n#include "nv-cxltee-native.h"\n'
           'NV_STATUS uvm_conf_computing_cxltee_native(uvm_channel_t *, '
           'NV_CXLTEE_NATIVE_REQUEST *, const NvU8 *, NvU8 *);\n')
    for name in ('ingress_api.h', 'source_api.h'):
        relative = 'kernel-open/nvidia-uvm/' + name
        assert not (tree / relative).exists(), relative
        writes[relative] = (HERE.parent / 'cxltee-ingress' / name).read_bytes()
    append('kernel-open/nvidia-uvm/nvidia-uvm-sources.Kbuild',
           '\nNVIDIA_UVM_SOURCES += nvidia-uvm/uvm_probe.c\n')
    edit('kernel-open/nvidia-uvm/uvm.c',
         'static long uvm_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)\n'
         '{\n    switch (cmd)\n    {\n',
         '#include "probe_api.h"\n#include "stream_api.h"\n'
         'static long uvm_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)\n'
         '{\n    switch (cmd)\n    {\n'
         '        case UVM_TEST_CXLTEE_NATIVE:\n'
         '            return uvm_cxltee_native_probe_ioctl(filp, arg);\n'
         '        case UVM_TEST_CXLTEE_NATIVE_STREAM:\n'
         '            return uvm_cxltee_native_stream_ioctl(filp, arg);\n')

    # Validate all anchors and existing files before any source mutation.
    for relative, data in writes.items():
        (tree / relative).write_bytes(data)
    result = {
        'status': 'NATIVE_API_STAGED_NOT_HARDWARE_QUALIFIED',
        'base_integration_sha256': sha((tree / 'cxltee-integration.json').read_bytes()),
        'compile_only': integration['status'] == 'BUILD_ONLY_NOT_DEPLOYABLE',
        'before_sha256': before,
        'after_sha256': {name: sha(data) for name, data in writes.items()},
        'physical_e2e_passed': False,
    }
    receipt.write_text(json.dumps(result, indent=2) + '\n')
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--driver-tree', type=Path, required=True)
    args = parser.parse_args()
    print(prepare(args.driver_tree)['status'])
