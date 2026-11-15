# Physical FPGA record consumption by a confidential GPU

This qualification is **not passed**. Topology, a software-produced native
record, a simulated consumer, or a successful CUDA copy is not sufficient.
The intended scope is a fresh TD-to-FPGA input record, FPGA translation into
GPU-native ciphertext in physical FPGA memory, and GPU authentication followed
by authenticated readback into the TD. A trusted experimental deployment must
be identified separately from production CPU/FPGA remote attestation.

## Current concrete gaps (15 November 2026)

The live host source observation finds a committed, single-target 16 GiB region:
`dax6.0 -> region6 -> decoder7.0 -> mem0 -> 0000:3b:00.0` (`8086:0ddb`).
The recovered experimental TD maps this DAX backing through a read-only PCI
shared-memory frontend. The revised QEMU test subsequently observed a
successful read-only mapping of the complete source in the GPU IOMMU domain.
Native record submission and consumption still need qualification. See the latest
[recovery and shared-source record](evidence/tdx-shared-source-20261115/README.md).

The historical 595.91.07 P1/P2 experiment encrypts with Linux AES-GCM and
copies the ciphertext into a selected source backend. The newer retained DAX
backend is guarded by a guest kernel profile for fixed emulated CXL RAM.
A DAX name inside the VM cannot establish physical FPGA backing on the host.
The retained source-mutation branch modifies the published source rather than
the private producer buffer, which is useful once physical backing is proven.
Its historical success does not qualify the complete FPGA producer path.

The runtime has authenticated RM-service bind/reserve/result APIs, but its
production TD policy and trusted clock remain unconfigured. The TD NVIDIA RM
provider, native source-submission integration and drain/activation composition are still missing
(see `firmware/runtime/CONTROL.md`). `native_rm_binding.c` deliberately requires
its C-derived H2D key to equal the actual RM keyOut. An unrelated GPU SPDM
session or an arbitrary test key cannot satisfy that contract.

The managed Stage1 enrollment image under construction exercises SDOS identity;
it does not deploy the complete application runtime or supply the TD provider.
Its successful completion must not automatically be labeled an e2e pass.

On 15 November, experiment 5 selected the physical authentication path. The
operator explicitly approved an alternative laboratory authorization profile
for this CPU. Its encrypted enrollment verifier and signing tools are now
implemented separately from production Intel admission; see
[operator-lab-profile.md](operator-lab-profile.md). Hosted and RV64 checks
do not close the physical mapping, native provider, clock/provisioning or GPU
execution gaps. Following the operator's explicit request to boot the TD and
run this experiment, the scoped FEMU process was stopped and KVM was reloaded
with TDX enabled. The 15 November TD/GPU control run passed three 30-second
compute/copy checks after fresh GPU attestation. That initial TD had no FPGA
memory mapping or deployed native provider, so record submission was not
attempted. The boot command line still disables TDX
for the next host boot; the current module is enabled. See the
[live run record](evidence/tdx-gpu-auth-20261115/README.md) for evidence,
workload state, and the unrun physical test cases.

The later [mapping continuation](evidence/tdx-fpga-map-20261115/README.md)
established a complete read-only host DAX mapping and matching guest PCI BAR in
a separate TD. This is a PCI shared-memory frontend over physical FPGA memory,
not PCI passthrough of the FPGA or a guest CXL protocol qualification. Combining
it with the GPU stopped before DMA mapping because the GPU VFIO interface was
missing. The previous GPU TD had also developed RCU stalls and is now stopped;
the earlier successful controls are historical evidence, not current health.

The subsequent recovery restored VFIO ownership and booted a TD with both GPU
and physical source attached. Fresh GPU attestation and three ordinary controls
passed. Source mapping diagnosis found that QEMU gave the external window a
private guest backing and discard manager. An explicit shared-source candidate
has passed configuration checks and a separate TD boot while preserving private
working RAM. The baseline later completed 31 load/idle cycles over 35 minutes 38 seconds,
with 80,061 verified ordinary copy/compute rounds. The combined candidate then
exposed a second failure: file-backed IOMMU mapping rejected the DAX descriptor
with `EINVAL`. A GPU-compatible hardware-page-table preflight accepted the
same source through its read-only VMA. The isolated QEMU option now selects
that mapping method. See the [QEMU patch and checks](../tools/qemu-shared-source/README.md)
and the recovery record for the subsequent live result. The revised combined
candidate booted, mapped the complete source read-only into the GPU IOMMU,
and passed fresh GPU attestation plus 7,665 ordinary compute/copy rounds.
No FPGA-produced record was submitted to the GPU.

