# Secure Crypto Lifecycle Design

## Objective

Make session rotation and revocation safe before connecting the K1-to-K2
translator to live CXL.mem traffic. A lifecycle event must never permit a
record to use metadata from one session with keys or sequence state from
another session.

## Scope

This change covers the lifecycle behavior of:

- `hdm_secure_record_translator`
- `hdm_authenticated_decrypt`
- `hdm_record_encrypt`
- `aes_gcm_256`

The existing `secure_session_cdc` remains the atomic source of destination
session snapshots and lifecycle pulses. Live HDM address routing and GPU-pull
FIFO integration remain the following milestone.

## Selected Approach

Add explicit lifecycle controls rather than resetting the complete HDM clock
domain or maintaining multiple key banks.

The translator receives:

- `session_update`: one-cycle pulse indicating that a new atomic session
  snapshot is present.
- `session_revoke`: one-cycle pulse that invalidates the current session.
- Session metadata and K1/K2 values from `secure_session_cdc`.

The translator exports `session_ready`, which is asserted only after both AES
engines have expanded the new keys and the authenticated-record gate has
accepted the new session configuration.

## Lifecycle State Machine

The translator lifecycle has four externally meaningful states:

1. `REVOKED`: ingress and output are blocked; no session is usable.
2. `ZEROIZE`: parser, candidate plaintext, tags, output buffers, replay state,
   and AES round keys are cleared.
3. `REKEY`: K1 and K2 key expansion runs from the newly captured snapshot.
4. `ACTIVE`: records for the configured session may be accepted.

Reset enters `REVOKED`.

### Session Update

On `session_update`, the translator immediately deasserts input readiness and
output validity. It then:

1. Aborts any partially received, decrypting, authenticated, re-encrypting, or
   queued output record.
2. Clears all record and replay state.
3. Zeroizes both AES key schedules and intermediate registers.
4. Loads K1 and K2 from the new CDC snapshot.
5. Waits for both key schedules to complete.
6. Configures session ID, epoch, direction, stream ID, and initial sequence in
   the authenticated-record gate.
7. Enters `ACTIVE` and asserts `session_ready`.

No old-session output may appear after the update pulse.

### Session Revoke

On `session_revoke`, the translator immediately blocks ingress and output,
aborts any record, performs the same complete zeroization, and returns to
`REVOKED`. It does not load keys or reactivate until a later `session_update`.

Revoke takes priority if update and revoke are asserted together.

## Component Changes

### AES-GCM Engine

Add a synchronous `zeroize` input. It has priority over `start`, `key_valid`,
and data handshakes. It clears:

- All expanded round keys and `key_expanded`.
- GHASH subkey and accumulator.
- Counter, IV-derived state, data/AAD lengths, and input/output data registers.
- Authentication tag and verdict registers.
- Internal AES states and control state.

After zeroization, `ready` remains low until a new key expansion completes.

### Authenticated Decryptor

Add lifecycle reset/abort handling. It must clear the parser, ciphertext
buffers, candidate plaintext, captured metadata/tag, and authenticated-record
gate. It reloads K1 only for a new session update.

### Record Encryptor

Add the same lifecycle reset/abort handling. It must clear plaintext and
ciphertext buffers, metadata, tag, and K2 schedule. No partially generated
record may remain visible after an update or revoke.

### Translator

Own the lifecycle state machine and coordinate both engines. Existing external
record input/output ports remain ready/valid streams. Their readiness/validity
is gated by `ACTIVE`.

## Error and Status Behavior

- Aborting an in-flight record because of update sets a sticky lifecycle-abort
  error bit.
- Revocation itself is not an error.
- Authentication, parser, replay, and encryption errors remain separately
  observable.
- `clear_error` clears sticky status but never activates a revoked session.
- A lifecycle event never increments the expected sequence number.

## Verification Requirements

Tests must prove:

1. Initial update loads K1/K2 and permits a known-answer translation.
2. Rotation without module reset produces the exact ciphertext/tag for the new
   K1/K2 and new epoch/sequence.
3. A record encrypted under the old K1 is rejected after rotation.
4. Revoke during header, ciphertext collection, K1 decryption, authenticated
   release, K2 encryption, and output prevents all later GPU-facing words from
   that record.
5. Revoke zeroizes both key schedules and record buffers.
6. Update during an in-flight record sets the lifecycle-abort status and emits
   no mixed-session output.
7. No input is accepted and no output is asserted while revoked, zeroizing, or
   rekeying.
8. Existing NIST AES-GCM, parser, replay, bad-tag, and K1-to-K2 tests continue
   to pass.

## Out of Scope

- Changing the CXL HDM decoder or DDR topology.
- Selecting the secure HPA aperture.
- Connecting the translator output to the cross-clock GPU pull FIFO.
- Supporting simultaneous records or multiple active sessions.
- Side-channel mitigation for access timing or traffic volume.
