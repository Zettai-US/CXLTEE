# CC-on ingress integration checkpoint — 16 November 2026

The physical confidential CXLTEE path is **not qualified**. This change repairs
record-key reuse and ingress ordering, adds the TD page-sealing path, and tests
the resulting record against the actual native RTL. No FPGA flash, GPU driver
replacement, shared-memory permission change, or application performance run
was performed. Existing CC-off paper measurements remain unchanged.

## Two corrected integration defects

The CXLTC001 RTL uses the fixed public GCM IV `CXLS || zero64`. The runtime
previously passed its session-wide producer K1 into every native reservation.
Using that key to encrypt multiple different pages with the fixed IV would
reuse a GCM key/nonce pair. The previously missing TD sealer must not be built
against that schedule.

`cc_ingress.c` now derives a fresh K1 for each monotonically consumed reservation
and complete canonical header, under the authenticated TD SPDM exporter. The
requester seals a 4-KiB page into a 4,352-byte private record; the firmware
responder derives the matching key from the encrypted RESERVE request. The
requester consumes the reservation before encryption and refuses duplicate,
stale and exhausted IDs. Numeric session-ID reuse after a fresh handshake does
not reuse the key. Header, padding and RTL format remain unchanged. The TD
client and runtime must be updated together.

The earlier native coordinator described publication during `acquire`, before
RESERVE. The board's striped ingress only accepts cache-line writes after the
reservation context becomes active. Publication now occurs after authenticated
RESERVE acceptance and before result polling. `td_native_flow_run_page` connects
private plaintext sealing to this order. The publication callback must finish
ciphertext visibility and cannot retain its private scratch pointer. Any
ambiguous publication quarantines the reservation and mappings; it does not
submit to the GPU, ACK, release or reuse the ID. Hardware timeout/revocation is
still necessary to retire that pending context.

## Verification and limits

- ASan/UBSan C tests execute a real requester/responder SPDM handshake with
  synthetic identities, the record KDF and AES-GCM. They check 128 header-byte
  mutations, 4,112 ciphertext/tag-byte mutations, repeated/stale/exhausted IDs,
  overlapping buffers, unauthenticated sessions and fresh-handshake separation.
- Python cryptography independently reproduces HKDF-SHA384 and the entire
  AES-GCM record from the synthetic C handshake output.
- The resulting C-produced record passes the existing native RTL testbench:
  47 named checks, 388,176 cycles with seed 42, including authentication,
  stalls, scrub, revoke/reset and replay controls. RTL output bytes match the
  independent AES-GCM oracle. The testbench's inherited StorageSession case
  labels describe its original fixtures; this run uses the same immutable
  synthetic C-produced ingress record in those slots. Test resets/replays do
  not model production nonce allocation.
- Composed encrypted RM/CSR tests exercise the new page path and failed
  publication, in addition to completion/drain errors. GPU and CSR callbacks
  remain modeled. A successful callback is not a real GPU authentication or
  drain receipt.
- RV64 replay and a separately built runtime check linkage, memory layout and
  the firmware side of the new K1 schedule. They do not execute runtime_main
  on the card. The workspace build includes pre-existing SDOS edits; a separate
  staged-source build is recorded independently.

## Newly identified activation gate

The complete board authorization transition is still missing. In
`firmware/runtime/admission.c`, `cxltee_runtime_waiting_for_native_rm` requires
POLICY_LOCKED and only producer-key-ready. Runtime native reserve/result/ACK
callbacks require that predicate. In `rv64_cxl_fpga_top.sv`, `native_board_admit`
and the host IOPMP gates require `secure_bulk_enable_cxl` and an active secure
session. `secure_boot_policy.sv` only grants bulk access in RUN. The current
runtime does not perform a native-specific activation transition, and ordinary
COMMIT in `rv64_cxl_top.sv` requires the legacy `trust_keys_ready` predicate.
Passing independent crypto/CSR tests therefore cannot establish board admission.

This needs an explicitly native hardware/firmware activation contract with
real native-slot readiness, session binding, IOPMP authorization and teardown
preserved; setting fake legacy key-ready bits or ignoring POLICY_LOCKED is not
a solution. The currently deployed read-only source mapping cannot publish KV
records either. Actual NVIDIA 590.48.01 provider registration, CE IV allocation,
authenticated native completion/drain, deployed TD/time policy and physical
Stage1 identity qualification remain necessary before CC-on E2E timing.

## Reproduce

From the repository root:

```sh
make -C firmware/cc_host test-ingress
make -C firmware/td_verifier test-native-flow
make -C firmware runtime/build/test_native_rm_reservation
ASAN_OPTIONS=detect_leaks=0 firmware/runtime/build/test_native_rm_reservation
python3 firmware/tests/check_rm_service.py --sanitize --output /tmp/cxltee-ingress-rm
python3 firmware/tests/check_rm_service_rv64.py --output /tmp/cxltee-ingress-rv64
python3 firmware/cc_host/test/check_ingress_rtl.py \
  --vector firmware/cc_host/build-ingress/synthetic-vector.bin \
  --output /tmp/cxltee-ingress-rtl
```

Use fresh output directories. `validation.json` records source/artifact hashes
and the verification scope. Full local logs and build products are in
`build/cc-on-ingress-20261116/`.
