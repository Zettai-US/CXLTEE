#!/usr/bin/env python3
"""Complete only the two unobserved pending-GPU software injections.

The earlier gate-only attempts remain in the artifact. This test does not
revoke the GPU's native K2 channel or inject faults into FPGA hardware.
"""
import argparse
import ctypes as C
import sys
import time
from pathlib import Path
from crypto import Store
from lease import Lease, Rejected
from gpu_delay import BoundedConsumer
from platform_check import inventory, save
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from vendor_transfer import VendorTransfer


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    assert not args.out.exists()
    result = dict(status='PREFLIGHT', scope='software lease with actual CC-on GPU compute pending; no FPGA/native channel revoke', cases=[])
    save(args.out, result)
    result['platform'] = inventory()
    backend = VendorTransfer(16 * 1024**2, 1)
    source, returned, gpu, stream = backend.bind_worker()
    consumer = BoundedConsumer(backend.cuda)
    for name in ('revoke_pending_gpu', 'early_slot_reuse'):
        store = Store()
        lease = Lease(store.session)
        sealed = store.seal(source, backend.size)
        token = lease.claim(store.session, lease.epoch, 1)
        store.open_into(sealed, source)
        lease.publish(token)
        lease.submit(token)
        row = dict(case_id=name, repetitions=1, scope='software surrogate',
                   injection='bounded GPU consumer after authenticated H2D, before readback/drain',
                   previous_attempt='GPU_PENDING_NOT_OBSERVED_SOFTWARE_GATE_ONLY')
        start = time.monotonic_ns()
        backend.cuda.call('cuMemcpyHtoDAsync_v2', gpu, source, backend.size, stream)
        consumer.launch(gpu, stream)
        before = backend.cuda.library.cuStreamQuery(stream)
        assert before in (0, 600), before
        row.update(gpu_pending_observed=before == 600, stream_query_before_injection=before)
        if name == 'revoke_pending_gpu':
            lease.revoke()
        try:
            lease.output(token)
        except Rejected as error:
            row.update(output_gate_checked=True, valid_output_exposed=False, output_gate_error=str(error))
        else:
            row.update(output_gate_checked=True, valid_output_exposed=True)
        try:
            lease.claim(store.session, lease.epoch, 2)
        except Rejected as error:
            row.update(expected_rejection=True, premature_slot_reuse=False, error_location=str(error))
        else:
            row.update(expected_rejection=False, premature_slot_reuse=True)
        after = backend.cuda.library.cuStreamQuery(stream)
        assert after in (0, 600), after
        row['stream_query_after_injection'] = after
        # Always drain issued GPU work before output retirement or cleanup.
        backend.cuda.call('cuMemcpyDtoHAsync_v2', returned, gpu, backend.size, stream)
        backend.cuda.call('cuStreamSynchronize', stream)
        assert not backend.cuda.libc.memcmp(source, returned, backend.size)
        row['gpu_consumer'] = consumer.marker(stream)
        lease.complete(token)
        row['post_drain_state'] = lease.state
        if name == 'revoke_pending_gpu':
            try:
                lease.output(token)
            except Rejected as error:
                row['revoked_output_after_drain_error'] = str(error)
            else:
                row['valid_output_exposed'] = True
        lease.retire(token)
        recovery = time.monotonic_ns()
        if name == 'revoke_pending_gpu':
            old_session = store.session
            store.close()
            store = Store()
            assert store.session != old_session
            sealed = store.seal(source, backend.size)
            lease = Lease(store.session)
            row['recovered_with_fresh_session_key'] = True
        fresh = lease.claim(store.session, lease.epoch, 3)
        store.open_into(sealed, source)
        lease.publish(fresh)
        lease.submit(fresh)
        backend.cuda.call('cuMemcpyHtoDAsync_v2', gpu, source, backend.size, stream)
        backend.cuda.call('cuMemcpyDtoHAsync_v2', returned, gpu, backend.size, stream)
        backend.cuda.call('cuStreamSynchronize', stream)
        assert not backend.cuda.libc.memcmp(source, returned, backend.size)
        lease.complete(fresh)
        lease.output(fresh)
        lease.retire(fresh)
        store.close()
        qualified = before == after == 600
        row.update(injection_observed=qualified, next_valid_request_completed=True,
                   recovery_ns=time.monotonic_ns() - recovery, total_ns=time.monotonic_ns() - start,
                   status='SOFTWARE_CASE_OBSERVED' if qualified else 'GPU_PENDING_NOT_OBSERVED_SOFTWARE_GATE_ONLY')
        result['cases'].append(row)
        save(args.out, result)
        assert row['expected_rejection'] and not row['valid_output_exposed'] and not row['premature_slot_reuse']
    consumer.close_drained()
    backend.close_drained()
    result['status'] = 'PENDING_GPU_SOFTWARE_INJECTIONS_OBSERVED' if all(c['injection_observed'] for c in result['cases']) else 'PENDING_GPU_INJECTION_UNQUALIFIED'
    save(args.out, result)


if __name__ == '__main__':
    main()
