# PCIe TEE Overhead Measurement Design

## Goal

Measure and visualize where time is spent in the PCIe TEE GPU data path on the NVIDIA RTX PRO 6000 Blackwell Server Edition class system, with emphasis on bounce-buffer overhead and encryption/decryption overhead.

The benchmark must separate directly measured components from inferred components. In the current host shell, `nvidia-smi conf-compute -q` reports `CC State: OFF` and `/sys/kernel/coco` is absent, so a local run from this shell is a bare-metal baseline, not a true TDX/GPU confidential-computing run.

## Measurement Model

The benchmark uses paired runs:

1. Bare-metal baseline on the same GPU and driver.
2. TDX guest with GPU confidential computing enabled.

Each run measures the same payload sizes and emits CSV rows with per-component timings. The plotter combines the two CSV files. The GPU confidential-computing bounce-buffer term is inferred as:

```text
gpu_cc_bounce_overhead_ms =
    tdx_raw_pcie_ms - bare_metal_raw_pcie_ms
```

This term is computed separately for H2D and D2H. If either input CSV is missing, the plotter must omit the inferred bounce-buffer bar and state that only direct measurements are available.

## Benchmark Components

Add a benchmark package under `benchmarks/pcie_tee_overhead/`:

- `measure_pcie_tee_overhead.cu`: CUDA/OpenSSL benchmark binary.
- `run_pcie_tee_overhead.sh`: build and run wrapper that captures environment metadata.
- `plot_pcie_tee_overhead.py`: CSV combiner and stacked bar chart generator.
- `README.md`: exact run instructions for bare metal, TDX/GPU-CC, and plotting.

## Data Collected

For each payload size, the benchmark records:

- `env`: `baremetal`, `tdx_cc`, or `unknown`, selected by command-line flag and checked against host probes.
- `gpu_name`
- `gpu_bus_id`
- `driver_version`
- `cuda_runtime_version`
- `cc_state`
- `tdx_detected`
- `pcie_link_gen`
- `pcie_link_width`
- `size_bytes`
- `encrypt_ms`
- `decrypt_ms`
- `host_stage_copy_ms`
- `raw_h2d_ms`
- `raw_d2h_ms`
- `secure_h2d_ms`
- `secure_d2h_ms`
- `total_secure_pipeline_ms`
- `raw_h2d_gbps`
- `raw_d2h_gbps`
- `secure_pipeline_gbps`
- `mismatch`

Default payload sizes are `4 KiB`, `64 KiB`, `1 MiB`, `16 MiB`, `256 MiB`, and `1 GiB`. The wrapper should allow overriding the size list.

## Timing Method

The benchmark allocates pinned host buffers with `cudaMallocHost` and GPU buffers with `cudaMalloc`. It runs warmup iterations before measured iterations.

Per iteration:

1. Measure AES-256-GCM encryption from plaintext pinned buffer to ciphertext pinned buffer.
2. Measure AES-256-GCM decryption from ciphertext pinned buffer to decrypted pinned buffer.
3. Measure host staging copy between pinned buffers with `memcpy`.
4. Measure raw `cudaMemcpy` H2D and D2H with no software crypto.
5. Measure secure pipeline using ciphertext payloads: encrypt, optional staging copy, H2D, D2H, decrypt, and verification.

Use CUDA events for GPU transfer timing and `clock_gettime(CLOCK_MONOTONIC_RAW)` for host-only crypto and staging timing. Synchronize the CUDA stream before reading elapsed transfer times.

## Output Layout

The run wrapper writes all artifacts under:

```text
results/pcie_tee_overhead/<timestamp>/
```

Required artifacts:

- `results.csv`
- `environment.txt`
- `nvidia-smi-query.txt`
- `nvidia-smi-conf-compute.txt`
- `build.log`
- `run.log`

The plotter writes:

- `pcie_tee_overhead_stacked.png`
- `pcie_tee_overhead_stacked.pdf`
- `pcie_tee_overhead_summary.csv`

## Charts

The main chart is a grouped stacked bar chart by payload size. For each size, show bare-metal and TDX/GPU-CC bars side by side.

Stacked components:

- software encrypt
- host staging copy
- raw PCIe H2D/D2H transfer
- inferred GPU-CC bounce-buffer overhead
- software decrypt

The inferred bounce-buffer segment appears only when both paired runs are available. Negative inferred values are clamped to zero in the chart and reported in the summary CSV as `inference_clamped=true`, because negative overhead indicates measurement noise or non-equivalent run conditions.

## Guardrails

The wrapper must print a warning when:

- The user labels a run as `tdx_cc`, but `/sys/kernel/coco` is absent and `nvidia-smi conf-compute -q` does not show `CC State: ON`.
- The user labels a run as `baremetal`, but confidential computing appears enabled.
- PCIe link generation or width differs between the two paired runs.
- GPU name, bus ID, or driver version differs between paired CSVs.

The final report must avoid claiming direct bounce-buffer timing. It should state that bounce-buffer overhead is inferred from paired raw PCIe transfer deltas.

## Verification

Build verification:

```bash
nvcc -O3 -std=c++17 measure_pcie_tee_overhead.cu -o measure_pcie_tee_overhead -lssl -lcrypto
```

Runtime verification:

- Run the wrapper on the current bare-metal host and confirm `results.csv` is populated.
- Confirm the current host is recorded as `CC State: OFF`.
- Confirm CSV rows have no mismatches.
- Run the plotter with only one CSV and verify it omits inferred bounce-buffer segments.
- When TDX/GPU-CC CSV is available, run the plotter with both CSVs and verify summary deltas are computed by subtraction.

## Non-Goals

This benchmark does not read private NVIDIA driver counters or claim to observe the internal bounce buffer directly. It also does not modify FPGA RTL, firmware, or the CXL TEE datapath.
