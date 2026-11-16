#!/usr/bin/env python3
"""Supported vendor CC-on H2D and authenticated readback, with raw samples.

This is a synthetic TD-private input control for native/stream.py, not an
application benchmark. The driver owns encryption and native GPU nonces.
No FPGA-output, key, raw DMA, module-loading or CC-mode-changing interface.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import ctypes as C
import hashlib
import json
import os
from pathlib import Path
import queue
import sys
import threading
import time

NATIVE = Path(__file__).resolve().parents[2] / 'kernel_driver/nvidia-590-cxltee/native'
sys.path.insert(0, str(NATIVE))
from probe import inventory
from stream import schedule

P = C.c_void_p
U = C.c_uint
D = C.c_uint64
Z = C.c_size_t


class Cuda:
    def __init__(self):
        self.library = C.CDLL('libcuda.so.1')
        self.libc = C.CDLL(None)
        self.libc.memcmp.argtypes, self.libc.memcmp.restype = [P, P, Z], C.c_int
        definitions = {
            'cuInit': [U], 'cuDeviceGetCount': [C.POINTER(C.c_int)],
            'cuDeviceGet': [C.POINTER(C.c_int), C.c_int],
            'cuDevicePrimaryCtxGetState': [C.c_int, C.POINTER(U), C.POINTER(C.c_int)],
            'cuDevicePrimaryCtxSetFlags_v2': [C.c_int, U],
            'cuDevicePrimaryCtxRetain': [C.POINTER(P), C.c_int],
            'cuDevicePrimaryCtxRelease_v2': [C.c_int],
            'cuCtxSetCurrent': [P], 'cuCtxGetFlags': [C.POINTER(U)],
            'cuDeviceGetUuid_v2': [C.POINTER(C.c_ubyte * 16), C.c_int],
            'cuMemHostAlloc': [C.POINTER(P), Z, U], 'cuMemFreeHost': [P],
            'cuMemAlloc_v2': [C.POINTER(D), Z], 'cuMemFree_v2': [D],
            'cuStreamCreate': [C.POINTER(P), U], 'cuStreamDestroy_v2': [P],
            'cuMemcpyHtoDAsync_v2': [D, P, Z, P],
            'cuMemcpyDtoHAsync_v2': [P, D, Z, P], 'cuStreamSynchronize': [P],
        }
        for name, types in definitions.items():
            function = getattr(self.library, name)
            function.argtypes, function.restype = types, C.c_int

    def call(self, name, *args):
        status = getattr(self.library, name)(*args)
        if status:
            raise RuntimeError(f'{name}: CUDA status {status}')


class VendorTransfer:
    def __init__(self, size, depth):
        self.cuda = c = Cuda()
        self.size, self.depth = size, depth
        self.context, self.device = P(), C.c_int()
        count, active, flags = C.c_int(), C.c_int(), U()
        c.call('cuInit', 0)
        c.call('cuDeviceGetCount', C.byref(count))
        if count.value != 1:
            raise RuntimeError('exactly one admitted GPU required')
        c.call('cuDeviceGet', C.byref(self.device), 0)
        c.call('cuDevicePrimaryCtxGetState', self.device, C.byref(flags), C.byref(active))
        if active.value:
            raise RuntimeError('pre-existing primary context; do not alter its policy')
        c.call('cuDevicePrimaryCtxSetFlags_v2', self.device, 4)  # blocking sync
        c.call('cuDevicePrimaryCtxRetain', C.byref(self.context), self.device)
        c.call('cuCtxSetCurrent', self.context)
        c.call('cuCtxGetFlags', C.byref(flags))
        if flags.value & 7 != 4:
            raise RuntimeError('blocking synchronization policy not established')
        uuid = (C.c_ubyte * 16)()
        c.call('cuDeviceGetUuid_v2', C.byref(uuid), self.device)
        self.uuid = bytes(uuid)
        self.slots = []
        self.available = queue.SimpleQueue()
        self.local = threading.local()
        for _ in range(depth):
            source, returned, gpu, stream = P(), P(), D(), P()
            c.call('cuMemHostAlloc', C.byref(source), size, 0)
            c.call('cuMemHostAlloc', C.byref(returned), size, 0)
            c.call('cuMemAlloc_v2', C.byref(gpu), size)
            c.call('cuStreamCreate', C.byref(stream), 1)  # nonblocking stream
            C.memset(source, 0x63, size)
            C.memset(returned, 0xa7, size)
            slot = (source, returned, gpu, stream)
            self.slots.append(slot)
            self.available.put(slot)

    def bind_worker(self):
        if not hasattr(self.local, 'slot'):
            self.cuda.call('cuCtxSetCurrent', self.context)
            self.local.slot = self.available.get_nowait()
        return self.local.slot

    def close_drained(self):
        # Only the successful all-operations-drained path calls this.
        self.cuda.call('cuCtxSetCurrent', self.context)
        for source, returned, gpu, stream in self.slots:
            self.cuda.call('cuStreamDestroy_v2', stream)
            self.cuda.call('cuMemFree_v2', gpu)
            self.cuda.call('cuMemFreeHost', source)
            self.cuda.call('cuMemFreeHost', returned)
        self.cuda.call('cuDevicePrimaryCtxRelease_v2', self.device)


def run_one(backend, uuid, records, index, phase, stop):
    if stop.is_set():
        return dict(index=index, phase=phase, status='NOT_SUBMITTED_AFTER_PEER_FAILURE')
    start, cpu_start = time.monotonic_ns(), time.thread_time_ns()
    try:
        if backend.uuid != uuid or backend.size != records * 4096:
            raise ValueError('input or GPU identity changed')
        source, returned, gpu, stream = backend.bind_worker()
        ticks = [time.monotonic_ns()]
        backend.cuda.call('cuMemcpyHtoDAsync_v2', gpu, source, backend.size, stream)
        ticks.append(time.monotonic_ns())
        backend.cuda.call('cuMemcpyDtoHAsync_v2', returned, gpu, backend.size, stream)
        ticks.append(time.monotonic_ns())
        backend.cuda.call('cuStreamSynchronize', stream)
        ticks.append(time.monotonic_ns())
        if backend.cuda.libc.memcmp(source, returned, backend.size):
            raise ValueError('confidential roundtrip output mismatch')
        ended = time.monotonic_ns()
        return dict(index=index, phase=phase, status='VENDOR_CC_COPY_AND_READBACK_VERIFIED',
                    start_ns=start, end_ns=ended, caller_thread_cpu_ns=time.thread_time_ns() - cpu_start,
                    requested_useful_bytes=backend.size, logical_record_bytes=4096,
                    requested_h2d_bytes=backend.size, requested_d2h_bytes=backend.size,
                    input_page_sha256=hashlib.sha256(bytes([0x63]) * 4096).hexdigest(),
                    td_api_observed_ns=ticks + [ended],
                    td_api_observations=['before_h2d', 'h2d_api_return', 'd2h_api_return',
                                         'stream_drained', 'output_compared'],
                    internal_crypto_timestamps=False, physical_bus_bytes_measured=False)
    except Exception as error:
        stop.set()
        return dict(index=index, phase=phase, status='FAILED_STOP_NEW_SUBMISSIONS',
                    start_ns=start, end_ns=time.monotonic_ns(), error=repr(error),
                    drain_established=False)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--gpu-ready-receipt', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--transfer-bytes', type=int, choices=(4096, 65536, 1048576, 16777216), required=True)
    parser.add_argument('--depth', type=int, choices=(1, 2, 4, 8), default=1)
    parser.add_argument('--operations', type=int, required=True)
    parser.add_argument('--warmup-operations', type=int, default=8)
    args = parser.parse_args()
    if args.operations <= 0 or args.warmup_operations < args.depth:
        parser.error('positive count and at least depth warmup operations required')
    args.output.mkdir()
    state = dict(status='PREFLIGHT', path='vendor_cc_synthetic_transfer',
                 application_benchmark=False, matched_rq_result=False,
                 parameters={k: str(v) if isinstance(v, Path) else v for k, v in vars(args).items()},
                 script_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
                 scheduler_sha256=hashlib.sha256((NATIVE/'stream.py').read_bytes()).hexdigest(),
                 cpu_scope='collector process user+system, including threads and logging; host helpers excluded',
                 input_pattern='4096 bytes of 0x63, repeated for each logical record',
                 input_page_sha256=hashlib.sha256(bytes([0x63]) * 4096).hexdigest(),
                 traffic_scope='requested CUDA bytes; driver staging and physical bus bytes unmeasured',
                 native_iv_source='supported vendor CUDA CC driver, not supplied by this collector')
    def save():
        temp = args.output/'state.tmp'
        temp.write_text(json.dumps(state, indent=2) + '\n'); temp.replace(args.output/'state.json')
    save()
    backend = None
    try:
        platform = inventory()
        receipt = json.loads(args.gpu_ready_receipt.read_text())
        assert receipt['status'] == 'GPU_READY_AFTER_REVIEWED_PHYSICAL_BOOTSTRAP'
        assert receipt['guest_boot_id'] == platform['guest_boot_id']
        assert receipt['after']['CC State'] == 'ON' and receipt['after']['CC GPUs Ready State'] == 'Ready'
        # This is a gate on an existing reviewed bootstrap, not an attestation
        # performed by a ReadyState query or by this benchmark process.
        state.update(platform=platform, gpu_ready_receipt_sha256=hashlib.sha256(args.gpu_ready_receipt.read_bytes()).hexdigest())
        backend = VendorTransfer(args.transfer_bytes, args.depth)
        state.update(gpu_uuid_hex=backend.uuid.hex(),
                     requested_gpu_buffer_bytes=args.transfer_bytes * args.depth,
                     requested_private_pinned_buffer_bytes=2 * args.transfer_bytes * args.depth,
                     actual_driver_staging_bytes=None, peak_whole_gpu_memory_bytes=None,
                     cuda_context_wait_policy='blocking', status='WARMUP_IN_PROGRESS'); save()
        stop = threading.Event()
        with (args.output/'operations.jsonl').open('x') as journal, ThreadPoolExecutor(max_workers=args.depth) as pool:
            def measure(count, phase):
                return schedule(pool, backend, backend.uuid, args.transfer_bytes // 4096,
                                count, args.depth, phase, journal, stop, run=run_one,
                                success_status='VENDOR_CC_COPY_AND_READBACK_VERIFIED')
            state['warmup'] = measure(args.warmup_operations, 'warmup')
            assert not stop.is_set(), 'warmup failed'
            state['status'] = 'MEASUREMENT_IN_PROGRESS'; save()
            window = state['window'] = measure(args.operations, 'measured')
        if window['failed']:
            state['status'] = 'FAILED_INCOMPLETE_WINDOW'
        else:
            backend.close_drained()
            state['status'] = ('WINDOW_TOO_SHORT_NOT_RQ_RESULT' if
                window['end_ns'] - window['start_ns'] < 30_000_000_000 else
                'VENDOR_CC_WINDOW_REQUIRES_MATCHED_NATIVE_REVIEW')
        save()
    except BaseException as error:
        state.update(status='STOPPED_REVIEW_REQUIRED', error=repr(error)); save()
        # No CUDA free/unload/reset after ambiguous execution.
        raise


if __name__ == '__main__':
    main()
