# NVIDIA 590.48.01 TD integration

`td_adapter.c` registers the actual TD bootstrap, encrypted RM requests, GPU
maintenance and native reservation protocol with the existing RM provider.
`linux_binding.c` supplies the Linux mailbox, entropy, public authorization
relay and explicit laboratory time services. `os_mailbox.c` is compiled into
`kernel-open/nvidia`; it pins the bounded mailbox module's exported functions
for the entire provider lifetime. Neither layer accepts a host key seed,
exporter, admission boolean or GPU-authentication verdict.

`provider/` preserves the reviewed provider implementation from the remote
590.48.01 checkout. `rm-hooks.patch` contains the matching changes to the
vendor's RM/SPDM/CCSL call sites; `driver-inputs.json` pins their source hashes
and upstream commit. `prepare.py` accepts an isolated source tree, verifies
those hashes, copies the protocol sources and BearSSL, and registers the
adapter immediately before `_spdmFirmwareStart` opens its real GSP transport.
It also adds the Linux module bridge. No installed driver is modified.

The existing provider serializes callbacks under RM locks, permits only the
documented nested locked-RPC updates during an actual GPU exchange, and defers
adapter destruction until callbacks unwind. The adapter wipes private
bootstrap/RM state before releasing the mailbox. Local close does not prove
GPU completion, hardware erasure or DMA drain.

`cxlteeProviderSealIngress` connects the trusted driver to K1 sealing with
the admitted TD/FPGA session. The kernel-only call accepts a private 4-KiB
page and returns a 4,352-byte ciphertext record, without exporting a K1 key.
It burns each reservation before sealing, rejects overlapping buffers, and
closes the session and erases output on a failed or repeated reservation.
The composed cryptographic test independently derives the receiver's key and
checks plaintext recovery, tag rejection and reservation reuse. This supplies
the TD producer interface; it does not map CXL or submit work to the GPU.

## Laboratory clock boundary

The operator explicitly approved this additional assumption on 2026-11-16:
the VM monotonic clock configuration/rate is trusted for this laboratory
session. Malicious time changes and VM suspension are excluded. UTC is
anchored to the independent authority's signed fresh boot challenge; the TD
checks a bounded interval, rollback, round-trip limit and maximum age.
FPGA expiry independently uses its private hardware counter. This is not
Intel TD attestation or production trusted time.

`generate_td_lab_time.py` emits the immutable clock policy only when an
explicit `CXLTEE_OPERATOR_VM_CLOCK_V1` input acknowledges that assumption.
The time authority must match the separately approved TD/bootstrap policy.
Neither the guest wall clock nor a courier timestamp supplies UTC.

## Build and qualification

Run `firmware/td_verifier/test/check_fpga_client.py --sanitize --bootstrap
--nvidia-source <reviewed-driver-tree>` to exercise the real registry and
adapter with actual cryptography and modeled OS/FPGA/GPU. This checks
bootstrap failures, RM channel allocation/rotation/retirement, heartbeat,
nested global-key rotation and deferred close. It is not live GPU validation.

`prepare.py --driver-tree <isolated-tree> --compile-only-fixture
<TEST_fpga_identity.h>` prepares a build with public TEST credentials only.
That build explicitly refuses physical registration at runtime. Do not load
it. It exists to compile and link the real driver and inspect its stack usage.

For an actual candidate, supply `--client-policy`, `--operator-root` and
`--lab-time-policy` generated from fresh physical enrollment and the signed
runtime. Then build the OS-independent core with `CXLTEE_FIRMWARE_KEYS=1` and
the kernel modules for the exact guest kernel. Preparation/build success does
not mark that candidate qualified or install it.

The x86-64 RM alternate stack is 12 KiB. The TD build selects
`CC_RECORD_PRIVATE_SCRATCH`: secured-message encode/decode allocate one
TD-private buffer per call and wipe its entire capacity before release.
Allocation failure rejects the operation without a stack fallback or IV
advance. Bare-metal firmware keeps its separately budgeted stack buffers.
`python3 kernel_driver/nvidia-590-cxltee/test_record_scratch.py` checks the
independent record vectors, rejected tags, memory exhaustion and erasure.
The actual core build reports 192/144-byte encode/decode frames after this
change, versus 4240/4208 bytes before it. These individual frame measurements
do not qualify the complete RM call chain or live driver.
The bootstrap also separates signed-time and TD-authorization workspaces into
non-inlined phases. The measured outer frame drops from 1,584 to 272 bytes,
so those temporary arrays no longer remain underneath certificate verification
and real GSP calls. The separate phases use 880 and 1,344 bytes respectively;
these are stack-frame measurements, not a complete stack bound.

Still required before claiming full E2E: retain the physical SDOS root through
enrollment and runtime reload; verify Stage1 and identity reopen; pass PF1 into
the TD; validate actual GPU certificate/measurements; qualify kernel stack and
live RM behavior; implement/validate the effective-IV allocator, CXL ingress
mapping, actual native GPU submission, authenticated readback and drain. Only
then can matched bounce/no-bounce results replace the paper's CC-off results.
