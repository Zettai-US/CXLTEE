#!/usr/bin/env python3
"""Collect bounded native-record transfers after physical qualification.

This exercises synthetic TD-private pages, including GPU-authenticated
readback. It is not a Qwen KV backend, a matched baseline, or an application
speedup. Does not flash, load modules, set CC state or retry failed records.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor, wait, FIRST_COMPLETED
import ctypes
import hashlib
import json
import os
from pathlib import Path
import threading
import time

from probe import Init, Params, inventory, ioctl


class StreamParams(ctypes.Structure):
    _fields_ = [('gpu_uuid', ctypes.c_ubyte * 16), ('batch_id', ctypes.c_uint64),
                ('records', ctypes.c_uint32), ('observed_records', ctypes.c_uint32),
                ('completed_records', ctypes.c_uint32), ('rmStatus', ctypes.c_uint32),
                ('samples_ptr', ctypes.c_uint64), ('input_page_ptr', ctypes.c_uint64),
                ('reserved', ctypes.c_uint64)]


def validate(params, samples):
    """Check every returned record, rather than trusting only the batch flag."""
    if not params.batch_id or params.rmStatus or params.completed_records != params.records:
        raise ValueError('incomplete or failed batch')
    if params.observed_records != params.records or len(samples) != params.records:
        raise ValueError('missing operation observations')
    for i, sample in enumerate(samples):
        if sample.request_id != params.batch_id + i or bytes(sample.gpu_uuid) != bytes(params.gpu_uuid):
            raise ValueError('record identity mismatch')
        if (sample.stage, sample.verified, sample.iv_reserved,
                sample.gpu_submissions, sample.rmStatus, sample.reserved) != (8, 1, 1, 1, 0, 0):
            raise ValueError('record was not authenticated and acknowledged')
        ticks = list(sample.observed_ns)
        if not all(b >= a > 0 for a, b in zip(ticks, ticks[1:])):
            raise ValueError('invalid TD monotonic observations')


def record_dict(sample):
    return {name: list(sample.observed_ns) if name == 'observed_ns' else
            bytes(sample.gpu_uuid).hex() if name == 'gpu_uuid' else int(getattr(sample, name))
            for name, _ in Params._fields_}


def run_one(fd, uuid, records, index, phase, stop):
    if stop.is_set():
        return dict(index=index, phase=phase, status='NOT_SUBMITTED_AFTER_PEER_FAILURE')
    samples = (Params * records)()
    # Fixed common input, repeated to fill the requested transfer. Native IVs
    # are still allocated freshly by RM; this public test page is not a nonce.
    page = (ctypes.c_ubyte * 4096).from_buffer_copy(bytes([0x63]) * 4096)
    params = StreamParams(gpu_uuid=(ctypes.c_ubyte * 16).from_buffer_copy(uuid),
                          records=records, samples_ptr=ctypes.addressof(samples),
                          input_page_ptr=ctypes.addressof(page))
    started = time.monotonic_ns()
    cpu_started = time.thread_time_ns()
    try:
        ioctl(fd, 317, params)  # One call; never retry an unknown outcome.
        ended = time.monotonic_ns()
        cpu_ns = time.thread_time_ns() - cpu_started
        observed = min(params.observed_records, records)
        row = dict(index=index, phase=phase, status='OBSERVED_REQUIRES_VALIDATION',
                   start_ns=started, end_ns=ended, caller_thread_cpu_ns=cpu_ns,
                   requested_useful_bytes=records * 4096, batch_id=int(params.batch_id),
                   completed_records=int(params.completed_records),
                   observed_records=int(params.observed_records), rmStatus=int(params.rmStatus),
                   records=[record_dict(x) for x in samples[:observed]])
        try:
            validate(params, samples)
            row['status'] = 'ALL_RECORDS_AUTHENTICATED_AND_ACKED'
        except ValueError as error:
            stop.set()
            row.update(status='FAILED_STOP_NEW_SUBMISSIONS', error=str(error))
        return row
    except Exception as error:
        stop.set()
        return dict(index=index, phase=phase, status='OUTCOME_UNKNOWN_STOP_NEW_SUBMISSIONS',
                    start_ns=started, end_ns=time.monotonic_ns(), error=repr(error))


def schedule(executor, fd, uuid, records, count, depth, phase, journal, stop,
             run=None, success_status='ALL_RECORDS_AUTHENTICATED_AND_ACKED'):
    """Bound interface requests; queued calls still finish after a peer fails."""
    pending, next_index, completed = {}, 0, 0
    run = run or run_one
    start_ns, cpu_start_ns = time.monotonic_ns(), time.process_time_ns()
    max_pending = 0
    try:
        while pending or (next_index < count and not stop.is_set()):
            while len(pending) < depth and next_index < count and not stop.is_set():
                future = executor.submit(run, fd, uuid, records, next_index, phase, stop)
                pending[future] = next_index
                next_index += 1
                max_pending = max(max_pending, len(pending))
            if not pending:
                break
            done, _ = wait(pending, return_when=FIRST_COMPLETED)
            for future in done:
                pending.pop(future)
                row = future.result()
                row['interface_requests_remaining_when_collected'] = len(pending)
                journal.write(json.dumps(row, separators=(',', ':')) + '\n')
                journal.flush()
                completed += row['status'] == success_status
    except BaseException:
        stop.set()
        # Cancel only tasks not started. Already issued ioctls must finish;
        # preserve their observations without retry or speculative cleanup.
        for future in pending:
            future.cancel()
        for future, index in pending.items():
            if future.cancelled():
                row = dict(index=index, phase=phase, status='NOT_SUBMITTED_ON_INTERRUPT')
            else:
                row = future.result()
            journal.write(json.dumps(row, separators=(',', ':')) + '\n')
            journal.flush()
        raise
    return dict(start_ns=start_ns, end_ns=time.monotonic_ns(),
                process_cpu_ns=time.process_time_ns() - cpu_start_ns,
                requested_operations=count, submitted_tasks=next_index,
                successful_operations=completed, max_interface_tasks=max_pending,
                failed=stop.is_set())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--qualification', required=True, type=Path)
    parser.add_argument('--probe-observation', required=True, type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--transfer-bytes', type=int, choices=(4096, 65536, 1048576, 16777216), required=True)
    parser.add_argument('--depth', type=int, choices=(1, 2, 4, 8), default=1)
    parser.add_argument('--operations', type=int, required=True)
    parser.add_argument('--warmup-operations', type=int, default=8)
    args = parser.parse_args()
    if args.operations <= 0 or args.warmup_operations < args.depth:
        parser.error('positive operation count and at least depth warmup operations required')
    assert ctypes.sizeof(StreamParams) == 64 and ctypes.sizeof(Params) == 104
    args.output.mkdir()  # Never overwrite a previous measurement.
    state = dict(status='PREFLIGHT', application_benchmark=False, matched_rq_result=False,
                 parameters=vars(args) | {'qualification': str(args.qualification),
                   'probe_observation': str(args.probe_observation), 'output': str(args.output)},
                 script_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
                 internal_backend_slots=1, fpga_internal_stage_timestamps=False,
                 input_page_sha256=hashlib.sha256(bytes([0x63]) * 4096).hexdigest(),
                 input_pattern='4096 bytes of 0x63, repeated for each record',
                 cpu_scope='collector process user+system, including its threads and logging; host helpers excluded',
                 traffic_scope='requested payload and record sizes; physical bus traffic unmeasured')

    def save():
        temp = args.output / 'state.tmp'
        temp.write_text(json.dumps(state, indent=2) + '\n')
        temp.replace(args.output / 'state.json')

    save()
    fd = None
    try:
        platform = inventory()
        enabled = Path('/sys/module/nvidia_uvm/parameters/uvm_cxltee_native_stream').read_text().strip()
        assert enabled in ('Y', '1'), 'bounded stream disabled'
        qualified = json.loads(args.qualification.read_text())
        observed = json.loads(args.probe_observation.read_text())
        assert qualified['status'] == 'ONE_PHYSICAL_FPGA_RECORD_GPU_AUTHENTICATED'
        assert qualified['guest_boot_id'] == platform['guest_boot_id'] == observed['platform']['guest_boot_id']
        assert qualified['observation_sha256'] == hashlib.sha256(args.probe_observation.read_bytes()).hexdigest()
        observation = observed['observation']
        assert (observation['stage'], observation['verified'], observation['rmStatus']) == (8, 1, 0)
        uuid = bytes.fromhex(observation['gpu_uuid_hex'])
        assert len(uuid) == 16
        state.update(platform=platform, qualification_sha256=hashlib.sha256(args.qualification.read_bytes()).hexdigest())
        fd = os.open('/dev/nvidia-uvm', os.O_RDWR | os.O_CLOEXEC)
        init = Init()
        ioctl(fd, 0x30000001, init)
        assert not init.rmStatus, 'UVM initialization failed'
        stop = threading.Event()
        with (args.output / 'operations.jsonl').open('x') as journal, ThreadPoolExecutor(max_workers=args.depth) as pool:
            state.update(status='WARMUP_IN_PROGRESS'); save()
            state['warmup'] = schedule(pool, fd, uuid, args.transfer_bytes // 4096,
                                       args.warmup_operations, args.depth, 'warmup', journal, stop)
            assert not stop.is_set(), 'warmup failed; no measured submission'
            state.update(status='MEASUREMENT_IN_PROGRESS'); save()
            window = schedule(pool, fd, uuid, args.transfer_bytes // 4096,
                              args.operations, args.depth, 'measured', journal, stop)
            state['window'] = window
            if window['failed']:
                state['status'] = 'FAILED_INCOMPLETE_WINDOW'
            elif window['end_ns'] - window['start_ns'] < 30_000_000_000:
                state['status'] = 'WINDOW_TOO_SHORT_NOT_RQ_RESULT'
            else:
                state['status'] = 'SYNTHETIC_NATIVE_WINDOW_REQUIRES_MATCHED_BASELINE_REVIEW'
            save()
    except BaseException as error:
        state.update(status='STOPPED_REVIEW_REQUIRED', error=repr(error)); save()
        raise
    finally:
        if fd is not None:
            os.close(fd)  # Kernel lifetime pins remain; never unload on error.


if __name__ == '__main__':
    main()
