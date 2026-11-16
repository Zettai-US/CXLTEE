#!/usr/bin/env python3
"""CPU-only collector tests; the modeled CUDA calls provide no GPU evidence."""
import ctypes as C
from concurrent.futures import ThreadPoolExecutor
import io
import json
from types import SimpleNamespace
import threading
import unittest

import vendor_transfer as vendor


class Model:
    def __init__(self, fail=None, corrupt=False):
        self.size, self.uuid = 4096, bytes(16)
        self.source = (C.c_ubyte * self.size)(*([0x63] * self.size))
        self.returned = (C.c_ubyte * self.size)()
        self.gpu = (C.c_ubyte * self.size)()
        self.fail, self.corrupt, self.calls = fail, corrupt, []
        libc = C.CDLL(None)
        libc.memcmp.argtypes, libc.memcmp.restype = [C.c_void_p, C.c_void_p, C.c_size_t], C.c_int
        self.cuda = SimpleNamespace(call=self.call, libc=libc)

    def bind_worker(self):
        return self.source, self.returned, self.gpu, None

    def call(self, name, *args):
        self.calls.append(name)
        if name == self.fail:
            raise RuntimeError('modeled CUDA failure')
        if name in ('cuMemcpyHtoDAsync_v2', 'cuMemcpyDtoHAsync_v2'):
            dst, src, length, _ = args
            C.memmove(dst, src, length)
            if name == 'cuMemcpyDtoHAsync_v2' and self.corrupt:
                self.returned[0] ^= 1
        else:
            assert name == 'cuStreamSynchronize'


class VendorTests(unittest.TestCase):
    def test_full_output_check_and_api_order(self):
        backend, stop = Model(), threading.Event()
        row = vendor.run_one(backend, backend.uuid, 1, 0, 'test_fixture', stop)
        self.assertEqual(row['status'], 'VENDOR_CC_COPY_AND_READBACK_VERIFIED')
        self.assertEqual(backend.calls, ['cuMemcpyHtoDAsync_v2', 'cuMemcpyDtoHAsync_v2', 'cuStreamSynchronize'])
        self.assertEqual(row['requested_useful_bytes'], 4096)
        self.assertEqual(row['requested_h2d_bytes'] + row['requested_d2h_bytes'], 8192)
        self.assertFalse(row['internal_crypto_timestamps'])
        self.assertFalse(row['physical_bus_bytes_measured'])
        self.assertEqual(row['td_api_observed_ns'], sorted(row['td_api_observed_ns']))
        self.assertFalse(stop.is_set())

    def test_failed_api_stops_without_retry_or_cleanup_calls(self):
        for name in ('cuMemcpyHtoDAsync_v2', 'cuMemcpyDtoHAsync_v2', 'cuStreamSynchronize'):
            with self.subTest(name=name):
                backend, stop = Model(fail=name), threading.Event()
                row = vendor.run_one(backend, backend.uuid, 1, 0, 'test_fixture', stop)
                self.assertEqual(row['status'], 'FAILED_STOP_NEW_SUBMISSIONS')
                self.assertTrue(stop.is_set())
                count = len(backend.calls)
                again = vendor.run_one(backend, backend.uuid, 1, 1, 'test_fixture', stop)
                self.assertEqual(again['status'], 'NOT_SUBMITTED_AFTER_PEER_FAILURE')
                self.assertEqual(len(backend.calls), count)

    def test_corruption_cannot_be_counted_successful(self):
        backend, stop = Model(corrupt=True), threading.Event()
        row = vendor.run_one(backend, backend.uuid, 1, 0, 'test_fixture', stop)
        self.assertTrue(stop.is_set())
        self.assertEqual(row['status'], 'FAILED_STOP_NEW_SUBMISSIONS')

    def test_common_scheduler_counts_vendor_status_without_fpga_ack_claim(self):
        backend, stop, log = Model(), threading.Event(), io.StringIO()
        with ThreadPoolExecutor(max_workers=1) as pool:
            window = vendor.schedule(pool, backend, backend.uuid, 1, 7, 1, 'test_fixture', log,
                                     stop, run=vendor.run_one,
                                     success_status='VENDOR_CC_COPY_AND_READBACK_VERIFIED')
        rows = [json.loads(line) for line in log.getvalue().splitlines()]
        self.assertEqual(window['successful_operations'], 7)
        self.assertEqual(len(rows), 7)
        self.assertTrue(all('records' not in row for row in rows))


if __name__ == '__main__':
    unittest.main()
