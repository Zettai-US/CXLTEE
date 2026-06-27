# PCIe TEE Overhead Measurement Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a reproducible PCIe TEE/GPU-CC overhead benchmark package that measures software crypto, host staging, raw PCIe transfers, secure pipeline cost, and inferred bounce-buffer overhead.

**Architecture:** The package has one CUDA/OpenSSL measurement binary, one Bash run wrapper that captures environment metadata, one Python plotter that merges bare-metal and TDX/GPU-CC CSVs, and focused unit tests for the inference math. Bounce-buffer timing is never reported as directly observed; it is inferred by subtracting paired raw PCIe transfer timings.

**Tech Stack:** CUDA runtime, OpenSSL EVP AES-256-GCM, Bash, Python 3 standard library, optional matplotlib for PNG/PDF chart output, `python3 -m unittest` for tests.

---

## File Structure

- Create: `benchmarks/pcie_tee_overhead/measure_pcie_tee_overhead.cu`
  - Owns CUDA allocation, OpenSSL crypto timing, raw transfer timing, secure pipeline timing, CSV emission, and mismatch detection.
- Create: `benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh`
  - Owns build/run orchestration, results directory creation, `nvidia-smi` metadata capture, TDX/GPU-CC guardrail warnings, and command logging.
- Create: `benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py`
  - Owns CSV parsing, paired-run validation, inferred bounce-buffer deltas, summary CSV output, and optional stacked bar chart output.
- Create: `benchmarks/pcie_tee_overhead/README.md`
  - Owns run order, examples, interpretation rules, and caveats.
- Create: `tests/pcie_tee_overhead/test_plotter_summary.py`
  - Unit tests for summary math and inferred bounce-buffer clamping.
- Create: `tests/pcie_tee_overhead/test_wrapper_static.py`
  - Static tests for wrapper flags and shell syntax.
- Modify: `.gitignore`
  - Ignore benchmark binaries and generated result artifacts without hiding source files.

## Task 1: Plotter Summary Tests

**Files:**
- Create: `tests/pcie_tee_overhead/test_plotter_summary.py`
- Test target: `benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py`

- [ ] **Step 1: Create the failing plotter tests**

Create `tests/pcie_tee_overhead/test_plotter_summary.py` with this content:

```python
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


if __name__ == "__main__":
    unittest.main()
```

- [ ] **Step 2: Run the tests and verify they fail because the plotter does not exist**

Run:

```bash
python3 -m unittest tests.pcie_tee_overhead.test_plotter_summary -v
```

Expected: FAIL or ERROR with `FileNotFoundError` for `benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py`.

- [ ] **Step 3: Commit the failing tests**

Run:

```bash
git add tests/pcie_tee_overhead/test_plotter_summary.py
git commit -m "test: add PCIe TEE plotter summary tests"
```

Expected: commit succeeds and only the test file is included.

## Task 2: Plotter Implementation

**Files:**
- Create: `benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py`
- Test: `tests/pcie_tee_overhead/test_plotter_summary.py`

- [ ] **Step 1: Implement CSV parsing and summary math**

Create `benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py` with these public functions:

```python
def load_rows(path: str) -> list[dict]:
    """Read benchmark CSV rows and coerce numeric fields."""


def build_summary(baremetal_csv: str, tdx_csv: str | None) -> tuple[list[dict], list[str]]:
    """Return paired summary rows and non-fatal validation warnings."""


def write_summary_csv(summary: list[dict], output_path: str) -> None:
    """Write pcie_tee_overhead_summary.csv."""


def write_stacked_chart(summary: list[dict], output_prefix: str) -> list[str]:
    """Write PNG/PDF charts when matplotlib is installed."""
```

Use these exact summary keys so the tests and chart code stay stable:

```python
SUMMARY_FIELDS = [
    "size_bytes",
    "baremetal_encrypt_ms",
    "baremetal_decrypt_ms",
    "baremetal_host_stage_copy_ms",
    "baremetal_raw_h2d_ms",
    "baremetal_raw_d2h_ms",
    "baremetal_total_secure_pipeline_ms",
    "tdx_encrypt_ms",
    "tdx_decrypt_ms",
    "tdx_host_stage_copy_ms",
    "tdx_raw_h2d_ms",
    "tdx_raw_d2h_ms",
    "tdx_total_secure_pipeline_ms",
    "inferred_h2d_bounce_ms",
    "inferred_d2h_bounce_ms",
    "has_inferred_bounce",
    "inference_clamped",
]
```

