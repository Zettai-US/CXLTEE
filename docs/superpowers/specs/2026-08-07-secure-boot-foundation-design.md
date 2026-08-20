# Secure-Booted Near-CXL RISC-V TEE Foundation Design

**Date:** 2026-08-07  
**Target:** BittWare IA-780i, Agilex 7 `AGIB023R18A1E2VR0`, R-Tile CXL 1.1 Type-2  
**Status:** Implementation active; the Stage 0/Stage 1 chain, SDM-SPDM root
verification, signed Runtime verification, private Runtime/workspace RAM,
PMP/IOPMP admission, S-mode handoff, GPU-requester trust path, distinct
producer/GPU key domains, and the inline authenticated-record path are
implemented and locally tested. The SDM-backed device-identity signer, private
FCS workspace, TD-facing responder, and producer-key gate are now integrated;
production root/key/profile provisioning, a corrected current SOF, and
live-silicon proof remain open.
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

   Here `keyed` is deliberately stronger than "the GPU session produced a
   key": it requires a valid producer/TD ingress key and the generation-matched
   NVIDIA H2D/D2H pair. The three domains are never aliases.

5. Reset, verification failure, attestation failure, session revocation, or a
   fatal authentication error returns the endpoint to a deny-all state and
   zeroizes runtime key material.

This design does not claim PCIe/CXL IDE, TDISP, TDX Connect, protection against
physical probing, or protection against traffic-analysis and timing channels.
NVIDIA SPDM/GSP interoperability is a separate downstream proof gate; local
firmware or RTL tests do not prove it.

## 3. Pre-implementation defects this design corrected

The August 7 baseline did not implement the chain above. The active `cxltee`
branch now addresses these defects; this list is retained to define the
regressions that build-time checks must continue to reject:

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
- `sdm_mailbox.sv` is a compatibility shim whose historical register map and
  command `0x10 = GET_RANDOM` do not match the Agilex 7 Mailbox Client. In the
  documented SDM command set, `0x10` is `GET_IDCODE`; no Agilex 7 random-byte
  operation has been established. The shim cannot be treated as a
  cryptographic entropy source or as evidence of authenticated configuration.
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

#### 4.1.1 Production SDM evidence contract

The root gate can consume a provider-neutral hard-evidence boundary:

```text
sdm_evidence_valid
configuration_authenticated
production_lifecycle
debug_locked
configuration_measurement[383:0]
```

The first four signals, when used, must originate in an authenticated hard
security path or an adapter whose authenticity is independently established by
that path. The corresponding hard-evidence predicate is:

```text
root_of_trust_ready = sdm_evidence_valid
                   && configuration_authenticated
                   && production_lifecycle
                   && debug_locked
                   && configuration_measurement != 0
```

There is also a bootstrap-safe Stage 1 evidence path. The FPGA configuration
contains Stage 0, Stage 1, and the verifier, and production device lifecycle
must prevent loading an unauthenticated configuration. Stage 0 may therefore
enter Stage 1 before `root_of_trust_ready`; otherwise the verifier needed to
obtain SDM evidence could never run. Stage 1 then authenticates SDM over SPDM,
checks its certificate, signed fresh measurements, production/debug policy,
and commits one immutable evidence record. A malformed or second commit makes
root loss sticky.

`root_of_trust_ready` is mandatory before `RUNTIME_VERIFIED`, Runtime execute,
the control plane, or any data-plane admission. For the hard-evidence path,
loss of a live evidence bit or measurement change is fatal for the reset
epoch. The 384-bit measurement is retained for later attestation; it is not
itself a substitute for either authenticated evidence path.

A fabric constant, parameter, unsigned development bitstream, or firmware
write must never assert `configuration_authenticated`. An attacker able to
load an unauthenticated bitstream could make any fabric-only constant true, so
such a construction would be circular evidence rather than a root of trust.
The current RTL ties the optional hard-evidence pins invalid and relies on the
verified Stage 1 SPDM commit. Consequently a locally generated unsigned `.sof`
is only a development artifact: the production claim additionally requires
live proof that the Agilex lifecycle/configuration policy rejects unsigned
configuration and that the signed SDM measurement identifies the intended
bitstream. Tests prove only the consuming and verifier logic.

