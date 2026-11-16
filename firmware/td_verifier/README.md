# Direct TDX verification components

This directory composes quote parsing/signature links, Intel certificate/CRL
authentication and signed TCBInfo/QEIdentity evaluation in `td_proof_verify`.
It authenticates report claims under the supported Intel profile and supplied
trusted verification time. `td_admission` adds a private policy/challenge state
machine around that complete proof check. Runtime enrollment, GPU relay and
RM key service use these checks; physical deployment remains unqualified.
Signature-link checks alone can
accept attacker-generated keys and fake PEM bytes; tests demonstrate this.

`td_quote_parse` accepts bounded v4 TDX1.0 and v5 TDX1.0/1.5 quotes, ECDSA-P256,
Intel QE vendor, outer certification type 6 and inner type 5. It preserves
the entire signed report, including TDX1.5 extensions. Unsupported formats
(including v5 extended body type 4) are rejected. All nested lengths must match
exactly, including the outer buffer. There is no allocation or packed-struct
casting. Input must be an immutable private snapshot, never shared DMA memory.

`td_quote_check_signature_links` re-parses the bytes and checks the PCK signature
on the QE report, SHA-256(attestation key || QE auth data) in QE REPORTDATA,
and the attestation-key signature on the quote. The supplied PCK key is not
authenticated by this API. Its success is a cryptographic relation, not trust.
The strict local format profile requires reserved header and QE REPORTDATA
bytes to be zero; it may reject inputs that Intel's generic parser accepts.

The remaining required checks and deployment blockers are in
[`2026-10-26-td-verifier.md`](../../docs/superpowers/plans/2026-10-26-td-verifier.md).
Certificate/CRL validation is now implemented for the restricted Intel profile
below. Deployment still needs trusted time/entropy providers, approved measured
TD endpoint software and runtime enrollment/key lifecycle. Private SPDM binding
and responder admission adapters are implemented below and wired into the
runtime dispatcher. The checked-in TD deployment profile still denies admission.
There is no bypass switch or host-supplied success flag.

## TD client bootstrap

`client/td_fpga_client.c` opens the actual SPDM requester, validates the FPGA
certificate chain against an independently configured CA, pins the exact leaf
certificate, checks both ends of a trusted UTC interval, and authenticates the
handshake signature. It preserves the session for subsequent enrollment.

`client/td_lab_bootstrap.c` composes the explicitly selected laboratory path:
signed boot-time relay, FPGA authentication, fresh TD endpoint key generation,
operator authorization, endpoint possession, encrypted GPU transport, verified
HANDOFF, and RM/maintenance initialization. Operator callbacks return public
signatures, never an admission verdict or GPU keys. The endpoint signing key
is erased after enrollment. The observed GPU session ID is published only
after the authenticated firmware handoff. Firmware retains responsibility for
GPU certificate and measurement verification.

These TD-only files are outside `src/` so firmware builds and RV64 verifier
tests do not accidentally incorporate driver-side bootstrap dependencies.
`make test-lab-bootstrap` runs actual cryptography with generated test
certificates and two bounded socket endpoints. It covers corrupted bindings,
bad authorizations, expiry, lost admission/handoff ACKs, a relay record-budget
failure, peer failures and post-handoff heartbeat.
Hardware remains modeled; the test does not validate GPU measurement policy.

The OS adapter must supply exclusive mailbox ownership, actual GSP transport,
trusted clock/entropy services and independent operator signers. No default
backend exists. Physical NVIDIA registration, native mappings/submission and
verified DMA drain are still required before CC-on E2E qualification.

## Authenticated TD to GPU relay

`td_enroll_take_admission` moves only a freshly checked ADMITTED enrollment into
separate private admission storage. It erases the enrollment context and proof
buffers while preserving the established responder and record counters. This
permits later reuse of the proof arena. Borrowed service/platform/certificate
storage and callback contexts must remain valid for the transferred session;
they cannot live in storage being released. The move is not serialization and
does not itself deliver a GPU key.

