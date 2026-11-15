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
set to `on` after binding without resetting the device, and a new bounded
35-minute load/idle test was started. Its final result will be recorded
separately; the initial three controls do not establish long-term stability.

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

A guest PCI configuration re-registration probe was denied by Secure Boot
lockdown. `setpci` printed EPERM while returning zero; command-register
readback remained `0003`. The result is recorded as blocked, and no region
re-registration occurred. Lockdown was not disabled.

## Remaining qualification and retained state

The combined candidate TD/GPU test is queued after a successful baseline
stability run. It must confirm the actual GPU IOMMU mapping and repeat fresh
GPU attestation and controls. A launch failure retains its logs and falls
back to the prior QEMU configuration, subject to unchanged device ownership.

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

`capture-manifest.json` records the remote path and SHA-256 of each copied
evidence file. Full operation and trace logs remain in those remote directories.
