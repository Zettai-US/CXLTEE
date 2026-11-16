# GPU boot-window diagnosis and prevalidated deployment identity

The preceding physical runtime waited 4.498765 seconds between receiving
GET_CERTIFICATE and sending KEY_EXCHANGE, then timed out. Its complete
X.509 validation ran during that interval. The retained public diagnostic
traces isolate the following observations on the same physical GPU, with a
GPU function reset before each attempt:

| Diagnostic | Observation |
| --- | --- |
| No inserted delay | KEY_EXCHANGE returned a 310-byte response in 3.871 ms. |
| Requested 4.5-s delay, CTExponent 0 | KEY_EXCHANGE timed out. |
| Requested 4.5-s delay, CTExponent 31 | KEY_EXCHANGE timed out. |
| Repeated certificate request every 500 ms | First repeated response matched; the second request timed out. |
| Requested 4.5-s delay, LibOS watchdog registry set to 60 s | KEY_EXCHANGE timed out. |

These diagnostics deliberately stop before FINISH and never authorize a
session, derive application keys, or submit a record. Each case was run once.
They establish sensitivity to a boot-time pause, not the identity of a
particular watchdog. The driver's reported 4,000-ms timeout also differs
from the observed elapsed wait; it is not a measured four-second window.

Fresh AK certificate bytes changed after GPU reset but the public key matched
the previously captured certificate. Both old and fresh certificates validate
through the same NVIDIA issuer chain and original root. The new runtime
therefore validates the deployment's public AK/IK certificates against that
root and signed time **before GSP starts**. During the live handshake it
checks the current leaf against this certificate-backed pin and verifies the
fresh KEY_EXCHANGE signature. No private key is cached or transferred.

The pin permits only boot control. Actual current certificates, fresh signed
GPU measurements, nonce, reference measurements and validity through the TD
lease still have to pass before hardware GPU authorization, K1 installation
and native-channel enablement. A pin match alone is insufficient: the hosted
test shows that a fresh certificate with a corrupted signature still exposes
the same public key, but full chain validation rejects it.

Configure `boot_identity_der` in the GPU profile JSON with `[AK.der, IK.der]`
in leaf-first order. `issuer_der` and `root_der` retain the original audited
issuer hierarchy and trust anchor. The generator checks the ordered signatures;
runtime independently checks the X.509 path and signed time. Changing GPU
identity requires a newly signed matching deployment. Missing boot identity
fails closed in runtime.

Handshake/session/RM KATs, seven generator tests, nine profile checks and the
ASan/UBSan real-certificate test passed. Reproduce the latter with
`python3 firmware/tests/test_gpu_boot_identity.py`; its fixtures contain
only public certificates, with hashes in `public-certificates/SHA256.json`.
The physical prevalidated-identity image (`0cfbe385...449b1`) subsequently
entered USER_MODE, enumerated both functions after two warm resets, restored
32 GiB of CXL memory and reached signed runtime admission. KEY_EXCHANGE
returned in 3.904 ms; the certificate-to-request interval fell to 525.325 ms.
However, FINISH was sent 1.506957 s after the KEY_EXCHANGE reply and timed out.
The public FPGA status reports failure with both control and bulk disabled.
The exact trace and image/runtime hashes are in
`prevalidated-runtime-result.json` and `prevalidated-runtime-public.log`.

The next candidate keeps pre-GSP certificate validation but uses the existing
deferred-authentication session API: FINISH first, then pin matching and
verification of the retained signed KEY_EXCHANGE transcript. Application
exchanges and RM keystore creation remain refused until peer authentication;
the SHA384 RM KAT explicitly exercises that refusal. Full current-chain and
fresh measurement authorization remain subsequent requirements. This avoids
the signature-verification pause before FINISH without releasing any key to
an unauthenticated peer. On image `01c1b6ed...b5605`, the physical GPU returned
FINISH in 0.664 ms. Peer authentication and control-key delivery completed;
the GSP boot token was written 1.185599 s after FINISH's response. Execution
then reached the measurement exchange over RPC, rather than polling.

That RPC returned `NV_ERR_INVALID_CLIENT` (`0x23`). The authorization hook was
immediately after `GSP_INIT_DONE`, before the driver fetches GSP static info
and assigns its internal client/subdevice handles. The driver-only repair
moves it after successful `INIT_RM_DATA` in `spdmStatePostLoad_KERNEL`; a
transport error still aborts initialization and all data gates remain closed.
The source and actual module compile passed, as did 782 hosted adapter checks
with ASan/UBSan. Reloading the same signed FPGA/runtime image with this repair
produced a successful report RPC: 4,139 bytes including its 12-byte NVIDIA
descriptor. The inferred 4,127-byte secured record contains 4,105 encrypted
bytes under the negotiated zero-length sequence header. That exceeds the
record decoder's old 4,096-byte scratch limit. Firmware failed in `gpu_attest`,
before `gpu_report_verify`; the TD then reached its bounded mailbox deadline.
See `report-client-runtime-result.json` and the matching public logs.

The record repair bounds scratch at 4,160 bytes, matching the existing
transport capacity. It does not enlarge the transport or the caller's output
buffer and preserves tag validation and sequence handling. Independent
responder records reproduce the old rejection. ASan/UBSan tests pass for both
stack and TD-private scratch, with the observed wire size, two different
application/padding splits, a full 4-KiB payload with padding, insufficient
output capacity, corrupted tags, the exact scratch limit and one byte beyond.
No application/padding split is inferred from the encrypted physical trace.
On image `5edaa307...8428a18`, the same response passed record authentication
and reached `runtime_authorize_gpu_report`. The phase trace then failed at
`gpu_report_verify`, before the first X.509 verification. The callback's
`runtime_gpu_time` still required the original GPU-handshake control phase,
although deferred authorization now executes after transition to boot-only
RM service. The actual helper regression reproduces that rejection.

