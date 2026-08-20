# CXL-Based Secure CPU–GPU Data Transfer: Research Assessment

**Date:** 2026-07-27  
**Repository:** `ia780i_type2_vortex`

## Executive Assessment

The proposal has the foundation of a compelling systems-security project, but its strongest defensible claim is narrower than “CXL eliminates double encryption and bounce buffers.”

A stronger framing is:

> An attested FPGA ciphertext-translation gateway uses a CXL.mem streaming ingress to eliminate shared host-memory staging from confidential CPU–GPU transfers while preserving separate CPU-TDX and GPU-TEE encryption domains.

This framing matches the current architecture more closely:

- The CPU trust domain encrypts data before it crosses an untrusted boundary.
- The FPGA authenticates and decrypts the CPU-side ciphertext.
- The FPGA re-encrypts the data for the GPU security domain.
- The GPU pulls the resulting ciphertext over a PCIe/CXL.io path.
- No plaintext is placed in host-visible shared DRAM.

The likely performance benefit is therefore not the elimination of cryptography. It is the removal of a host shared-memory staging step, combined with streaming and overlapping the cryptographic and transfer pipelines.

The most important risks are:

1. Whether a confidential NVIDIA GPU can directly read the FPGA BAR or peer-memory region.
2. Whether the FPGA crypto pipeline authenticates data before releasing plaintext.
3. Whether keys can be provisioned to an attested FPGA without exposing them through software-visible registers.
4. Whether the resulting two-link path outperforms a properly optimized vendor bounce-buffer baseline.

## 1. Required Corrections to the Current Framing

| Current claim | Problem | Defensible replacement |
|---|---|---|
| CXL removes double encryption. | The CPU-side ciphertext must still be decrypted and then encrypted for the GPU domain unless both devices share one security domain. | CXL removes shared host-memory staging and permits pipelined cipher-domain translation. |
| The system uses cache-coherent CPU–GPU shared memory. | The repository design uses CXL.mem writes into the FPGA and a CXL.io/PCIe GPU-pull path. CXL.cache is optional and currently disabled. | The design is a credit-controlled secure streaming channel, not a coherent shared-memory system. |
| PMP securely stores and distributes keys. | RISC-V Physical Memory Protection controls accesses made by RISC-V privilege modes. PMP is not a root of trust, key vault, attestation mechanism, or secure provisioning protocol. | A measured FPGA root of trust provisions wrapped keys into write-only crypto key slots, with PMP used as one defense around controller-local resources. |
| SPDM protects the CXL link. | SPDM authenticates devices, measures components, and establishes sessions. Link confidentiality and integrity are separate functions, such as IDE. Device assignment and isolation are addressed separately by mechanisms such as TDISP. | Use SPDM for identity, measurement, and session establishment; specify separately how link and assignment security are provided. |
| H100 or MI300 is a CXL endpoint. | Public product descriptions expose PCIe plus NVLink or Infinity Fabric, not a standard CXL.cache/CXL.mem accelerator endpoint. | Treat the FPGA as the CXL endpoint and the GPU as a PCIe peer unless a specific CXL-capable accelerator is demonstrated. |
| The latest Linux kernel handles speculation attacks. | Kernel updates reduce known risks but do not prove the absence of transient-execution or device-side microarchitectural channels. | Record the exact kernel, microcode, TDX module, firmware, and mitigations; explicitly exclude unresolved transient and traffic-analysis channels. |

The repository already describes the secure path as TD CXL.mem writes followed by a CXL.io/BAR-based GPU pull, with CXL.cache disabled. See:

- [`README.md`](../README.md)
- [`docs/superpowers/specs/2026-06-07-cxl-secure-gpu-pull-stream-design.md`](superpowers/specs/2026-06-07-cxl-secure-gpu-pull-stream-design.md)

## 2. Precise Threat Model

### 2.1 Adversary

The adversary may control:

- The host operating system and hypervisor.
- Host userspace and management software.
- Other applications, VMs, or trust domains.
- CXL and PCIe fabric-management software.
- Untrusted CXL switches and routing components.
- Shared system memory outside the CPU trust domain.

