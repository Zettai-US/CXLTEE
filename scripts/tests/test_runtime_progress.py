"""Reject inconsistent diagnostics; no model result is physical qualification."""
import importlib.util
from pathlib import Path
import unittest

spec = importlib.util.spec_from_file_location("progress", Path(__file__).parents[1] / "decode_runtime_progress.py")
progress = importlib.util.module_from_spec(spec)
spec.loader.exec_module(progress)


def samples(fw=0xb0000005, flags=0x73, count=10):
    return "\n".join(f"SNAPSHOT {n*10} 3251f83f{n:08x}{fw:08x}5331{flags:04x}"
                     for n in range(count))


class Decode(unittest.TestCase):
    def test_wait_td_observation_does_not_claim_authentication(self):
        data = progress.decode(samples())
        self.assertTrue(data["waiting_for_td_observed"])
        self.assertFalse(data["provisioning_complete"])
        self.assertFalse(data["cryptographic_possession_verified"])

    def test_must_observe_stability(self):
        self.assertFalse(progress.decode(samples(count=1))["waiting_for_td_observed"])

    def test_wrong_boot_state_root_or_admission_rejected(self):
        for flags in (0x33, 0x53, 0x63, 0x72, 0xf3, 0x173, 0x7c):
            with self.subTest(flags=flags), self.assertRaises(ValueError):
                progress.decode(samples(flags=flags))

    def test_fail_marker_preserves_last_phase_and_blocks_success(self):
        data = progress.decode(samples()+"\n"+samples(fw=0xbf000003, flags=0x05))
        self.assertTrue(data["failure_observed"])
        self.assertEqual(data["last"]["phase"], "identity_open")
        self.assertFalse(data["waiting_for_td_observed"])

    def test_tag_and_phase_validation(self):
        for text in ("", samples().replace("3251", "3252"), samples(fw=0xb000000d)):
            with self.assertRaises(ValueError):
                progress.decode(text)

    def test_gpu_verification_phases_never_open_data_plane(self):
        for phase, name in progress.GPU_PHASES.items():
            with self.subTest(phase=phase):
                data = progress.decode(samples(fw=0xb0000000 | phase))
                self.assertEqual(data["last"]["phase"], name)
                self.assertFalse(data["provisioning_complete"])
                with self.assertRaises(ValueError):
                    progress.decode(samples(fw=0xb0000000 | phase, flags=0x7b))
                failed = progress.decode(samples(fw=0xbf000000 | phase, flags=0x03a5))
                self.assertTrue(failed["failure_observed"])

    def test_native_phase_is_diagnostic_not_delivery_proof(self):
        for phase, name in progress.NATIVE_PHASES.items():
            for flags in (0x73, 0x7c):
                data = progress.decode(samples(fw=0xb0000000 | phase, flags=flags))
                self.assertEqual(data["last"]["phase"], name)
                self.assertFalse(data["physical_e2e_passed"])
                self.assertFalse(data["provisioning_complete"])
            with self.assertRaises(ValueError):
                progress.decode(samples(fw=0xb0000000 | phase, flags=0x33))
            failed = progress.decode(samples(fw=0xbf000000 | phase, flags=0x05))
            self.assertTrue(failed["failure_observed"])


if __name__ == "__main__":
    unittest.main()
