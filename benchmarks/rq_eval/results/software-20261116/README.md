# Software-only RQ1–4 measurements

This artifact contains 36 performance runs on a real TD and CC-on GPU, plus software lifecycle cases. It does not measure an FPGA or CXL storage. Both paths retain the stock GPU driver’s native confidential-transfer staging.

The eight security rows contain 5 observed software injections, 2 gate-only outcomes without observed pending GPU work, and one unsupported native K2 tag injection. Gate-only is not pending-GPU coverage and unsupported is not a pass. The TD uses the operator-approved laboratory trust profile, without Intel production attestation.

Raw samples are in `raw/`; JSONL files are gzip compressed without losing samples. Invalid attempts stay under `raw/invalid-windows/` and are excluded from accepted statistics. `manifest.json` records compressed and original hashes. No private keys, VM disks or credential files are included.

To regenerate, decompress the JSONL files alongside their metadata, then run `benchmarks/rq_eval/software/summarize.py` with this artifact’s `raw/` directory and the manuscript’s `tools/` style directory.

One run per configuration, direct before bounce: observed ratios are not between-run confidence intervals or FPGA acceleration estimates.