Implement these rules:

```python
def _bounce_delta(tdx_value: float, bare_value: float, direction: str, size_bytes: int, warnings: list[str]) -> tuple[float, bool]:
    delta = tdx_value - bare_value
    if delta < 0:
        warnings.append(
            f"size {size_bytes}: negative inferred {direction} bounce delta "
            f"({delta:.6f} ms); clamped to 0.0"
        )
        return 0.0, True
    return round(delta, 6), False
```

The `build_summary()` function must:

```python
bare_rows = {row["size_bytes"]: row for row in load_rows(baremetal_csv)}
tdx_rows = {row["size_bytes"]: row for row in load_rows(tdx_csv)} if tdx_csv else {}
sizes = sorted(bare_rows)
for size in sizes:
    bare = bare_rows[size]
    tdx = tdx_rows.get(size)
    if tdx is None:
        inferred_h2d = 0.0
        inferred_d2h = 0.0
        has_inferred = False
        clamped = False
    else:
        inferred_h2d, h2d_clamped = _bounce_delta(tdx["raw_h2d_ms"], bare["raw_h2d_ms"], "H2D", size, warnings)
        inferred_d2h, d2h_clamped = _bounce_delta(tdx["raw_d2h_ms"], bare["raw_d2h_ms"], "D2H", size, warnings)
        has_inferred = True
        clamped = h2d_clamped or d2h_clamped
```

- [ ] **Step 2: Add the CLI**

The script must support:

```bash
python3 benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py \
  --baremetal results/bare/results.csv \
  --tdx results/tdx/results.csv \
  --out-dir results/pcie_tee_overhead/combined
```

Also support `--no-plot` for systems without matplotlib:

```bash
python3 benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py \
  --baremetal results/bare/results.csv \
  --out-dir /tmp/pcie_tee_plot_test \
  --no-plot
```

The CLI must always write `pcie_tee_overhead_summary.csv`. When `--no-plot` is absent and matplotlib is installed, write `pcie_tee_overhead_stacked.png` and `pcie_tee_overhead_stacked.pdf`. If matplotlib is missing, print `matplotlib unavailable; wrote summary CSV only` and exit with status 0.

- [ ] **Step 3: Run tests and verify they pass**

Run:

```bash
python3 -m unittest tests.pcie_tee_overhead.test_plotter_summary -v
```

Expected:

```text
test_negative_bounce_delta_is_clamped_and_reported ... ok
test_paired_csv_computes_positive_bounce_delta ... ok
test_single_csv_has_no_inferred_bounce ... ok
```

- [ ] **Step 4: Commit the plotter**

Run:

```bash
git add benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py tests/pcie_tee_overhead/test_plotter_summary.py
git commit -m "feat: add PCIe TEE overhead plotter"
```

Expected: commit succeeds.

## Task 3: Wrapper Static Tests

**Files:**
- Create: `tests/pcie_tee_overhead/test_wrapper_static.py`
- Test target: `benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh`

- [ ] **Step 1: Create failing static tests for the wrapper**

Create `tests/pcie_tee_overhead/test_wrapper_static.py`:

```python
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
```

- [ ] **Step 2: Run the tests and verify they fail because the wrapper does not exist**

Run:

```bash
python3 -m unittest tests.pcie_tee_overhead.test_wrapper_static -v
```

Expected: FAIL or ERROR with `FileNotFoundError` for `run_pcie_tee_overhead.sh`.

- [ ] **Step 3: Commit the failing wrapper tests**

Run:

```bash
git add tests/pcie_tee_overhead/test_wrapper_static.py
git commit -m "test: add PCIe TEE wrapper static tests"
```

Expected: commit succeeds.

## Task 4: Run Wrapper and Ignore Rules

**Files:**
- Create: `benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh`
- Modify: `.gitignore`
- Test: `tests/pcie_tee_overhead/test_wrapper_static.py`