The adversary may:

- Observe CXL and PCIe traffic.
- Read host-visible shared memory.
- Modify, inject, reorder, replay, delay, or drop messages.
- Reset devices and induce error or recovery paths.
- Attempt unauthorized access to the FPGA transfer buffers.

### 2.2 Assumptions

The adversary cannot:

- Break the selected cryptographic primitives.
- Compromise correctly measured CPU, GPU, or FPGA trusted firmware.
- Extract fused device secrets through an excluded physical attack.
- Physically probe the CXL or PCIe interconnect.

Denial of service, physical attacks, access-pattern leakage, traffic-volume leakage, and cache or coherency timing channels should be stated as out of scope for the first paper.

### 2.3 Trusted Computing Base

The TCB must include:

- Intel TDX hardware, the TDX module, and relevant CPU microcode.
- The TD guest kernel, NVIDIA guest driver/runtime, and protected application.
- NVIDIA GPU confidential-computing hardware and trusted firmware.
- The FPGA root of trust and measured bitstream.
- RISC-V security firmware, PMP configuration, reset logic, and zeroization logic.
- AES-GCM, HKDF, nonce-generation, replay-protection, and key-slot logic.
- The trusted portions of the FPGA interconnect and transfer controller.
- The attestation verifier and key broker.

The FPGA cannot be outside the TCB if it sees decrypted plaintext. Similarly, TDX protects a TD from the host and other VMs; it does not isolate mutually malicious applications placed inside the same TD.

## 3. Security Architecture

### 3.1 Three Cryptographic Domains

The system contains three distinct protection domains:

1. **CPU private domain:** memory protected by Intel TDX.
2. **FPGA secure-processing domain:** authenticated ciphertext buffers, crypto engines, and access-controlled internal storage.
3. **GPU private domain:** memory protected by the GPU confidential-computing architecture.

CPU-private and GPU-private memory do not become one coherently encrypted domain merely because CXL is present. The FPGA instead acts as a controlled translator between independently keyed domains.

### 3.2 Record Format

Transfers should use authenticated records rather than independently encrypting cache lines without an explicit protocol. A practical record size is approximately 4 KiB to 64 KiB, subject to measurement.

Associated data should bind at least:

```text
session_id || epoch || direction || stream_id || sequence || length
```

Each record requires:

- A unique nonce for a given key and direction.
- Monotonic sequence or replay-window enforcement.
- Length and direction binding.
- Authentication before plaintext becomes visible to a downstream consumer.
- Explicit handling for incomplete, duplicated, reordered, or truncated records.

AES-GCM is compatible with streaming, but nonce uniqueness is mandatory. Address-derived IVs are unsafe if an address can be rewritten with the same key and IV.

### 3.3 Attestation and Key Provisioning

A suitable sequence is:

1. The TD verifies the FPGA identity, firmware, and bitstream measurement through SPDM or an equivalent attestation protocol.
2. The NVIDIA guest software verifies that the GPU is in the required confidential-computing state.
3. A verifier or key broker authorizes the measured CPU–FPGA–GPU composition.
4. Session keys are derived for the two directions:
   - `K_TF`: TD-to-FPGA protection.
   - `K_FG`: FPGA-to-GPU protection.
5. Keys are wrapped to an attested FPGA device key and installed into write-only key slots.
6. The session transcript binds both endpoint measurements, the FPGA bitstream measurement, algorithms, directions, and epoch.
7. Keys and buffered plaintext are zeroized on reset, FLR, revocation, fatal authentication error, or epoch change.

PMP may restrict RISC-V software access to the provisioning mailbox and key-control registers, but it does not replace secure boot, attestation, anti-rollback protection, or protected key storage.

## 4. RTL Implementation Status and Remaining Security Blockers

The RTL now contains an authenticated, lifecycle-controlled HDM write path,
but it remains a fail-closed prototype until the real SDM evidence and entropy
providers are connected and the design is validated on the board.

