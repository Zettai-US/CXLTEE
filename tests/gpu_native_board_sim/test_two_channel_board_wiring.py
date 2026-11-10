"""Native profiles must own and arbitrate both physical memory channels."""
import importlib.util
from pathlib import Path
import unittest
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('wiring',ROOT/'scripts/check_native_board_wiring.py')
wiring=importlib.util.module_from_spec(spec);spec.loader.exec_module(wiring)
class TwoChannelProfile(unittest.TestCase):
    def test_native_owns_two_channels(self):
        source=(ROOT/'hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv').read_text()
        for profile in (True,'mmio'):
            selected=wiring.select(source,profile)
            self.assertNotIn('u_hdm1_secure_writer',selected,'native channel1 still owned by legacy writer')
            self.assertIn('cxltee_native_striped_hdm_endpoint',selected)
            self.assertIn('cxltee_native_two_channel_mc',selected)
        self.assertIn('u_hdm1_secure_writer',wiring.select(source,False))
    def test_both_native_sources_in_generated_project(self):
        spec=importlib.util.spec_from_file_location('profile',ROOT/'scripts/prepare_native_mmio_build.py')
        profile=importlib.util.module_from_spec(spec);spec.loader.exec_module(profile)
        qsf=profile.native_qsf((ROOT/'hardware_test_design/cxltyp2_ed_host_cxl.qsf').read_text())
        for name in ['cxltee_native_striped_hdm_endpoint.sv','cxltee_native_two_channel_mc.sv']:
            self.assertEqual(qsf.count('./common/rv64/'+name),1)
if __name__=='__main__':unittest.main()