- [ ] **Step 1: Implement the wrapper**

Create `benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh` with these behaviors:

```bash
#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"
ENV_LABEL="unknown"
SIZES="4096,65536,1048576,16777216,268435456,1073741824"
ITERS="5"
WARMUP="3"
OUT_ROOT="${REPO_ROOT}/results/pcie_tee_overhead"

usage() {
  cat <<'USAGE'
Usage: run_pcie_tee_overhead.sh --env baremetal|tdx_cc|unknown [options]

Options:
  --env VALUE       Environment label for CSV rows.
  --sizes CSV      Comma-separated byte sizes.
  --iters N        Measured iterations per size.
  --warmup N       Warmup iterations per size.
  --out-root DIR   Root directory for timestamped result output.
  -h, --help       Show this help.
USAGE
}
```

Argument parsing must accept exactly the flags covered by the static test. The wrapper must create:

```bash
STAMP="$(date -u +%Y%m%dT%H%M%SZ)"
OUT_DIR="${OUT_ROOT}/${STAMP}-${ENV_LABEL}"
mkdir -p "${OUT_DIR}"
```

It must build with:

```bash
nvcc -O3 -std=c++17 \
  "${SCRIPT_DIR}/measure_pcie_tee_overhead.cu" \
  -o "${SCRIPT_DIR}/measure_pcie_tee_overhead" \
  -lssl -lcrypto \
  >"${OUT_DIR}/build.log" 2>&1
```

It must capture metadata:

```bash
{
  date -u
  uname -a
  echo "env=${ENV_LABEL}"
  echo "sizes=${SIZES}"
  echo "iters=${ITERS}"
  echo "warmup=${WARMUP}"
  test -d /sys/kernel/coco && echo "tdx_sysfs=present" || echo "tdx_sysfs=absent"
} >"${OUT_DIR}/environment.txt"

nvidia-smi --query-gpu=name,pci.bus_id,driver_version,pcie.link.gen.current,pcie.link.width.current,addressing_mode,dramEncryption.mode.current,protected_memory.total,protected_memory.used \
  --format=csv >"${OUT_DIR}/nvidia-smi-query.txt" 2>&1 || true
nvidia-smi conf-compute -q >"${OUT_DIR}/nvidia-smi-conf-compute.txt" 2>&1 || true
```

It must warn when labels conflict with probes:

```bash
CC_STATE="$(awk -F: '/CC State/ {gsub(/^[ \t]+|[ \t]+$/, "", $2); print $2; exit}' "${OUT_DIR}/nvidia-smi-conf-compute.txt" || true)"
TDX_SYSFS="absent"
test -d /sys/kernel/coco && TDX_SYSFS="present"
if [[ "${ENV_LABEL}" == "tdx_cc" && ( "${TDX_SYSFS}" != "present" || "${CC_STATE}" != "ON" ) ]]; then
  echo "WARNING: env=tdx_cc but TDX sysfs=${TDX_SYSFS} and CC State=${CC_STATE:-unknown}" | tee -a "${OUT_DIR}/run.log"
fi
if [[ "${ENV_LABEL}" == "baremetal" && "${CC_STATE}" == "ON" ]]; then
  echo "WARNING: env=baremetal but CC State=ON" | tee -a "${OUT_DIR}/run.log"
fi
```

It must run the binary:

```bash
"${SCRIPT_DIR}/measure_pcie_tee_overhead" \
  --env "${ENV_LABEL}" \
  --sizes "${SIZES}" \
  --iters "${ITERS}" \
  --warmup "${WARMUP}" \
  --out "${OUT_DIR}/results.csv" \
  >>"${OUT_DIR}/run.log" 2>&1

echo "${OUT_DIR}"
```

- [ ] **Step 2: Add ignore rules**

Append these lines to `.gitignore` if they are not already present:

```gitignore
/results/pcie_tee_overhead/
/benchmarks/pcie_tee_overhead/measure_pcie_tee_overhead
```

- [ ] **Step 3: Make wrapper executable**

Run:

```bash
chmod +x benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh
```

- [ ] **Step 4: Run wrapper static tests**

Run:

