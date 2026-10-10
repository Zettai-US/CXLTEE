# Positive native software producer compatibility pass

**PASS at 2026-10-10 11:07 UTC.** A separate Linux AES-GCM producer inside a
TDX guest generated one 4096-byte record that the GPU's existing confidential
copy engine accepted. Native confidential readback authenticated successfully
and matched all 4096 private random expected bytes. The exact retry returned
the cached result without another H2D reservation or data submission. The
runner exited cleanly with status 0.

This is the bounded positive P1 compatibility experiment on ordinary shared
DMA memory. It is not completion of all P1 negative tests or the FPGA/CXL
system. No external FPGA produced this record.

## Live result

One invocation of `p1_probe.py --run --request-id 1 --repeat 2` produced two
identical records:

```json
{"request_id": 1, "fault": 0, "verified": 1, "stage": 5,
 "reservations": 1, "submissions": 1, "rmStatus": 0}
```

Stage 5 is VERIFIED. The counters refer to the tested H2D data record; native
command encryption and confidential D2H verification have their own operations
and counters. Verification is an authenticated full readback, not a shared
completion flag and not the proposed P5 GPU HMAC receipt.

Post-test checks found CC ON/Ready, GPU recovery action None, one GPU, no new
Xid/fatal diagnostic, and no leftover Python runner. At that 11:07 UTC check,
the test TD remained running and responsive. No further test ioctl or fault
injection was issued. A later 13:08 UTC check found the guest stalled; see
[the follow-up evidence](2026-10-10-followup-guest-stall.json). That later
failure blocks additional tests and long-running stability qualification;
it does not change the recorded positive transfer result.

## Platform and admission

| Property | Verified value |
|---|---|
| Host kernel | `7.0.0-38-generic` |
| Host boot | `2b041ee5-3285-4181-bbf1-b472426fef56` |
| Guest kernel | `6.8.0-106-generic` |
| Fresh guest boot | `f730d01a-ece1-4595-b5e6-2f4e4411c506` |
| Guest protection | TDX, Secure Boot, integrity lockdown |
| GPU | RTX PRO 6000 Blackwell Server Edition / GB202 |
| GPU UUID | `GPU-f07ea2df-1b6f-9a02-b534-5090abf3c174` |
| Host / guest BDF | `0000:8a:00.0` / `0000:01:00.0` |
| Driver and GSP | `595.91.07` |
| VBIOS | `98.02.8D.00.01` |
| GPU mode | CC ON, DevTools off, multi-GPU None |
| Test QEMU | PID 174659, start 11:05:45 UTC, `cxlcc-p1-single-gpu-test-20261010` |

Fresh GPU attestation passed all 14 required checks and three certificate
chains before Ready was enabled. Challenge:
`f10380b8004d44d617793a3bef56a0b73e1002f05320dc349c36418b2cbf65a5`.
This is development GPU admission. Production TD quote/workload policy,
authorization grants, and external-device key delegation are not established.

The GPU root port was launched with `hotplug=off`; the guest reported
`HotPlug- Surprise-`. No topology change occurred during this experiment.
The global VFIO mapping limit was restored to 65535 after allocating the
existing 4194304-entry container budget. Unsafe interrupts and no-IOMMU mode
remained disabled. There was no host reboot, manual GPU reset, CC setting
change, or FPGA programming during this correction run. VFIO may perform its
normal device lifecycle operations on assignment and teardown.

## Correction and verification

The previous [platform rejection](2026-10-10-cc-restored-platform-rejection.md)
was caused by the project treating Blackwell's internal NVLE flag as proof of
multiple GPUs. The corrected predicate requires exactly one **attached** GPU,
HCC capability and CC enabled, and excludes APM, DevTools, and protected PCIe.
It does not change NVIDIA's NVLE state or native cryptography.

