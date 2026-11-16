# Runtime control path and qualification

The runtime establishes the FPGA responder and checks the selected TD trust
profile before sending a GPU request through that TD. The default profile
requires a complete Intel production proof; a separately compiled operator lab
profile requires fresh signed operator approval and endpoint possession. It
does not assert Intel attestation. The host only carries
encrypted records. GPU certificate/session authentication and measurement
verification precede persistent GPU key derivation in RISC-V C.

Startup now follows this order:

1. Validate the Stage-1 handoff, GPU root/measurement profile and SDM-backed
   device identity. Open the device signer and private platform services.
2. Load the immutable TD policy, obtain a nonce-bound signed time anchor and
   advance it with the private Rocket cycle counter. Require the entire UTC
   uncertainty window to fit credential validity. Establish the FPGA SPDM
   responder and run encrypted TD enrollment. Production quote/certificate/
   collateral checks and endpoint possession run inside firmware.
3. Send the authenticated COMMIT acknowledgment, check admission again, move
   the admission state, and erase enrollment storage before reusing it.
4. Initialize the GPU requester with the typed TD relay. Verify the GPU chain,
   handshake signature and measurement report using the current trusted time
   sampled by TD admission, then derive persistent NVIDIA RM key state in C.
5. Derive the TD producer readiness key from the established responder and
   install it in its write-only vault. Require the native bitstream profile,
   POLICY_LOCKED, producer-key-ready and no installed native slot or committed
   CXL context. Start the authenticated RM service bound to both sessions.
   Its encrypted terminal GPU-relay HANDOFF/ACK transfers ownership to RM while
   preserving the TD SPDM record counters.
6. For NATIVE_BIND, compare the TD RM's reported live CE H2D keyOut with the
   firmware's C-derived channel key, pin the channel and install that C-derived
   K2 in the protected native slot. Its real authority plus the TD producer
   domain allows hardware policy to enter RUN. Ordinary legacy H2D/D2H vault
   keys cannot substitute for the native slot.
7. Wait for native key readiness, RUN and an idle session transport, then
   COMMIT the generation to the three-domain lifecycle owner. Require a fresh
   destination-domain CONTEXT_LIVE receipt before returning bind success.
   Generation must fit the hardware's nonzero 32-bit epoch. Slot readiness
   alone cannot open HDM: the CXL admission gates also require the committed
   session and their existing IOPMP/lifecycle checks. Failed or ambiguous
   activation revokes the native slot and secure session.
8. Accept an RM-owned effective IV and device-local CXL addresses only through
   an encrypted NATIVE_RESERVE request while the native session is active.
   Derive the record-specific K1, reserve hardware, then allow the TD to publish
   ciphertext. `td_native_flow_run_page` composes authenticated RESULT, native
   GPU submit/completion, bounded drain, ACK and mapping release. Failures
   quarantine the reservation and retain mappings. A successful software or
   RTL test does not prove physical GPU consumption or drain.
9. Poll TD admission/time validity and hardware trust/teardown continuously.
   Renew the one-second hardware lease only after a successful control poll
   and while the native session remains active. Busy transport defers renewal;
   stalled firmware cannot renew the lease. Expiry/revocation closes the slot,
   committed context and software sessions. The actual NVIDIA provider,
   writable encrypted-ingress mapping and deployed TD/time policy remain
   necessary for physical CC-on E2E qualification.

The previous automatic initial-key/producer-key/activation sequence is no
longer reachable from `runtime_main`. A verified GPU alone cannot substitute
for complete TD admission. Expiry or session replacement closes the software
state; runtime failure/teardown separately requests hardware revocation.

## Native hardware status contract

Session status bits 0..4 retain transport-ready, profile-key-ready, raw crypto
readiness, legacy GPU-pair readiness and producer readiness. Bit 5 identifies
compiled native MMIO ownership; bit 6 reports the synchronized committed CXL
context, qualified by zeroize and lifecycle closure. Both are read-only.
Raw native K2 readiness and CONTEXT_LIVE must remain separate: the lifecycle
owner requires RUN before accepting a candidate, so making RUN depend on the
candidate's receipt would recreate the startup deadlock. Policy, IOPMP and
actual session validity jointly gate data access. The firmware and new RTL must
be deployed together; the native runtime refuses images without bit 5.

