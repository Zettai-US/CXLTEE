# Secure-Booted Near-CXL RISC-V TEE Foundation Design

**Date:** 2026-08-07  
**Target:** BittWare IA-780i, Agilex 7 `AGIB023R18A1E2VR0`, R-Tile CXL 1.1 Type-2  
**Status:** Approved architecture, implementation specification  
**Parent objective:** A bounce-buffer-free confidential CXL-to-GPU data path whose FPGA endpoint is a measured, fail-closed hardware TEE.

## 1. Objective

Replace the current monolithic 4 KiB key-install boot stub with a multistage
chain of trust:

```text
Agilex SDM authenticated configuration
        -> immutable 4 KiB Stage 0
        -> bitstream-bound 128 KiB Stage 1
        -> signed mutable Runtime Firmware
        -> locked PMP + fabric IOPMP
        -> SPDM/attestation policy
        -> keyed CXL data path
```

No CXL data request, DMA request, GPU doorbell, or inline-crypto operation may
reach a protected data region before this chain authorizes it. The design does
not introduce a host-side bounce buffer: host software may transport control
messages, but runtime payload plaintext remains inside the TD, FPGA trusted
fabric, or confidential GPU.

## 2. Security claim and proof boundary

The FPGA prototype may claim the following only when the corresponding gates
are enabled and tested:

1. The authenticated Agilex configuration binds the instantiated RTL, Stage 0
   ROM contents, Stage 1 BRAM contents, root verification key, and reset-time
   access policy.
2. Stage 1 executes only from bitstream-bound BRAM and authenticates the exact
   Runtime Firmware copy that will execute.
3. Runtime Firmware cannot enable the CXL data plane until the fabric IOPMP is
   configured and irreversibly locked for the current reset epoch.
4. Data-plane admission is an RTL property:

   ```text
   grant = RUN && keyed && session_ready && range_ok && source_ok && op_ok
   ```

5. Reset, verification failure, attestation failure, session revocation, or a
   fatal authentication error returns the endpoint to a deny-all state and
   zeroizes runtime key material.

This design does not claim PCIe/CXL IDE, TDISP, TDX Connect, protection against
physical probing, or protection against traffic-analysis and timing channels.
NVIDIA SPDM/GSP interoperability is a separate downstream proof gate; local
firmware or RTL tests do not prove it.

## 3. Current-state defects this design corrects

The current checkout does not yet implement the chain above:

- `firmware/Makefile` links `boot_stub.elf` into a 64 KiB RAM region and then
  uses `truncate -s 4096`. It does not reject an oversized ROM image.
- The current ELF contains dynamic/PIE-related loadable sections including
  `.interp`, `.dynamic`, `.got`, and relocations. The final loadable address is
  beyond the 4 KiB Boot ROM window, so truncation can create a non-executable
  image while still reporting build success.
- `boot_stub.c` includes HMAC, host-delivered raw-key processing, HKDF control,
  and PMP configuration. These are Stage 1/Runtime responsibilities, not
  minimal Stage 0 responsibilities.
- `BRINGUP_MODE` directly drops the memory fence. A production secure image
  must not contain a runtime bypass that can authorize CXL traffic.
- `rv64_cxl_fpga_top.sv` currently leaves `mem_fence_enable` and
  `mem_cfg_window` unconnected. Firmware writes therefore do not establish a
  non-bypassable hardware admission property.
- `sdm_mailbox.sv` is a deterministic LFSR stub. It cannot be treated as a
  cryptographic entropy source or evidence of a real Agilex SDM integration.
- The current top-level disconnects the Rocket external AXI master, and only
  the 4 KiB Boot ROM is locally served. There is no executable Stage 1 BRAM or
  protected Runtime Firmware RAM.

## 4. Selected architecture

### 4.1 Root of trust

Agilex SDM authentication is the hardware root of trust. Production images
must enable configuration authentication and production lifecycle/debug
policy. The authenticated configuration contains:

- all security-relevant RTL;
- Stage 0 ROM initialization;
- Stage 1 BRAM initialization;
- the Runtime Firmware verification public key or its pinned descriptor hash;
- reset values for the boot-policy FSM, IOPMP, key-vault ACLs, and CXL
  admission gates.

An unsigned development `.sof` may be used for simulation or electrical
bring-up, but it must report `SECURITY_MODE=DEVELOPMENT` and cannot be used as
evidence for the hardware-TEE claim.

### 4.2 Trusted memory layout

The Rocket-local address map is frozen as follows:

