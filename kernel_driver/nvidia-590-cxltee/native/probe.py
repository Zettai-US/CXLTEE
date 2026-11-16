#!/usr/bin/env python3
"""Inventory by default; --run invokes one FPGA-to-GPU qualification record.

Run inside the approved candidate TD after Stage1, identity reopen and GPU
bootstrap. Does not load modules, change CC mode, flash or reset a device.
This is not an application benchmark, a KV cache, or an RQ4 fault outcome.
"""
import argparse
import ctypes
import fcntl
import hashlib
import json
import os
from pathlib import Path
import subprocess
import time


class Params(ctypes.Structure):
    _fields_ = [('gpu_uuid', ctypes.c_ubyte * 16), ('request_id', ctypes.c_uint64),
                ('stage', ctypes.c_uint32), ('verified', ctypes.c_uint32),
                ('iv_reserved', ctypes.c_uint32), ('gpu_submissions', ctypes.c_uint32),
                ('rmStatus', ctypes.c_uint32), ('reserved', ctypes.c_uint32),
                ('observed_ns', ctypes.c_uint64 * 7)]


class Init(ctypes.Structure):
    _fields_ = [('flags', ctypes.c_uint64), ('rmStatus', ctypes.c_uint32)]


def command(*args):
    return subprocess.check_output(args, text=True, stderr=subprocess.PIPE, timeout=20).strip()


def inventory():
    mode = command('nvidia-smi', 'conf-compute', '-q')
    fields = {k.strip(): v.strip() for line in mode.splitlines() if ':' in line
              for k, v in [line.split(':', 1)]}
    versions = command('nvidia-smi', '--query-gpu=driver_version', '--format=csv,noheader').splitlines()
    result = {'confidential_vm': command('systemd-detect-virt', '--cvm'),
              'kernel': os.uname().release, 'gpu_versions': versions,
              'cc_state': fields.get('CC State'), 'cc_ready': fields.get('CC GPUs Ready State'),
              'guest_boot_id': Path('/proc/sys/kernel/random/boot_id').read_text().strip(),
              'modules': {name: Path('/sys/module', name).exists() for name in
                          ('nvidia', 'nvidia_uvm', 'cxltee_ingress', 'cxltee_source', 'cxltee_mailbox')}}
    result['enabled'] = {
        name: Path('/sys/module/nvidia_uvm/parameters', name).read_text().strip()
        for name in ('uvm_cxltee_native_probe',)}
    assert result['confidential_vm'] == 'tdx', 'not a TD'
    assert versions == ['590.48.01'], 'exactly one pinned GPU driver required'
    assert result['cc_state'] == 'ON' and result['cc_ready'] == 'Ready', 'CC-on not ready'
    assert all(result['modules'].values()), 'missing qualified module'
    assert all(value in ('Y', '1') for value in result['enabled'].values()), 'probe disabled'
    return result


def ioctl(fd, number, params):
    data = bytearray(ctypes.string_at(ctypes.addressof(params), ctypes.sizeof(params)))
    fcntl.ioctl(fd, number, data, True)
    ctypes.memmove(ctypes.addressof(params), bytes(data), len(data))