`td_gpu_relay` provides both protocol endpoints. Firmware's typed SPDM callback
fragments GPU requests into authenticated TD records; the trusted TD peer
assembles them, builds the pinned NVIDIA descriptor and calls its local backend
once. Both endpoints pin their private SPDM channel binding. Firmware rechecks
the complete TD admission before and after every courier exchange. Only a final
authenticated acknowledgment permits publishing the complete GPU response.
All three NVIDIA message classes remain explicit. A missing final acknowledgment
is terminal, including when the backend may already have changed GPU state.

The wire format and state transitions are in the
[relay plan](../../docs/superpowers/plans/2026-10-26-td-gpu-relay.md).
The relay bounds GPU payloads to the requester's 4,160-byte buffer, uses at most
2,048 bytes per fragment and needs two private 2,104-byte courier buffers on
FPGA. The TD peer has two 4,608-byte NVIDIA descriptor buffers. Compilation
rejects incompatible scratch/payload overrides. Every callback must honor
capacity, have bounded/cancelable execution, and obey exclusive ownership;
checking a returned length cannot repair a callback's out-of-bounds write.

`make test-gpu-relay` runs the handoff KAT and ASan/UBSan C tests. The Python
driver first supplies a complete synthetic Intel proof over real C SPDM
requester/responder engines. Tests exercise the handoff, all message classes,
fragment boundaries, a nested modeled-GPU handshake/attestation/application,
single backend dispatch, malformed authenticated frames, corruption/replay,
expiry/session replacement, backend failures, lost final ACKs, counter limits,
aliases, and zeroing of partial results. TEST-only context snapshots isolate
faults and reuse deterministic keys/counters; deployment must never do this.
BearSSL's prebuilt archive and Python are not sanitizer-instrumented.

These endpoints do not install an NVIDIA RM hook, a measured TD service, a
trusted clock, or a real SDM device identity. They are not linked into the
deployed secure runtime. Runtime must revoke hardware/RM keys, drain outstanding
work, scrub retired crypto stack and close both endpoints on uncertainty. A
lost connection can leave the remote endpoint alive until its local teardown
policy runs. Hosted tests, RV64 compilation and enrollment emulation do not
establish physical FPGA/CXL zero-bounce operation or whole-runtime memory fit.

## Software checks

Run `make test rv64` for sanitized hosted C tests, independent OpenSSL-backed
synthetic vectors and freestanding RV64 object compilation. `make fuzz` runs
100,000 parser mutations under libFuzzer/ASan/UBSan. RV64 object compilation
does not prove linkage, total crypto stack usage or execution on FPGA.

The Intel sample quote and public key are pinned by `test/fixtures/provenance.json`
and covered by the accompanying Intel license. Its root differs from the real
Intel production root. QVL v1.27 rejects this sample's complete proof with
`STATUS_TDX_MODULE_MISMATCH`, even though its signature links are valid. Tests
must not call it a production or full-verification positive control.

An optional host-only differential oracle uses the pinned Intel QVL parser
and crypto implementations, not a second copy of the firmware parser:

```
python3 test/build_qvl_oracle.py /path/to/built/intel-qvl /tmp/qvl-links.so
TD_QVL_LINK_ORACLE=/tmp/qvl-links.so python3 test/check_quote.py
```

This adapter deliberately checks only signature links. It does not replace
running the complete Intel QVL over independently valid certificates and
collateral when those components are implemented.

## Certificate and CRL authentication

`td_x509_verify_pck` validates a PCK leaf and processor/platform CA under the
compiled Intel production root, authenticates root and PCK CRLs, checks serial
revocation and validity, and copies the PCK point plus authenticated SGX
extension fields. `td_x509_verify_tcb_signer` authenticates a direct TCB signer
and root CRL. `td_x509_verify_pck_ca` separately checks the PCK CA and both CRLs.
No production API takes a replacement root.