```bash
python3 -m unittest tests.pcie_tee_overhead.test_wrapper_static -v
```

Expected:

```text
test_wrapper_has_expected_flags_and_artifacts ... ok
test_wrapper_shell_syntax ... ok
```

- [ ] **Step 5: Commit the wrapper and ignore rules**

Run:

```bash
git add .gitignore benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh tests/pcie_tee_overhead/test_wrapper_static.py
git commit -m "feat: add PCIe TEE benchmark runner"
```

Expected: commit succeeds.

## Task 5: CUDA Measurement Binary

**Files:**
- Create: `benchmarks/pcie_tee_overhead/measure_pcie_tee_overhead.cu`
- Uses: `benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh`

- [ ] **Step 1: Create the CUDA/OpenSSL benchmark source**

Create `benchmarks/pcie_tee_overhead/measure_pcie_tee_overhead.cu` with these exact functional sections:

```cpp
#include <cuda_runtime.h>
#include <openssl/evp.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#define CUDA_CHECK(call) do { \
  cudaError_t err__ = (call); \
  if (err__ != cudaSuccess) { \
    std::fprintf(stderr, "CUDA error at %s:%d: %s\n", __FILE__, __LINE__, cudaGetErrorString(err__)); \
    std::exit(1); \
  } \
} while (0)

struct Options {
  std::string env = "unknown";
  std::string sizes_csv = "4096,65536,1048576,16777216,268435456,1073741824";
  int iters = 5;
  int warmup = 3;
  std::string out = "results.csv";
};

struct Measurement {
  size_t size_bytes = 0;
  double encrypt_ms = 0;
  double decrypt_ms = 0;
  double host_stage_copy_ms = 0;
  double raw_h2d_ms = 0;
  double raw_d2h_ms = 0;
  double secure_h2d_ms = 0;
  double secure_d2h_ms = 0;
  double total_secure_pipeline_ms = 0;
  double raw_h2d_gbps = 0;
  double raw_d2h_gbps = 0;
  double secure_pipeline_gbps = 0;
  int mismatch = 0;
};
```

Implement:

```cpp
static double now_ms();
static Options parse_args(int argc, char **argv);
static std::vector<size_t> parse_sizes(const std::string &csv);
static std::string shell_capture_first_line(const char *cmd);
static std::string csv_escape(const std::string &value);
static double aes_gcm_encrypt(const unsigned char *plain, unsigned char *cipher, size_t size);
static double aes_gcm_decrypt(const unsigned char *cipher, unsigned char *plain, size_t size);
static float cuda_copy_ms(void *dst, const void *src, size_t size, cudaMemcpyKind kind, cudaStream_t stream);
static Measurement measure_size(size_t size, int warmup, int iters, cudaStream_t stream);
```

The AES helpers must use fixed test key/IV bytes because this benchmark measures throughput, not key management:

```cpp
unsigned char key[32];
unsigned char iv[12];
std::memset(key, 0xAA, sizeof(key));
std::memset(iv, 0xBB, sizeof(iv));
EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
```

The `measure_size()` implementation must allocate pinned host buffers and a device buffer:

```cpp
const size_t xfer = size + 16;
unsigned char *h_plain = nullptr;
unsigned char *h_cipher = nullptr;
unsigned char *h_stage = nullptr;
unsigned char *h_back = nullptr;
unsigned char *h_decrypted = nullptr;
unsigned char *d_data = nullptr;
CUDA_CHECK(cudaMallocHost(&h_plain, size));
CUDA_CHECK(cudaMallocHost(&h_cipher, xfer));
CUDA_CHECK(cudaMallocHost(&h_stage, xfer));
CUDA_CHECK(cudaMallocHost(&h_back, xfer));
CUDA_CHECK(cudaMallocHost(&h_decrypted, size));
CUDA_CHECK(cudaMalloc(&d_data, xfer));
```

Per measured iteration, compute direct component timings and then the full secure pipeline timing:

```cpp
double encrypt_ms = aes_gcm_encrypt(h_plain, h_cipher, size);
sum_encrypt += encrypt_ms;

double stage_start = now_ms();
std::memcpy(h_stage, h_cipher, xfer);
double stage_ms = now_ms() - stage_start;
sum_stage += stage_ms;

sum_decrypt += aes_gcm_decrypt(h_stage, h_decrypted, size);
sum_raw_h2d += cuda_copy_ms(d_data, h_plain, size, cudaMemcpyHostToDevice, stream);
sum_raw_d2h += cuda_copy_ms(h_decrypted, d_data, size, cudaMemcpyDeviceToHost, stream);

double pipeline_encrypt_ms = aes_gcm_encrypt(h_plain, h_cipher, size);
double pipeline_stage_start = now_ms();
std::memcpy(h_stage, h_cipher, xfer);
double pipeline_stage_ms = now_ms() - pipeline_stage_start;
double secure_h2d_ms = cuda_copy_ms(d_data, h_stage, xfer, cudaMemcpyHostToDevice, stream);
double secure_d2h_ms = cuda_copy_ms(h_back, d_data, xfer, cudaMemcpyDeviceToHost, stream);
double pipeline_decrypt_ms = aes_gcm_decrypt(h_back, h_decrypted, size);

sum_secure_h2d += secure_h2d_ms;
sum_secure_d2h += secure_d2h_ms;
sum_total_pipeline += pipeline_encrypt_ms + pipeline_stage_ms + secure_h2d_ms + secure_d2h_ms + pipeline_decrypt_ms;
```

After averaging, set:

```cpp
m.raw_h2d_gbps = (size / 1e9) / (m.raw_h2d_ms / 1000.0);
m.raw_d2h_gbps = (size / 1e9) / (m.raw_d2h_ms / 1000.0);
m.secure_pipeline_gbps = (size / 1e9) / (m.total_secure_pipeline_ms / 1000.0);
m.mismatch = std::memcmp(h_plain, h_decrypted, size) == 0 ? 0 : 1;
```

The CSV header must exactly match the spec:

```text
env,gpu_name,gpu_bus_id,driver_version,cuda_runtime_version,cc_state,tdx_detected,pcie_link_gen,pcie_link_width,size_bytes,encrypt_ms,decrypt_ms,host_stage_copy_ms,raw_h2d_ms,raw_d2h_ms,secure_h2d_ms,secure_d2h_ms,total_secure_pipeline_ms,raw_h2d_gbps,raw_d2h_gbps,secure_pipeline_gbps,mismatch
```

- [ ] **Step 2: Build the benchmark directly**

Run:

```bash
nvcc -O3 -std=c++17 benchmarks/pcie_tee_overhead/measure_pcie_tee_overhead.cu \
  -o /tmp/measure_pcie_tee_overhead_build_check \
  -lssl -lcrypto
```

Expected: command exits 0.

- [ ] **Step 3: Run a tiny smoke test on the current GPU**

Run:

```bash
/tmp/measure_pcie_tee_overhead_build_check \
  --env baremetal \
  --sizes 4096 \
  --iters 1 \
  --warmup 0 \
  --out /tmp/pcie_tee_overhead_smoke.csv
```

Expected:

```text
wrote /tmp/pcie_tee_overhead_smoke.csv
```

Then run:

```bash
python3 - <<'PY'
import csv
rows = list(csv.DictReader(open('/tmp/pcie_tee_overhead_smoke.csv')))
assert len(rows) == 1, rows
assert rows[0]['env'] == 'baremetal', rows[0]
assert rows[0]['mismatch'] == '0', rows[0]
print(rows[0]['gpu_name'], rows[0]['size_bytes'], rows[0]['total_secure_pipeline_ms'])
PY
```

Expected: prints the GPU name, `4096`, and a positive timing value.

- [ ] **Step 4: Commit the CUDA benchmark**

Run:

```bash
git add benchmarks/pcie_tee_overhead/measure_pcie_tee_overhead.cu
git commit -m "feat: add PCIe TEE CUDA overhead benchmark"
```

Expected: commit succeeds.

## Task 6: Documentation and End-to-End Verification

**Files:**
- Create: `benchmarks/pcie_tee_overhead/README.md`
- Uses: all benchmark package files

- [ ] **Step 1: Write benchmark README**

Create `benchmarks/pcie_tee_overhead/README.md` with:

````markdown
# PCIe TEE Overhead Benchmark