### 4.1 Legacy Interceptor Missing Authentication on the K1 Path

In the legacy [`hardware_test_design/common/rv64/hdm_bb_interceptor.sv`](../hardware_test_design/common/rv64/hdm_bb_interceptor.sv), the K1 decryption path supplies a zero tag and comments that tag verification is not implemented. That block must not be used as the secure data path. The replacement [`hardware_test_design/common/rv64/hdm_secure_record_translator.sv`](../hardware_test_design/common/rv64/hdm_secure_record_translator.sv) parses a tagged record, verifies K1 before release, and emits a complete K2-protected record.

### 4.2 Plaintext Released Before Authentication

The AES-GCM primitive necessarily computes candidate plaintext before its final tag comparison. [`hardware_test_design/common/rv64/hdm_authenticated_decrypt.sv`](../hardware_test_design/common/rv64/hdm_authenticated_decrypt.sv) therefore routes that candidate only into [`hardware_test_design/common/rv64/hdm_authenticated_record.sv`](../hardware_test_design/common/rv64/hdm_authenticated_record.sv), which buffers and scrubs the complete record and releases it only after a successful verdict.

The integrated AXI writer
[`hardware_test_design/common/rv64/cxltee_hdm_record_axi_writer.sv`](../hardware_test_design/common/rv64/cxltee_hdm_record_axi_writer.sv)
adds a second commit boundary: it does not issue a downstream DRAM `AW` until
the complete K1 record has authenticated and the complete K2 record has been
buffered on die. A failed tag, replay, malformed header, or malformed AXI burst
therefore produces a local `SLVERR` and zero downstream writes.

### 4.3 Nonce-Reuse Risk

The secure-record path uses `nonce = epoch || sequence`, binds the same fields
in the authenticated header, and accepts only the exact next sequence for the
configured session. Rotation installs a new atomic epoch/key snapshot; replay,
reorder, old-key records, and sequence mismatch are rejected. The legacy
address-derived interceptor remains forbidden.

### 4.4 Software-Readable Raw Keys

The composed trust boundary now contains write-only active/next key slots and
a fabric KDF, and the production CC-host interface rejects a missing fabric-KDF
path. However, the current HDM translator still receives its K1/K2 snapshot
over the on-die RISC-V-to-CXL session CDC. Eliminating all firmware-visible raw
key custody remains a production hardening task. A production design needs:

- Write-only or wrapped-key installation.
- Hardware key slots inaccessible to ordinary firmware.
- Attested provisioning.
- Anti-rollback and epoch handling.
- Reset and error-path zeroization.
- No debug or CSR readback of installed session keys.

### 4.5 Negative Testing Status

The RTL now includes AES-256-GCM known-answer tests, exact independent K1-to-K2
vectors, lifecycle tests, AXI commit-boundary tests, and live IOPMP/CDC tests:

- [`hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv`](../hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv)
- [`hardware_test_design/common/rv64/tb/tb_hdm_secure_record_translator.sv`](../hardware_test_design/common/rv64/tb/tb_hdm_secure_record_translator.sv)
- [`hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer.sv`](../hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer.sv)
- [`hardware_test_design/common/rv64/tb/tb_cxltee_iopmp.sv`](../hardware_test_design/common/rv64/tb/tb_cxltee_iopmp.sv)
- [`hardware_test_design/common/rv64/tb/tb_cxltee_iopmp_policy_cdc.sv`](../hardware_test_design/common/rv64/tb/tb_cxltee_iopmp_policy_cdc.sv)

The tests currently prove valid translation, bad-tag suppression, old-key
rejection after rotation, mid-record update abort, output-phase revoke,
expanded-key erasure, malformed AXI containment, IOPMP range/source checks,
and atomic CDC snapshots. Remaining tests and proof work include:

- Modified ciphertext and associated data at the integrated boundary.
- Modified associated data.
- Replayed, duplicated, reordered, missing, and truncated records.
- Nonce-reuse detection.
- Reset and partial-transfer behavior.
- Attempts to read back or bypass installed keys.
- Formal proof that no unauthenticated plaintext reaches the downstream AXI
  interface for every lifecycle interleaving.