BearSSL performs X.509 path/signature validation. Additional bounded DER parsing
enforces P-256/SHA-256, the supported Intel names/roles, key usage, basic
constraints, AKI/SKI relationships, exact lengths and unique required SGX
fields. The restricted profile rejects unknown certificate extensions even
when noncritical. Certificate distribution points must contain URI fullNames
without reason masks, relative names or a different CRL issuer. Only complete
direct CRLs are supported; delta, indirect and scoped forms are rejected.

All inputs must remain immutable in private firmware memory throughout each
call. Limits are 4 KiB per certificate, 16 KiB per CRL and 1,024 revoked entries.
These are rejection bounds, not evidence that simultaneous inputs and runtime
state fit in the private workspace. Integration must schedule private buffers,
validate stack usage and prevent host DMA double-fetch.

Time is an explicit private firmware dependency. The timestamp argument enables
deterministic software tests; it does not authenticate time. No trusted time
provider or production runtime caller has been implemented. Host-supplied time
and historical fixture timestamps must never satisfy live admission.

`make test-x509` runs sanitized C checks and independently signed Python/OpenSSL
PKI cases. Authentic Intel production platform CA/CRLs and TCB signer are pinned
by `test/fixtures/certs/provenance.json`; they exercise production-root code.
Positive PCK leaf cases use explicitly synthetic test roots. No genuine device
PCK or complete production TD proof is available on this pre-production CPU.
The alternate-root API exists only with `TD_X509_TEST_ROOT` in test builds;
`make rv64` checks that ordinary firmware objects contain no such symbols.

`TD_QVL_CHECKOUT=/path/to/built/intel-qvl python3 test/check_x509.py` additionally
compares supported certificate/revocation cases with the pinned QVL C API.
Our stricter extension/profile rejections are tested separately.
`make fuzz-x509` fuzzes the DER, certificate, SGX extension and CRL parsers under
ASan/UBSan with a 100,000-run or 45-second bound, whichever occurs first.

See the [certificate phase plan](../../docs/superpowers/plans/2026-10-26-td-certificates.md)
for the exact proof boundary and validation record.

## Signed collateral and TCB/QE evaluation

`td_collateral_verify` authenticates each TCB/QE signer under the production
root and root CRL, verifies P-256/SHA-256 signatures, and evaluates TDX v3/type-0
TCBInfo and v2 TD_QE Identity against supplied PCK and quote claims. Separate
signer certificates support certificate rotation. It checks FMSPC/PCEID,
all SGX components and PCESVN, applicable TDX components, module version/minor
SVN and launch-module MRSIGNERSEAM/zero SEAMATTRIBUTES. Both TDX1.5 SVN arrays
are evaluated. QE MISCSELECT and ATTRIBUTES are masked in wire-byte order;
MRSIGNER, ISVPRODID and ISVSVN must match. Every selected status must be
`UpToDate`; mitigated, outdated, revoked and unknown states cannot admit a TD.

JSON signatures use QVL's canonical signed body on a restricted ASCII subset.
Whitespace outside strings is omitted without changing member or array order.
Integers must have canonical unsigned spellings. Canonical quote, backslash
and short control-character escapes are supported; escaped slash, Unicode
escapes, raw non-ASCII strings, unknown/duplicate keys and unsupported schemas
are rejected. This deliberately rejects some valid JSON accepted by QVL.
Platform levels must be strictly descending by QVL's SGX-components/PCESVN/
TDX-components comparator; QE/module SVN levels must be strictly descending.
QVL sorts parsed levels, whereas this bounded profile rejects unsorted or
duplicate thresholds. All levels are validated even when a match was found.

Limits are 32 KiB per envelope, nesting depth 12, 64 levels per list, 32 module
identities and 32 advisory IDs per level. The parser allocates no heap. These
limits do not establish total runtime memory/stack fit. Inputs must be private
immutable snapshots; time and the minimum evaluation number are trusted local
policy inputs. The result's deadline is for the JSON documents only, not the
certificate/CRL chain. No trusted time provider is supplied here.

