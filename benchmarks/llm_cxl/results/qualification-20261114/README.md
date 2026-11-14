# Correctness qualification, 2026-11-14 UTC

These are physical-card checks, not the full performance matrix. Each of two
configurations has one warmup and one measured repetition across all five
modes, including the unmodified Transformers cache. All generated token hashes
match within each configuration. The physical transfer receipt also proves
GPU reads observe a deliberate change to the actual CXL source byte.

The hardware used GPU CC OFF. No GPU authentication, FPGA cryptographic record
production or complete confidential CXLTEE path is established by these tests.
Single-repeat timings are diagnostic only; use the separate three-repeat
matrix for performance reporting. The scoped GPU workload was restored when
qualification finished. Raw kernel logs remain in the private build directory.
