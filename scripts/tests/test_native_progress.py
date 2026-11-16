import importlib.util
from pathlib import Path
import unittest

spec = importlib.util.spec_from_file_location("native_progress", Path(__file__).parents[1] / "decode_native_progress.py")
decoder = importlib.util.module_from_spec(spec)
spec.loader.exec_module(decoder)


class NativeProgressTests(unittest.TestCase):
    def test_collected_record_waiting_for_replay_response_is_not_authentication_proof(self):
        result = decoder.decode("NDATA 20 23 4e44017a00c88f400102444422222222\n")
        last = result["last"]
        self.assertEqual(last["unique_lines"], 68)
        self.assertEqual(last["replay_state"], "response")
        self.assertEqual(last["port_states"], ["final", "data"])
        self.assertTrue(last["scalar_authenticated"])
        self.assertEqual(last["handshake_cycles"]["native_mc_aw"], 2)
        self.assertEqual(last["handshake_cycles"]["native_mc_b"], 1)
        self.assertEqual(last["handshake_cycles"]["admitted_w_any"], 68)
        self.assertFalse(result["authentication_proven"])

    def test_saturated_counts_are_lower_bounds_and_decreases_are_preserved(self):
        result = decoder.decode("NDATA 0 1 4e44010000000000ffffffffffffffff\n"
                                "NDATA 3 4 4e440100000000000000000000000000\n")
        self.assertEqual(len(result["saturated_counters"]), 8)
        self.assertEqual(len(result["counter_discontinuities"]), 1)
        self.assertEqual(result["maximum_observed_handshake_cycles"]["hip_aw0"], 255)

    def test_final_read_time_retained_even_when_state_stays_unchanged(self):
        result = decoder.decode("NDATA 0 1 4e440100000000000000000000000000\n"
                                "SNAPSHOT 2 3251000000000000b000003553310073\n"
                                "NDATA 2 3 4e440100000000000000000000000000\n")
        self.assertEqual(result["samples"], 2)
        self.assertEqual(len(result["transitions"]), 1)
        self.assertEqual(result["last"]["read_end_ms"], 3)

    def test_malformed_or_impossible_snapshots_are_rejected(self):
        for sample in ("", "NDATA 1 2 garbage", "NDATA 3 2 4e440100000000000000000000000000",
                       "NDATA 1 2 4e440200000000000000000000000000",
                       "NDATA 1 2 4e440100000000010000000000000000",
                       "NDATA 1 2 4e4401000008a0000000000000000000",
                       "NDATA 1 2 4e440100000014000000000000000000"):
            with self.subTest(sample=sample), self.assertRaises(ValueError):
                decoder.decode(sample)

    def test_overlapping_read_intervals_are_rejected(self):
        with self.assertRaises(ValueError):
            decoder.decode("NDATA 0 3 4e440100000000000000000000000000\n"
                           "NDATA 2 4 4e440100000000000000000000000000\n")


if __name__ == "__main__":
    unittest.main()