The caller must separately authenticate the quote/PCK binding and apply TD
measurements, fresh nonce and endpoint-key binding before any key release.
The public collateral KAT uses authentic Intel signatures with **modeled PCK
and unsigned quote claims**. It is not proof of a genuine TD or this host's
identity. Its fixture FMSPC was selected from Intel's public list, not read
from gpu01. No complete production TD proof is available on this CPU.

`make test-collateral` runs the sanitized public-collateral KAT and independent
OpenSSL-signed mutation cases. `make fuzz-json` runs up to 100,000 restricted
JSON parser mutations (45-second limit) under ASan/UBSan; this fuzz target does
not verify signatures or complete attestation. `make rv64` also confirms that
the alternate-signer test API is absent from ordinary RV64 objects.

Optional pinned-QVL comparisons:

```
python3 test/build_qvl_collateral_oracle.py /path/to/built/intel-qvl /tmp/qvl-collateral.so
TD_QVL_CHECKOUT=/path/to/built/intel-qvl \
TD_QVL_COLLATERAL_ORACLE=/tmp/qvl-collateral.so python3 test/check_collateral.py
```

The adapter invokes QVL's own JSON parser/serializer, crypto, QE report verifier
and TCB evaluators. Its separate partial checks exclude certificate/quote
binding, module MRSIGNER/attributes, time and TD policy. The QVL public C API
also authenticates the genuine production collateral. These comparisons do
not replace a complete proof positive control. See the
[collateral phase plan](../../docs/superpowers/plans/2026-10-26-td-collateral.md).

## Composed proof verification

`td_proof_verify` extracts exactly three embedded PEM certificates (PCK leaf,
PCK CA, root), requires the embedded root DER to equal the compiled production
anchor, authenticates the chain and CRLs, and checks the quote signatures with
that authenticated PCK key. It then verifies TCB/QE collateral against the same
PCK claims and quote bytes. The caller cannot substitute a prevalidated PCK
identity, root, callback or success flag. Base64 padding and pad bits must be
canonical; common PEM whitespace and one terminal NUL are supported.

Output is a copy of the authenticated TD report and verification metadata,
published only after all stages succeed. Failure clears output and the supplied
private workspace. NULL output or overlapping writable/input ranges return
without writes. The caller owns a 9,216-byte private DER workspace; decoded
certificates are limited to 4 KiB each. No heap is used by production code.
These buffers and the unchanged immutable inputs still require whole-runtime
private-memory and call-stack qualification. No live admission caller exists.

Authenticated claims are not authorization: DEBUG/measurement/owner/configuration
policy, migration/service-TD semantics, a fresh session-bound REPORTDATA challenge
and endpoint key possession must all be checked before releasing any GPU key.
Time and minimum evaluation numbers remain trusted local dependencies. The
`valid_until` in the composed result is the exclusive minimum of all five
authenticated certificate notAfter+1 values, both CRL nextUpdate values and
both JSON nextUpdate values. The nested collateral deadline remains JSON-only.
Inputs remain immutable through this authenticated expiry extraction.

`make test-proof` creates independently signed synthetic PKI, collateral and
v4/v5 quotes. Positive cases use a separately compiled test-root interface;
the ordinary production entry rejects those same test identities. Every regular
vector is replayed through an ASan/UBSan C executable. Cases include certificate
substitution, proof splicing, leaf/CA/signer revocation, expiry, quote/link/JSON
tampering, both TDX1.5 SVN arrays, output zeroing and alias/no-write checks.
`make fuzz-pem` fuzzes encoding and capacity handling, not trust, for up to
100,000 iterations or 45 seconds under ASan/UBSan. `make rv64` checks that
ordinary proof objects contain no alternate-root/signer APIs or references.