| Range | Size | Owner | Execute policy |
| --- | ---: | --- | --- |
| `0x8000_0000..0x8000_0FFF` | 4 KiB | Stage 0 ROM | RX, immutable |
| `0x8000_1000..0x8002_0FFF` | 128 KiB | Stage 1 BRAM/TCM | RX after reset, bitstream-bound |
| `0x8004_0000..0x8007_FFFF` | 256 KiB | Runtime secure RAM | NX until verification succeeds |
| `0x8008_0000..0x8008_FFFF` | 64 KiB | Secure workspace/stack | RW, never executable |

These regions are served inside `rv64_cxl_top`; they are not forwarded to the
host-reachable CXL/EMIF path. Host CXL.io, CXL.mem, GPU DMA, and other fabric
masters have no address route to them.

### 4.3 Hardware-owned boot policy

A new `secure_boot_policy` RTL block owns the only data-path enable. Its states
are:

1. `RESET_LOCKED`: default after every reset; all data and DMA requests denied,
   key slots zeroized, Runtime RAM NX.
2. `STAGE1_RUNNING`: Stage 0 has made the fixed handoff; external data remains
   denied.
3. `RUNTIME_VERIFY`: Stage 1 is loading and verifying a candidate image;
   external data remains denied.
4. `POLICY_LOCKED`: Runtime Firmware is authenticated and executable, and the
   fabric IOPMP configuration is locked; SPDM/attestation control traffic may
   run, but bulk data remains denied.
5. `RUN`: attestation policy passed and the active session/key snapshot is
   ready; admitted data requests may flow.
6. `FAIL_STOP`: sticky until cold reset; all external data denied and key
   zeroization asserted.

The FSM accepts narrow command pulses from trusted firmware, but validates
hardware-observable preconditions. Firmware cannot write an arbitrary state.
`RUN` requires all of:

```text
runtime_measurement_valid
&& runtime_exec_enabled
&& iopmp_locked
&& debug_policy_ok
&& attestation_authorized
&& keys_valid
&& secure_session_ready
```

Loss of `keys_valid`, session revocation, a fatal authentication failure, or a
security reset removes `RUN` combinationally before any later request can be
granted.

## 5. Stage 0 contract

Stage 0 must fit in the 4 KiB ROM without truncation. It performs only:

1. disable interrupts and install a fail-stop trap vector;
2. execute stacklessly because the reset-visible 4 KiB region is read-only;
3. confirm that the hardware boot-policy state is `RESET_LOCKED`;
4. request zeroization of volatile secure workspace and key state;
5. validate the fixed Stage 1 base, limit, and entry constants;
6. issue the one-way `ENTER_STAGE1` policy command;
7. jump to the fixed Stage 1 entry point.

Stage 0 contains no host mailbox parser, HMAC install key, runtime signing
algorithm, SPDM code, X.509 parser, dynamic allocation, logging library, or
bring-up bypass.

The ROM build must fail if the disassembly references the stack pointer or any
allocated loadable ROM section crosses
`0x8000_1000`. It must also fail if the ELF contains an interpreter, dynamic
section, unresolved relocation, writable loadable section, or executable stack.
Padding to exactly 4096 bytes happens only after these checks pass.

## 6. Stage 1 contract

Stage 1 is initialized into authenticated BRAM as part of the FPGA
configuration. It performs:

1. cryptographic primitive known-answer self-tests;
2. boot-media initialization through the SDM/serial-flash mailbox adapter;
3. fixed-slot manifest reading;
4. strict manifest, address, length, version, and algorithm validation;
5. anti-rollback comparison;
6. copying the candidate Runtime Firmware into protected Runtime RAM;
7. hashing the destination copy and verifying its signature;
8. recording the boot measurement and security version;
9. configuring and locking PMP and the fabric IOPMP;
10. clearing verification workspace;
11. enabling execute permission for the authenticated Runtime RAM;
12. issuing `RUNTIME_VERIFIED` and transferring control.

Any failure sends the hardware policy directly to `FAIL_STOP`, clears the
candidate Runtime RAM and workspace, and does not return to the caller.

### 6.1 Boot-media abstraction

Stage 1 uses this fixed interface:

```c
typedef enum {
    SB_MEDIA_OK = 0,
    SB_MEDIA_IO,
    SB_MEDIA_BOUNDS,
    SB_MEDIA_SHORT_READ
} sb_media_status_t;

typedef struct {
    sb_media_status_t (*read_exact)(void *ctx, uint32_t slot_offset,
                                    void *dst, uint32_t length);
    void *ctx;
    uint32_t slot_size;
} sb_boot_media_t;
```

