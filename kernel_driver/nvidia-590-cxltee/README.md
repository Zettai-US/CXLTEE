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
those hashes, copies the protocol sources and BearSSL, and prepares signed
time and authenticated FPGA identity before `kgspBootstrap_GH100` starts GPU
firmware. `_spdmFirmwareStart` then opens the registered provider, completing
TD admission and the real GPU handshake. GPU boot has a bounded initial SPDM
window; spending that window on FPGA identity caused the first GPU request to
time out. The prepared state grants no RM or native access. Open requires the
same immutable policy and services, and cancellation erases the private state.
It also adds the Linux module bridge. No installed driver is modified.

GPU boot and GPU measurement authorization are separate phases. Before GSP
starts, the FPGA validates the deployment's public AK/IK certificate path to
the original NVIDIA root. It completes FINISH, then verifies the retained
key-exchange signature against that certificate-backed public-key pin, starts a
restricted RM service, and sends a distinct authenticated `BOOT_HANDOFF`.
Global RM control material and metadata are available in this phase. Channel
allocation, native operations and K1 ingress sealing remain refused; the FPGA
hardware remains policy-locked without GPU authorization or data keys.

After `spdmSendInitRmDataCommand_HAL` succeeds in `spdmStatePostLoad_KERNEL`,
the driver requests `AUTHORIZE` through the RPC transport. `GSP_INIT_DONE`
alone is too early: GSP static information and internal client/subdevice
handles are populated later, and using them early returned
`NV_ERR_INVALID_CLIENT` on the physical board. This request contains neither
a report nor an approval bit. The
FPGA generates a fresh challenge, obtains the actual GPU report, verifies its
signature, measurements and the complete current certificate chain with
current/lease-end validity, then commits
hardware authorization. Only the authenticated completion receipt makes the TD
provider fully live. Global GSP CCSL contexts have a separate control epoch;
per-channel contexts still require the authorized epoch. Failed reports and
transport errors close the acquired sessions. This avoids requesting reports
inside the GSP polling boot window, where both secured and unsecured physical
measurement requests timed out on this board.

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

## Native record qualification

`prepare_native.py --driver-tree <prepared-isolated-tree>` adds an opt-in
native-record API and a default-disabled UVM probe. It preserves the TEST
credential prohibition and does not change `prepare.py`'s bootstrap-only
default. Only this probe's module parameter is enabled for the physical test;
NVIDIA's unrelated built-in test ioctls remain disabled. Build `nvidia` and
`nvidia-uvm` for the target kernel, with the separately
built ingress/source modules' `Module.symvers` in `KBUILD_EXTRA_SYMBOLS`.
The deployment driver must be rebuilt with the actual public identity and
policy, signed inside the TD and explicitly loaded; a TEST build must never
be loaded.

| File in `native/` | Purpose |
| --- | --- |
| `nv-cxltee-native.h` | Private kernel request contract; no userspace key or nonce input. |
| `cxltee_native_ops.inc` | Verify the live RM GPU/channel, allocate the actual native IV, seal K1 and send authenticated FPGA commands. |
| `rm_native.inc`, `linux_native.inc` | RM stack and TDX-only Linux entry points. |
| `uvm_native.inc` | Require a live push reservation, hold the CSL lock and charge the pool's actual encryption accounting. |
| `uvm_probe.c` | One real CXL-source CE decrypt, protected GPU readback, byte comparison, drain and ACK. |
| `probe_api.h`, `probe.py` | Bounded qualification ioctl and user-side inventory/collector. |
| `test_native.py`, `test_*.c`, `test_probe_prefix.h` | RM boundary and actual worker control-flow tests with modeled external dependencies. |

The probe writes a fresh 4-KiB private page as a K1 record through the bounded
ingress. The FPGA must publish authenticated output before a native CE decrypt
reads ciphertext and tag directly through the GPU DMA API's CXL source mapping.
The GPU then encrypts readback into shared RAM; TD authentication and a full
comparison with the private expected page precede ACK and mapping release.
The probe never CPU-reads or CPU-replaces FPGA K2 output. Its readback is a
qualification cost, not an application performance measurement.