### 4.6 Live HDM Admission Path

The R-Tile HDM0 write channel is no longer connected directly to `mc_top`.
Transactions first cross a snapshotting AXI admission gate, then the
authenticate-before-commit writer. Stage-1 IOPMP configuration events cross an
ordered CDC mailbox and program separate read/write lock-once filters in the
CXL clock domain. Each AW/AR grant now depends on RUN, an active crypto
session, the locked policy, requester label, operation, and full burst range.
An event-overflow or malformed policy keeps the mirror fail closed.

The current FPGA top intentionally ties SDM authentication evidence invalid,
so a synthesized image cannot enter RUN by software alone. This is a safety
property, but it also means an SOF built before the real SDM evidence export is
connected is a fail-closed integration artifact, not proof of live encrypted
CXL traffic.

### 4.7 Quartus v7 Fail-Closed Integration Artifact

The 2026-08-11 v7 build completed IP generation, synthesis, fitting, final
timing analysis, and assembly for `AGIB023R18A1E2VR0`. The resulting artifact
is [`hardware_test_design/output_files/cxltyp2_ed.sof`](../hardware_test_design/output_files/cxltyp2_ed.sof):

- Size: `14,355,871` bytes.
- SHA-256: `d1e512402df68bc6d2241199c6a77a0350ba6ae11c8057cea002dd4c5be44cd2`.
- Fitter: successful, using 165,466 ALMs (21%) and 1,721 RAM blocks (16%).
- Timing: all reported setup/hold/recovery/removal and pulse-width classes have
  nonnegative slack; worst setup slack is `+0.244 ns` with zero TNS.
- The post-fit one-slice pin-contract checker passes.
- The build launcher compared the QSF and all security RTL/firmware inputs at
  process entry and exit and reported no mutation.

This SOF is deliberately **deny-all**. Fitted-hierarchy inspection confirms
that the HDM admission gate remains present, while the secure writer,
translator, and mirrored IOPMP appear in synthesis but are optimized out of
the fitted image because the SDM trust predicate is statically false. Thus v7
proves that the board shell, one-slice topology, deny path, and current
fail-closed integration build successfully; it does **not** prove that the
complete inline-crypto datapath fits, meets timing, or can enter RUN. That
stronger artifact requires a real, non-forgeable SDM evidence source. A
separate lab-only retention profile may be used for placement/timing
experiments, but it must be visibly marked non-production and cannot replace
the SDM-rooted build.

## 5. Hardware and Implementation Feasibility

### 5.1 The Critical NVIDIA Peer-Mapping Gate

The most important practical question is whether the target NVIDIA confidential-computing stack permits the GPU to directly access the FPGA BAR or peer-memory region.

NVIDIA's confidential-container documentation currently lists PCI peer-to-peer DMA as unsupported where IOMMUFD cannot map hardware PCI BAR regions. Therefore, the first go/no-go experiment should be:

> From a TDX guest with GPU confidential computing enabled, copy a fixed pattern directly from an FPGA BAR or registered peer-memory region into GPU-private memory without staging through host memory.

The experiment must prove:

- The mapping is accepted by the guest IOMMU and NVIDIA driver.
- The GPU can issue the peer read.
- The transfer does not silently fall back through host memory.
- The destination remains protected by GPU confidential-computing semantics.
- Performance counters confirm the intended link path.

The repository design specification already identifies this as a hard feasibility gate.

### 5.2 Staged Validation

If full production hardware is unavailable, validate in stages:

1. Prove real CXL.mem writes into the FPGA.
2. Use Vortex or another on-FPGA consumer to validate the record protocol and crypto pipeline.
3. Prove FPGA-to-NVIDIA peer transfers without confidential computing.
4. Validate TDX and GPU confidential computing independently.
5. Attempt the full composed path only after the peer-mapping gate succeeds.

