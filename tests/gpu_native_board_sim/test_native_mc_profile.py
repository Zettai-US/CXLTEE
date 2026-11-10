"""The native generated project must elaborate the real MC adapter hook."""
import importlib.util
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]
SPEC = importlib.util.spec_from_file_location('native_profile', ROOT / 'scripts/prepare_native_mmio_build.py')
PROFILE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(PROFILE)


class NativeMcProfile(unittest.TestCase):
    def test_generated_native_profile_contains_adapter_once(self):
        host = (ROOT / 'hardware_test_design/cxltyp2_ed_host_cxl.qsf').read_text()
        generated = PROFILE.native_qsf(host)
        assignment = 'set_global_assignment -name SYSTEMVERILOG_FILE ./common/rv64/cxltee_native_mc_write_adapter.sv'
        self.assertEqual(generated.count(assignment), 1)
        self.assertIn('cxltee_native_mc_write_adapter.sv', PROFILE.NATIVE_FILES)
        self.assertIn('set_global_assignment -name VERILOG_MACRO CXLTEE_NATIVE_BOARD_MMIO\n', generated)
        self.assertNotIn('set_global_assignment -name VERILOG_MACRO CXLTEE_NATIVE_BOARD_SIM\n', generated)


if __name__ == '__main__':
    unittest.main()
