# Snapshot diagnostics and VFIO launch checkpoint

**Diagnostic source/build/install passed; live diagnostic NOT_RUN.** The
replacement TD failed before guest boot. This is a host VFIO group-open blocker,
not a GPU ciphertext rejection or compatibility result. The original native
snapshot predicate behind `NV_ERR_INVALID_ARGUMENT` remains unknown.

The artifact name follows the October 10 run label. Launch failed at
**2026-10-09 19:12:57 UTC** (October 10, 00:42:57 IST).

## Implementation and verification

Parent: `cxltee`, `431eafbe6bf4a74a4014393971272096e70f5833`.
NVIDIA 595.91.07 base: `9f087a6d4e86d85acc0ce1d354d6276fe5047b29`.
Full patch SHA-256:
`7db4905cc1e6ce4f1b7807bf78455be33e9c7369d9ff46dc369ee74ec0fda4d0`.

Relative to the previous Blackwell correction, only
`nvUvmInterfaceCxlccPrepareH2d` and `nvGpuOpsCxlccPrepareH2d` changed in the
driver. Twenty fixed rejection labels cover eight wrapper and twelve RM
branches. No keys, nonces, plaintext, private addresses or context dumps are
logged. Validation order, statuses, output clearing, IV freshness, accounting,
generation and quarantine are unchanged. No ioctl ABI change.

- New tests failed on the original unlabeled rejection, then passed after the
  diagnostic-only change.
- 50 existing C cases plus 22 TDX-enabled and 15 TDX-disabled diagnostic case
  executions passed on host, clean patch reproduction and guest. Some RM cases
  repeat across profiles; 87 executions are not 87 distinct behaviors.
- Five Python launcher tests passed on host and guest. Final host reruns and
  the isolated driver whitespace check also passed.
- Independent source review found no blockers. Combined-fault precedence was
  source-reviewed, not separately tested. Kernel/logger forwarding is synthetic
  in the harness; RM log visibility depends on existing filtering.
- Matching modules built for guest kernel `6.8.0-106-generic` with GCC 13 and
  the qualified return-thunk flag. Compiler-name and unavailable-BTF warnings
  remain; no compilation errors or objtool diagnostics.
- Five modules were signed with the existing guest development key, installed
  with backups, and initramfs regenerated. The private signing key was not
  exported. This is not a production deployment.

Signed `nvidia.ko` SHA-256:
`abbda51bd4bbb875d2d8552b24da595cdae99f02a647ef0bbdff3eac87862272`.
Signed `nvidia-uvm.ko` SHA-256 (unchanged by diagnostics):
`c14a55e3db3e9d66c7b084dec437d9301c0cf9355a23877d513910c22eca224e`.
Initramfs SHA-256:
`14ffeae84928734dc4594a33916d2ee3f9cad62520ccf21d39841459712ca152`.
The new diagnostic module has **not** been observed loaded.

## Recovery and launch failure

After sync and normal guest shutdown reached its final stage, the old CUDA
helper still prevented exit. Host boot, exact QEMU PID 249840, start time and
QMP name were checked before QMP `quit`. Only that disposable VM was terminated.
A new child qcow2 preserves the previous Blackwell-run disk as its backing file.

The single replacement launch reported:

```text
qemu-system-x86_64: -device vfio-pci,host=0000:8a:00.0,bus=gpuport,addr=0x0: vfio 0000:8a:00.0: Could not open '/dev/vfio/34': Device or resource busy
```

At the 19:15-19:17 UTC read-only checkpoint, no QEMU remained, SSH port 10022
was closed, and serial output was empty. `fuser`, `lsof` and a `/proc/*/fd` scan
found no visible VFIO owner. GPU `0000:8a:00.0` remained bound to `vfio-pci`,
alone in group 34. No D-state task or surviving per-VM KVM debug directory was
found. Scoped kernel logs did not explain the cleanup failure.

Host boot remained `563e0226-289d-4335-b1fd-2f43164c8725`, the VFIO mapping
limit was restored to 65535, and both unsafe VFIO parameters remained N.
Installed kernel image and local source package both report `7.0.0-38.38`.
In local `drivers/vfio/group.c`, `vfio_group_fops_open` returns EBUSY for
`cdev_device_open_cnt` or `opened_file`. This narrows possible rejection paths,
but does not establish the live predicate, retained owner, or a kernel leak.

**Current state: TD down; diagnostic installation retained on the disk chain.**
No launch retry, manual reset, rebind, host reboot or policy change followed the
blocker. Fresh guest admission, GPU attestation and P1 were not run. Prior CC
and attestation results remain historical. No new GPU acceptance, exact retry,
tamper rejection, FPGA, CXL, OFFLOAD or DIRECT evidence exists.

## Evidence and checkpoint

Run root: `/root/tdx/guest-tools/image/cxlcc-p1-diagnostics-20261010.zvklZC`.

- [Result](/root/tdx/guest-tools/image/cxlcc-p1-diagnostics-20261010.zvklZC/result.json)
- [Launch error](/root/tdx/guest-tools/image/cxlcc-p1-diagnostics-20261010.zvklZC/test/qemu.log)
- [Guest build](/root/tdx/guest-tools/image/cxlcc-p1-diagnostics-20261010.zvklZC/guest-build/build.log)
- [Installation](/root/tdx/guest-tools/image/cxlcc-p1-diagnostics-20261010.zvklZC/install.log)
- [Independent review](/root/tdx/guest-tools/image/cxlcc-p1-diagnostics-20261010.zvklZC/review.md)

Pause at the unexpected-live-blocker checkpoint. Further read-only VFIO
reference/teardown diagnosis is possible; material recovery requires an explicit
decision. The host is on a one-time TDX-capable kernel boot, so rebooting is
particularly consequential. Preserve the failed evidence and backing chain;
do not weaken isolation to obtain a result.