The revoke command is issued even while the transport is busy. Policy zeroize
closes local admission immediately; CXL slot/context cleanup still requires the
existing CDC and teardown protocol. A revoke command is not a drain receipt.

## Authenticated RM service contract

Native CXLTC001 ingress uses a fixed public `CXLS || zero64` GCM IV in the
existing RTL. It must not use the session-wide producer-vault K1 for successive
pages. `cc_ingress.c` now derives each record key with HKDF-Expand-SHA384 from
the authenticated TD SPDM exporter, the NUL-terminated domain
`CXLTEE native ingress record v1`, LE32 session ID, LE64 reservation ID, and
the complete canonical 128-byte header. The runtime computes the same key from
its authenticated RESERVE request; a stored header cannot choose the key.
This changes the native key schedule, so the TD client and runtime must be
updated together. Legacy diagnostic StorageSession fixtures are not deployment
records and do not establish compatibility with the new schedule.

`cc_session_seal_ingress` burns the TD session's reservation high-water mark
before encryption. It returns one private 4,352-byte ciphertext record with
zero padding; a repeated, stale or exhausted reservation is rejected. Do not
restore this state or retry an ambiguous publication under another plaintext.
`td_native_flow_run_page` pins the mappings, seals one private 4-KiB page,
obtains authenticated RESERVE acceptance, then publishes only ciphertext
through the bounded ingress callback and erases its scratch. Input cannot be
written before RESERVE: the board's native ingress only accepts writes while
that context is active. The flow then performs result/submit/completion/drain/
ACK/release. A failed publication quarantines the reservation and mapping
before any GPU submit; remote timeout/revocation must retire the active FPGA
context, so publication failure cannot immediately free its addresses.
The callback still requires an actual writable encrypted-ingress mapping and
visibility fence; these APIs do not change the current read-only guest window.

`td_rm_service.h` defines both private endpoints. Runtime starts the server only
after `gv_verify`, hardware GPU authorization, and `cc_session_rm_start`. The
trusted TD client must already authenticate the FPGA and complete enrollment.
Both endpoints use the same SPDM record counters as the GPU relay, so the TD
provider must serialize direction changes and all commands. No concurrent use,
automatic retry, session restoration or reinitialization on a live channel is
permitted. INFO exposes free capacity and the current CE ratchet position so RM
can preflight a GPU operation; any ambiguous operation requires session teardown.

The ordinary request header is64 bytes: `CTRM`, version1, opcode, reserved2,
transaction LE64, key-ID LE32, reserved4, cookie LE64, generation LE64,
next-generation LE64, reserved16. Responses echo canonical fields with opcode
bit7 set and actual generation, followed by64 key bytes. Global keys occupy the
first32 bytes with a zero tail; channel keys are H2D32 then D2H32. INFO and retire
carry zero key bytes. INFO returns capacity in ID, last-cookie in cookie and CE
ratchet generation in generation. All reserved bytes and unused request fields
must be zero. Ordinary encrypted records are88 and152 bytes respectively.

Operations1..7 are GLOBAL_GET, GLOBAL_UPDATE, CHANNEL_ALLOC, CHANNEL_GET,
CHANNEL_ROTATE, CHANNEL_RETIRE and INFO. Global reads specify the expected
generation; updates return its successor. Allocation requires generation0 and
the next global CE ratchet position; rotation names the current channel
generation and next ratchet position. Cookies strictly increase even after
retirement. Pinned channels cannot rotate/retire. Operation8 is NATIVE_BIND:
it uses a 96-byte plaintext request (120-byte encrypted record), the normal
header with channel cookie and generation, followed by the TD RM's 32-byte CE
H2D keyOut. Its encrypted reply contains no key. The native session ID comes
from the server's authenticated TD responder; the request cannot supply it.
The native slot's write-only key words receive the firmware C-derived key,
never the TD-supplied bytes. No wire operation permits unpinning, asserting DMA
drain, or exporting the master secret.

