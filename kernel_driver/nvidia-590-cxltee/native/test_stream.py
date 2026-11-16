#!/usr/bin/env python3
"""Collector validation tests with modeled ioctls; never opens a device."""
import ctypes
import io
import json
import threading
import unittest
from concurrent.futures import ThreadPoolExecutor
from unittest.mock import patch

import stream


def fixture(count=2):
    samples = (stream.Params * count)()
    params = stream.StreamParams(records=count, observed_records=count,
                                 completed_records=count, batch_id=10)
    for i, row in enumerate(samples):
        row.request_id, row.stage, row.verified = 10 + i, 8, 1
        row.iv_reserved = row.gpu_submissions = 1
        row.observed_ns[:] = list(range(100 + i * 10, 107 + i * 10))
    return params, samples


class CollectorTests(unittest.TestCase):
    def test_abi_and_complete_observation(self):
        self.assertEqual(ctypes.sizeof(stream.StreamParams), 64)
        self.assertEqual(ctypes.sizeof(stream.Params), 104)
        stream.validate(*fixture())

    def test_rejects_incomplete_authentication_and_stale_records(self):
        for field, value in (('verified', 0), ('stage', 7), ('rmStatus', 1),
                             ('request_id', 10), ('iv_reserved', 0), ('gpu_submissions', 0)):
            with self.subTest(field=field):
                params, samples = fixture()
                setattr(samples[1], field, value)
                with self.assertRaises(ValueError):
                    stream.validate(params, samples)
        params, samples = fixture()
        samples[1].observed_ns[3] = 1
        with self.assertRaises(ValueError):
            stream.validate(params, samples)
        params, samples = fixture()
        params.observed_records = 1
        with self.assertRaises(ValueError):
            stream.validate(params, samples)

    def test_partial_failure_preserves_all_returned_observations(self):
        def modeled_ioctl(fd, number, params):
            self.assertEqual(number, 317)
            self.assertEqual(ctypes.string_at(params.input_page_ptr, 4096), bytes([0x63]) * 4096)
            params.batch_id, params.observed_records, params.completed_records = 10, 2, 1
            params.rmStatus = 64
            samples = (stream.Params * params.records).from_address(params.samples_ptr)
            samples[0].request_id = 10
            samples[1].request_id, samples[1].stage, samples[1].rmStatus = 11, 9, 64
        stop = threading.Event()
        with patch.object(stream, 'ioctl', modeled_ioctl):
            row = stream.run_one(123, bytes(16), 2, 0, 'test_fixture', stop)
        self.assertTrue(stop.is_set())
        self.assertEqual(row['status'], 'FAILED_STOP_NEW_SUBMISSIONS')
        self.assertEqual(len(row['records']), 2)
        self.assertEqual(row['records'][1]['stage'], 9)

    def test_schedule_records_every_operation_with_bounded_tasks(self):
        journal = io.StringIO()
        stop = threading.Event()
        def modeled_run(fd, uuid, records, index, phase, stopped):
            return dict(index=index, phase=phase, status='ALL_RECORDS_AUTHENTICATED_AND_ACKED')
        with patch.object(stream, 'run_one', modeled_run), ThreadPoolExecutor(max_workers=4) as pool:
            window = stream.schedule(pool, 0, bytes(16), 1, 17, 4, 'test_fixture', journal, stop)
        rows = [json.loads(line) for line in journal.getvalue().splitlines()]
        self.assertEqual(sorted(row['index'] for row in rows), list(range(17)))
        self.assertEqual(window['successful_operations'], 17)
        self.assertLessEqual(window['max_interface_tasks'], 4)

    def test_unknown_outcome_is_not_retried(self):
        journal = io.StringIO()
        stop = threading.Event()
        with patch.object(stream, 'ioctl', side_effect=OSError('modeled interruption')) as call:
            with ThreadPoolExecutor(max_workers=1) as pool:
                window = stream.schedule(pool, 0, bytes(16), 1, 10, 1, 'test_fixture', journal, stop)
        self.assertEqual(call.call_count, 1)
        self.assertTrue(window['failed'])
        self.assertEqual(window['successful_operations'], 0)
        self.assertEqual(json.loads(journal.getvalue())['status'], 'OUTCOME_UNKNOWN_STOP_NEW_SUBMISSIONS')


if __name__ == '__main__':
    unittest.main()
