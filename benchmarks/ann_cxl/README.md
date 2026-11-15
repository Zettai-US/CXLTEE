# ANN CPU/GPU offload on physical CXL

**The November 15 physical campaign passed all 60 cases.** See the
[results and reproduction instructions](results/sift1m-20261115/README.md)
and [six-panel figure](results/sift1m-20261115/figures/ann-cpu-gpu-summary.pdf).
The user requested wrapping up the partial Qwen matrix to run ANN first;
Qwen's full matrix and wait-policy controls remain incomplete.

The public SIFT1M dataset has one million 128-dimensional vectors. A fixed
random subset of 100,000 base vectors trains one Faiss IVF1024-Flat index;
1,024 held-out queries are selected deterministically from the public 10,000
query set. Published ground truth is checked against exact full-database search
for 16 queries. Every returned neighbor's squared distance is independently
recomputed from the original vector. All modes must match CPU IVF top-k
distances (ties may exchange equally distant IDs); bounce/direct IDs must match.
Recall@10 uses intersection with the published ten neighbors, not Recall@1.

| Mode | Index vectors | Search |
| --- | --- | --- |
| `cpu_dram` | Host DRAM | Native Faiss AVX2 IVF scan |
| `cpu_cxl` | Physical FPGA DAX | Same native CPU scan, borrowed CXL lists |
| `gpu_native` | GPU VRAM | Native Faiss GPU IVF scan with CPU coarse assignment |
| `dram_offload` | Pinned DRAM | Candidate lists uploaded to GPU, Faiss GPU fine search |
| `cxl_bounce` | Physical FPGA DAX | CXL lists copied through pinned staging, then GPU fine search |
| `cxl_direct` | Registered FPGA DAX | Lists uploaded directly from CXL, same GPU fine search |

All paths use the same trained centroids and candidate-list policy. GPU
offload is a controlled synchronous implementation: coarse assignment is
batched on CPU, candidate uploads and GPU fine search are serial per query,
and results return to CPU before completion. The resident GPU index uses its
optimized native IVF scan. It is a separate backend control; a CPU/resident-GPU
ratio must not be attributed solely to staging removal. No overlapping/prefetch
or graph-based ANN optimization is claimed. SIFT1M fits GPU VRAM, so the resident
control does not demonstrate out-of-core capacity. No artificial copies are
inserted into native CPU/GPU controls.

The ten planned configurations are complete slices, not a Cartesian product:

- Recall/work sweep: nprobe 1/4/16/64/256, batch 32, four host cores.
- Batch sweep: 1/8/32/128, nprobe 16, four host cores.
- Core sweep: 1/4/16, nprobe 16, batch 32.

Six modes yield 60 cases. One warmup plus three measured passes each use all
1,024 fixed queries. Throughput includes coarse search, candidate transfers,
GPU distance/top-k, result return and ID remapping. Build, data loading,
registration, initial allocation and result validation are outside timing. Report
batch latency as batch latency, not per-request latency under an arrival model.
Compare recall alongside throughput; do not select the fastest low-recall run
and call it a matched-quality acceleration.

CPU limits use distinct physical cores, not VM vCPUs. OpenMP waits passively,
OpenBLAS uses one thread, and CUDA uses blocking synchronization. Native Faiss
CPU search can still use multiple OpenMP threads. Process CPU excludes the
separate observer and whole-host IRQ/backend costs. Core and clock isolation
are not claimed.

Memory reports separate sampled process PSS (200 ms), physical DAX mapping,
exact candidate staging, tracked GPU allocations after search, and internal
Faiss transfer/temp reservations. PSS may include DAX. GPU allocations after
search are not peak whole-device memory and omit driver context overhead.
Tracked GPU memory sums only disjoint Faiss-owned and application-owned device
allocations; never add process PSS, CXL capacity and staging to create a total.
`explicit_cpu_index_copy_bytes` counts candidate-vector staging only; query
packing and ID metadata are separate work included in CPU time.

GPU CC stays OFF. Index vectors are plaintext, CPU-loaded into the FPGA's
existing DAX mapping. This is not FPGA-produced ciphertext, authenticated GPU
consumption, or a Bifrost reproduction. Registration and sampled physical PFNs
are checked, and no direct-path fallback is allowed.

## Execution and artifacts

`prepare_environment.py` pins Faiss 1.16.0 commit
`6ccfd5f9be2283ebc037564bb45c6ba63b71e96a`, CUDA 13.0, SM120 and AVX2/OpenBLAS.
It creates an isolated data venv and downloads the public HDF5 file with TLS
verification. `prepare_index.py` performs CPU-only index preparation.
It also validates CPU outputs on spare preparation cores; these diagnostic
timings are excluded from the controlled performance figures.
`ann_bench.cpp` is the native measurement harness; `run_case.py` coordinates
the external memory observer and independent distance checks.
`run_campaign.py` quiesces only the authorized GPU service and restores it.
`queue_campaign.py` honors both local board and remote DAX/GPU locks; failed
prior experiments stop the queue for review. It never flashes or reboots.
The explicit `--reviewed-handoff` option accepts a verified user-requested
Qwen wrap-up receipt; it checks the original termination record, restored
workload, unchanged boot and released DAX before proceeding.

The remote root is `/root/cxltee-ann-cxl-20261114` on 6787p. Local receipts,
frozen sources and mirrored results are in `build/ann-cxl-20261114`.
`summarize.py` refuses incomplete campaigns, verifies all 60 case receipts and
raw output hashes, then generates CSV and a six-panel PDF/PNG. The published
result bundle contains the reviewed figure, exact frozen measurement sources,
independent analysis source and compressed raw neighbor outputs.
The generated `paper-section.tex` contains measured numbers only after all
sixty cases pass; it is a draft fragment, not an automatic manuscript update.
Use `--paper-tools PATH/TO/PAPER/tools` to adopt the manuscript's font helper.

For a quick validation of the independent correctness checks:

```sh
python3 -m unittest discover -s benchmarks/ann_cxl -p test_validation.py -v
```

Primary references:

- [Faiss installation and build](https://github.com/facebookresearch/faiss/blob/v1.16.0/INSTALL.md).
- [Faiss GPU interfaces](https://github.com/facebookresearch/faiss/wiki/Faiss-on-the-GPU).
- [ANN-Benchmarks dataset definitions](https://github.com/erikbern/ann-benchmarks/blob/main/ann_benchmarks/datasets.py).
- [SIFT1M dataset](https://ann-benchmarks.com/sift-128-euclidean.hdf5).