def transfer(request_id):
    cuda = ctypes.CDLL('libcuda.so.1')

    def call(name, types, *args):
        fn = getattr(cuda, name)
        fn.argtypes, fn.restype = types, ctypes.c_int
        status = fn(*args)
        if status:
            raise RuntimeError(f'{name}: CUDA status {status}')

    device, count = ctypes.c_int(), ctypes.c_int()
    context, allocation = ctypes.c_void_p(), ctypes.c_uint64()
    uuid = (ctypes.c_ubyte * 16)()
    call('cuInit', [ctypes.c_uint], 0)
    call('cuDeviceGetCount', [ctypes.POINTER(ctypes.c_int)], ctypes.byref(count))
    assert count.value == 1, 'CUDA device topology changed'
    call('cuDeviceGet', [ctypes.POINTER(ctypes.c_int), ctypes.c_int], ctypes.byref(device), 0)
    safe_cleanup = True
    try:
        call('cuDevicePrimaryCtxRetain', [ctypes.POINTER(ctypes.c_void_p), ctypes.c_int],
             ctypes.byref(context), device)
        call('cuCtxSetCurrent', [ctypes.c_void_p], context)
        # Registration only: test payload/keys live exclusively in the kernel.
        call('cuMemAllocManaged', [ctypes.POINTER(ctypes.c_uint64), ctypes.c_size_t, ctypes.c_uint],
             ctypes.byref(allocation), 4096, 1)
        call('cuDeviceGetUuid_v2', [ctypes.POINTER(ctypes.c_ubyte * 16), ctypes.c_int],
             ctypes.byref(uuid), device)
        fd = os.open('/dev/nvidia-uvm', os.O_RDWR | os.O_CLOEXEC)
        try:
            init = Init()
            ioctl(fd, 0x30000001, init)
            assert init.rmStatus == 0, f'UVM init: {init.rmStatus:#x}'
            params = Params(gpu_uuid=uuid, request_id=request_id)
            safe_cleanup = False
            cpu_start = time.thread_time_ns()
            ioctl(fd, 316, params)
            cpu_end = time.thread_time_ns()
            result = {name: int(getattr(params, name)) for name in
                      ('request_id', 'stage', 'verified', 'iv_reserved', 'gpu_submissions', 'rmStatus')}
            result['caller_thread_cpu_ns'] = cpu_end - cpu_start
            result['cpu_scope'] = 'caller user+system CPU around ioctl; excludes other tasks and host'
            result['observed_ns'] = list(params.observed_ns)
            result['gpu_uuid_hex'] = bytes(uuid).hex()
            safe_cleanup = (params.rmStatus == 0 and params.verified == 1 and params.stage == 8)
            return result
        finally:
            os.close(fd)
    finally:
        # Never issue extra CUDA commands after ambiguous submission. The
        # kernel retains its GPU/module/mapping references until VM teardown.
        if safe_cleanup:
            if allocation.value: call('cuMemFree_v2', [ctypes.c_uint64], allocation)
            if context.value: call('cuDevicePrimaryCtxRelease_v2', [ctypes.c_int], device)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--run', action='store_true')
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--request-id', type=int, default=None)
    args = parser.parse_args()
    assert ctypes.sizeof(Params) == 104
    request_id = args.request_id if args.request_id is not None else time.monotonic_ns()
    assert 0 < request_id < 2**64
    result = {'kind': 'single_physical_record_qualification', 'status': 'NOT_RUN',
              'request_id': request_id, 'application_benchmark': False,
              'persistent_kv_qualified': False, 'fpga_internal_stage_timings': False,
              'script_sha256': hashlib.sha256(Path(__file__).read_bytes()).hexdigest()}
    # Exclusive create records intent before a potentially interrupted ioctl.
    with args.output.open('x') as output:
        json.dump(result, output, indent=2)
        output.flush()
        os.fsync(output.fileno())
    try:
        result['platform'] = inventory()
        result['status'] = 'INVENTORY_OK_NOT_RUN'
        if args.run:
            result['status'] = 'SUBMISSION_OUTCOME_UNKNOWN'
            args.output.write_text(json.dumps(result, indent=2) + '\n')
            result['observation'] = transfer(request_id)
            q = result['observation']
            passed = q['rmStatus'] == 0 and q['verified'] == 1 and q['stage'] == 8
            passed &= q['iv_reserved'] == 1 and q['gpu_submissions'] == 1
            passed &= all(b >= a > 0 for a, b in zip(q['observed_ns'], q['observed_ns'][1:]))
            result['status'] = 'RECORD_AUTHENTICATED_REQUIRES_EVIDENCE_REVIEW' if passed else 'FAILED'
    except (AssertionError, OSError, RuntimeError, AttributeError, subprocess.SubprocessError) as error:
        result['status'] = 'UNQUALIFIED_ERROR'
        result['error'] = str(error)
    args.output.write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps(result, indent=2))
    return 0 if result['status'] in ('INVENTORY_OK_NOT_RUN', 'RECORD_AUTHENTICATED_REQUIRES_EVIDENCE_REVIEW') else 1


if __name__ == '__main__':
    raise SystemExit(main())