With `TD_QVL_CHECKOUT=/path/to/built/intel-qvl`, proof tests additionally call
QVL's PCK chain, TCBInfo, QEIdentity and quote-verification C APIs on each
applicable case. One intentionally stricter policy is checked separately:
QVL's `checkForRelaunch` can retain an UpToDate launch result when the current
module is OutOfDate; this firmware requires BOTH results to be UpToDate.
The earlier partial TCB adapter explicitly evaluated both results, and therefore
does not establish equality with QVL's final converged status in that case.

There is still no complete genuine production TD proof from gpu01. Synthetic
end-to-end cryptographic checks do not prove trusted time, measured endpoint
policy, FPGA execution, live RM integration or physical CXL transfers. See the
[composition plan](../../docs/superpowers/plans/2026-10-26-td-proof-composition.md).

## TD policy and session admission state

`td_admission_init` copies a trusted local policy, authenticated FPGA identity
digest and private clock/random callbacks. No deployment policy or provider is
supplied. Policy version 1 requires a nonzero epoch, evaluation floor and MRTD,
allowed quote versions, challenge/lease durations and exact 400-byte TDINFO:
TDATTRIBUTES, XFAM, MRTD, MRCONFIGID, MROWNER, MROWNERCONFIG and four RTMRs.
There are no masks or learned measurements. DEBUG, migration, profiling and
unknown attributes are rejected. LASS, SEPT_VE_DISABLE, PKS and KL may be
allowed by exact local policy. TDX1.5 MRSERVICETD must be zero; service TD and
migration support have not been qualified.

`begin` validates the TD endpoint's P-384 point and creates a fresh 32-byte nonce
with a generation counter. It binds policy digest, FPGA identity, the actual
private transport channel binding and endpoint point into REPORTDATA. `finish`
consumes the challenge, runs `td_proof_verify` itself, checks exact measurements
and REPORTDATA, then verifies endpoint possession. It never accepts a caller's
verification verdict. It samples trusted wall and monotonic clocks before and
after proof verification; authorization expires at the earlier effective bound
of complete proof validity and local monotonic lease duration.

Canonical encodings (each ASCII domain includes a terminal NUL):

```
policy_digest = SHA384("CXLTEE TD policy v1\0" ||
    LE32(version, minimum_evaluation, quote_versions, reserved=0) ||
    LE64(epoch, challenge_ticks, lease_ticks) || tdinfo[400])
REPORTDATA = SHA512("CXLTEE TD channel quote v1\0" || policy_digest[48] ||
    fpga_identity[48] || channel[48] || nonce[32] || LE64(generation) || endpoint[97])
possession_digest = SHA384("CXLTEE TD endpoint possession v1\0" ||
    REPORTDATA[64] || SHA384(exact_quote_bytes))
signature = ECDSA-P384(possession_digest), raw big-endian r[48] || s[48]
```

The measured TD endpoint must derive `channel` from its **own authenticated
SPDM session** and compute REPORTDATA locally. Quoting a host-supplied digest
would allow relaying an unrelated TD proof. The FPGA caller must derive the
same binding from its private live transport state. `cc_channel_binding` now
provides that derivation; `td_control` below uses it on every operation. The
encrypted enrollment dispatcher is described below. Raw admission-unit tests
use a synthetic channel; adapter tests derive it through hosted requester and
responder handshake engines. No raw secret exporter is exposed as the binding.

All operations are serialized; callbacks must not reenter or mutate admission
state. Inputs are immutable private snapshots. A new challenge, failed non-alias
finish/check, explicit revoke or policy reinitialization removes authorization.
Revoke preserves generation and clock high-water marks; close clears everything.
Reset replay protection additionally depends on strong fresh entropy and a fresh
authenticated channel. There is no persistent boot counter in this component.
NULL state, NULL challenge output and aliases are no-write exceptions; callers
must honor every error. Call `check` with the current channel before each key
delivery, and couple transport/boot changes and expiry to hardware/RM key
revocation. The state machine alone cannot erase previously delivered keys.