Simulation can validate protocol correctness, replay behavior, ordering, and fault handling. FPGA prototyping can validate timing, buffering, CXL.mem behavior, and crypto throughput. Neither substitutes for proving NVIDIA driver, IOMMU, TDX, and GPU-CC interoperability on real hardware.

## 6. CXL Protocol Selection

The current design should explicitly select:

- **CXL.mem** for CPU-to-FPGA writes into device-attached memory.
- **CXL.io/PCIe** for device discovery, control registers, doorbells, and the GPU-facing peer-transfer path.
- **No CXL.cache requirement** in the first design.

This choice avoids overstating cache coherence. It also makes the core abstraction a secure record stream:

```text
TD private memory
    |
    | encrypt K_TF
    v
CXL.mem ingress buffer in FPGA
    |
    | authenticate, decrypt, and re-encrypt K_FG
    v
credit-controlled FPGA output ring
    |
    | CXL.io/PCIe peer read
    v
GPU confidential memory
```

Bulk transfers should be segmented into authenticated records, with cache-line writes assembled by the FPGA before authentication and release. Credits and producer/consumer indices must prevent overwrite, underflow, and visibility of partially completed records.

## 7. Performance Hypothesis

### 7.1 Existing Bounce-Buffer Path

A representative vendor path is:

```text
TD private memory
  -> CPU encrypts and copies to host-visible shared memory
  -> one PCIe transfer
  -> GPU authenticates/decrypts into GPU-private memory
```

### 7.2 Proposed Path

The proposed path is:

```text
TD private memory
  -> CPU encrypts and writes through CXL.mem
  -> FPGA authenticates/decrypts
  -> FPGA re-encrypts for the GPU
  -> a second PCIe peer transfer
  -> GPU authenticates/decrypts
```

The proposal introduces an extra device traversal and retains two cryptographic boundaries. Its possible advantages are:

- Removal of shared host-DRAM allocation and staging.
- Reduced CPU copy work.
- Reduced host DRAM bandwidth consumption.
- Pipelined CXL ingress, authentication, re-encryption, and GPU egress.
- Better overlap across repeated or streaming transfers.
- Isolation of the translation mechanism in hardware.

The research question is therefore empirical:

> Under which transfer sizes, frequencies, and CPU/DRAM contention levels does removing host-memory staging outweigh the extra link traversal and FPGA crypto processing?

### 7.3 Existing Baseline Limitation

The local baseline document at `/home/5iri/cxl_baseline_benchmarks/benchmark.md` notes that its bare-metal and TDX cases use different host allocation methods, including ordinary `malloc` versus pinned `cudaMallocHost`. Those results are useful for bring-up but are not yet an apples-to-apples publication baseline.

## 8. Evaluation Methodology

### 8.1 Baselines

Compare against:

1. Bare-metal pinned-memory `cudaMemcpyAsync`.
2. TDX plus GPU confidential computing using the vendor-supported bounce-buffer path.
3. An optimized software baseline with pinned buffers, batching, double buffering, and overlapping crypto with DMA.
4. Raw CXL.mem transfer without cryptography.
5. CXL.mem with one FPGA crypto stage.
6. The complete `K_TF -> K_FG` translation pipeline.
7. A direct confidential device-assignment path using TDISP/IDE if supported on the evaluated future platform.

### 8.2 Microbenchmarks

Measure:

- Transfer sizes from 4 KiB through at least 1 GiB.
- One-way and bidirectional transfers.
- Streaming, bursty, and random record submission.
- Single and concurrent streams.
- Warm and cold cache or buffer conditions.
- Different record sizes and FIFO depths.
- Different CPU and host-DRAM contention levels.

Report:

- Median, p95, and p99 latency.
- Sustained and peak bandwidth.
- Effective application throughput.
- CPU cycles and utilization.
- Host DRAM read/write bandwidth.
- CXL and PCIe traffic counters.
- FPGA FIFO occupancy, stalls, and backpressure.
- Crypto-engine utilization.
- Energy per transferred byte.

### 8.3 Application Benchmarks

Suitable workloads include:

- Confidential LLM inference with frequent input, output, or activation movement.
- Model loading and secure weight transfer.
- KV-cache migration or disaggregated inference.
- Confidential analytics pipelines.
- Secure database or vector-search acceleration.
- Other accelerator pipelines with repeated high-value data exchange.

For LLM workloads, report:

- Time to first token.
- Inter-token latency.
- Tokens per second.
- Model-loading time.
- CPU utilization and memory bandwidth.
- Transfer time as a fraction of end-to-end latency.

The proposal is strongest for transfer-bound or host-memory-bandwidth-bound workloads. It is less likely to help large compute-bound kernels with infrequent transfers.

### 8.4 Security Evaluation

Inject:

- Ciphertext and tag corruption.
- Associated-data corruption.
- Replay, reorder, duplication, and omission.
- Partial cache-line and partial-record writes.
- Producer or consumer resets.
- Link errors and timeouts.
- Key expiry or revocation during transfer.
- Unauthorized BAR and mailbox accesses.

Success requires deterministic rejection, no unauthenticated plaintext release, correct zeroization, and a safe session restart.

## 9. Novel Contribution Beyond “Bifrost Plus CXL”

Bifrost removes redundant encryption and packet-processing costs from confidential-VM network I/O. Merely replacing PCIe staging with CXL would not provide enough intellectual separation.

The proposed work can make the following original contributions:

1. **Attestation-bound cipher-domain translation:** a hardware gateway that safely translates between independent CPU and GPU confidential-computing keys.
2. **Authenticated CXL.mem streaming protocol:** a record protocol with explicit credits, ordering, replay protection, nonce management, and auth-before-release.
3. **Composite session binding:** key derivation that binds the CPU TD, FPGA bitstream and firmware, GPU confidential state, direction, and epoch.
4. **FPGA prototype and decomposition:** measurements that isolate the benefit of removing shared host-DRAM staging from the cost of an additional link traversal and crypto stages.
5. **Workload crossover model:** a model predicting when transfer size, frequency, compute intensity, and DRAM pressure make the gateway better or worse than an optimized bounce buffer.

These mechanisms can generalize to DPUs, FPGAs, storage accelerators, and other devices that maintain separate confidential-computing domains.

## 10. Comparison with Alternatives

### GPUDirect RDMA

GPUDirect RDMA enables peer devices to access GPU memory efficiently, but it does not by itself establish a confidential channel, perform attestation, translate between encryption domains, or solve confidential-guest IOMMU restrictions.

### GPUDirect Storage

GPUDirect Storage optimizes storage-to-GPU data movement. It is relevant as an architectural comparison, but its storage path and security assumptions differ from a CPU-TD-to-GPU record stream.

### Software Pipelining and Batching

These are mandatory baselines, not competing ideas to omit. If batching, pinned memory, and overlapped encryption eliminate most of the measured overhead, the additional FPGA and CXL complexity may not be justified.

### Dedicated Crypto Accelerators

Intel QAT or DPU-based crypto may reduce CPU crypto cost, but may still require shared host-memory staging and introduce another trusted component. The evaluation should separate crypto acceleration from staging elimination.

### Direct GPU Decryption from Host Memory

This is likely the strongest alternative when supported. The research must show whether GPU access to host ciphertext is allowed under the selected TDX and GPU-CC configuration and whether it provides equivalent isolation without the FPGA translation gateway.

### PCIe 6.0

Higher PCIe bandwidth does not automatically remove host staging, trust-domain translation, or CPU copy overhead. It may nevertheless shift the crossover point enough to make the proposed design unattractive, so the performance model should include link bandwidth as a parameter.

## 11. Recommended First-Paper Scope

Limit the first implementation and evaluation to:

- One Intel TDX trust domain.
- One FPGA CXL endpoint.
- One NVIDIA GPU or Vortex consumer.
- CXL.mem ingress and CXL.io/PCIe egress.
- One-way, authenticated CPU-to-GPU streaming.
- A small number of fixed record sizes.
- A malicious host/VMM and other VMs in scope.

