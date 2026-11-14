"""Reject incorrect grouping or provenance before reporting benchmark results."""
import json
from pathlib import Path
import tempfile
import unittest

from summarize import summarize


class SummaryTests(unittest.TestCase):
    def make_pair(self, root, cases, budget, bounce_rate, direct_rate):
        for mode, rate in (("cxl_bounce", bounce_rate), ("cxl_direct", direct_rate)):
            name = f"{budget}-{mode}.json"
            sample = dict(warmup=False, token_sha256="test-fixture-output",
                          ttft_ms=1, tpot_median_ms=1000/rate, tpot_p95_ms=1000/rate,
                          output_tokens_per_s=rate, decode_tokens_per_s=rate,
                          peak_allocated_gpu_bytes=100, process_cpu_s=2,
                          transfers={"explicit_cpu_copy_bytes": 123})
            (root/name).write_text(json.dumps({"samples": [sample]}))
            cases.append(dict(prompt=512, generate=128, batch=1,
                              host_cpu_budget=budget, mode=mode, result=name,
                              status="PAIRED_OUTPUT_VERIFIED", token_sha256="test-fixture-output"))

    def test_cpu_budgets_are_separate_and_unpaired_cases_are_excluded(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory); cases = []
            self.make_pair(root, cases, 1, 10, 20)
            self.make_pair(root, cases, 4, 20, 30)
            cases.append(dict(status="RUNNING", result="not-written-yet.json"))
            (root/"state.json").write_text(json.dumps({"cases": cases}))
            _, rows = summarize(root)
            self.assertEqual([r["host_cpu_budget"] for r in rows], [1, 4])
            self.assertEqual([r["direct_throughput_gain_pct"] for r in rows], [100, 50])
            self.assertTrue(all(r["vm_vcpus"] is None for r in rows))

    def test_hash_mismatch_and_duplicate_configuration_rejected(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory); cases = []
            self.make_pair(root, cases, 1, 10, 20)
            cases[1]["token_sha256"] = "wrong"
            (root/"state.json").write_text(json.dumps({"cases": cases}))
            with self.assertRaisesRegex(ValueError, "raw token hashes"):
                summarize(root)
            cases[1]["token_sha256"] = "test-fixture-output"
            cases.append(cases[0])
            (root/"state.json").write_text(json.dumps({"cases": cases}))
            with self.assertRaisesRegex(ValueError, "Duplicate"):
                summarize(root)


if __name__ == "__main__":
    unittest.main()
