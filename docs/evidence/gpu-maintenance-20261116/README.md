# GPU session maintenance after RM handoff

Status: firmware and TD protocol implemented and tested in software. Physical
CC-on CXLTEE E2E is **not qualified**. No FPGA flash, driver reload, VM restart,
DAX permission change, or performance-paper replacement occurred in this step.

The NVIDIA 590.48.01 firmware provider requests heartbeat, measurement,
application-message and key-update services. Previously the firmware RM loop
accepted only key/native-record commands, and its GPU relay permanently handed
over record ownership after bootstrap. Those maintenance calls had no deployed
firmware handler.

The new service resumes the authenticated relay for one maintenance operation,
waits for a second authenticated HANDOFF, then returns the result in bounded
fragments. TD SPDM record counters never reset. Ordinary RM/native requests are
blocked while a maintenance result remains pending. Reports are copied to the
TD caller only through authenticated fragments; final failure erases partial
output. The firmware reuses its initial GPU evidence workspace.

During the actual GPU transport callback, NVIDIA's locked-RPC pump can request
one rotation of global key 0 and one of key 1 per actual GPU transport exchange.
The two exchanges inside KEY_UPDATE each get their own bounded window. The
firmware accepts only these two nested requests per exchange, after authenticating each TD record exactly once. Other
keys, duplicate rotations, extra nesting, stale transactions and changed leases
terminate the session. This exception grants neither native DMA completion nor
mapping-release authority.

The requester now negotiates heartbeat/key-update capabilities, retains the
authenticated heartbeat period, and implements secured HEARTBEAT and two-phase
KEY_UPDATE. It keeps the exporter and CE ratchet unchanged. An uncertain
exchange closes the session rather than retrying or restoring old keys. The
wire/key transition follows [DMTF DSP0274 1.1.4, sections 10.20–10.21](https://www.dmtf.org/sites/default/files/standards/documents/DSP0274_1.1.4.pdf)
and was cross-checked against the pinned NVIDIA 590.48.01 libspdm 3.5.0 source.

Files to read:

- `firmware/cc_host/src/cc_session.c`: secured heartbeat, traffic-key updates,
  and measurement requests bound to the caller's exact nonce.
- `firmware/td_verifier/src/td_gpu_maintenance.c`: authenticated maintenance
  client/server, fragmented results, ownership and failure handling.
- `firmware/td_verifier/src/td_gpu_relay.c`: bounded nested RPC window and
  private resume after an authenticated maintenance request.
- `firmware/td_verifier/src/td_rm_service.c`: restricted nested global updates.
- `firmware/runtime/main.c`: real firmware dispatch and workspace attachment.

Application-message input is deliberately limited to 176 bytes; larger requests
are rejected, never truncated. This is a deployment interface limit that the
concrete driver adapter must check. GPU reports use fragmented responses.

## Verification

The independent Python HKDF/AES-GCM oracle validates 76 actual requester wire
records and 12 traffic-key updates across SHA-256 and SHA-384 sessions. Negative
tests cover malformed or replayed ACKs, old-key responses, transport-type
confusion, entropy failures, timeouts and counter exhaustion.

The two-thread authenticated relay test passes 4,371 assertions for each of
three synthetic admission profiles under ASan/UBSan. It exercises heartbeat,
key updates, the exact caller measurement nonce, a 4,000-byte fragmented
response, two nested RPC rotations per GPU exchange, four across both KEY_UPDATE exchanges,
forbidden/duplicate nested updates,
authenticated malformed commands, aliases, response loss, tag corruption,
expiry and output-capacity failure. Its GPU is a software responder; these are
not physical GPU acceptance results.

Existing relay regression passes 46,701 assertions per profile. Existing RV64
RM replay passes 81 encrypted exchanges with native K1/K2 reservations and expiry
revocation, with 12,120 observed stack bytes. That replay does **not** execute the
new maintenance path. Full runtime compilation/layout passes separately:
114,376 bytes from the staged sources; 118,264 bytes including the existing
uncommitted SDOS changes. Both reserve a 16 KiB stack. Neither binary is a
provisioned deployment image: its TD policy remains the denial template.

Commands:

```sh
make -C firmware/cc_host test-maintenance CC_HOST=gcc
python3 firmware/tests/check_gpu_maintenance.py --output /tmp/maintenance-test --sanitize
python3 firmware/td_verifier/test/check_gpu_relay.py --output /tmp/relay-test --sanitize
python3 firmware/tests/check_rm_service_rv64.py --output /tmp/rm-rv64-test
```

## Live observations and remaining integration

The current TD VM was responsive and reported GPU **CC ON**. A fresh raw
TDREPORT obtained from `/dev/tdx_guest` passed nonce and TDINFO-hash consistency
checks; TD attributes were `0x10000000`, with DEBUG unset. This was collected
over operator SSH, **not an Intel-verified quote**. The approved deployment
continues to use the explicitly labeled operator laboratory trust profile.

The 350 MHz native-activation build passed synthesis and was in fitter when
this checkpoint was recorded. It still embeds the enrollment bootstrap,
not this full runtime. The physical SDOS enrollment/certificate proof from
November 14 succeeded; reopening that identity after cache-root reapplication
failed at SDOS decrypt (phase 3, command 0x7f, error 0x3ff). The earlier
[board investigation](../../stage1-cache-drain-2026-11-14.md) established an
invalid root-lifetime assumption: reapplying the authorization certificate
generates a fresh random SDOS root; it cannot restore the previous sealed key.
This explains why that sequence cannot establish identity persistence. The
next physical test must retain one cache-root lifetime across enrollment,
certificate issuance and signed-runtime reload. Its success is still unproven.

Still required: real identity reopen/provisioning, configured lab TD/time
authority, concrete NVIDIA provider registration and FPGA mailbox transport,
bounded encrypted ingress, and physical native submission/authentication/drain.
The existing CC-off Qwen/ANN results remain outside the requested full CC-on
E2E comparison. No new qualified performance numbers are claimed.
