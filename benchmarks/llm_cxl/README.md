# Physical CXL KV cache inference experiment

This experiment compares **explicit application-level DRAM staging** against
CUDA transfers that use the registered physical FPGA devdax pointer directly.
It runs on 6787p with GPU confidential computing **OFF**. It does not establish
TD-to-FPGA-to-confidential-GPU authentication or FPGA ciphertext production.
“No bounce” means no application-allocated host staging buffer; it does not
claim visibility into every internal operation of the proprietary GPU driver.

| Mode | Persistent KV location | Transfer path |
| --- | --- | --- |
| `gpu` | GPU VRAM | Resident correctness/performance control |
| `dram_direct` | Pinned host DRAM | DRAM ↔ GPU |
| `cxl_bounce` | Physical `/dev/dax6.0` | CXL ↔ pinned DRAM staging ↔ GPU |
| `cxl_direct` | Physical `/dev/dax6.0` | Registered CXL pointer ↔ GPU |

Both CXL modes append each layer's new KV to CXL and read the entire populated
prefix back for attention. Both use the same synchronous, per-layer policy,
GPU scratch space, BF16 format, model, tokens and CUDA 2D copy operations.
There is no prefetch or overlap. Direct mode never falls back to staging.
This is a controlled offload implementation, not a claim of optimal serving.

## Files

- `kv_cache.py`: storage and explicit CUDA transfers; sampled physical PFNs
  must match the FPGA CXL address range.
- `probe_dax_cuda.py`: registration-only preflight; no payload proof.
- `probe_transfer.py`: real 4 KiB GPU/CXL round trip, CPU readback, and a source
  mutation check showing that GPU reads reflect the actual CXL mapping.
- `run_case.py`: fixed-length greedy Qwen inference, timings, token hashes,
  transfer counts and memory-placement evidence.
- `resource_metrics.py`: separate observer process samples inference RSS/PSS,
  private/locked memory and virtual address space every 200 ms.
- `run_campaign.py`: machine-specific orchestration, scoped GPU workload
  pause/restore, hardware-error checks, qualification and parameter sweep.
- `summarize.py`: measured-only medians and bounce/direct comparisons from
  cases whose output hashes match the GPU control.
- `plot_results.py`: PDF/PNG CPU and request-length figures; requires complete
  paired slices and retains input hashes. Bars show observed min/max across
  three repetitions, not confidence intervals. Also exports a separate memory
  footprint figure and CSV with RSS/PSS, CXL mapping, pinned staging, GPU
  scratch and GPU allocated/reserved peaks, without summing overlapping counters.
- `validate_results.py`: independently checks the full configuration inventory,
  output hashes, actual CPU affinity, copy-byte formulas and footprint sizes.

## Measurement contract

Qwen3-4B-Instruct-2507, prompt 512/2048/8192/32768 tokens, generation 128/512
tokens, batch 1/4/8, host CPU budgets 1/2/4/8/16; identical repeated public
technical prompts within a batch. CPU budgets pin the process to that many
distinct physical cores on NUMA node 0 and set PyTorch intra-op threads to the
same count (inter-op threads: 1). They are **not VM vCPU measurements**. These
cores are not exclusively isolated from other host tasks. The observer runs on
a different core and its CPU time is reported separately.
Qualification additionally compares against the unmodified Transformers
`DynamicCache` (`gpu_reference`) at batch 1 and 4; its allocation occurs inside
timing and its timings are not part of the bounce comparison.

One warmup and three measured repetitions per configuration/mode. Generation
ignores EOS to preserve the requested length. TTFT includes prefill and the
first token. Decode throughput excludes prefill; total output throughput
includes it. Raw per-token latencies, CPU time, peak allocated VRAM, exact
output hashes and explicit copy-byte counts are retained. Model loading and
KV allocation/registration are outside timed intervals. GPU control runs first;
the order of the other modes and configurations is deterministically shuffled,
with the bounded 512-prompt/128-generation/batch-1 configuration run first.
No statistical confidence interval is claimed from three repetitions.

Schema 2 records user/system/process CPU seconds, CPU seconds per output token,
CPU core equivalents (`process_cpu_s / wall_s`) and budget utilization (core
equivalents divided by affinity size). These are inference-process costs, not
whole-host IRQ, kernel worker, hypervisor or network-backend costs. Explicit
bounce-copy intervals also record process CPU time and wall time; the former
includes all process threads active during those intervals, not an attributed
hardware cycle count. Memory sampling is outside the inference process and
outside its CPU accounting, although sampling still has host overhead.