This benchmark measures software encryption, software decryption, host staging copy, raw CUDA PCIe transfer time, secure pipeline time, and inferred GPU confidential-computing bounce-buffer overhead.

The bounce-buffer term is inferred, not directly observed:

```text
gpu_cc_bounce_overhead_ms = tdx_raw_pcie_ms - bare_metal_raw_pcie_ms
```

## Bare-Metal Baseline

```bash
benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh --env baremetal
```

## TDX/GPU-CC Run

Run inside the TDX guest after GPU confidential computing is enabled:

```bash
nvidia-smi conf-compute -q
benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh --env tdx_cc
```

The wrapper warns if `--env tdx_cc` is used while `/sys/kernel/coco` is absent or `nvidia-smi conf-compute -q` does not report `CC State: ON`.

## Plotting

Single-run summary:

```bash
python3 benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py \
  --baremetal results/pcie_tee_overhead/<baremetal-run>/results.csv \
  --out-dir results/pcie_tee_overhead/single-summary
```

Paired summary with inferred bounce-buffer overhead:

```bash
python3 benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py \
  --baremetal results/pcie_tee_overhead/<baremetal-run>/results.csv \
  --tdx results/pcie_tee_overhead/<tdx-run>/results.csv \
  --out-dir results/pcie_tee_overhead/paired-summary
```

## Interpretation

Use the bare-metal run to report direct crypto, staging, and raw PCIe costs on the current GPU. Use the paired TDX/GPU-CC run to infer bounce-buffer overhead. Do not cite a bounce-buffer number from a single bare-metal run.
````

- [ ] **Step 2: Run all unit tests**

Run:

```bash
python3 -m unittest discover -s tests -v
```

Expected: all `pcie_tee_overhead` tests pass.

- [ ] **Step 3: Run the wrapper on the current bare-metal host with a small size list**

Run:

```bash
benchmarks/pcie_tee_overhead/run_pcie_tee_overhead.sh \
  --env baremetal \
  --sizes 4096,65536 \
  --iters 1 \
  --warmup 0
```

Expected:

- Command prints a result directory under `results/pcie_tee_overhead/`.
- That directory contains `results.csv`, `environment.txt`, `nvidia-smi-query.txt`, `nvidia-smi-conf-compute.txt`, `build.log`, and `run.log`.
- `nvidia-smi-conf-compute.txt` records `CC State                   : OFF` on the current host.
- `results.csv` has two data rows and all rows have `mismatch=0`.

- [ ] **Step 4: Run the plotter with only the bare-metal CSV**

Set `RUN_DIR` to the directory printed by the wrapper, then run:

```bash
python3 benchmarks/pcie_tee_overhead/plot_pcie_tee_overhead.py \
  --baremetal "${RUN_DIR}/results.csv" \
  --out-dir "${RUN_DIR}/single-summary" \
  --no-plot
```

Expected:

- `${RUN_DIR}/single-summary/pcie_tee_overhead_summary.csv` exists.
- Summary rows have `has_inferred_bounce=False`.
- Inferred bounce columns are `0.0`.

- [ ] **Step 5: Commit docs and verification-safe outputs**

Do not commit generated results. Commit only source, tests, README, and ignore rules:

```bash
git add .gitignore benchmarks/pcie_tee_overhead tests/pcie_tee_overhead
git status --short
git commit -m "docs: document PCIe TEE overhead benchmark"
```

Expected: generated files under `results/pcie_tee_overhead/` are ignored and not staged.

## Final Verification Checklist

- [ ] `python3 -m unittest discover -s tests -v` passes.
- [ ] `nvcc -O3 -std=c++17 benchmarks/pcie_tee_overhead/measure_pcie_tee_overhead.cu -o /tmp/measure_pcie_tee_overhead_build_check -lssl -lcrypto` passes.
- [ ] Small bare-metal wrapper run writes all required artifacts.
- [ ] Current host metadata records the run as non-TDX and `CC State: OFF`.
- [ ] Single-CSV plotter run omits inferred bounce-buffer overhead.
- [ ] `git diff --check` passes.
- [ ] `git status --short` shows only intentional uncommitted changes or is clean.
