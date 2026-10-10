# Blackwell accounting correction and live result

**Result: correction implemented and source/build-verified; live compatibility remains unproven.**

The approved nonrotating profile now follows NVIDIA's native pool capability:
one native data-IV reservation, with rotation counters charged only when the
pool enables kernel-key rotation. No CC gate, freshness rule, generation check,
or quarantine behavior was removed. The full patch remains pinned to NVIDIA
595.91.07, commit `9f087a6d4e86d85acc0ce1d354d6276fe5047b29`.

Patch SHA-256: `559d0b6d70f331b07a524e8be238618f6f6772ffbdae19cbaa75808351bc5a33`.

## Verified this run

- New UVM regression fails on the original patch and passes after correction.
- 50 hosted C cases and five Python launcher tests pass on the host and in TD;
  all C cases also pass on a clean reproduction from the full patch.
- Independent source review found no blocking issues in the correction.
- Five matching guest modules built, signed, installed, and backed up.
  Build emitted six unchanged-source missing-prototype warnings, a compiler
  spelling warning (identical compiler binary hashes), and unavailable-BTF
  notices; no compilation errors or objtool diagnostics.
- Fresh TD `cb91e15a-8e15-4c27-adf9-142f05e5e4fd`, kernel
  `6.8.0-106-generic`, Secure Boot and integrity lockdown enabled.
- Fresh GPU attestation passed before Ready; GPU CC remained ON.

## Live result

The 4096-byte experiment returned `NV_ERR_INVALID_ARGUMENT` (`0x1f`),
`verified=0`, one data-IV reservation, zero data submissions, and quarantined
stage 6. This advances past the original rotation-prerequisite failure, but
**the GPU has not yet consumed an alternative-producer ciphertext record**.
Source control flow localizes the error to native snapshot validation after
IV allocation. The exact predicate is not yet proven; diagnostics must not
print keys, nonces, plaintext, or private addresses.

The runner emitted its JSON, but its CUDA helper remained runnable after the
main thread became a zombie. No process-exit success is claimed. UVM reported
fatal `0x1f` and Xid 154 at 2026-10-09 18:50:05 UTC (2026-10-10 00:20:05 IST).
No further transfer or recovery was attempted after this new blocker.

QEMU PID 249840 remains running for diagnosis, with the TD/device state
quarantined. The host was not rebooted. No FPGA or CXL test was performed.

## Evidence and next checkpoint

Full record: [result.json](/root/tdx/guest-tools/image/cxlcc-p1-blackwell-20261010.LqfnvG/result.json).
Raw result: [p1-result.json](/root/tdx/guest-tools/image/cxlcc-p1-blackwell-20261010.LqfnvG/test/p1-result.json).
Diagnostics: [failure-diagnostics.log](/root/tdx/guest-tools/image/cxlcc-p1-blackwell-20261010.LqfnvG/test/failure-diagnostics.log).
Independent review: [review.md](/root/tdx/guest-tools/image/cxlcc-p1-blackwell-20261010.LqfnvG/review.md).

Recommended next action, pending user confirmation: add non-secret rejection
reason diagnostics, test/build/review, and recover only the disposable TD for
one fresh run. Do not remove argument checks speculatively.

Automatic kernel rekey, production admission/delegation, GPU tamper rejection,
FPGA acceleration, CXL/DIRECT mapping and the P5 receipt remain unqualified.
