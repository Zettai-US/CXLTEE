# TD/GPU recovery and shared FPGA source preparation — 15 November 2026

**The complete physical authentication experiment has not passed.** This
record contains GPU controls and source-mapping prerequisites. No FPGA payload
access or GPU consumption of FPGA-produced records was requested in these steps.

## Recovery and GPU controls

The recovered TD boot ID is `60f0d3be-9e06-4365-a0ca-c9858b26f889`:
8 vCPUs, 16 GiB private working RAM, Secure Boot, GPU CC ON, and a separate
read-only 16 GiB physical FPGA DAX window. The GPU is
`GPU-f07ea2df-1b6f-9a02-b534-5090abf3c174`, running guest driver 590.48.01.

Fresh NVIDIA GPU attestation passed 14 required checks and three certificate
chains. Only then was GPU Ready enabled. Three 30-second ordinary encrypted
copy/compute controls passed 2,584, 2,557 and 2,546 rounds: **7,687 rounds**.
Each round copies 16 MiB in each direction and checks every returned word.
This control does not use FPGA-produced ciphertext.

An initial long-test preflight stopped because the host GPU power policy was
`auto`, although it had been set to `on` before VFIO binding. The driver,
override, FLR-only reset method and VM identity remained correct. Power was
set to `on` after binding without resetting the device. The subsequent bounded
load/idle test passed **31 cycles, 80,061 checked rounds, and 2,137.753 seconds**
(35 minutes 38 seconds). Every cycle checked VM identity, VFIO ownership,
FLR-only reset policy, power policy, guest CC state and guest kernel faults.
This is a bounded control result, not an indefinite stability guarantee.

The earlier RCU stall and unexpected ownership change remain historical
failures. This recovery does not establish their root cause.

## Firmware GPU-policy replay

The existing firmware C verifier also accepted this captured GPU report using
the checked-in NVIDIA root and 44-entry measurement policy, the independently
recorded request nonce, and the capture's validation time. The driver claim
was `590.48.01`. Wrong-nonce, corrupted-report and altered-golden controls
rejected at their respective nonce, signature and RIM stages.

This is an offline CPU replay under ASan/UBSan, with an uninstrumented BearSSL
archive. It does not execute FPGA firmware or establish a new live session.
The report has 64 measurement blocks; the policy selects 44 of them. The
result explicitly lists the unselected indices. This acceptance does not add
a per-device identity allowlist or replace the separate NVIDIA revocation
and attestation checks.

`firmware-gpu-replay/evidence.h` contains only the public captured report,
certificate chain and expected nonce. `verify.c` is the replay harness;
`manifest.json` records the input and verifier-source hashes. Reproduce with:

```sh
sh docs/evidence/tdx-shared-source-20261115/firmware-gpu-replay/replay.sh
```

## Mapping diagnosis and candidate

The original QEMU maps the complete DAX VMA into the expected guest BAR, but
its trace contains no IOMMU mapping for that source. Read-only inspection of
QEMU management structs found a private guest backing and attribute/discard
manager on the external source. No guest private RAM contents or FPGA payload
were read by that inspection.

The [isolated QEMU patch](../../../tools/qemu-shared-source/README.md) removes
that private alias only for an explicitly selected read-only shared device
source. It rejects using the source as system RAM and retains ordinary TDX
RAM defaults. Seven TCG configuration checks passed.

A separate 2-vCPU, 4-GiB Secure Boot TD booted with the candidate binary,
boot ID `68b23f53-425a-4ec4-b1cd-76c9e4655d39`. Its observed state was:

| Backend | Private guest backing | Attribute/discard manager |
|---|---:|---:|
| FPGA source, read-only 16 GiB | Absent (`guest_memfd=-1`) | Absent |
| TD working RAM, 4 GiB | Present | Present |

The source BAR was `0x4000000000–0x43ffffffff`. It backed the same physical
`dax6.0 -> region6 -> decoder7.0 -> mem0 -> 0000:3b:00.0` region, with
HPA base `0xc1f80000000`. This small TD had no GPU and shut down cleanly after
metadata collection.

An isolated IOAS accepted both file-backed and virtual-address read-only
2-MiB mappings of the DAX device. That IOAS had no attached device, so this
is an API preflight and does not prove GPU DMA reachability.

