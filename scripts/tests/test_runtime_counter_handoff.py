"""Use real RISC-V instruction bytes; no FPGA access."""
import importlib.util
from pathlib import Path
import subprocess
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location(
    "counter_check", Path(__file__).resolve().parents[1] / "check_runtime_counter_handoff.py")
CHECK = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CHECK)
ENABLE = "li t0,1\ncsrc mcountinhibit,t0\ncsrw mcounteren,t0\ncsrw scounteren,zero\n"


class Handoff(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.runtime = self.assemble("runtime", "rdcycle a0\nret")

    def assemble(self, name, code):
        source = self.root / (name + ".S")
        source.write_text(".text\n.globl _start\n_start:\n" + code + "\n")
        output = source.with_suffix(".elf")
        subprocess.run(["riscv64-linux-gnu-gcc", "-nostdlib", "-static", "-Wl,--build-id=none",
                        "-march=rv64imac_zicsr", "-mabi=lp64", str(source), "-o", str(output)],
                       check=True, capture_output=True)
        return output

    def test_actual_handoff_enables_only_s_cycle(self):
        result = CHECK.check(self.assemble("stage1", ENABLE + "mret"), self.runtime)
        self.assertTrue(result["s_mode_cycle_enabled"])
        self.assertTrue(result["u_mode_cycle_disabled"])

    def test_old_stage1_missing_enable_is_rejected(self):
        with self.assertRaises(ValueError):
            CHECK.check(self.assemble("old", "csrw mie,zero\nmret"), self.runtime)

    def test_wrong_mask_u_permission_or_late_disable_rejected(self):
        for i, code in enumerate((ENABLE.replace("li t0,1", "li t0,0"),
                                 ENABLE.replace("scounteren,zero", "scounteren,t0"),
                                 ENABLE + "csrw mcounteren,zero\n",
                                 ENABLE + "j bypass\nbypass:\n")):
            with self.subTest(case=i), self.assertRaises(ValueError):
                CHECK.check(self.assemble(f"bad{i}", code + "mret"), self.runtime)

    def test_instructions_after_handoff_cannot_satisfy_it(self):
        with self.assertRaises(ValueError):
            CHECK.check(self.assemble("late", "mret\n" + ENABLE), self.runtime)

    def test_symbol_named_cycle_is_not_a_counter_read(self):
        ordinary = self.assemble("ordinary", "j cycle\ncycle:\nret")
        result = CHECK.check(self.assemble("no_counter", "mret"), ordinary)
        self.assertFalse(result["required"])


if __name__ == "__main__":
    unittest.main()