`make test-admission` runs the production-default-denial C KAT and the independent
Python/OpenSSL suite with ASan/UBSan on verifier C. BearSSL's linked archive and
Python dependencies are not instrumented. Positive admission uses complete
**synthetic** Intel-profile proofs and a separate test-root build; the ordinary
API rejects that root. Cases cover all 400 TDINFO byte mismatches, attribute
policy, session/nonce/identity/endpoint binding, proof and possession tampering,
replay, time boundaries/rollback, callback faults, overflow and aliases.
`make rv64` verifies the alternate admission entry is absent from normal objects.

The current runtime responder authenticates FPGA to a peer; SPDM ESTABLISHED
alone does **not** attest that requester as an approved TD. Do not use it as RM
key-delivery authorization. Runtime integration still requires enrollment,
measured TD code, transport integration, trusted services, signed policy,
private buffer/stack fit and key teardown. No production TD is admitted or GPU
key released by this software-only phase. See the
[admission plan](../../docs/superpowers/plans/2026-10-26-td-admission.md).

## SPDM-bound admission adapters

`cc_session_td_binding` and `cc_responder_td_binding` derive a 48-byte channel
binding from private SPDM state. The supported profile is SPDM 1.1, SHA-384,
P-384 and AES-256-GCM. The requester must have verified KEY_EXCHANGE_RSP against
a separately trusted FPGA leaf key. A responder's ESTABLISHED state still
does not establish the requester's TD identity.

```
channel = HKDF-Expand-SHA384(export_master_secret[48],
    "CXLTEE TD SPDM binding v1\0" || LE16(48) || LE16(0x1100) ||
    LE32(SPDM_SHA384_id=2) || LE32(session_id) || TH2[48], 48)
```

TH2 includes FINISH_RSP. This is a CXLTEE application binding, distinct from the
NVIDIA 32-byte exporter-prefix key schedule. Both endpoints use the complete
48-byte SPDM exporter; no API accepts a host-supplied ID, transcript or exporter.
Fresh handshake secrets change the binding even when numeric IDs are reused.
Application record counters do not change the binding. Derivation does not
mutate session state or invoke callbacks, and temporary exporter/info buffers
are wiped. Runtime must still scrub retired crypto frames.

`td_control_begin`, `td_control_finish` and `td_control_check` recompute binding
from the current private responder, then call the admission component. A closed,
failed or replaced session denies authorization. Transport errors consume the
attempt/revoke authorization through the same cleanup path; NULL context, NULL
challenge output and aliases retain their no-write exception. Additional alias
guards protect responder state, its platform table and borrowed certificate
chain. The implicit Intel root remains protected even when transport fails.

`make -C ../cc_host test-td-binding` runs hosted two-engine handshake, peer-
identity gate, profile/state/alias, fresh-session and secured-record replay KATs.
`make test-control` checks adapter denial/alias handling and complete synthetic
proof admission with independently computed Python HKDF/REPORTDATA and OpenSSL
signatures. Both verifier and CC engine C are instrumented with ASan/UBSan in
the Python suite; the linked BearSSL archive and Python dependencies are not.
Known TEST keys, deterministic entropy and modeled FPGA chain bytes are confined
to `cc_host/test/td_spdm_fixture.c`; no device or production TD identity is
established by these tests. Ordinary RV64 objects exclude all test trust APIs.

These adapters are not an enrollment dispatcher, a TD client service or an RM
key broker. No key is installed or delivered by them. Runtime must serialize
secured messages, copy proof inputs privately, call `check` on each delivery,
and couple authorization/session loss to RM and hardware key revocation/DMA
drain. Measured endpoint code must derive its own binding before quoting
REPORTDATA. Runtime enrollment integration, trusted services, signed policy and memory/stack
qualification remain open. See the
[SPDM binding plan](../../docs/superpowers/plans/2026-10-26-td-spdm-binding.md).

## Encrypted TD enrollment