Operations 9, 10 and 11 are NATIVE_RESERVE, NATIVE_RESULT and
NATIVE_ACK_RESULT. They require the bound cookie and generation and are
serialized on the same authenticated SPDM record counters. RESERVE uses a
240-byte plaintext and 264-byte encrypted record: the 64-byte header is
followed by reservation ID LE64, input/cipher/tag device-local addresses LE64,
length LE32 (4096), the RM-owned opaque effective IV (12 bytes) and a
128-byte expected CXLTC001 header. RESULT and ACK use ordinary 88-byte
encrypted requests; `next_generation` names the reservation ID. Replies are
152-byte encrypted records with reservation ID, status (QUEUED, PENDING,
SUCCESS or ACKED), zero error and an IV echo only for QUEUED. The server
accepts one pending reservation, requires strictly increasing IDs and an exact
binding, and closes both sessions and requests native revoke on terminal
failure. A lost reply is ambiguous and must never trigger automatic retry.
The trusted RM must retain its key-plus-IV uniqueness ledger and mapping
through GPU consumption and drain; firmware cannot establish that from the
wire request alone.

Server failure erases admission and both firmware sessions. A server with a
successfully bound native slot also requests slot revocation on any later
terminal error. Client failure
erases its local session/output. A lost response can leave the remote endpoint
temporarily live, so each side must enforce its own bounded timeout/lease and
erase consumed key copies. Runtime revokes hardware on service/send failure and
scrubs retired crypto stack frames. Software close does not prove remote RM
erasure or GPU DMA quiescence. Private opaque callback contexts must remain
outside owned objects and I/O spans for their complete allocation extents.

## Memory ownership

`cxltee_control_state_t` permanently owns the TD responder and transferred
admission. Its union contains either enrollment proof/workspace/wire buffers or
the GPU requester, measurement evidence and relay buffers. Borrowed platform,
certificate and callback/context storage must outlive the union and stay
outside it. The transition erases the entire union, including unused tails.

The enrollment arena is 20 KiB. Oversize complete proofs are rejected; this
limit must be checked against the deployment's actual PCK/CRLs/collateral.
The receive buffer permits 2,104-byte records, covering the fixed handshake
requests and bounded enrollment fragments; certificate replies may use the
separate 4,160-byte output buffer. The runtime RX/RW/NX regions and 16 KiB
stack allocation remain unchanged.

## Deployment inputs

`generated/cxltee_td_profile.c` contains a zero, unprovisioned data object.
The loader and signed-time provider are implemented in `td_profile.c` and
`signed_clock.c`; zero configuration still denies. `tools/td_deployment.py
profile` emits immutable exact TDINFO, policy epoch, lease bounds, an operator
time public key and fitted-counter frequency bounds. Include that source via
`TD_PROFILE_SOURCE`, then sign the resulting runtime. The lab build additionally
requires `OPERATOR_LAB_PROFILE=1` and `TD_LAB_ROOT_SOURCE`; production and lab
sources reject accidental mixing. No private authority key enters the image.

Before TD SPDM, firmware sends a 136-byte `CTTIME01` challenge through the
bounded mailbox: magic, fresh SDM nonce (32 bytes), runtime measurement (48),
policy digest (48). An independent operator machine runs `td_deployment.py
time-response` with independently approved runtime/policy hashes. Its 240-byte
response repeats the challenge, appends LE64 Unix seconds and a raw P-384
signature over the NUL-terminated domain `CXLTEE signed boot time v1` and the
144-byte body. Never copy the time private key onto the FPGA host or TD.
Delayed, replayed, mismatched and corrupt responses fail closed. There is one
anchor per boot, with a maximum configured lifetime of one hour; no renewal
or automatic retry after uncertainty. Enrollment and GPU validation use both
ends of the UTC window, not an estimated midpoint. GPU certificates must also
remain valid through a conservative full TD lease; RM cannot renew that lease.
Failure and teardown invalidate the clock anchor until a fresh runtime boot.