The next repair accepts either GPU phase or explicitly boot-only RM phase
after the existing safe-point/lease check; normal RM and all other phases
remain rejected. New literal progress markers distinguish current-time,
current-evidence and lease-end verification. Its hosted regression also
checks cancellation, missing time, zero oscillator bounds and overflow.
The mailbox retains its five-second default but permits an explicit finite
30-second receive bound for the two complete firmware verification passes.
This is a host wait budget, not a change to signed-time freshness or the TD
lease. Tests verify a delayed response, one deadline across all fragments,
terminal timeout, zeroization and out-of-range timeout rejection. On image
`03899def...fbec274`, physical verification passed both the current-time and
lease-end checks, installed K1 and reached `RM_READY`. Matched signed TD
modules loaded with CC on and DevTools off. After review of the firmware,
authority and live TD evidence, the operator set NVIDIA's GPU ReadyState.
The temporary cache-root and laboratory TD/clock trust limits still apply.

The first native-record attempt stopped at `cuDevicePrimaryCtxRetain`, before
the qualification ioctl or any native record. CUDA returned status 2, but
the first kernel error was `NV_ERR_INSUFFICIENT_RESOURCES` from
`cxlteeProviderPrepareChannel`: the paired driver/firmware registry permitted
only 32 live channels. Later encryption errors followed provider teardown;
the public FPGA probe still showed `RM_READY`. Thus this is a successful
physical bootstrap followed by a CUDA initialization failure, not completed
GPU delivery or an established GPU-memory OOM. See
`report-time-runtime-result.json` and its public traces.

The capacity repair uses one shared 64-channel constant for both ends. The
actual registry/adapter test fills all 64 entries, retires and reuses one,
and drains them through the authenticated modeled firmware service. Its
2,082 ASan/UBSan checks pass; the firmware KAT also checks bounded exhaustion,
non-advancement on refusal, retired-key erasure and session teardown. The
complete linked runtime still reserves its 16-KiB stack and has 2,616 bytes
between static data and that stack. The matched image has now been loaded.
CUDA initialization reaches the native-record ioctl, but that first attempt
crashed in UVM error cleanup before a result could be returned; delivery is
unqualified. See `channel-capacity-physical-result.json`.

The cleanup called `uvm_push_end` after a native failure had made the
provider unavailable. WLC launch returned `NV_ERR_NOT_READY`, and its
assert-only error path then dereferenced a null indirect channel. The repair
reserves the channel without opening a push until the FPGA result succeeds.
Failure releases the CPU reservation and quarantines mappings without
launching work; ACK follows the already drained GPU/readback pushes and does
not need an extra push. All 26 modeled worker cases pass with ASan/UBSan,
including assertions that only the two intended DMA pushes can be submitted.
The original native error is still unknown because the cleanup crash hid it;
the repaired physical attempt is pending. This driver change does not require
a new FPGA fitter run.

All `CXLTEE SPDM receive` byte counts in these driver logs include the
12-byte NVIDIA descriptor, unlike the send log's SPDM payload count.

These logs supply neither RQ performance data nor the eight physical fault
outcomes.

The reserved-channel repair was then run on the card. CUDA initialization,
native BIND, the authenticated reservation and ciphertext publication all
completed. RESULT failed with `NV_ERR_INVALID_STATE` after publication; no
GPU decrypt was submitted and no null-pointer oops was observed. The host
kernel had no fresh hardware errors, and BMC had no new SERR/MCERR in this
reload cycle. See `reserved-channel-physical-result.json` and the exact failed
receipt. This narrows the blocker to FPGA-result delivery; it does not prove
K1 authentication, DDR publication or GPU consumption.

The RESULT helper was found to reuse the million-poll synchronous command
bound, although its protocol already supports PENDING responses. That can
starve the outer runtime's authority checks and one-second hardware lease
refresh. The candidate repair samples status once and returns PENDING while
retaining cancellation, identity and result checks. The hardware lease is
unchanged. A regression with a million-poll configuration verifies one status
read and no mutation of the caller's configuration. Additional public phase
markers identify the next physical failure without publishing payload or key
material. The hypothesis still needs the paired image's physical test.

The nonblocking-query image (`593ba684...782c6c`) was subsequently loaded
and completed the same physical laboratory bootstrap. BIND, reservation and
input publication returned. The public probe observed `native_pending` with
bulk enabled, then bulk closure 1,124 ms later. RESULT ultimately failed with
`NV_ERR_INVALID_STATE`; no GPU submission or authenticated record occurred.
The current host boot has no kernel hardware errors. One new BMC PCI SERR
appeared during this reload interval, before the warm restarts. These facts
are retained in `query-physical-result.json` and its supporting receipts.

Source inspection identifies an additional liveness dependency: both
firmware and the RTL command decoder gated lease refresh on the same
readiness bit as COMMIT, and that bit is false whenever a writer is busy.
The new paired RTL/runtime uses a separate control-CDC readiness bit for
REFRESH while retaining idle-writer gating for COMMIT, revoke priority,
destination session/epoch/authority checks and the one-second lease duration.
All 66 firmware admission checks pass. The actual command decoder and CSR
tests pass with assertions enabled; restoring the old writer gate fails the
new liveness check. A separate public-probe test checks event counting,
saturation, reset and a disconnected JTAG source. No trust assertion was
disabled to obtain these results.

The new 350-MHz full synthesis/fitter run also includes read-only native
handshake counts and collector state. Physical timing and delivery are still
unknown. The original input/crypto/DDR stall is not yet identified, and
repairing lease renewal alone does not establish record delivery. The
36 requested performance configurations and eight physical fault cases
still have no qualified result from this campaign.