## Read-only source inspection

Run on the hardware host, with the exact test VM PID when available:

```sh
python3 scripts/inspect_fpga_gpu_source.py \
  --dax dax6.0 --pci 0000:3b:00.0 --vm-pid TEST_VM_PID
```

This reads metadata only. It validates the DAX/region/decoder/PCI chain and
matching sizes, then checks QEMU memory-backend objects and live mappings.
Ordinary files, anonymous RAM, another device, private mappings, interleaved
regions and incomplete topology cannot count as this physical source.
The output always leaves `gpu_authentication_proven` and `fpga_producer_proven`
false. Host metadata is not protected against a malicious host and does not
prove the GPU's submitted DMA address or the complete guest translation.

The checker now requires a complete shared VMA matching the backing inode,
device, zero offset, access permissions and exact configured extent. A partial
mapping or merely seeing the DAX pathname cannot qualify. Read-only mappings
are recorded separately as `qemu_readonly_mapping_observed`; they never satisfy
the existing writable mapping field or promote any GPU proof field.

The focused fixture tests run without opening a device:

```sh
python3 -m unittest discover -s scripts/tests -p test_fpga_gpu_source.py -v
```

## Required real execution evidence

1. Bind the actual image, runtime, card UID and fresh session to a qualified
   deployment. Establish TD/GPU admission and the actual native RM channel;
   retain private key/nonce ownership, never publish raw key material.
2. Hold the exact physical source mappings for the full operation. Trace the
   GPU submission address through guest and host mappings into the approved
   FPGA extent. A QEMU CXL object backed by a RAM file is a negative control,
   not a substitute. Exclude an intermediate host ciphertext copy.
3. Submit a fresh unpredictable payload from the TD using the K1 record path.
   Match the FPGA reservation, K1 verdict, native K2 output and acknowledged
   writes to that same session, generation and slot. Observe publication before
   submitting GPU consumption; retain the original private expected payload.
4. Require native GPU completion/error checks, authenticated D2H readback and
   equality of all 4096 plaintext bytes. This establishes a bounded trusted
   observer result, not an independently signed GPU HMAC receipt.
5. In a separately fresh lease, change the actual published FPGA ciphertext or
   tag after FPGA publication and before GPU submission. Preserve the private
   reference and exclude any alternate source. Require a recorded GPU/native
   authentication failure with no accepted plaintext. A timeout, driver crash,
   generic nonzero return or a test's `fault` flag is not authentication proof.
6. Repeat a fresh positive operation after qualified recovery. Never resubmit
   an uncertain consumed nonce or reuse a slot until GPU DMA drain is proven.
   Retain failed attempts separately and restore the authorized environment.

Do not enable the data path by replacing admission checks with constant true,
force a successful GPU result, or treat copy-engine submission as completion.
Performance timing begins only after this byte-path and failure qualification.

## Experiment 5 case interpretation

Each destructive negative uses a fresh lease and retained mappings. Never
reuse a nonce after uncertain submission or treat timeout as successful denial.

| Case | Required observation | Meaning |
|---|---|---|
| Valid 4096-byte record | FPGA publication, native GPU completion, authenticated D2H readback equal to the private expected bytes | Bounded positive physical path |
| Published ciphertext changed | Mutation in the exact FPGA extent, then a native GPU authentication failure attributable to this operation | GPU rejected damaged source bytes |
| Published tag changed | Same source and failure evidence as the ciphertext case | GPU rejected damaged authentication tag |
| Wrong RM key at binding | Firmware refuses binding before publication/submission | Key-binding rejection, not a GPU authentication result |
| Old ciphertext under a newly reserved IV | Verified new lease and native authentication failure | GPU replay negative for this distinct lease |
| Stale generation/session | Firmware/provider rejection before GPU submission | Control-plane freshness enforcement |
| Fresh valid record after recovery | New admitted session, qualified drain/recovery, full authenticated readback | Recovery qualification |

The laboratory profile must be recorded in every result. Native GPU
authentication alone does not establish production CPU attestation.