CPU time also includes OpenMP worker waiting. The initial multi-core runs
consume substantial CPU time outside explicit copy intervals, so their total
CPU reduction cannot be attributed wholly to data movement. A separate bounded
`--plan cpu-wait` comparison uses the 512/128/batch-1 case at all five budgets.
Run it in separate directories with `--cpu-wait-policy active` and `passive`;
qualify each profile first. Passive sets `OMP_WAIT_POLICY=PASSIVE`,
`KMP_BLOCKTIME=0` and `GOMP_SPINCOUNT=0`; active sets `OMP_WAIT_POLICY=ACTIVE`
and leaves the two runtime-specific spin controls unset. The default `inherit`
does not change waiting policy. New case records include those environment
values and PyTorch's parallel-runtime description. Keep policies separate in
summaries, and compare against the tuned passive baseline before claiming
savings over optimized software. These controls are additional experiments,
not a retroactive change to the running full matrix.

Memory footprint is reported in separate categories:

| Metric | Meaning |
| --- | --- |
| Sampled peak RSS/PSS/private/locked bytes | Linux process accounting during each inference repetition; may miss peaks between 200 ms samples |
| Lifetime RSS high-water mark | Diagnostic process-lifetime value, **not** a per-repetition peak |
| CXL mapping bytes | Registered device-DAX mapping, rounded to 2 MiB; not assumed to appear in RSS |
| Logical KV capacity | BF16 KV allocation for all layers and requested maximum sequence length |
| Pinned staging bytes | Exact application bounce allocation; zero for `cxl_direct` |
| Pinned DRAM pool bytes | Persistent KV allocation in the DRAM control |
| GPU scratch/resident KV bytes | Explicit allocations, separate from model and other activations |
| GPU allocated/reserved peaks | PyTorch allocator counters during inference; not whole-device memory usage |

Do not add these overlapping counters into a single total: staging may already
appear in RSS, and scratch/model/KV are already included in GPU allocation.
Linux locked-memory accounting may omit driver-pinned pages; explicit buffer
sizes supply the application allocation count independently.
Process PSS may include the DAX mapping; it is not a host-DRAM-only measurement.
Allocations and registration occur before timing; footprints include those
resident allocations. Capacity is not equivalent to the amount of valid KV at
every decode step. Raw repetitions remain available; summaries report medians
of the three measured values, including median sampled peaks.

## Relationship to Bifrost

[Bifrost (USENIX ATC 2023)](https://www.usenix.org/conference/atc23/presentation/li-dingji)
studies network I/O in confidential VMs. Its copy/encryption deduplication
motivates comparing staging overhead here, but these Qwen experiments measure
a different workload and a CC-OFF host GPU/CXL path. They are not a Bifrost
reproduction and do not establish its CVM security properties or end-to-end
speedup. The [authors' artifact](https://github.com/IPADS-Bifrost/ae-guide)
uses dedicated network servers, custom guest/host software and NICs; published
network results must not be mixed numerically with these LLM measurements.

Use matched local bounce/direct pairs for throughput, TTFT/TPOT, CPU cost per
token, explicit copied bytes and memory footprint. Keep the unmodified GPU
cache correctness control and pinned-DRAM control. Actual VM-vCPU scaling and
confidential GPU execution require separate qualification and are not supplied
by the host CPU-affinity sweep.

The 16 GiB CXL capacity is a hard bound. BF16 KV requires
`36 * 2 * batch * 8 * (prompt + generate) * 128 * 2` bytes. The 32K prompt
batch-4/8 CXL cases are recorded as capacity skips. There is no DRAM spill.

The campaign requires root for DAX and physical PFN checks. Before running,
confirm the model/venv paths and workload-unit names in `run_campaign.py`.
Copy these scripts plus `scripts/inspect_fpga_gpu_source.py` to the remote
experiment directory. Run qualification before the matrix:

```sh
python3 run_campaign.py --stage qualification
python3 run_campaign.py --stage matrix
python3 summarize.py matrix --csv comparison.csv
python3 validate_results.py matrix --out validation.json
python3 plot_results.py matrix --output figures
```

Results directories must not already exist. Preserve failed attempts under a
new name before rerunning. Keep FPGA programming and other DAX consumers
stopped for the campaign. The worker terminates a timed-out/interrupted test
process group before restoring the scoped GPU timer/service. New kernel
hardware errors abort the campaign. State and raw case logs remain available
on failure. Do not reset the GPU or reconfigure DAX while a worker is active.