## Combined GPU mapping failure and correction

The first combined candidate exited during boot. It attempted a read-only
16 GiB `IOMMU_IOAS_MAP_FILE` at `0x6400000000`, but the kernel returned
`EINVAL`. QEMU's file mapping path expects a memfd; this backing is a DAX
character device. The earlier IOAS-only preflight did not exercise pinning
into a hardware page table.

With the GPU idle and the operation locks held, a new preflight allocated a
GPU-compatible hardware page table without attaching a device or submitting
DMA. Mapping 2 MiB through the DAX descriptor again returned `EINVAL`;
mapping the same read-only DAX VMA succeeded. The retained C source and result
are `hardware-page-table-preflight.c` and `.json`. This case-specific program
was run only after host/GPU identity and exclusive ownership checks.

The revised QEMU option maps its explicitly selected source through that
VMA. It rechecks shared/read-only state and absence of private backing.
Other backends keep their mapping behavior, and mapping errors remain errors.
The first binary and failed boot logs are retained. The retry worker also
handles a QEMU exit after daemon startup, which the first worker's automatic
fallback did not cover.

## Combined candidate result

The revised candidate booted an 8-vCPU, 16-GiB Secure Boot TD, boot ID
`ad8e8fba-a503-46d4-b609-6bafaf69df11`. Fresh GPU attestation again passed
14 required checks and three certificate chains before Ready was enabled.
Three 30-second controls passed **2,550 + 2,542 + 2,573 = 7,665 rounds**.

The bounded metadata/trace observation at 22:48:11 UTC matched:

| Layer | Observed mapping |
|---|---|
| Physical backing | `dax6.0`, 16 GiB, HPA `0xc1f80000000`, FPGA `0000:3b:00.0` |
| QEMU source VMA | `0x724b02e00000`, complete read-only/shared extent |
| Guest PCI source BAR 2 | `0x6400000000–0x67ffffffff` |
| GPU IOMMU mapping | Same guest range, same host VMA, read-only, return 0 |
| GPU attachment | `0000:8a:00.0`, IOAS 2 through HWPT 3 on iommufd 46 |
| TD working RAM | Separate private `guest_memfd` and attribute/discard manager retained |

The trace includes six successful source maps and five unmaps during
boot/initialization; the source is mapped at the captured prefix's end.
That observation does not prove mapping retention through a future native
operation. `mapping-result.json` binds the topology, QMP, QEMU metadata,
attestation/control summary and exact trace-prefix hash. Full logs remain
on the host. The candidate's 90-second controls are separate from the
35-minute stability run on the preceding QEMU configuration.

**No GPU source DMA or authentication of FPGA-produced records was submitted.**
The result establishes the observed physical-source IOMMU mapping prerequisite.

A guest PCI configuration re-registration probe was denied by Secure Boot
lockdown. `setpci` printed EPERM while returning zero; command-register
readback remained `0003`. The result is recorded as blocked, and no region
re-registration occurred. Lockdown was not disabled.

## Remaining qualification and retained state

The revised candidate TD remains running with the GPU and read-only physical
source attached. The operation worker retains both locks while it owns the VM.

FPGA firmware deployment, laboratory authorization, native RM integration,
key/IV ownership and drain still gate the complete experiment. Valid,
tamper, replay, stale-generation and recovery cases remain unrun on the
physical producer path. Intel production TD attestation is unavailable;
the approved laboratory trust profile is not an Intel attestation result.

The FPGA image, CXL region and FPGA payload remain unchanged. The original
FEMU VM and paused GPU jobs remain stopped; the per-boot NVIDIA autoload
guard remains installed while the GPU belongs to the test TD. Remove that
guard before restoring host NVIDIA ownership, then restore the original
polling service. No host cold boot or permanent fuse write was performed.

Remote artifacts:

- `/root/cxltee-gpu-source-recovery-20261115`
- `/root/cxltee-qemu-shared-source-20261115`
- `/root/cxltee-gpu-shared-source-live-20261115`
- `/root/cxltee-gpu-shared-source-hva-20261115`

`capture-manifest.json` and `continuation-manifest.json` record remote paths
and SHA-256 hashes of copied evidence. `SHA256SUMS` covers this local bundle,
including the replay subdirectory. Full operation and trace logs remain in
those remote directories.
