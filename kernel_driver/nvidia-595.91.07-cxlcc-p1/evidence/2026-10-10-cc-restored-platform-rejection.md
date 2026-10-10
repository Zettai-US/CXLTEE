# CC restoration and P1 platform rejection

Status at 2026-10-10 09:59 UTC: **UNQUALIFIED_FAILURE before CE data submission**.
GPU CC restoration, fresh TD boot, and development GPU admission succeeded.
The corrected alternate-stack wrapper no longer blocks P1. The next rejection
is the project's RM platform predicate; no alternative-producer ciphertext
has yet been accepted by the GPU.

## Recovery and admission

The user authorized continuing recovery after the previous disposable TD
stalled. Its exact QEMU process was stopped through QMP at 09:49 UTC, with its
disk preserved. NVIDIA GPU Tools `v2025.11.21o`, commit
`6495b91c33a5e9f7fdd969c8daf7887b61b0a3f3`, confirmed CC off, enabled CC on
`0000:8a:00.0`, and completed the required device reset at 09:50:17 UTC.
A separate query confirmed CC on and DevTools off. No host reboot, IOMMU
bypass, arbitrary physical-address mapping, or FPGA change was performed.

A new child of the checked clean recovery image booted with the corrected
signed driver. The host remains `7.0.0-38-generic`, boot
`2b041ee5-3285-4181-bbf1-b472426fef56`. The guest is
`6.8.0-106-generic`, boot `37e63a4d-dab0-45dc-b068-6dc85b7f9ec1`, with
TDX, Secure Boot, and integrity lockdown. QEMU PID `116917`, started
09:50:54 UTC, is named `cxlcc-p1-cc-restored-20261010`.

The GPU is RTX PRO 6000 Blackwell Server Edition, UUID
`GPU-f07ea2df-1b6f-9a02-b534-5090abf3c174`, driver/GSP `595.91.07`,
VBIOS `98.02.8D.00.01`. Fresh GPU attestation passed all 14 required checks
and three certificate chains before Ready was enabled. NVML reported
CC ON, multi-GPU mode None, and CPU capability INTEL TDX. This is development
GPU admission, not production TD/workload quote policy or FPGA delegation.

Complete project patch SHA-256:
`042bc8ae86c31ec31e2a9872be125046d33eb89e4caac5b4ee0605419f6d0c46`.
Loaded core/UVM srcversions remain `A95C75C6F2FE12358DDCCF8` and
`9F25F47F7A9D531D90A72A6`; signed module identities are unchanged from the
[alternate-stack recovery checkpoint](2026-10-10-altstack-recovery.md).

## Actual P1 result

One invocation requested the positive transfer followed by a cached retry:

```text
p1_probe.py --run --request-id 1 --repeat 2
```

Only the first result was emitted; the runner stopped after its failure:

```text
verified=0 stage=6 reservations=1 submissions=0 rmStatus=86
CXLCC_P1_REJECT rm:platform
```

Status 86 is `NV_ERR_NOT_SUPPORTED` (`0x56`). The rejection occurs before
snapshot freshness consumption, accounting, key export, software encryption,
and CE data submission. The native IV had already been reserved, so the lease
was quarantined and UVM entered global fatal state. No same-lease retry was
attempted. The Python main thread became a zombie while its CUDA helper
remained runnable; emitted JSON is available, but no clean process exit was
observed. The test TD remains running at this checkpoint and must not be reused
for another P1 attempt.

## Source diagnosis and required checkpoint

The pinned NVIDIA source explains the single-GPU mismatch:

- `gpuIsMultiGpuNvleEnabledInHw_GB100` in
  `src/nvidia/src/kernel/gpu/arch/blackwell/kern_gpu_gb100.c:1166` returns true
  when CC is enabled in a non-MODS build, even without a second GPU or a
  hardware NVLE-mode bit. `generated/rmconfig.h:313` selects non-MODS, and
  `generated/g_gpu_nvoc.c:2374` maps GB202 to that implementation.
- That value populates `ccCaps.bMultiGpuNvleModeEnabled` through
  `conf_compute.c:121`, `gpu.c:6046`, and `gpu_mgr.c:154`.
- Native `confComputeApiCtrlCmdSystemGetCapabilities_IMPL` in
  `conf_compute_api.c:147` reports NVLE multi-GPU mode only if the flag is set
  **and** more than one GPU is attached.
- The project's `cxlccPlatformAllowsH2d` in `nv_gpu_ops.c:11879` instead
  rejects the internal flag unconditionally. Existing snapshot tests replace
  this helper with a Boolean seam, so they do not exercise this distinction.

A fresh host rerun of the unchanged suites passed all 135 C case executions
across profiles and five Python launcher tests (`source-tests.log` and
`launcher-tests.log`). This passing result does not cover the real platform
predicate or establish GPU interoperability.

This is a source-grounded explanation consistent with the live NVML and
rejection evidence, not a direct dump of internal live RM state. No platform
predicate correction has been applied. The proposed correction must enforce
exactly one attached GPU while preserving CC/HCC, DevTools-off, and
protected-PCIe exclusions; it must not simply delete the safety gate. Native
locking/lifetime, real-helper regression tests, review, matching guest build,
and fresh-state admission are required before another live attempt. Approval
for that correction and fresh-TD recovery was requested at this checkpoint.

Independent read-only review corroborated the diagnosis and identified a
topology-locking requirement. P1 currently owns the CSL context lock; native
RM API/GPU locks precede it in the lock hierarchy. The correction must not
acquire those locks underneath CSL or traverse GPU objects without their
lifetime protection. A scalar attached-GPU count is conservative relative to
the initialized-GPU query but does not serialize topology changes. An explicit
fixed-topology experiment boundary or synchronized admission/lifetime is
required. The review is recorded in `platform-review.json`; it is not approval
of an implemented fix or evidence of a hardware pass.

## Evidence and remaining limits

Evidence root:
[/root/tdx/guest-tools/image/cxlcc-p1-cc-restore-20261010.Wa7jVc](/root/tdx/guest-tools/image/cxlcc-p1-cc-restore-20261010.Wa7jVc)

Key records are `qmp-quit.log`, `cc-before.log`, `cc-enable-reset.log`,
`cc-after.log`, `test/boot-identity.log`, `test/guest-identity.log`,
`test/admission.log`, `test/attestation/`, `test/p1-result.json`,
`test/failure-diagnostics.log`, and `test/result.json`. Earlier evidence is
preserved, including the separate CC-off checkpoint and closed test disk.

No GPU-accepted alternative-producer record, live cached retry, GPU tamper
rejection, production rekey, FPGA integration, CXL OFFLOAD/DIRECT, P5 receipt,
or production delegation is established by this result.