The FPGA adapter uses the Agilex SDM Serial Flash Mailbox Client path. Unit
tests use a bounded memory-backed implementation. A short read is always a
failure. Stage 1 never accepts a caller-supplied physical load address.

## 7. Runtime manifest

All integer fields are little-endian. The manifest has a fixed 256-byte header
and is read from a fixed slot offset. Reserved bytes must be zero.

| Offset | Size | Field | Required value or check |
| ---: | ---: | --- | --- |
| `0x00` | 4 | `magic` | `0x544C5843` (little-endian bytes `CXLT`) |
| `0x04` | 2 | `format_version` | `1` |
| `0x06` | 2 | `header_size` | `256` |
| `0x08` | 4 | `image_version` | reported measurement metadata |
| `0x0C` | 4 | `security_version` | at least the fused/protected minimum |
| `0x10` | 4 | `image_size` | `1..256 KiB`, within slot |
| `0x14` | 4 | `image_offset` | fixed approved payload offset, 64-byte aligned |
| `0x18` | 8 | `load_address` | exactly `0x8004_0000` |
| `0x20` | 8 | `entry_point` | 4-byte aligned and inside loaded image |
| `0x28` | 2 | `algorithm_id` | `1` = SHA-384 + ECDSA-P384 |
| `0x2A` | 2 | `key_id` | allowlisted bitstream-bound verification key |
| `0x2C` | 4 | `flags` | zero for version 1 |
| `0x30` | 48 | `image_digest` | SHA-384 of destination Runtime image |
| `0x60` | 96 | `signature` | ECDSA-P384 `(r || s)`, 48-byte big-endian values |
| `0xC0` | 64 | `reserved` | all zero |

The signed digest is:

```text
SHA-384("CXLTEE-RUNTIME-V1" || canonical_header_without_signature
        || runtime_image_bytes)
```

The canonical header includes the stored `image_digest` and has the signature
field zeroed. Verification therefore binds version, security version, length,
fixed load address, entry point, algorithm, key ID, flags, claimed digest, and
the actual bytes copied into Runtime RAM.

The separate `image_digest` must also equal SHA-384 of the destination copy.
This gives SPDM a direct Runtime Firmware measurement while the signature
still authenticates the complete boot policy.

## 8. Anti-rollback and key policy

The prototype supports a monotonic minimum security version through an SDM- or
board-protected policy input. If no persistent protected counter is provisioned,
the build must advertise `ANTI_ROLLBACK=VOLATILE_ONLY`; it may test version
comparison logic but may not claim persistent rollback protection.

The Runtime verification private key remains offline. The FPGA stores only an
allowlisted ECDSA-P384 public key descriptor or descriptor hash in the
authenticated Stage 1 image. Firmware-signing keys and device-attestation keys
are separate domains and are never reused.

## 9. PMP, IOPMP, and execute permission

Stage 1 configures PMP so Runtime Firmware can access only its code, secure
workspace, explicitly assigned control registers, and approved shared
ciphertext windows. PMP configuration is locked for the reset epoch.

PMP does not protect against DMA. A fabric `cxltee_iopmp` independently checks:

- initiator/source ID;
- read/write/execute operation;
- base and limit;
- current boot-policy state;
- session/key readiness for protected data windows.

IOPMP entries are writable only before `iopmp_lock`. Lock is one-way until
cold reset. The implementation must deny integer overflow, wraparound ranges,
partial overlaps, unknown source IDs, and accesses spanning two regions.

Each enabled entry carries independent `allow_read` and `allow_write` bits.
An entry with neither bit set is malformed and causes lock to enter the sticky
fail-closed configuration-error state. The HDM AXI path has no execute
transaction, so execute permission is represented only in the hart PMP; no
memory read is treated as an implicit execute grant.

The Stage 1 trust-control CSR page uses the following frozen IOPMP layout:

| Offset | Register | Meaning |
| --- | --- | --- |
| `0x180` | `IOPMP_INDEX` | Entry number. |
| `0x184` | `IOPMP_CONTROL` | `[0]=enable`, `[1]=allow_read`, `[2]=allow_write`. |
| `0x188/0x18c` | `IOPMP_BASE_LO/HI` | Inclusive 64-bit base. |
| `0x190/0x194` | `IOPMP_LIMIT_LO/HI` | Inclusive 64-bit limit. |
| `0x198` | `IOPMP_SOURCE_MASK` | Allowed hardware ingress classes. |
| `0x19c` | `IOPMP_COMMAND` | `[0]=commit entry`, `[1]=lock`; commands are issued separately. |