#### 4.1.2 Entropy is a separate trust dependency

Runtime entropy is not sourced from the historical shim's invented command
`0x10`. The production binding uses the SDM Firmware Cryptographic Service
`RANDOM_GEN` command `0x80`, documented in Altera's current Arm Trusted
Firmware implementation as a zero-argument request returning exactly eight
32-bit words. The firmware still keeps a provider-neutral all-or-failure
boundary so the source can be tested and so a future approved conditioned DRBG
can replace or sit above the raw service without changing SPDM.

The generic adapter rejects provider errors, short output, all-zero output,
and repeated adjacent words; it wipes the caller's entire destination on every
failure. Missing providers fail closed. Entropy readiness gates creation of a
new SPDM/secure session, but it does not replace SDM configuration evidence and
does not need to delay Stage 1 firmware verification.

The generated Mailbox Client carries the RNG command, documented SDM
attestation/MCTP commands, and serial-flash operations. Its Avalon-MM FIFO
interface is frozen to the vendor layout: command
data/EOP at word addresses `0/1`, command-space information at `2`, response
data/fill information at `5/6`, and interrupt/timer registers at `7..10`.
Software must encode the documented command header and drain the complete
response. References:
[Commands and Responses](https://docs.altera.com/r/docs/683673/26.1/agilextm-7-configuration-user-guide/commands-and-responses),
[Operation Commands](https://docs.altera.com/r/docs/683510/24.2/mailbox-client-with-avalon-streaming-interface-ip-user-guide/operation-commands),
and [Using the Mailbox Client IP](https://docs.altera.com/r/docs/683290/25.1.1/mailbox-client-ips-user-guide/using-the-mailbox-client-ip).
The exact command and eight-word response contract are also pinned to
[Altera's FCS implementation](https://github.com/altera-fpga/arm-trusted-firmware/blob/2ea5afda7f34774ddcc677fb3a728fa57f780a1e/plat/intel/soc/common/sip/socfpga_sip_fcs.c).

### 4.2 Trusted memory layout

The Rocket-local address map is frozen as follows:

| Range | Size | Owner | Execute policy |
| --- | ---: | --- | --- |
| `0x8000_0000..0x8000_0FFF` | 4 KiB | Stage 0 ROM | RX, immutable |
| `0x8000_1000..0x8002_0FFF` | 128 KiB | Stage 1 BRAM/TCM | RX after reset, bitstream-bound |
| `0x8004_0000..0x8007_FFFF` | 256 KiB | Runtime secure RAM | NX until verification succeeds |
| `0x8008_0000..0x8008_FFFF` | 64 KiB | Secure workspace/stack | RW, never executable |

These regions are served inside `rv64_cxl_top`; they are unconditionally
removed from the host-reachable CXL/EMIF route even while a local slave is
backpressured. Host CXL.io, CXL.mem, GPU DMA, and other fabric masters have no
address route to them. Runtime writes are allowed only before the first
`runtime_exec_enable`. That event sets a sticky write lock until reset; later
deassertion cannot reopen writes. AXI `ARPROT[2]` instruction reads are denied
until the live execute policy is true. Workspace instruction reads are always
denied.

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
5. `RUN`: GPU attestation policy passed, the producer/TD secure session supplied
   its independent ingress key, and the complete active session/key snapshot
   is ready; admitted data requests may flow.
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
&& gpu_h2d_key_valid
&& gpu_d2h_key_valid
&& producer_ingress_key_valid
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

Any failure sends the hardware policy directly to `FAIL_STOP` and does not
return to the caller. Digest/signature/media failures clear the complete
candidate Runtime destination and verification workspace. Once PMP or execute
locking has begun, a later admission failure leaves the already-authenticated
candidate private and inaccessible rather than attempting a write through a
locked RX mapping; reset reinitializes the local security epoch.

### 6.1 SDM identity and configuration authentication

Before committing the hardware root-gate payload, Stage 1 executes a strict
SPDM 1.2 requester profile over SDM Mailbox command `0x194`:

```text
GET_VERSION -> GET_CAPABILITIES -> NEGOTIATE_ALGORITHMS
            -> GET_DIGESTS -> GET_CERTIFICATE (bounded chunks)
            -> GET_MEASUREMENTS (fresh nonce, signed, all measurements)
```

The profile requires DMTF measurements, SHA-384, ECDSA-P384, responder
`CERT_CAP`, and signed-measurement capability. It rejects downgrade, SPDM
`ERROR`, reserved-field violations, inconsistent certificate remainders,
nonzero mailbox padding, and any negotiated algorithm outside that exact
profile. The fetched slot-0 certificate-chain bytes must hash to the slot-0
value returned by `DIGESTS`.

The certificate chain is then validated to the bitstream-bound Altera root;
the validated P-384 leaf key verifies the SPDM 1.2 measurement signature over
the exact VCA transcript, fresh request nonce, and response. Only then is the
Altera device-state policy checked and the SHA-384 of the complete measurement
record converted to the write-once root-gate evidence. Transport success alone
cannot set any authenticated predicate.

The checked-in `firmware/stage1/generated/sb_sdm_root_profile.c` deliberately
contains no root and returns failure. A deployment must generate a strong
profile from an audited root certificate and signed-RIM-derived device-state
expected/mask values:

```bash
make -C firmware stage1-profile \
  SDM_ROOT_DER=/secure/provisioning/altera-root.der \
  SDM_DEVICE_STATE_EXPECTED=<16 canonical hex digits> \
  SDM_DEVICE_STATE_MASK=<16 canonical hex digits> \
  SDM_VALIDATION_DATE=YYYY-MM-DD
```

The validation date is a trusted build-time date in BearSSL's day epoch. This
prototype does not yet implement a trusted runtime clock or online revocation;
those remain explicit deployment limitations. Test Altera roots, unsigned
CoRIM/RIM input, or a zero policy mask must not be used for a production image.

The linked Stage 1 currently allocates 67,144 bytes, including its static SPDM,
flash, profile, and verification workspaces. Its largest measured local frame
is 4,480 bytes in X.509 validation; the linker reserves 16 KiB for the complete
BearSSL call chain inside the 128 KiB TCM.

### 6.2 Boot-media abstraction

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

The SDM adapter uses the documented serial-flash commands `QSPI_OPEN (0x32)`,
`QSPI_SET_CS (0x34)`, bounded `QSPI_READ (0x3a)` chunks of at most 1,024 words,
and `QSPI_CLOSE (0x33)`. It owns the flash only during verification, rejects
unaligned/overflowing reads, and atomically wipes the output on any mailbox
failure.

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

Runtime packaging is deliberately split so Stage 1 tooling never needs the
offline private key. First, prepare the zero-signature manifest and exact
48-byte prehashed signing input:

```bash
python3 firmware/tools/build_runtime_image.py prepare \
  --elf runtime.elf --image runtime.bin \
  --image-version 1 --security-version 7 \
  --entry-point 0x80040000 --key-id 3 \
  --manifest runtime.manifest --digest runtime.sha384
```

After an HSM or offline signer produces a raw 96-byte P-384 `r||s` signature
over `runtime.sha384` using ECDSA with a prehashed SHA-384 input, finalize the
slot image:

```bash
python3 firmware/tools/build_runtime_image.py finalize \
  --elf runtime.elf --image runtime.bin --manifest runtime.manifest \
  --signature runtime.sig --public-key runtime-p384.pub \
  --slot-size 0x80000 --output runtime-slot.bin
```

Both operations run the Runtime ELF policy checker, independently extract a
flat image with the RV64 `objcopy`, and require it to be byte-exact with
`runtime.bin`. Finalization also recomputes the destination image digest and
signed digest, validates the public point, verifies the external signature,
and only then inserts it and pads the slot with erased-flash `0xff` bytes.
An arbitrary flat binary cannot enter the signing workflow without a matching
ELF that satisfies the executable-memory contract.

## 8. Anti-rollback and key policy

The prototype supports a monotonic minimum security version through an SDM- or
board-protected policy input. If no persistent protected counter is provisioned,
the build must advertise `ANTI_ROLLBACK=VOLATILE_ONLY`; it may test version
comparison logic but may not claim persistent rollback protection.

The Runtime verification private key remains offline. The FPGA stores only an
allowlisted ECDSA-P384 public key descriptor or descriptor hash in the
authenticated Stage 1 image. Firmware-signing keys and device-attestation keys
are separate domains and are never reused.

The checked-in `firmware/stage1/generated/sb_runtime_profile.c` has no implicit
development key and returns failure. Production provisioning consumes one
audited JSON profile containing the flash slot, nonzero rollback floor,
uncompressed on-curve P-384 public keys, hart PMP windows, and fabric IOPMP
entries:

```bash
make -C firmware stage1-runtime-profile \
  RUNTIME_PROFILE_CONFIG=/secure/provisioning/runtime-profile.json
```

The generator pins Runtime RAM to `0x8004_0000/256 KiB`, workspace to
`0x8008_0000/64 KiB`, validates every P-384 point on `secp384r1`, requires the
key mask to match the generated keyring exactly, and requires the S-mode MMIO
window to retain the hardware fail-stop command. It does not create or import
private signing keys.

## 9. PMP, IOPMP, and execute permission

Stage 1 configures PMP so Runtime Firmware can access only its RX code, secure
workspace, explicitly assigned control registers, and approved shared
ciphertext windows. PMP configuration is locked for the reset epoch.

### 9.1 Signed Runtime ELF contract

The reference S-mode Runtime uses two program segments and no relocations:

| Object | VMA / permission | Signed-image LMA | Rule |
| --- | --- | --- | --- |
| `.text`, `.rodata` | `0x8004_0000..0x8008_0000`, RX | same address | immutable after first execute |
| Stage-1 handoff | `0x8008_0000..0x8008_0100`, read by Runtime | not part of Runtime image | reserved ABI page prefix |
| `.data` initializer | `0x8008_0100..`, RW/NX | contiguous after RX text | startup copies signed bytes to workspace |
| `.bss` | workspace RW/NX | none | startup clears before C |
| stack | `0x8008_c000..0x8009_0000`, RW/NX | none | fixed 16 KiB reservation |

`firmware/tools/check_runtime_elf.py` requires exactly one RX and one RW
`PT_LOAD`, rejects RWX, executable workspace, writable Runtime sections,
dynamic sections, relocations, out-of-range load bytes, handoff/stack overlap,
and a noncanonical entry point. It also checks that the S-mode trap reaches a
fail-stop sequence that writes `FORCE_FAIL`, fences, and parks. The linker
assertions and checker are complementary: the linker makes the intended image,
while the checker treats the linked ELF as untrusted build output.

The shared `firmware/include/cxltee_runtime_handoff.h` freezes the 64-byte
Stage1-to-Runtime ABI: magic, version, security version, and the exact SHA-384
measurement of the verified destination copy. Runtime validates that record,
loads only a provisioned NVIDIA root/RIM profile, establishes the GPU SPDM
requester session, validates the returned certificate chain to that root, and
uses the validated P-384 leaf key to verify the SPDM 1.1
`KEY_EXCHANGE_RSP` signature over the signed transcript. Secured application
exchange, measurement retrieval, and CC-key release are all refused until that
identity binding succeeds. Runtime then verifies the fresh evidence through
`gv_verify()`, authorizes that exact session, and derives the NVIDIA H2D/D2H
pair into fabric. The checked-in profile intentionally fails closed. Even with
a provisioned GPU profile, Runtime cannot request `RUN` until the separate
producer/TD responder session has installed its ingress key; GPU keys alone are
an incomplete key set.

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
page. Logical messages are up to 8 KiB and are carried as one or more
contiguous ownership frames, so the 4,121-byte captured Blackwell evidence and
its secured envelope do not require a larger BAR aperture. The names below
describe direction relative to the Rocket endpoint:

- D2H: Rocket writes and publishes once; the untrusted host reads and consumes;
- H2D: the untrusted host writes and publishes once; Rocket reads and consumes.

This supports requester-style `sb_attestation_send_recv()` by publishing the
SPDM request on D2H and accepting the courier's response on H2D. The implemented
responder-style `sb_attestation_recv_send()` performs the reverse sequence:
it receives and strictly reassembles an H2D request, invokes the responder, and
publishes the fragmented D2H response. Only one bank may be published at a
time. Policy revocation immediately removes logical ownership,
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
| `0xf28/0xf30/0xf38` | read | H2D frame offset / logical total / `[0]=FIRST,[1]=LAST` |
| `0xf40/0xf48/0xf50` | write | stage D2H frame offset / logical total / flags |
| `0xff0` | read | `[0]=H2D pending`, `[1]=D2H pending`, `[2]=sticky error` |

The host view preserves the complementary contract: `0xf00` stages H2D
length, `0xf08` publishes H2D, `0xf10` reports D2H length, `0xf18` reports D2H
pending, and `0xf20` consumes D2H. Host-written H2D metadata uses
`0xf28/0xf30/0xf38`; host-readable D2H metadata uses `0xf40/0xf48/0xf50`.
Legacy messages that leave all metadata zero normalize to one `FIRST|LAST`
frame. Multi-frame receivers require offset zero on `FIRST`, exact contiguous
offsets thereafter, one stable bounded logical total, and `LAST` exactly when
`offset + frame_length == total`; malformed continuations are consumed and the
whole partially reassembled output is zeroed. The mailbox is transport only:
it neither parses SPDM nor makes an attestation decision. Both transport
directions add bounded polling, fragmentation/reassembly, exact-length
transfer, final-word zero padding, and caller-output zeroization on failure. A
requester timeout leaves the outstanding D2H message owned by the courier and
therefore requires reset/recovery before a retry; it is never silently
overwritten.

The attestation decision binds:

- FPGA configuration/security-mode evidence;
- Stage 1 version;
- Runtime manifest digest and security version;
- IOPMP policy digest and lock state;
- debug lifecycle state;
- peer evidence, session ID, epoch, direction, stream ID, and algorithms.

Only an accepted GPU decision may set `attestation_authorized`. The NVIDIA
H2D/D2H session pair and producer/TD ingress session key enter different
write-only active/next vaults. The existing `secure_session_cdc` performs the
atomic destination snapshot. The hardware policy enters `RUN` only after all
three active keys exist and the inline AES-GCM translator reports
`session_ready`.

### 10.1 Frozen CC platform and fabric-ratchet contract

The imported CC requester is bound to hardware only through `cc_platform_t`.
The production requester requires five capabilities: opaque `send_recv`, exact
validated `random`, write-only `key_install`, fabric `kdf_seed`, and fabric
`kdf_derive`. `now_ms` is optional. The responder additionally requires
`sign`. The generated Agilex Mailbox Client now has `HAS_OFFLOAD=1`; its crypto
AXI manager terminates in a private 64 KiB on-chip workspace inside the generated
subsystem and is not exported. Runtime imports an SDM-wrapped P-384 identity
object, challenge-binds it to the provisioned leaf key, and only then exposes
the signer callback to the responder. The checked-in identity profile is empty,
so an unprovisioned image still fails closed. No firmware-embedded identity
private key is an acceptable substitute.

`sb_cc_platform.c` binds those services to the attestation courier, independent
entropy provider, and the Stage 1 trust page. Multi-byte secret values use one
unambiguous convention: word 0 holds secret bytes 0..3 in big-endian byte order
and becomes bits `[255:224]`. Secret staging words always read as zero and are
erased on handoff, reset, or security zeroize.

| Offset | Access | Meaning |
| --- | --- | --- |
| `0x200..0x21c` | write-only | direct AES-256 key staging words 0..7 |
| `0x220` | write | install `[0]`, GPU RX/D2H `[1]`, next `[2]`, producer `[3]`; rotate `[8]`, GPU RX/D2H `[9]`, producer `[10]` |
| `0x224` | read | install done, rotate done, rotation error |
| `0x240..0x25c` | write-only | one-time SPDM export-master-key staging |
| `0x260` | write | bit 0 seed, bit 1 derive, bit 2 clear reported KDF error |
| `0x264` | read | seeded, busy, done, error, seed-done, derive-done |
| `0x268` | read | non-secret ratchet generation only |

The fabric implements the Blackwell GPU schedule as exact
HKDF-SHA256-Expand calls:

```text
seed_0     = Expand(exportMasterKey, "ce_channel")
h2d_n      = Expand(seed_n, "update_key1")
d2h_n      = Expand(seed_n, "update_key2")
seed_{n+1} = Expand(seed_n, "update_keyseeed")
```

The misspelled final label is wire format. Generation zero populates empty
active TX/RX slots. Later generations populate both next slots and promote the
pair at one clock edge; traffic therefore cannot observe mixed-generation
directional keys. Revocation, hard-root loss, and the boot-policy zeroize erase
the resident seed, temporary outputs, generation, and all vault banks.

Independent firmware-generated vectors for master key `00 01 .. 1f` are used
by the RTL test and the composed trust-controller test. This proves byte-exact
agreement for two generations, including H2D/D2H separation and the pair
rotation rule. It is local cross-implementation evidence, not live Blackwell
interoperability.

The producer domain is not derived from that Blackwell ratchet. Once the
device's SPDM responder session with the TD/producer reaches `ESTABLISHED`, the
firmware helper exports that session's SPDM export master secret and derives:

```text
producer_ingress = HKDF-Expand(
    producer_export_master_secret,
    "cxltee producer ingress v1" || LE32(producer_session_id), 32)
```

It installs the result through logical slot 4 (or slot 5 for next generation)
and wipes the firmware copies. The current forward translator therefore maps
K1 to `producer_ingress` for decrypt/authenticate and K2 to NVIDIA H2D for
encrypt/authenticate. NVIDIA D2H remains resident only for the future reverse
GPU-to-producer path; substituting D2H for K1 is forbidden.

The copied requester/verifier snapshot currently links to 59,917 bytes
(`text=58,581`, `data=1,320`, `bss=16`) under the RV64 size probe. Moving the
responder's secured-message temporaries into its caller-owned object reduced
`cc_responder_handle` from an 8,560-byte frame to below the reported top eight;
the largest individual frame is now `gv_verify` at 4,480 bytes. The complete
Runtime image is 53,576 bytes, uses 32,128 bytes of static workspace, and retains
a dedicated 16 KiB stack. Peak call-chain analysis and interrupt headroom still
matter; individual frame size alone is not a stack proof.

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
5. Private Runtime/workspace decodes suppress `mem_aw_valid`/`mem_ar_valid`
   without depending on a successful local handshake.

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
- profile rejection for off-curve keys, zero rollback floor, W+X Runtime PMP,
  malformed IOPMP entries, and missing fail-stop MMIO access;
- ordered initialization of all IOPMP slots, one-way lock, evidence readback,
  RX PMP encoding, and rejection of every incomplete admission operation.

### 13.3 RTL simulation/formal properties

The RTL proof suite must establish:

```text
!RUN |-> !data_grant
data_grant |-> keyed && session_ready && range_ok && source_ok && op_ok
keyed |-> gpu_h2d_valid && gpu_d2h_valid && producer_ingress_valid
!iopmp_locked |-> !bulk_data_enable
FAIL_STOP |=> FAIL_STOP until cold_reset
session_revoke |=> !data_grant
```

Directed tests attempt host, DMA, and unknown-source access to every secure
region before verification, during verification, after lock, during RUN, and
after revocation. Key-slot readback always returns an error or zero. The
current local RTL regression contains twelve simulations plus lint/static
wiring checks; the composed tests specifically prove that a GPU H2D/D2H pair
alone cannot enter `RUN`, that adding the producer key completes admission,
and that revocation clears every domain.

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
   confidential-computing control;
7. provision a non-exportable SDM-wrapped device identity and demonstrate the
   integrated TD-to-device SPDM responder on real hardware before claiming the
   producer key is hardware-rooted; generated offload RTL and local KATs alone
   do not establish that claim.

## 14. Implementation decomposition

This specification is implemented in dependency order:

1. strict Stage 0 build and minimal reset/handoff code;
2. local Stage 1/Runtime memories and hardware boot-policy FSM;
3. manifest parser, bounded media reader, SHA-384/ECDSA-P384 verifier, and
   destination-copy verification;
4. PMP/IOPMP configuration and lock enforcement;
5. SDM configuration-authentication evidence and boot-policy binding;
6. documented SDM serial-flash mailbox integration plus an independent,
   validated entropy provider;
7. SPDM platform adapter and attestation-to-admission binding;
8. inline authenticated-record data path and session lifecycle integration;
9. live CXL/FPGA/GPU gates.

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
