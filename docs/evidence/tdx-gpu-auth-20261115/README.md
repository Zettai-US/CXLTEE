# Experiment 5: live TDX/GPU controls, physical FPGA path blocked

As of 15 November 2026, 20:22 UTC, the new TD is running on 6787p and all
three GPU compute/copy controls passed. **The physical FPGA-produced-record
experiment has not run.** Its prerequisites fail before record submission;
no tamper/replay result or complete provisioning pass is claimed.

## Live result

| Check | Observation |
|---|---|
| TD | 8 vCPUs, 16 GiB; `systemd-detect-virt --cvm` reports `tdx` |
| Guest | Linux 6.8.0-106-generic; Secure Boot enabled |
| GPU | RTX PRO 6000 Blackwell Server Edition; NVIDIA 590.48.01 |
| GPU confidential computing | CC ON; Ready after fresh GPU attestation |
| Fresh GPU admission | Nonce-bound verifier result; 14 required checks, three certificate chains |
| Copy/compute run 1 | 2,561 rounds in 30.010 s |
| Copy/compute run 2 | 2,611 rounds in 30.006 s |
| Copy/compute run 3 | 2,537 rounds in 30.006 s |
| Source per round | 16 MiB ordinary TD host-to-device copy, GPU transform, 16 MiB device-to-host copy; every returned word compared |
| Host physical FPGA memory | 16 GiB `dax6.0`, region6, decoder7.0, mem0, PF0 `0000:3b:00.0` |
| VM physical FPGA backing | Absent: only its ordinary RAM backend is configured |
| Native FPGA record submission | Not attempted; prerequisites unavailable |

The 7,709 control rounds establish bounded compute/copy correctness with this
GPU in this TD. They are not a bandwidth benchmark, prolonged stability proof,
physical FPGA producer test, or evidence of GPU authentication of FPGA bytes.
The final checked guest log contained no matching Xid, GPU-fallen-off, machine
check, kernel panic or fatal AER messages. The corresponding host kernel search
from 20:10 through 20:22 UTC returned no matches. This is a scoped log check,
not a claim about historical BMC events.

The operator-approved laboratory trust model remains explicit. A verified Intel
TD quote was not obtained. The GPU attestation result does not establish Intel
CPU attestation or complete FPGA application enrollment.

## Why the physical cases did not execute

The TD has the GPU but no FPGA control function or FPGA memory mapping.
The installed vendor NVIDIA driver does not contain the recovered CXLTEE
provider. That provider's deployed TD bootstrap, RM IV allocation call site,
physical source mapping and DMA drain integration remain incomplete.

The complete FPGA application runtime is also not deployed. The checked-in
TD policy and clock providers deliberately return failure; their source is
retained under `measurement-source/unprovisioned_td_profile.c`. The available
managed enrollment image exercises identity enrollment, not the complete
TD-to-FPGA-to-GPU application. This run did not flash it or modify FPGA state.

All seven physical cases are recorded as `NOT_RUN` in `result.json`: valid
record, ciphertext tamper, tag tamper, wrong RM key, replay under a newly
reserved IV, stale session/generation, and fresh operation after recovery.
They are blocked prerequisites, not successful authentication rejections.

To execute them, deploy the complete lab runtime and actual identity/policy,
connect the TD's authenticated RM provider to it, and retain/prove the physical
FPGA source mapping through native GPU consumption and DMA drain. Then run the
positive case before fresh, isolated negative cases, using the requirements in
[the physical proof procedure](../../fpga-gpu-physical-proof.md).

## Host changes and retained state

The user explicitly requested booting the TD and running the experiment after
the scoped FEMU/KVM conflict had been identified. The prior FEMU guest had
already panicked at 06:25 UTC; its QEMU process retained KVM and GPU resources.
Its command, input path and logs were preserved. SIGTERM timed out, so the exact
verified process was terminated through its pidfd. No guest RAM state was
saved. KVM was then reloaded with `tdx=1`, without rebooting the host.

At the observation time, the test TD was PID 1329237, boot ID
`f8775593-737d-4da6-b373-7d4e32ea7b46`, with SSH forwarded only on the host's
loopback port 10035. The GPU remains assigned to it through VFIO. FEMU remains
stopped and `nvclc-eval.timer` / `nvclc-eval.service` remain paused. A dedicated
worker holds the benchmark exclusion lock while this exact TD process lives.
The test TD is intentionally left running; restoration has not been claimed.

Persistent `kvm_intel.tdx=0` configuration is unchanged, so another host boot
will disable KVM TDX again. FPGA PF0 remains on `cxl_type2_accel`; the FPGA image,
16 GiB DAX region and permanent security fuses were not changed by this run.
Raw host transition and restoration scripts are retained at
`6787p:/root/cxltee-gpu-auth-20261115/`. Stop and drain the exact task TD before
restoring GPU ownership; restarting the saved FEMU command reruns its input and
does not restore the earlier RAM state.

## Evidence and reproduction limits

`qualification.json` records GPU admission and the three control results.
`attestation.stdout` and `public_evidence.stdout` retain the public verifier
result/evidence; `attestation-request.json` records the fresh nonce and options.
`attestation_policy.stdout` records the policy decision. `source-preflight.json`
is a read-only host topology/mapping observation with proof fields left false.
`host-final.json` and `final_inventory_verified.*` record the final scoped checks.

One manual inventory command was incorrectly quoted at the outer SSH shell,
so most of its read-only subcommands executed on the host. That attempt is
excluded from guest evidence and marked invalid in `final_inventory-invalid.json`.
The replacement passed the complete command as one subprocess argument and
checked the expected guest boot ID before collecting observations.

`measurement-source/` archives the actual control, verifier and topology code.
These scripts have deployment-specific paths and are evidence, not a generic
unattended launcher. The archived CUDA source performs ordinary encrypted
NVIDIA copies; it has no FPGA producer. `SHA256SUMS` hashes this evidence bundle;
these host-generated hashes are provenance checks, not remote attestation.
