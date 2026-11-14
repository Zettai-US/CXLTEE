# First measured matrix pair (partial)

This is the first completed configuration, not the full matrix: Qwen3-4B,
prompt 512, generate 128, batch 1. Each mode has one excluded warmup and
three measured repetitions. All output token hashes match the GPU control.
`comparison.json` reports medians of measured repetitions. No confidence
interval or generalization to other context lengths is claimed.

The remaining configurations continue under the remote matrix worker. GPU CC
was OFF; this measures application-level bounce removal, not confidential GPU
authentication. Full live results are synchronized to
`build/llm-cxl-kv-20261114/matrix` by the controller.
