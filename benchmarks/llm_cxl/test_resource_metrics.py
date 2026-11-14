import time
import unittest
from resource_metrics import MemoryObserver, parse_kib_fields


class ResourceMetricsTests(unittest.TestCase):
    def test_only_kib_fields_are_counted(self):
        self.assertEqual(parse_kib_fields('Rss: 1024 kB\nThreads: 8\nPss: 17 kB\nName: worker\n'),
                         {'Rss': 1048576, 'Pss': 17408})

    def test_observer_tracks_target_allocation_across_intervals(self):
        observer = MemoryObserver(interval=0.05)
        try:
            baseline = observer.start()['baseline']
            payload = bytearray(32 * 1024**2)
            payload[::4096] = b'\x01' * (len(payload) // 4096)
            time.sleep(0.12)
            measured = observer.stop()
            self.assertGreater(measured['sampled_peak']['rss_bytes'], baseline['rss_bytes'] + 16 * 1024**2)
            self.assertGreaterEqual(measured['samples'], 3)
            self.assertGreaterEqual(measured['observer_cpu_s'], 0)
            del payload
            observer.start()
            self.assertEqual(observer.stop()['status'], 'COMPLETE')
        finally:
            observer.close()
        self.assertEqual(observer.child.returncode, 0)


if __name__ == '__main__':
    unittest.main()