On the current R-Tile HDM interface, AXI `AWID/ARID` is a transaction ID, not
authenticated PCIe requester identity. Therefore `source_ok` may distinguish
only hardware ingress classes that remain structurally separate at the gate
(for example HDM channel versus a future DMA master). It must not be described
as distinguishing GPU DMA from malicious-host CXL.mem traffic unless a future
interface exposes and authenticates that requester identity. Payload secrecy
against the host continues to rely on authenticated ciphertext, not this tag.

Runtime RAM, Stage 1 BRAM, verification-key storage, measurement registers,
and raw key slots are structurally unreachable from host, CXL, GPU, and DMA
initiators even if an IOPMP programming bug occurs.

## 10. SPDM and inline-crypto enable sequence

After Stage 1 enters `POLICY_LOCKED`, Runtime Firmware may initialize its SPDM
control plane. The only traffic permitted at this stage is the bounded
attestation mailbox/DOE courier path. Bulk CXL data and GPU doorbell writes
remain disabled.

The implemented opaque courier uses two 3,840-byte BRAM banks in one 4 KiB
page. The names below describe direction relative to the Rocket endpoint:

- D2H: Rocket writes and publishes once; the untrusted host reads and consumes;
- H2D: the untrusted host writes and publishes once; Rocket reads and consumes.

This supports requester-style `send_recv()` by publishing the SPDM request on
D2H and accepting the courier's response on H2D. A future responder may use
the same two banks in the reverse message sequence. Only one bank may be
published at a time. Policy revocation immediately removes logical ownership,
masks all reads, and starts a physical BRAM scrub. Byte-valid metadata makes
unwritten bytes read as zero, so a partially written message cannot expose a
previous owner's BRAM contents.
Session revocation drives a separate `security_clear` input because the boot
policy intentionally keeps `control_plane_enable` asserted in
`POLICY_LOCKED` so a new peer can be attested. Thus revocation purges the old
message immediately without disabling the control plane needed for recovery.

The host and Rocket have separate register views over the same page. The
Rocket-facing view frozen in `sb_attestation_transport.h` is:

| Offset | Rocket operation | Meaning |
| --- | --- | --- |
| `0x000..0xeff` | write/read | D2H request bytes / H2D response bytes |
| `0xf00` | read | H2D response length |
| `0xf08` | read | H2D pending |
| `0xf10` | write-one | consume H2D response |
| `0xf18` | write | stage D2H request length |
| `0xf20` | write-one | publish D2H request |
| `0xff0` | read | `[0]=H2D pending`, `[1]=D2H pending`, `[2]=sticky error` |

The host view preserves the complementary contract: `0xf00` stages H2D
length, `0xf08` publishes H2D, `0xf10` reports D2H length, `0xf18` reports D2H
pending, and `0xf20` consumes D2H. The mailbox is transport only: it neither
parses SPDM nor makes an attestation decision. `sb_attestation_send_recv()`
adds bounded polling, exact-length transfer, final-word zero padding, and
caller-output zeroization on failure. A timeout leaves the outstanding D2H
message owned by the courier and therefore requires reset/recovery before a
retry; it is never silently overwritten.

The attestation decision binds:

- FPGA configuration/security-mode evidence;
- Stage 1 version;
- Runtime manifest digest and security version;
- IOPMP policy digest and lock state;
- debug lifecycle state;
- peer evidence, session ID, epoch, direction, stream ID, and algorithms.

Only an accepted decision may set `attestation_authorized`. Session keys enter
write-only active/next slots. The existing `secure_session_cdc` performs the
atomic destination snapshot. The hardware policy enters `RUN` only after the
inline AES-GCM translator reports `session_ready`.

Data records continue to bind at least:

```text
session_id || epoch || direction || stream_id || sequence || length
```

Authentication completes before plaintext is released to downstream state.
Revocation and rotation follow the existing secure-crypto lifecycle design and
zeroize both key schedules and buffered records.

## 11. Reset, failure, and recovery

All resets assert deny-all admission asynchronously or through a reset-safe
synchronizer before releasing functional logic. Warm CXL reset and FLR revoke
the session and keys even if the Rocket hart is stalled.

Security failures are sticky until cold reset:

