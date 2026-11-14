# Qwen memory and CPU slices (partial matrix)

These are 32 completed, correctness-qualified cases covering eight configurations:
prompt 512 with host CPU budgets 1/2/4/8/16, and prompts 512/2048/8192/32768
with budget 4. Every case generates 128 tokens at batch 1, with one excluded
warmup and three measured repetitions. Four modes run at each configuration:
GPU-resident KV, pinned DRAM KV, CXL with application staging, and direct CXL.
All output hashes match the corresponding GPU control. The larger matrix is
still running; this snapshot is immutable and does not claim full completion.

The model is Qwen3-4B-Instruct-2507 on the physical FPGA CXL DAX mapping and a
native host GPU with CC OFF. CPU budgets are affinity limits on distinct physical
cores, not VM vCPU counts. This is a staging-cost experiment informed by
Bifrost's network-I/O study, not a Bifrost reproduction or a confidential path.
The precise measurement implementation is retained under `measurement-source`;
hashes in `state.json` identify the files actually used by the remote worker.

`figures/qwen-memory-footprint.csv` separates these counters in MiB:

| Prompt | CXL mapping, either path | Bounce staging | Direct staging | GPU peak allocated, either path |
| --- | ---: | ---: | ---: | ---: |
| 512 | 90 | 2.5 | 0 | 7,785.5 |
| 2,048 | 306 | 8.5 | 0 | 7,898.0 |
| 8,192 | 1,170 | 32.5 | 0 | 8,387.1 |
| 32,768 | 4,626 | 128.5 | 0 | 10,343.5 |

The table uses the 4-core budget. Allocations are capacities, not cumulative
traffic. GPU allocated peaks are PyTorch allocator counters and include the
model, scratch and activations; they are not whole-device memory measurements.
Linux process RSS/PSS is sampled every 200 ms and may include DAX pages, so it
is not host DRAM alone. Staging may already appear in PSS. **Do not sum these
overlapping counters.** The explicitly allocated staging saved is known;
differences in process PSS must not all be attributed to that single buffer.

Both figures show medians and observed min/max over three repetitions, not
confidence intervals. The memory figure uses the four prompt lengths at a
4-core budget. The CPU figure's top row varies cores at prompt 512; its bottom
row varies prompt length at budget 4. Batch and generation length stay fixed.
CPU totals include OpenMP worker waiting and exclude the separate memory
observer and whole-host CPU costs. Separate active/passive waiting controls
are queued; these results do not establish savings over a tuned passive baseline.

Reproduce the independent accounting check and figures from the repository root:

```sh
python3 benchmarks/llm_cxl/validate_results.py benchmarks/llm_cxl/results/footprint-slices-20261114 --allow-partial --out /tmp/qwen-footprint-validation.json
python3 benchmarks/llm_cxl/plot_results.py benchmarks/llm_cxl/results/footprint-slices-20261114 --output /tmp/qwen-footprint-figures
```

`accounting.json` verifies output pairing, actual CPU affinity, transfer-byte
formulas and exact allocation sizes. `figures/figure-evidence.json` identifies
the raw files behind the plots. `figures/visual-review.json` records review of
the exported PNG files. The full campaign and its restoration receipts remain
under `build/llm-bifrost-footprint-20261114`.
