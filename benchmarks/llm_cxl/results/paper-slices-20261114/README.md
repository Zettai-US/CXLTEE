# Six-panel Qwen paper summary: complete slices of an ongoing matrix

This immutable snapshot contains 64 completed, output-verified cases: 16
configurations with GPU-resident, pinned-DRAM, CXL-bounce and CXL-direct modes.
Each has one excluded warmup and three measured repetitions. All four modes
match the same GPU-control output hash. The full matrix remains incomplete.

The figure combines six panels:

1. Prompt 512/2K/8K/32K, generation 128/512, batch 1, four host cores.
2. Host core budgets 1/2/4/8/16, prompt 512, generation 128, batch 1.
3. Batch 1/4/8, prompt 512/2K, generation 128, four host cores.
4. Process CPU time per output token for the same core-budget sweep.
5. Sampled peak process PSS versus prompt length, generation 128, batch 1, four cores.
6. Exact pinned staging allocation for that same prompt-length sweep.

The plotted slices were selected by configuration, not by observed speedup.
They cover different subsets, not the full Cartesian product. Throughput
counts all generated batch tokens and includes prefill. Medians and observed
min/max use three measurements; these are not statistical confidence intervals.

GPU CC is OFF. Core affinity is not VM vCPU allocation, the physical cores are
not exclusively isolated, and direct means no application staging, not proof
about every internal GPU-driver operation. This is physical FPGA DAX KV with
BF16 plaintext, not the confidential ciphertext-translation path or a Bifrost
reproduction. Both paths use synchronous per-layer full-prefix KV reloads.
Process CPU includes worker waiting; the separate passive-wait control is
still pending. PSS may include DAX and is not host DRAM alone. Staging, CXL
mapping, GPU allocation and process counters overlap and must not be summed.

`measurement-source` retains the exact seven hashed files used on the host.
`state.json` retains environment, actual affinity, physical DAX topology and
per-case pairing. `accounting.json` independently checks token equality,
transfer formulas, affinity and exact memory allocations. Figure provenance,
raw-file hashes and generated manuscript metrics are under `figures`.

From the source repository root:

```sh
python3 benchmarks/llm_cxl/validate_results.py benchmarks/llm_cxl/results/paper-slices-20261114 --allow-partial --out /tmp/qwen-paper-validation.json
python3 benchmarks/llm_cxl/plot_paper_summary.py benchmarks/llm_cxl/results/paper-slices-20261114 --output /tmp/qwen-paper-figures
```

The manuscript contains a self-contained copy under
`experiments/qwen-cxl-20261114`, plus the plot and validation scripts.
