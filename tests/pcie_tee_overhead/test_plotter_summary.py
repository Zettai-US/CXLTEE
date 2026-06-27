import csv
import importlib.util
from pathlib import Path
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[2]
PLOTTER = ROOT / "benchmarks" / "pcie_tee_overhead" / "plot_pcie_tee_overhead.py"


def load_plotter():
    spec = importlib.util.spec_from_file_location("plot_pcie_tee_overhead", PLOTTER)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def write_csv(path, env, rows):
    fieldnames = [
        "env",
        "gpu_name",
        "gpu_bus_id",
        "driver_version",
        "cuda_runtime_version",
        "cc_state",
        "tdx_detected",
        "pcie_link_gen",
        "pcie_link_width",
        "size_bytes",
        "encrypt_ms",
        "decrypt_ms",
        "host_stage_copy_ms",
        "raw_h2d_ms",
        "raw_d2h_ms",
        "secure_h2d_ms",
        "secure_d2h_ms",
        "total_secure_pipeline_ms",
        "raw_h2d_gbps",
        "raw_d2h_gbps",
        "secure_pipeline_gbps",
        "mismatch",
    ]
    with path.open("w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=fieldnames)
        writer.writeheader()
        for row in rows:
            full = {
                "env": env,
                "gpu_name": "NVIDIA RTX PRO 6000 Blackwell Server Edition",
                "gpu_bus_id": "00000000:8A:00.0",
                "driver_version": "590.48.01",
                "cuda_runtime_version": "13010",
                "cc_state": "OFF" if env == "baremetal" else "ON",
                "tdx_detected": "0" if env == "baremetal" else "1",
                "pcie_link_gen": "5",
                "pcie_link_width": "16",
                "size_bytes": row["size_bytes"],
                "encrypt_ms": row.get("encrypt_ms", "1.0"),
                "decrypt_ms": row.get("decrypt_ms", "0.5"),
                "host_stage_copy_ms": row.get("host_stage_copy_ms", "0.25"),
                "raw_h2d_ms": row["raw_h2d_ms"],
                "raw_d2h_ms": row["raw_d2h_ms"],
                "secure_h2d_ms": row.get("secure_h2d_ms", "2.0"),
                "secure_d2h_ms": row.get("secure_d2h_ms", "1.5"),
                "total_secure_pipeline_ms": row.get("total_secure_pipeline_ms", "5.25"),
                "raw_h2d_gbps": row.get("raw_h2d_gbps", "10.0"),
                "raw_d2h_gbps": row.get("raw_d2h_gbps", "11.0"),
                "secure_pipeline_gbps": row.get("secure_pipeline_gbps", "3.0"),
                "mismatch": "0",
            }
            writer.writerow(full)


class PlotterSummaryTests(unittest.TestCase):
    def test_single_csv_has_no_inferred_bounce(self):
        plotter = load_plotter()
        with tempfile.TemporaryDirectory() as tmp:
            bare = Path(tmp) / "bare.csv"
            write_csv(
                bare,
                "baremetal",
                [{"size_bytes": "1048576", "raw_h2d_ms": "0.10", "raw_d2h_ms": "0.20"}],
            )
            summary, warnings = plotter.build_summary(str(bare), None)

        self.assertEqual(warnings, [])
        self.assertEqual(len(summary), 1)
        row = summary[0]
        self.assertEqual(row["size_bytes"], 1048576)
        self.assertEqual(row["baremetal_raw_h2d_ms"], 0.10)
        self.assertEqual(row["baremetal_raw_d2h_ms"], 0.20)
        self.assertEqual(row["inferred_h2d_bounce_ms"], 0.0)
        self.assertEqual(row["inferred_d2h_bounce_ms"], 0.0)
        self.assertFalse(row["has_inferred_bounce"])

    def test_paired_csv_computes_positive_bounce_delta(self):
        plotter = load_plotter()
        with tempfile.TemporaryDirectory() as tmp:
            bare = Path(tmp) / "bare.csv"
            tdx = Path(tmp) / "tdx.csv"
            write_csv(
                bare,
                "baremetal",
                [{"size_bytes": "16777216", "raw_h2d_ms": "1.00", "raw_d2h_ms": "1.50"}],
            )
            write_csv(
                tdx,
                "tdx_cc",
                [{"size_bytes": "16777216", "raw_h2d_ms": "3.25", "raw_d2h_ms": "2.25"}],
            )
            summary, warnings = plotter.build_summary(str(bare), str(tdx))

        self.assertEqual(warnings, [])
        row = summary[0]
        self.assertTrue(row["has_inferred_bounce"])
        self.assertEqual(row["inferred_h2d_bounce_ms"], 2.25)
        self.assertEqual(row["inferred_d2h_bounce_ms"], 0.75)
        self.assertFalse(row["inference_clamped"])

    def test_negative_bounce_delta_is_clamped_and_reported(self):
        plotter = load_plotter()
        with tempfile.TemporaryDirectory() as tmp:
            bare = Path(tmp) / "bare.csv"
            tdx = Path(tmp) / "tdx.csv"
            write_csv(
                bare,
                "baremetal",
                [{"size_bytes": "1048576", "raw_h2d_ms": "0.50", "raw_d2h_ms": "0.40"}],
            )
            write_csv(
                tdx,
                "tdx_cc",
                [{"size_bytes": "1048576", "raw_h2d_ms": "0.30", "raw_d2h_ms": "0.60"}],
            )
            summary, warnings = plotter.build_summary(str(bare), str(tdx))

        self.assertTrue(any("negative inferred H2D" in warning for warning in warnings))
        row = summary[0]
        self.assertTrue(row["has_inferred_bounce"])
        self.assertEqual(row["inferred_h2d_bounce_ms"], 0.0)
        self.assertEqual(row["inferred_d2h_bounce_ms"], 0.20)
        self.assertTrue(row["inference_clamped"])

    def test_missing_required_timing_raises_value_error(self):
        plotter = load_plotter()
        with tempfile.TemporaryDirectory() as tmp:
            bare = Path(tmp) / "bare.csv"
            write_csv(
                bare,
                "baremetal",
                [
                    {
                        "size_bytes": "4096",
                        "encrypt_ms": "",
                        "raw_h2d_ms": "0.10",
                        "raw_d2h_ms": "0.20",
                    }
                ],
            )
            with self.assertRaisesRegex(
                ValueError,
                r"missing required field encrypt_ms.*size_bytes=4096.*env=baremetal",
            ):
                plotter.build_summary(str(bare), None)

    def test_duplicate_size_raises_value_error(self):
        plotter = load_plotter()
        with tempfile.TemporaryDirectory() as tmp:
            bare = Path(tmp) / "bare.csv"
            write_csv(
                bare,
                "baremetal",
                [
                    {"size_bytes": "4096", "raw_h2d_ms": "0.10", "raw_d2h_ms": "0.20"},
                    {"size_bytes": "4096", "raw_h2d_ms": "0.30", "raw_d2h_ms": "0.40"},
                ],
            )
            with self.assertRaisesRegex(ValueError, r"duplicate size_bytes=4096"):
                plotter.build_summary(str(bare), None)

    def test_tdx_only_size_is_reported_as_warning(self):
        plotter = load_plotter()
        with tempfile.TemporaryDirectory() as tmp:
            bare = Path(tmp) / "bare.csv"
            tdx = Path(tmp) / "tdx.csv"
            write_csv(
                bare,
                "baremetal",
                [{"size_bytes": "4096", "raw_h2d_ms": "0.10", "raw_d2h_ms": "0.20"}],
            )
            write_csv(
                tdx,
                "tdx_cc",
                [
                    {"size_bytes": "4096", "raw_h2d_ms": "0.30", "raw_d2h_ms": "0.40"},
                    {"size_bytes": "8192", "raw_h2d_ms": "0.50", "raw_d2h_ms": "0.60"},
                ],
            )
            summary, warnings = plotter.build_summary(str(bare), str(tdx))

        self.assertEqual([row["size_bytes"] for row in summary], [4096])
        self.assertTrue(any("TDX-only sizes" in warning and "8192" in warning for warning in warnings))


if __name__ == "__main__":
    unittest.main()
