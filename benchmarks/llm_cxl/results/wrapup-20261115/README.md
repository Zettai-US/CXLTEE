# Qwen campaign wrap-up, November 15, 2026

The user requested wrapping up the long matrix and prioritizing ANN GPU/CXL
measurements. This is a **partial campaign**, not a completed full matrix.

- 107 cases passed token-output and placement checks.
- 25 configurations have complete CXL bounce/direct pairs.
- Four CXL cases were skipped for capacity.
- One running case was interrupted and excluded from comparisons.
- The full Cartesian matrix and active/passive wait-policy controls remain incomplete.

`qwen-qualified-pairs.json` and CSV contain only qualified paired measurements.
The original worker records signal 15 as `FAILED`; `verified.json` documents the
intentional stop, unchanged boot/topology, lack of new hardware errors, released
DAX, and restored GPU task timer. No raw failure was relabeled as success.
The manuscript's existing sixteen-configuration figure remains an immutable
subset; it predates the concurrent ANN CPU-only preparation interval recorded
in the local campaign directory.

Full raw case records remain in `build/llm-bifrost-footprint-20261114/matrix`
and on 6787p under `/root/cxltee-llm-bifrost-footprint-20261114/matrix`.
