# CXLTEE TDX VFIO Bring-Up Design

## Goal

Launch one Intel TDX trust-domain VM with both IA-780I endpoint functions,
`0000:15:00.0` and `0000:15:00.1`, assigned through VFIO/IOMMUFD, then prove
inside the guest that it is a TD and that both `8086:0ddb` functions enumerate.

This is a controlled first bring-up. It does not claim PCIe IDE, TDISP, TDX
Connect, or standards-compliant confidential I/O.

## Current Host Contract

- Host kernel: `7.0.0-30-generic`, booted with `intel_iommu=on`, `iommu=pt`,
  and `kvm_intel.tdx=1`.
- Host TDX initialization reports an enabled private KeyID range.
- QEMU `/usr/local/bin/qemu-system-x86_64` exposes the `tdx-guest` object.
- TDVF firmware is `/usr/share/ovmf/OVMF.fd`.
- Base guest image is
  `/root/tdx/guest-tools/image/tdx-guest-ubuntu-24.04-generic.qcow2`.
- PF0 `0000:15:00.0` is isolated in IOMMU group 61; PF1
  `0000:15:00.1` is isolated in group 62. The upstream bridge is in a
  different group and is not assigned.
- Both functions identify as `8086:0ddb` and are currently unbound.
- The active endpoint image advertises the secure VFIO-only contract and does
  not expose host CXL.mem.

All values above are preflight expectations, not remembered constants to use
without revalidation.

## Implementation

Add `scripts/launch_cxl_secured_td.sh` as the single entry point. The launcher
uses explicit defaults for this host but validates every live object before
mutation.

The launcher has four phases:

1. **Preflight:** verify root privileges, both exact BDF identities, distinct
   single-device IOMMU groups, TDX host state, QEMU/TDVF/base-image presence,
   an unused SSH port, sufficient memory, and no already-running launch owned
   by this script.
2. **Prepare:** load `vfio-pci`, bind both functions through the existing
   `scripts/bind_cxl_secured_vfio.sh` with explicit BDF arguments, and create a
   disposable qcow2 overlay under `/tmp` without modifying the base image.
3. **Launch:** start an 8-vCPU, 16-GiB Q35 TD using private RAM, TDVF,
   user-mode networking, a unique PID/log path, one IOMMUFD backend, one PCIe
   root port, and both physical functions at the same multifunction guest
   slot.
4. **Prove:** require a live QEMU PID, wait conditionally for SSH, verify TDX
   from inside the guest, and require exactly two guest PCI functions with ID
   `8086:0ddb`.

The launcher supports `start`, `status`, and `stop`. `status` is read-only.
`stop` terminates only the PID recorded by this launcher, waits for exit,
clears `driver_override` for the two exact BDFs, reprobes them, and reports the
result. It does not remove shared VFIO or CXL modules.

## QEMU Topology

The TD uses:

- `-object tdx-guest,id=tdx` with the existing quote-generation vsock;
- `-machine q35,kernel_irqchip=split,confidential-guest-support=tdx`;
- a 16-GiB `memory-backend-ram`;
- `/usr/share/ovmf/OVMF.fd`;
- a qcow2 overlay backed by the existing prepared Ubuntu image;
- user networking with host TCP port 10022 forwarded to guest SSH port 22;
- one `iommufd` object;
- one multifunction PCIe root port; and
- PF0/PF1 presented together as guest functions 0 and 1.

The launcher uses `/usr/local/bin/qemu-system-x86_64` explicitly so it cannot
silently select a different QEMU build.

## Failure and Rollback

No binding occurs until all read-only preflight checks pass. After binding,
any failure before successful QEMU launch triggers rollback: terminate only
the launcher-owned QEMU process if present, clear the two exact
`driver_override` values, reprobe both BDFs, and preserve the log for diagnosis.

After a successful launch, failure of guest SSH or guest proof stops the VM
and performs the same binding rollback. The qcow2 overlay is retained for
diagnosis unless the operator explicitly requests cleanup.

The launcher refuses to act if a recorded PID belongs to a different process,
if either IOMMU group contains an unexpected device, if either endpoint
identity differs, or if the requested host port is already in use.

## Verification

Offline tests exercise the launcher's source contract and a fixture-backed
preflight/rollback path without touching sysfs. Live completion requires all
of the following from one run:

1. PF0 and PF1 are bound to `vfio-pci` and `/dev/vfio/61` plus
   `/dev/vfio/62` exist.
2. QEMU remains alive after device realization.
3. SSH reaches the prepared guest through the selected forwarded port.
4. Guest evidence identifies a TDX guest.
5. Guest `lspci` reports exactly two `8086:0ddb` functions.
6. The host log contains no VFIO, IOMMUFD, KVM, or QEMU fatal error for the
   launch.

If guest credentials or SSH configuration prevent step 3, the console log and
QEMU process state are retained as partial evidence, but bring-up is not
declared complete.

## Security Boundary

TDX protects TD-private CPU memory from the host VMM. Standard VFIO assignment
does not by itself authenticate the FPGA, protect PCIe traffic, or establish
IDE/TDISP. The host still controls device assignment and emulated platform
construction. This bring-up therefore validates functionality and the intended
software ownership boundary only.
