# Alternate-stack correction and recovery checkpoint

Status at 2026-10-10 08:12 UTC (13:42 IST): **BLOCKED before P1**.

The correction is implemented and installed. The GPU-accepted software-producer
experiment remains **NOT_RUN** for this corrected driver, not a transfer failure
or a compatibility pass.

## Correction and verification

The wrapper requires a non-NULL RM stack only when the pinned native
`rm_is_altstack_in_use()` capability requires one. Context/buffer validation,
TDX/CC checks, nonce freshness/accounting and quarantine remain unchanged.

- NVIDIA 595.91.07 upstream commit: `9f087a6d4e86d85acc0ce1d354d6276fe5047b29`.
- Complete patch SHA-256: `042bc8ae86c31ec31e2a9872be125046d33eb89e4caac5b4ee0605419f6d0c46`.
- Prior red/green regression and independent review are preserved in the run
  directory. Fresh host and recovery-TD runs passed all 135 C case executions
  across the synthetic suites/profiles plus five Python launcher tests.
- Matching GCC-13 build for guest kernel `6.8.0-106-generic` passed. Compiler
  executable-name and missing-vmlinux/BTF warnings remain, not build errors.
- All five modules were signed using the existing guest-only development key,
  installed, and their installed content compared against the signed artifacts.
  Initramfs was updated and the GPU-free recovery TD shut down normally.
- Clean recovery image passed `qemu-img check`; the GPU test uses a new child.
  The old stalled guest and interrupted installation evidence were preserved.

## Live identity

| Property | Verified value |
|---|---|
| Host kernel / boot | `7.0.0-38-generic` / `2b041ee5-3285-4181-bbf1-b472426fef56` |
| Host TDX | Module initialized; KVM VM-type mask `0x23` includes TDX |
| GPU ownership | `0000:8a:00.0`, `vfio-pci`, sole member of IOMMU group 34 |
| GPU test QEMU | PID `40526`, start `2026-10-10 08:09:51 UTC`, name `cxlcc-p1-altstack-test-20261010` |
| Test guest boot | `d8fae3df-f94f-4c1b-9812-a84b6c5e2429` |
| Guest kernel / protection | `6.8.0-106-generic`, TDX, Secure Boot, integrity lockdown |
| Guest GPU PCI | `0000:01:00.0`, `10de:2bb5`, bound to `nvidia` |
| Loaded core srcversion | `A95C75C6F2FE12358DDCCF8` |
| Loaded UVM srcversion | `9F25F47F7A9D531D90A72A6` |
| Signed core SHA-256 | `8e333717590469b5604929e0c2418a160cf05a9c91942dc30bb0155b1b59a9d0` |
| Signed UVM SHA-256 | `c14a55e3db3e9d66c7b084dec437d9301c0cf9355a23877d513910c22eca224e` |
| Initramfs SHA-256 | `3274cfe3c99230b64bb06dfeb6d7cfc05504c001515df31fe3d439e802a3d6c1` |

The UVM module did not auto-load; after checking its signature and hash, it was
loaded explicitly inside the test TD. Its test parameters are `Y` and `1`.
Both loaded srcversions match the installed files. The first incomplete identity
check and subsequent successful module checks are preserved separately.

VFIO's global DMA-entry limit was restored to 65535 after creating the container
with a 4194304-entry budget. Unsafe interrupts and no-IOMMU mode remain disabled.
The previously observed QEMU theoretical mapping-capacity warning and GRUB policy
message repeat; the signed guest nevertheless boots. No isolation bypass was used.
The saved GRUB default already pointed to 7.0.0-38 at reconnect and was not changed
during this continuation.

## Blocker and next checkpoint

Native RM fails before P1:

```text
GPU confidential compute capability is not enabled.
RmInitAdapter failed! (0x22:0x3f:894)
```

The pinned `conf_compute.c` emits that message when the guest OS requires CC,
the GPU hardware CC/protected-PCIe enable predicates are false, and the GPU is
CC-capable. PCI passthrough succeeded; NVML instead reports no devices. The
read-only launcher preflight exited 2 with `status: BLOCKED` and
`hardware_test: NOT_RUN`. NVML CC/Ready fields are unavailable, so this is a
native-driver report of disabled hardware CC, not a successful NVML mode query.

Fresh GPU UUID/firmware measurements and attestation have not been established.
No Ready setting, P1 ioctl, P1 IV reservation, CE test submission, key export,
or fault-injection test occurred. Normal driver initialization is not P1 work.

Per the live-system checkpoint, no CC mode change, manual reset, or further
rebind was attempted after this blocker. The test TD remains running pending
direction. Recovery requires explicit approval to shut down this test TD,
qualify/restore the intended GPU CC mode with any required device reset, then
boot fresh state and repeat admission. Do not bypass the CC gate or repeat a
transfer whose state is uncertain.

Evidence root:
[/root/tdx/guest-tools/image/cxlcc-p1-altstack-20261010.EVnRTb](/root/tdx/guest-tools/image/cxlcc-p1-altstack-20261010.EVnRTb)

Key records: `review.json`, `red.log`, `recovery/build.log`,
`recovery/install.log`, `recovery/installed-identity.log`,
`test/boot-identity.log`, `test/uvm-setup.log`, `test/gpu-init-failure.log`,
`test/preflight.json`, `test/host-identity.log`, and `test/result.json`.

No FPGA, CXL OFFLOAD/DIRECT, production rekey, tamper rejection, or P5 receipt
qualification is claimed.
