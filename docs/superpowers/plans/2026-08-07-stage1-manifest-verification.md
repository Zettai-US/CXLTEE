# Stage 1 Runtime Manifest Verification Plan

**Goal:** Implement the bounded, no-heap Stage 1 verification core for the
frozen 256-byte Runtime Firmware manifest.

**Proof boundary:** This slice proves strict parsing, fixed-address loading,
anti-rollback comparison, exact media reads, destination-copy hashing,
SHA-384 correctness, canonical signed-digest construction, fail-closed
signature dispatch, and workspace clearing. It does not claim production
ECDSA-P384 until a real RV64 or hardware-backed verifier is connected.

## Task 1: Manifest parser and policy

- [ ] Add failing host tests for every fixed field, reserved byte, range,
  alignment, key allowlist, rollback boundary, and integer-overflow case.
- [ ] Implement byte-wise little-endian parsing without packed-struct casts.
- [ ] Keep load address and payload offset fixed by policy, never by caller.

## Task 2: SHA-384 primitive

- [ ] Add NIST/RFC known-answer tests for empty input, `abc`, and streaming
  chunk boundaries.
- [ ] Implement a freestanding, caller-owned SHA-384 context with no heap or
  writable global state.

## Task 3: Copy-then-verify engine

- [ ] Add an exact-read memory-media test adapter and fault injection for I/O,
  short reads, image mutation, digest mismatch, signature failure, and wrong
  key ID.
- [ ] Copy only into the caller-supplied protected destination buffer.
- [ ] Hash the destination copy, compare its declared measurement in constant
  time, then hash domain separator + canonical header with zeroed signature +
  destination bytes.
- [ ] Dispatch ECDSA-P384 verification through a required callback; a missing,
  failing, or non-allowlisted backend is fatal.

## Task 4: Freestanding build and regression

- [ ] Compile the core for host KATs with sanitizers.
- [ ] Compile the same sources as RV64 freestanding objects with warnings as
  errors.
- [ ] Add Makefile targets and rerun Stage 0 and RTL policy regressions.

## Deferred production gate

- [ ] Connect a constant-time ECDSA-P384 backend or an authenticated hardware
  verifier and validate it against independent positive, bad-signature,
  wrong-key, high-S, and malformed-point vectors.
