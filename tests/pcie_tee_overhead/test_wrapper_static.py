from pathlib import Path
import subprocess
import unittest


ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "benchmarks" / "pcie_tee_overhead" / "run_pcie_tee_overhead.sh"


class WrapperStaticTests(unittest.TestCase):
    def test_wrapper_has_expected_flags_and_artifacts(self):
        text = SCRIPT.read_text()
        for flag in ["--env", "--sizes", "--iters", "--warmup", "--out-root"]:
            self.assertIn(flag, text)
        for artifact in [
            "results.csv",
            "environment.txt",
            "nvidia-smi-query.txt",
            "nvidia-smi-conf-compute.txt",
            "build.log",
            "run.log",
        ]:
            self.assertIn(artifact, text)
        self.assertIn("nvidia-smi conf-compute -q", text)
        self.assertIn("CC State", text)

    def test_wrapper_shell_syntax(self):
        result = subprocess.run(
            ["bash", "-n", str(SCRIPT)],
            check=False,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        self.assertEqual(result.returncode, 0, result.stderr)


if __name__ == "__main__":
    unittest.main()