The helper reads scalar manager state without walking GPU objects or taking
RM locks under CSL. This is explicitly a fixed-topology experiment; the check
does not serialize hotplug/reconfiguration and is not general dynamic-topology
admission. A broader deployment needs a separately qualified lifetime design.

The harness now executes the real helper and native capability declaration
instead of replacing the helper with a Boolean. The new singleton/NVLE case
failed against the old driver before the correction. All 207 C case executions
under ASan/UBSan and five Python launcher tests then passed on the host and
GPU-free build TD. Of those C executions, 72 cover the real predicate through
RM and UVM across topology/capability inputs and accounting modes. GPU manager
inputs remain synthetic; initialization/lifetime distinctions are source-reviewed.
Independent review reported no actionable findings for the bounded experiment.

The one-file correction was built with GCC-13 against the guest kernel, signed
using the existing guest-only development key, installed with hash readback,
and followed by initramfs update and clean build-TD shutdown. The closed image
passed `qemu-img check`; the live test used a new child. Loaded GNU build IDs
matched the signed artifacts. Core `srcversion` did not change with this RM-only
edit, so it was not used alone as proof of the corrected loaded binary.

The build emitted the compiler executable-name warning and skipped BTF because
vmlinux was unavailable; it completed with correct vermagic and no build error.

## Artifact identity and evidence

| Artifact | SHA-256 or build ID |
|---|---|
| Pinned upstream commit | `9f087a6d4e86d85acc0ce1d354d6276fe5047b29` |
| Full project patch SHA-256 | `067bc6a562d8c21c02b35a06b0b48634735382300fa2f67f70224dfa0ed4a5be` |
| One-file delta SHA-256 | `9ec06cb661f4a8a2448ed257db46f16535082d2a787b9487408f32b2ddb6a49f` |
| Signed core SHA-256 | `449aa9df60766348ed7dca352c6cbe418fc4372e1618eb4aaf2bf204929024c6` |
| Signed UVM SHA-256 | `c14a55e3db3e9d66c7b084dec437d9301c0cf9355a23877d513910c22eca224e` |
| Loaded core build ID | `ed27b985f72430b6af403a1b8ece11f2476fec8d` |
| Loaded UVM build ID | `a1193e7574ed078a1719e4194ea9b95aff840ad8` |
| Initramfs SHA-256 | `9a3d4fb22dd8a9468994fec3a368ea525debfa7a7340b6fe87f7e1b314d5009d` |
| Raw P1 JSON SHA-256 | `bae69fffd3e83650baf443494095083a32135558eb45cf533bb08cccd55e2317` |

Evidence root:
[/root/tdx/guest-tools/image/cxlcc-p1-single-gpu-20261010.LzZ27N](/root/tdx/guest-tools/image/cxlcc-p1-single-gpu-20261010.LzZ27N)

Key files: `baseline.log`, `red.log`, `green.log`, `review.json`,
`recovery/build.log`, `recovery/install.log`, `recovery/installed-identity.log`,
`test/guest-identity.log`, `test/admission.log`, `test/attestation/`,
`test/p1-result.json`, `test/post-test.log`, and `test/result.json`.
The guest and host raw P1 JSON hashes match. The generated patch also applied
cleanly to a fresh index of the pinned upstream source.

Previous failed guests, disk chains, logs, and patches remain preserved.
The implementation remains on isolated branch `codex/cxlcc-p1-single-gpu`;
the parent bundle contains the reproduced patch and tests. No merge or push
was performed and unrelated firmware/RTL changes were left untouched.

## Remaining gates

GPU rejection of tampered ciphertext, tag, and nonce still requires negative
live tests with fresh-state recovery. Blackwell kernel-key rotation is disabled
by the pinned native driver; production rekey and the full accounting matrix
remain unqualified. FPGA isolation/enrollment, external key delegation, CXL
source mapping and DIRECT placement, the P5 receipt, and object publication
also remain untested. The positive result establishes native-format compatibility
only, not a merged hardware trust boundary.
