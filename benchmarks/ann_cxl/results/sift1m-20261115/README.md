# Physical CXL ANN results — November 15, 2026

All **60/60 cases passed**, with one warmup and three measured repetitions
per case. The original GPU workload timer and 16-GiB devdax configuration were
restored; the worker exited successfully. No new hardware errors were detected
during the campaign. This is **host execution with GPU CC OFF**, not a TD/GPU
confidential path or FPGA cryptography test.

SIFT1M (one million 128-D FP32 vectors), Faiss 1.16.0 IVF1024-Flat, 1,024 fixed
queries. The ten slices vary nprobe 1/4/16/64/256, batch 1/8/32/128 and physical
host cores 1/4/16. Six modes share the trained index and CPU coarse assignment.
Offload performs synchronous candidate uploads and GPU fine search per query;
the GPU-resident control uses native IVF scanning. SIFT1M fits GPU VRAM.

At nprobe 16, batch 32 and four cores:

| Path | Median queries/s | Process CPU ms/query | Recall@10 |
| --- | ---: | ---: | ---: |
| CPU DRAM | 3,507 | 1.055 | 0.9355 |
| CPU CXL | 1,270 | 2.927 | 0.9355 |
| GPU-resident IVF | 29,534 | 0.028 | 0.9355 |
| DRAM offload | 3,006 | 0.136 | 0.9354 |
| CXL bounce | 334 | 2.948 | 0.9354 |
| CXL direct | 1,564 | 0.147 | 0.9354 |

Direct/bounce throughput ratios span 2.56–5.63× across the ten configurations.
At the representative point, direct is 4.69× faster, uses 95.0% less process CPU
time and removes 19.30 MiB of explicit staging. Both CXL offload modes have
83.32 MiB tracked live GPU allocations versus 568.24 MiB for the resident index.
PSS can include DAX; memory counters overlap and must not be summed.
The resident GPU is much faster at the representative point; CPU DRAM wins
at nprobe 1. These results do not establish a universal GPU/offload advantage.

## Reproduce the analysis

`raw-results.tar.xz` preserves all result JSON plus neighbor IDs and distances.
No large SIFT data download is included. `dataset-manifest.json` records its
URL, hashes and selected queries. `measurement-source/` is the exact frozen
source used on the machine; `analysis-source/` contains the final independent
checks and figure generator. `figures/` includes the CSV, PDF/PNG, source hashes,
computed LaTeX macros and a draft prose fragment.

```sh
mkdir -p /tmp/cxltee-ann-review
tar -xJf raw-results.tar.xz -C /tmp/cxltee-ann-review
python3 analysis-source/summarize.py /tmp/cxltee-ann-review/results \
  --output /tmp/cxltee-ann-review/figures
```

Python needs NumPy and Matplotlib. To reproduce manuscript typography, add
`--paper-tools /path/to/paper/tools`; numeric results do not depend on the font.
The validator checks the complete inventory, binary/source hashes, CPU placement,
transfer-byte formulas, raw output hashes and matched bounce/direct results.
The measurement runner independently recomputed every returned distance from
source vectors. Small recall differences result from tied neighbor IDs, not a
change in the coarse candidate policy.

## Termination and earlier attempt

An initial attempt stopped before its first GPU timing because C++ buffered
pagemap reads returned EINVAL. It was archived, the read was changed to aligned
8-byte pread, and **all 60 cases were rerun**. None of that attempt's timings
enter this dataset. The prior Qwen matrix was explicitly wrapped up at the
user's request (107 verified cases, 25 CXL pairs); it is not reported as a full
matrix pass. See `benchmarks/llm_cxl/results/wrapup-20261115` for that receipt.
