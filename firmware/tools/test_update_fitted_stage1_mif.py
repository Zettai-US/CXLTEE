import tempfile
import unittest
from pathlib import Path

from update_fitted_stage1_mif import INSTANCE, WORDS, prepare, read_mif


class FittedStage1Update(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        self.mif = self.root / "qdb/mifs/stage1.hdl.mif"
        self.mif.parent.mkdir(parents=True)
        self.old = self.root / "old.hex"
        self.new = self.root / "new.hex"
        self.report = self.root / "syn.rpt"
        self.receipt = self.root / "update.json"
        self.old.write_text("@00000000\n" + "0123456789abcdef\n" * WORDS)
        self.new.write_text("@00000000\n8000000000000001\n" +
                            "0123456789abcdef\n" * (WORDS - 2) +
                            "fedcba9876543210\n")
        self.mif.write_text(
            "-- begin_signature\n-- rv64_m20k_ram\n-- end_signature\n"
            "WIDTH=64;\nDEPTH=16384;\nADDRESS_RADIX=UNS;\nDATA_RADIX=BIN;\n"
            "CONTENT BEGIN\n" + "".join(
                f"{i} : {0x0123456789abcdef:064b};\n" for i in reversed(range(WORDS)))
            + "END;\n")
        self.report.write_text(
            f"; Parameter Settings for Inferred Entity Instance: {INSTANCE} ;\n"
            "; INIT_FILE ; qdb/mifs/stage1.hdl.mif ; Untyped ;\n"
            "; INIT_FILE_LAYOUT ; PORT_A ; Untyped ;\n"
            "; NUMWORDS_A ; 16384 ; Untyped ;\n; WIDTH_A ; 64 ; Untyped ;\n\n")

    def run_update(self, apply=False):
        return prepare(self.root, self.report, self.old, self.new, self.receipt, apply)

    def test_dry_run_and_update_preserve_word_order_and_backup(self):
        original = self.mif.read_bytes()
        self.assertEqual(self.run_update()["changed_words"], 2)
        self.assertEqual(self.mif.read_bytes(), original)
        self.run_update(apply=True)
        words = read_mif(self.mif.read_text())
        self.assertEqual(words[0], 0x8000000000000001)
        self.assertEqual(words[-1], 0xfedcba9876543210)
        self.assertEqual(words[1:-1], [0x0123456789abcdef] * (WORDS - 2))
        self.assertEqual(self.receipt.with_suffix(".original.mif").read_bytes(), original)
        with self.assertRaises(ValueError):
            self.run_update(apply=True)

    def test_wrong_old_firmware_is_rejected_without_writes(self):
        original = self.mif.read_bytes()
        self.old.write_text(self.new.read_text())
        with self.assertRaisesRegex(ValueError, "baseline"):
            self.run_update(apply=True)
        self.assertEqual(self.mif.read_bytes(), original)
        self.assertFalse(self.receipt.exists())

    def test_wrong_memory_instance_is_rejected(self):
        self.report.write_text(self.report.read_text().replace("u_stage1_tcm", "u_boot_media"))
        with self.assertRaisesRegex(ValueError, "parameter table"):
            self.run_update()

    def test_duplicate_or_missing_address_is_rejected(self):
        self.new.write_text(self.new.read_text() + "@0\n1\n")
        with self.assertRaisesRegex(ValueError, "Duplicate"):
            self.run_update()
        self.new.write_text("@0\n1\n")
        with self.assertRaisesRegex(ValueError, "128 KiB"):
            self.run_update()

    def test_unknown_bits_are_rejected(self):
        self.mif.write_text(self.mif.read_text().replace("00000001", "0000000x", 1))
        with self.assertRaisesRegex(ValueError, "Unknown"):
            self.run_update()


if __name__ == "__main__":
    unittest.main()