- malformed manifest;
- unsupported algorithm/key ID;
- image bounds or entry-point violation;
- rollback violation;
- SHA-384 or ECDSA self-test failure;
- destination digest mismatch;
- signature failure;
- PMP/IOPMP readback or lock failure;
- debug policy violation;
- fatal authenticated-record error.

Failure status may be read through a non-secret diagnostic CSR. No failure
path exposes digests of secret runtime data, raw keys, candidate plaintext, or
signature workspace. Production recovery accepts only a separately signed
recovery image under the same fixed-address and rollback rules.

## 12. Development and production separation

Link/electrical bring-up remains supported as a distinct artifact, never as a
runtime branch inside the secure image:

- `make stage0` builds the production-behavior Stage 0 and enforces all checks.
- `make bringup-image` builds a visibly marked development image with security
  admission permanently disabled or restricted to a non-confidential test
  aperture.
- The development image reports a different measurement and cannot produce
  `SECURITY_MODE=PRODUCTION` attestation evidence.

There is no `BRINGUP_MODE` code path that drops the production data fence.

## 13. Verification requirements

### 13.1 Build-time proof

1. A normal Stage 0 build contains no dynamic sections or relocations and fits
   entirely below `0x8000_1000`.
2. Deliberately adding one byte beyond the ROM limit makes the build fail
   before padding.
3. Stage 1 and Runtime RAM link maps remain inside their frozen regions.
4. Generated ROM/BRAM hex files reproduce the hashed ELF loadable bytes.

### 13.2 Stage 1 unit tests

Tests use independently generated ECDSA-P384/SHA-384 vectors and cover:

- valid image authorization and exact measurement recording;
- bad magic, version, header size, flags, algorithm, and key ID;
- zero/oversized image, slot overflow, offset overflow, misalignment, and
  entry outside the image;
- wrong digest, wrong signature, wrong public key, and post-copy mutation;
- rollback rejection and exact-boundary acceptance;
- short boot-media reads and I/O errors;
- workspace and candidate-image clearing on every failure.

### 13.3 RTL simulation/formal properties

The RTL proof suite must establish:

```text
!RUN |-> !data_grant
data_grant |-> keyed && session_ready && range_ok && source_ok && op_ok
!iopmp_locked |-> !bulk_data_enable
FAIL_STOP |=> FAIL_STOP until cold_reset
session_revoke |=> !data_grant
```

Directed tests attempt host, DMA, and unknown-source access to every secure
region before verification, during verification, after lock, during RUN, and
after revocation. Key-slot readback always returns an error or zero.

### 13.4 Hardware proof gates

Hardware acceptance is separate from simulation:

1. authenticate and load the intended IA-780i configuration;
2. prove the production measurement changes when Stage 1 or security RTL
   changes;
3. prove invalid Runtime Firmware leaves CXL bulk data inaccessible;
4. prove the intended FPGA HDM enumerates and its served BAR does not return
   unsupported requests;
5. prove GPU DMA reaches the FPGA HDM without using host DRAM;
6. prove real GPU/SPDM/GSP interoperability before claiming device-hosted GPU
   confidential-computing control.

## 14. Implementation decomposition

This specification is implemented in dependency order:

1. strict Stage 0 build and minimal reset/handoff code;
2. local Stage 1/Runtime memories and hardware boot-policy FSM;
3. manifest parser, bounded media reader, SHA-384/ECDSA-P384 verifier, and
   destination-copy verification;
4. PMP/IOPMP configuration and lock enforcement;
5. SDM configuration-authentication evidence, serial-flash mailbox, and TRNG;
6. SPDM platform adapter and attestation-to-admission binding;
7. inline authenticated-record data path and session lifecycle integration;
8. live CXL/FPGA/GPU gates.

Each step has its own failing tests before production code and may strengthen
the implementation without weakening the final architecture. A passing local
step never substitutes for a later live-hardware gate.

## 15. Authoritative relationship to existing documents

This document adds the missing secure-boot foundation beneath:

- `2026-08-01-secure-crypto-lifecycle-design.md`, which remains authoritative
  for key rotation, revocation, and record zeroization;
- `2026-06-07-cxl-secure-gpu-pull-stream-design.md`, which remains the
  no-host-bounce data-plane target;
- `cxl-secure-cpu-gpu-transfer-research-assessment.md`, which remains the
  claim-discipline and evaluation boundary.

The externally supplied `HW-HANDOFF.md` and `DESIGN.md` are not present in the
current `cxltee` checkout. Their register contracts and GPU-control claims are
inputs to later integration, not evidence that the corresponding firmware or
hardware is already implemented here.
