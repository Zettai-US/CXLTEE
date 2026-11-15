# Physical source mapping and TD enrollment client continuation

The physical 16 GiB FPGA DAX was successfully exposed as a read-only shared
PCI memory BAR in a separate TDX VM. The GPU DMA test was **not reached**:
the existing GPU TD developed RCU stalls, and its host VFIO ownership changed
before the combined configuration could start. At the final observation the
test VMs were stopped and the GPU was unbound. Recovery awaits confirmation
that another terminal or agent is not changing GPU ownership concurrently.
The earlier successful GPU controls are historical, not current VM health.

## Physical mapping observation

| Boundary | Observed value |
|---|---|
| Physical source | IA-780I PF0 `0000:3b:00.0`, mem0, decoder7.0, region6, dax6.0 |
| Source size | 17,179,869,184 bytes (16 GiB) |
| Host physical base / device-local base | `0xc1f80000000` / `0` |
| QEMU backing | `/dev/dax6.0`, shared, read-only, offset zero, full 16 GiB |
| Frontend | `ivshmem-plain`, PCI shared-memory device; no FPGA PCI function passthrough |
| Guest BAR2 | `0x4000000000–0x43ffffffff`, full 16 GiB |
| QEMU flat memory view | Same range, `fpga-source`, read-only KVM memory region |
| Guest | TDX, Secure Boot enabled, Linux 6.8.0-106-generic |
| Guest boot ID | `1651d06a-494e-4c4b-a2bf-c55a02b0c34a` |
| Source VMA resident bytes during check | Zero, as reported by host smaps |
| GPU attached to this metadata TD | No |

The mapping checks requested no FPGA payload reads or writes. The frontend
exposes physical FPGA backing through a shared PCI BAR; it is not a guest CXL
protocol test or proof of native FPGA control access. Host-observed metadata
does not attest the mapping against a malicious host. In particular, no guest
BAR-to-GPU DMA address translation, FPGA ciphertext production, native GPU
authentication, tamper rejection or replay result was obtained.

The mapping checker now checks exact configured size, complete VMA coverage,
shared permissions, zero offset, backing inode and device identity. It reports
read-only mappings separately without promoting the writable-source field or
any GPU proof field. Ten focused tests passed, including rejection of private,
partial, executable, shifted and wrong-inode mappings.

## Interruptions and current state

The first metadata TD booted, but its launcher returned and systemd stopped the
remaining QEMU process in that service's cgroup. The launcher was changed to
remain alive for the exact VM lifetime. A second attempt stopped at its GPU
ownership guard. The third metadata TD completed the observations above and
was subsequently shut down. Its worker hit a process-exit observation race;
the process was gone and its DAX mapping was released. The combined launcher
was updated to tolerate a completed exit while still rejecting PID reuse.

The host was repeatedly trying to load NVIDIA modules while the GPU belonged
to VFIO. The GPU owner polling service was paused and a temporary
`/run/modprobe.d/cxltee-vfio-guard.conf` suppresses host NVIDIA autoload. It
does not change the guest driver or unload/reset a device. This guard must be
removed before returning the GPU to the host NVIDIA driver; the previously
active owner polling service then needs restoration. Existing paused eval
service/timer state is recorded in `host-final.json`.

Before any FPGA source was attached to the GPU TD, its serial console reported
RCU CPU stalls and SSH banner exchanges timed out. CPU/thread observations and
the serial excerpt were retained. The first combined-launch failure was
incorrectly labeled a new GPU workload by a generic guard; inspection showed
SSH failure, not evidence of a new workload. The guard now distinguishes them.
The stalled test TD did not complete a graceful powerdown and was stopped
through its exact QMP endpoint. Its RAM state was not retained.

Host GPU settings no longer matched the task's activation state:
`driver_override` had reverted from `vfio-pci` to `(null)` and reset methods
from `flr` to `flr bus cxl_bus`; the kernel had also logged VFIO device release
requests. The origin is not established. After the old TD exited, the GPU was
unbound and its `vfio-dev` directory was absent. Both the combined launch and
the attempt to restore the previous GPU-only configuration failed opening that
interface. **This is not evidence that IOMMU rejected DAX memory.** The failure
occurred before the source DMA test. No host reboot, FPGA image reload, FPGA
payload probe or permanent security-root change was performed in this continuation.

The prepared recovery is to establish exclusive GPU ownership, restore the
scoped VFIO configuration, launch the saved TD configuration, freshly attest
the GPU, and then retry the source mapping while tracing IOMMU map results.
The intended trial/rollback arguments and host scripts are retained under
`6787p:/root/cxltee-gpu-fpga-map-20261115/`. They require recovery preflight;
do not rerun the original one-shot transition blindly against changed state.

## TD client implementation and validation

The new [TD laboratory enrollment client](../../../firmware/td_verifier/include/td_lab_client.h)
checks BEGIN against its own authenticated SPDM binding and independently
approved policy, FPGA identity and endpoint key. It verifies both token
signatures, lifetime and monotonic clock before sending COMMIT, validates the
encrypted acknowledgment, and releases the session without resetting record
counters. Ambiguous delivery is terminal with no automatic retry.

The hosted client passed 31 checks with real SPDM/client/server C and independent
TEST signatures under ASan/UBSan (BearSSL archive uninstrumented). Production
admission passed 6,390 assertions; production enrollment passed 3,090 assertions
and 342 records. Existing lab admission passed 28 checks and its freestanding
RV64 replay passed. These are software results using test identities and clocks.
The client is not yet registered in the live NVIDIA provider, and the complete
FPGA runtime/clock/identity deployment and GPU bootstrap remain outstanding.

This work keeps the operator-approved laboratory trust limits. No verified
Intel TD quote, complete real-card provisioning or physical FPGA-to-GPU
authentication pass is claimed. The physical experiment's seven data-plane
cases remain unrun.

`source-preflight.json`, `source-smaps.txt`, `metadata.stdout`, `query-pci.json`
and `human-monitor-command.json` contain the mapping observations.
`gpu-open-error.txt` records the actual startup blocker, and `host-final.json`
records the final state. Failed attempts are retained separately. Source hashes,
client results and authorization regression output are included; the evidence
hashes are provenance checks, not remote attestation.