Explicitly exclude:

- CXL.cache-based CPU–GPU coherence.
- Multi-GPU, multi-socket, and multi-node scaling.
- CXL fabric pooling and complex switching.
- Physical attacks.
- Denial-of-service prevention.
- Access-pattern and traffic-volume confidentiality.
- Cache, coherency, and timing-channel mitigation.
- Full transient-execution analysis.
- Detailed production TCO claims without deployed hardware evidence.

All experimental reports should give exact versions for:

- Linux kernel.
- CPU microcode.
- Intel TDX module.
- QEMU and OVMF.
- NVIDIA driver and CUDA.
- GPU VBIOS and confidential-computing firmware.
- FPGA bitstream and RISC-V firmware.

Do not describe a version as merely “latest.”

## 12. Immediate Go/No-Go Milestones

The project should proceed through four hard gates:

### Gate 1: GPU Peer Read

Prove that the target GPU and confidential guest can directly read FPGA-backed memory without host staging.

### Gate 2: Authenticated Crypto Correctness

Implement and verify complete authenticated records, unique nonces, replay rejection, and auth-before-release.

### Gate 3: Protected Key Provisioning

Replace software-readable raw-key mailboxes with attested, wrapped, write-only key installation and reliable zeroization.

### Gate 4: Fair Performance Win

Beat an apples-to-apples, optimized vendor bounce-buffer implementation for at least one clearly characterized workload region.

Failure at any gate does not make the prototype useless, but it changes the paper:

- Failure at Gate 1 limits the work to an FPGA/Vortex prototype and architectural study.
- Failure at Gate 2 prevents credible security claims.
- Failure at Gate 3 limits the work to trusted-lab performance evaluation.
- Failure at Gate 4 makes the main contribution protocol or security architecture rather than performance.

## Conclusion

The project is promising if it is presented as a secure streaming and cipher-domain translation system rather than as coherent shared memory that eliminates encryption.

The strongest headline is:

> An attested CXL streaming crypto gateway eliminates shared host-memory staging for confidential CPU–accelerator transfers.

The paper becomes compelling when it proves:

1. A feasible protected GPU peer-access path.
2. Authenticated, replay-safe translation with no unauthenticated plaintext release.
3. Attested and non-readable key provisioning.
4. A measurable end-to-end benefit over a carefully optimized vendor baseline.

## References

- [Compute Express Link: introductory architecture overview](https://computeexpresslink.org/blog/introduction-to-compute-express-link-cxl-the-cpu-to-device-interconnect-breakthrough-2313/)
- [Intel Trust Domain Extensions documentation](https://www.intel.com/content/www/us/en/developer/tools/trust-domain-extensions/documentation.html)
- [Intel TDX security guidance for developers](https://www.intel.com/content/www/us/en/developer/articles/technical/software-security-guidance/best-practices/trusted-domain-security-guidance-for-developers.html)
- [NVIDIA H100 product specifications](https://www.nvidia.com/en-us/data-center/h100/)
- [NVIDIA Confidential Containers: limitations and restrictions](https://docs.nvidia.com/datacenter/cloud-native/confidential-containers/1.0.0/overview.html#limitations-and-restrictions)
- [NVIDIA Secure AI with Blackwell and Hopper GPUs](https://docs.nvidia.com/nvidia-secure-ai-with-blackwell-and-hopper-gpus-whitepaper.pdf)
- [AMD Instinct MI300 platform specifications](https://www.amd.com/en/products/accelerators/instinct/mi300/platform.html)
- [RISC-V privileged architecture: Physical Memory Protection](https://docs.riscv.org/reference/isa/priv/machine.html)
- [NIST SP 800-38D: Galois/Counter Mode](https://csrc.nist.gov/pubs/sp/800/38/d/final)
- [Bifrost: USENIX ATC 2023](https://www.usenix.org/conference/atc23/presentation/li-dingji)
- [Serialized Bridge: secure communication between confidential-computing domains](https://arxiv.org/abs/2606.23969)