`td_enroll` accepts actual SPDM data records after the responder handshake. It
pins the private session binding at initialization and checks it on every record
and poll. BEGIN creates a challenge; PREPARE declares the seven proof lengths
and endpoint possession signature; sequential DATA fragments assemble the proof
in caller-supplied private memory. COMMIT invokes complete proof verification
and admission through `td_control_finish`. CHECK rechecks an admitted lease.
The exact wire format is in the
[enrollment plan](../../docs/superpowers/plans/2026-10-26-td-enrollment.md).

Fragments are limited to 2048 bytes and must begin at exactly the next expected
offset. Every field and the aggregate private arena have independent bounds.
There is no plaintext dispatcher, shared descriptor, host verification verdict,
or key-delivery API. `td_control_check_pending` checks a challenge's session and
deadline without granting authorization. Periodic polling also expires idle
challenges and admitted leases.

Protocol, record, proof, clock and response-encryption failures erase proof,
admission and responder secrets. Even an ACK encryption failure after successful
verification revokes admission. NULL context/output/length and alias errors are
no-write exceptions; aliases are checked against the full 232-byte response
span even when supplied capacity is zero. Other errors clear at most the supplied
capacity, capped at 232 bytes. Uninitialized contexts cannot trigger cleanup of
unknown ownership. A live context must be explicitly closed before reuse.

`make test-enrollment` runs ordinary production-root denial/alias KATs and an
independent Python/OpenSSL suite over real requester/responder record encoding.
Synthetic Intel-profile proofs exercise v4 and both supported v5 bodies, proof
tampering, replay, fragmentation, timeouts, replaced sessions, counter overflow,
cleanup and alias contracts. Verifier and CC C sources are ASan/UBSan-instrumented;
the BearSSL archive and Python dependencies are not. Test roots and fixture APIs
are excluded from ordinary RV64 objects. No production device is authenticated
by the hosted positive cases.

This component is not yet called by the deployed runtime. The maximum proof
arena is 120 KiB, plus a 9216-byte DER workspace and other state; deployment must
choose and qualify actual protected storage against the runtime's 64 KiB RW
budget. No trusted time/entropy provider, measured TD client, signed policy,
RM key handoff, or hardware/DMA teardown is supplied by this dispatcher. Runtime
must couple every authorization loss to hardware/RM revocation and drain, and
scrub retired crypto frames. No physical CXL or zero-bounce result is established.

## Freestanding RV64 enrollment execution

`make test-rv64-enrollment` generates hosted TEST requester transcripts and runs
the real responder/enrollment/proof C sources in a freestanding RV64 ELF under
`qemu-riscv64`. It checks exact encrypted responses for v4, v5 body 2 and v5 body
3 admission, corrupt quote/possession rejection, normal production-root denial,
record tampering/truncation/replay, expiry, owned-state cleanup and alias handling.
The requester independently computes REPORTDATA from its authenticated session.

The ELF uses the runtime's addresses: up to 256 KiB RX at `0x80040000`, and a
64 KiB writable-address window at `0x80080000`. Within that window, it reserves
44 KiB for objects, a 4 KiB unmapped guard and a 16 KiB stack. Objects include a
20 KiB proof arena, 9216-byte workspace, responder/admission state and two full
4160-byte private record buffers. Static immutable BearSSL tables are in RX;
the runner checks load-segment permissions/ranges and absence of relocations.
A deliberate stack-overflow build must SIGSEGV at the guard. No memory limit is
expanded to make the test pass.

Stack paint reports the deepest observed byte touched across these paths. It
does not prove a bound for every input or call path. Retired stack scrubbing is
deliberately omitted to preserve this measurement; owned-state cleanup is not a
claim that every retired crypto stack copy is erased. The separate runtime
stack-scrub regression covers its existing caller boundary.

All fixture services, alternate roots and generated transcripts are TEST-only.
This ELF contains no GPU requester, actual SDM service, measured TD client, RM
integration or FPGA hardware. The standalone TD phase fitting does not establish
the combined runtime's memory fit or a complete production proof fitting the
20 KiB arena. See the [RV64 plan](../../docs/superpowers/plans/2026-10-26-td-rv64.md).