Stage1 enables read-only S-mode `cycle` access and disables cycle inhibition;
U-mode access stays disabled. The fitted Rocket clock must run continuously
within the signed bounds while a lease is active. Current RTL routes Rocket
through the independent 100 MHz `refclk4`, not the 350 MHz CXL fabric clock.
Oscillator bounds, clock gating/reset behavior, and the actual fitted image
still need board qualification before this is a deployed trusted clock.
A fixed fixture date, host timestamp, or resettable timer alone cannot authorize a TD.
The GPU and SDM identity profiles must also be qualified against the selected
runtime and live device state. The checked-in GPU profile accepted the
15 November 2026 captured real GPU evidence in an offline C replay, including
nonce/signature/golden negative controls; see the
[replay record](../../docs/evidence/tdx-shared-source-20261115/README.md).
This does not establish FPGA execution or successful reopening of an SDOS
identity after its volatile wrapping root has been cleared.

The current machine's production CPU attestation blocker is unchanged. Software
tests do not turn its sandbox identity into an Intel production identity.

## Reproducible checks

```
make runtime-control-test
make runtime-clock-test
make -C td_verifier test-admission test-lab-admission test-native-flow
make runtime-control-rv64-test
make runtime-rm-service-test runtime-rm-service-rv64-test
make runtime-native-rm-binding-rv64-test
make runtime-image runtime-layout-test runtime-host-test runtime-stack-scrub-test
```

Hosted control tests perform complete synthetic TD enrollment over actual SPDM
engines, phase erasure, a nested modeled GPU handshake, C RM derivation, and
expiry/early-transition rejection. Python independently checks the 13 global
keys against NVIDIA's pinned label contract. Known TEST context snapshots are
used only to isolate faults; deployment must never restore or reuse them.

The freestanding RV64 harness replays exact authenticated TD and GPU relay
transcripts, uses the production control-state layout, checks C-derived keys,
and verifies expiry erasure with a 16 KiB stack and unmapped guard negative
control. It does not execute the MMIO-bound `runtime_main`, real GPU measurement
policy, SDM provisioning, real NVIDIA RM, or physical FPGA/CXL traffic. Its stack
high-water result is for that harness. The actual runtime ELF separately proves
static linkage/layout; full runtime stack and board qualification remain open.

Evidence: `/home/5iri/cxltee-runtime-td-first-20261026`.

RM service tests add actual encrypted requester/responder exchanges after full
synthetic enrollment and a modeled GPU session. Independent Python HMAC/SHA256
checks cover delivered globals, global update and two CE generations. Faults
cover replay, corruption, stale generations, exhaustion, pinned-channel denial,
expiry including final publication, session replacement, aliases and response
loss. The RV64 server replays69 encrypted exchanges across three synthetic
quote profiles, including channel allocation and NATIVE_BIND through the
modeled K2 slot, then checks expiry-triggered slot revoke and software erasure.
All 13 globals, the global update, and three channel generations have
independent Python HMAC/SHA-256 key checks. The third native-bound generation
is also checked against the RISC-V C session state and exact modeled CSR words.
The replay retains production-root
denial and the unmapped-stack-guard negative control. This is instruction-set
emulation; it does not execute MMIO-bound runtime_main or real NVIDIA RM.

The NATIVE_BIND hosted test exercises the encrypted extension through a modeled
native MMIO K2 slot. It checks exact C-derived key words, authenticated TD
session binding, mismatch denial, and revocation after a later terminal error.
The dedicated freestanding RV64 KAT executes the binding function and modeled
native MMIO writes with the production soft-float crypto archive under QEMU.
The separately built runtime ELF retains the NATIVE_BIND dispatcher, bridge,
and hardware install functions. These checks do not prove a live RM keyOut,
actual FPGA key-slot access, or physical GPU consumption.

RM service evidence: `/home/5iri/cxltee-rm-service-20261026`.