RM locks are acquired conditionally before any IV or FPGA operation. A lock
busy result is the only retryable case. Once an IV is consumed it is never
reused. Failed or ambiguous work retains DMA mappings, GPU and module references
until separately established VM teardown. The probe binds only once per VM
session; even successful operation retains its pinned channel/GPU until teardown.
An exact repeated ioctl returns the cached observation, never a second transfer.

## Bounded follow-on transfers

`native/stream_api.h` adds a separate ioctl, 317. It is disabled unless
`uvm_cxltee_native_stream=1` was set when loading the reviewed UVM module.
It requires the first probe to have authenticated and acknowledged its record
in the same live TD/GPU lifetime. The original ioctl 316 keeps its cached-result
behavior. This extension does not alter the currently frozen first-record
deployment or qualify the new module on hardware.

The caller supplies one 4-KiB TD-private input page, copied into private kernel
memory and repeated for 1--4096 records per call. RM allocates a fresh native IV
for every record; callers cannot supply keys, nonces, DPAs or GPU destinations.
Each record performs K1 sealing, bounded ingress, FPGA result checking, native
GPU decryption, authenticated GPU readback, drain and ACK. Only then may its
slot be reused. The existing channel and allocations are retained; a changed
key version or an ambiguous operation stops reuse. Normal rotation checks
remain active: this implementation does not bypass key-lifetime limits.

`native/stream.py` saves every record observation and transfer interval, caller
thread CPU, collector process CPU and outstanding interface tasks. It uses a
common public input page (4096 bytes of `0x63`) so a baseline can use identical
bytes. It supports the requested transfer sizes and interface depths, while
the physical backend still has one live slot. Depth is not GPU queue depth.
Warmups are saved separately. A window shorter than 30 seconds is explicitly
invalid for RQ3. Equal payload and a matched software baseline remain required.
Requested record bytes are not measured PCIe/DDR traffic; the timestamps are
TD observations, not FPGA phase timing. Protected readback is included, so this
is a synthetic transfer experiment, not a persistent KV or ANN implementation.

The collector requires the reviewed qualification receipt and its exact
observation file from the same TD boot. Any failed or unknown call stops new
submissions without retrying, unloading, or resetting hardware. The kernel
independently gates access on its own successful probe state.

`native/test_native.py` executes the actual worker and ioctl validation with
modeled OS/GPU boundaries under ASan/UBSan. `native/test_stream.py` checks
partial observation retention, authentication/freshness rejection, bounded
collection and no retries after unknown outcomes. Neither is physical evidence.

Run `python3 kernel_driver/nvidia-590-cxltee/native/test_native.py
--nvidia-source <prepared-tree>` for the ASan/UBSan checks. The 26 worker cases
cover allocation failures, lock retry/timeout, FPGA rejection, GPU wait/auth
failure, mismatched plaintext and ACK failures. These modeled cases do not
count as the paper's eight physical RQ4 injections. The probe records TD-domain
observations only; they cannot replace separate FPGA stage counters or clock
calibration. User-side thread CPU accounting uses `CLOCK_THREAD_CPUTIME_ID`,
not an unexported kernel scheduler symbol.

Still required before claiming full E2E: retain the physical SDOS root through
enrollment and runtime reload; verify Stage1 and identity reopen; pass PF1 into
the TD; validate actual GPU certificate/measurements; qualify kernel stack and
live RM behavior; validate the implemented native IV, ingress/source mappings,
GPU submit, authenticated readback and drain on hardware. Application tests
additionally need GPU-origin KV export/import and persistent encrypted KV
storage; this one-record translator is not a persistent KV cache. Only then
can matched CC-on results replace the paper's CC-off results.
