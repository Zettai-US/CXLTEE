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
- `run_campaign.py`: machine-specific orchestration, scoped GPU workload
  pause/restore, hardware-error checks, qualification and parameter sweep.
- `summarize.py`: measured-only medians and bounce/direct comparisons from
  cases whose output hashes match the GPU control.

## Measurement contract

Qwen3-4B-Instruct-2507, prompt 512/2048/8192/32768 tokens, generation 128/512
tokens, batch 1/4/8; identical repeated public technical prompts within a batch.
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
```

Results directories must not already exist. Preserve failed attempts under a
new name before rerunning. Keep FPGA programming and other DAX consumers
stopped for the campaign. The worker terminates a timed-out/interrupted test
process group before restoring the scoped GPU timer/service. New kernel
hardware errors abort the campaign. State and raw case logs remain available
on failure. Do not reset the GPU or reconfigure DAX while a worker is active.
