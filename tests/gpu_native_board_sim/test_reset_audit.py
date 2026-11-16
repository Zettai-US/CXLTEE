"""The old reset audit must stay strict for each mutually exclusive profile."""
import importlib.util
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]
SPEC = importlib.util.spec_from_file_location('security_tests', ROOT / 'scripts/run_cxltee_security_rtl_tests.py')
SECURITY = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(SECURITY)
TOP = ROOT / 'hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv'


class ProfileResetAudit(unittest.TestCase):
    def test_all_security_source_audits(self):
        for name in [
                'audit_reset_structure', 'audit_aes_key_schedule_structure',
                'audit_zeroize_fanout_structure', 'audit_lifecycle_key_valid_structure',
                'audit_legacy_top_key_owners_removed', 'audit_teardown_bundle_sources',
                'audit_task7_source_clean_lifecycle', 'audit_task7_pf1_snapshot_validity',
                'audit_task7_runtime_relock_ordering', 'audit_task7_reusable_real_integration',
                'audit_task7_reject_dominance', 'audit_task7_authoritative_fault_and_bulk_gates']:
            getattr(SECURITY, name)()

    def test_each_real_profile_and_existing_mutations(self):
        source = TOP.read_text()
        SECURITY.audit_top_reset_structure(source)
        SECURITY.mutation_test_reset_audit(source)

    def test_each_bulk_gate_profile(self):
        SECURITY.audit_top_bulk_gate_fanout(TOP.read_text())

    def test_native_bulk_gate_removal_and_duplicate_rejected(self):
        source = TOP.read_text()
        token = 'pf0_bulk_open_cxl[0]'
        self.assertEqual(source.count(token), 1)
        with self.assertRaises(RuntimeError):
            SECURITY.audit_top_bulk_gate_fanout(source.replace(token, "1'b1", 1))
        with self.assertRaises(RuntimeError):
            SECURITY.audit_top_bulk_gate_fanout(source + '\nwire bad = pf0_bulk_open_cxl[0];\n')

    def test_native_endpoint_cannot_use_sys_reset(self):
        source = TOP.read_text()
        anchor = '.hdm_rst_n(secure_writer_rst_n_sync)'
        self.assertEqual(source.count(anchor), 1)
        with self.assertRaises(RuntimeError):
            SECURITY.audit_top_reset_structure(source.replace(anchor, '.hdm_rst_n(sys_rst_n_sync)'))

    def test_native_lifecycle_cannot_use_sys_reset(self):
        source = TOP.read_text()
        anchor = 'always_ff @(posedge ip2hdm_clk or negedge secure_writer_rst_n_sync)'
        self.assertEqual(source.count(anchor), 1)
        with self.assertRaises(RuntimeError):
            SECURITY.audit_top_reset_structure(source.replace(anchor, 'always_ff @(posedge ip2hdm_clk or negedge sys_rst_n_sync)'))

    def test_native_router_cannot_use_sys_reset(self):
        source = TOP.read_text()
        anchor = '.clk(ip2hdm_clk), .rst_n(secure_writer_rst_n_sync)'
        self.assertEqual(source.count(anchor), 1)
        with self.assertRaises(RuntimeError):
            SECURITY.audit_top_reset_structure(source.replace(anchor, '.clk(ip2hdm_clk), .rst_n(sys_rst_n_sync)'))

    def test_native_second_bulk_gate_removal_rejected(self):
        source = TOP.read_text()
        token = 'pf0_bulk_open_cxl[2]'
        self.assertEqual(source.count(token), 1)
        with self.assertRaises(RuntimeError):
            SECURITY.audit_top_bulk_gate_fanout(source.replace(token, "1'b1", 1))
        with self.assertRaises(RuntimeError):
            SECURITY.audit_top_bulk_gate_fanout(source + '\nwire bad = pf0_bulk_open_cxl[2];\n')

    def test_extra_native_reset_consumer_rejected(self):
        source = TOP.read_text()
        source += '\n`ifdef CXLTEE_NATIVE_BOARD_SIM\nwire bad = secure_writer_rst_n_sync;\n`endif\n'
        with self.assertRaises(RuntimeError):
            SECURITY.audit_top_reset_structure(source)

    def test_dedicated_native_lifecycle_gate_removal_rejected(self):
        source = TOP.read_text()
        token = 'native_admission_open_cxl && !iopmp_mirror_overflow_cxl'
        self.assertEqual(source.count(token), 1)
        with self.assertRaises(RuntimeError):
            SECURITY.audit_top_bulk_gate_fanout(source.replace(token, "1'b1"))


if __name__ == '__main__':
    unittest.main()
