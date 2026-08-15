# Aligned-v1 Release-RAM Synthesis-Proof Design

**Date:** 2026-08-15

**Status:** Approved

**Parent design:** `2026-08-15-secure-datapath-physical-timing-closure-design.md`

**Scope:** Correct the physical-RAM proof contract for the integrated authenticated-release buffer without changing datapath behavior or security semantics.

## 1. Decision

The integrated v1 secure datapath shall prove the authenticated release buffer
as a 512-entry by 64-bit physical RAM, or **32,768 logical block bits**.

The reusable `hdm_authenticated_record` module remains a generic 72-bit
data-plus-keep implementation and retains standalone tests for partial final
words. Only its integrated v1 instance has a narrower physical proof contract.

No dummy fanout, preserve attribute, or artificial consumer shall be added to
force constant keep bits into block memory.

## 2. Why 64 physical bits are correct in the integrated v1 path

The integrated record parser accepts only nonzero payload lengths that are
multiples of 64 bytes. The decrypt pipeline consequently emits eight complete
64-bit words for every accepted 64-byte chunk and drives `data_keep = 8'hff` on
every word. There is no partial final word in this protocol version.

The release gate's generic logical input is therefore 72 bits
(`data[63:0] + keep[7:0]`), but its eight keep inputs are compile-time constants
in the integrated hierarchy. Quartus is expected to constant-fold those lanes.
The resulting 512 x 64 M20K storage contains every information-bearing bit and
loses no payload or protocol state.

The number 64 describes the release RAM's data word width. It does not change
AES-256 keys, AES-GCM tags, nonces, authentication, replay protection, record
alignment, or the CXL interface width.

## 3. Verification contract

The synthesis and fitted-structure checkers shall use these exact integrated
logical-bit expectations:

```text
decrypt ciphertext chunk RAM       64 x 512 = 32,768
decrypt release data RAM          512 x  64 = 32,768
encrypt plaintext chunk RAM        64 x 512 = 32,768
encrypt ciphertext chunk RAM       64 x 512 = 32,768
writer output-line RAM              66 x 512 = 33,792
```

For the release RAM, the checkers must still require:

- the exact integrated hierarchy name;
- a physical M20K/`ALTERA_SYNCRAM` implementation;
- exactly 32,768 logical block bits;
- no register-bank or decoder fallback.

The standalone release-gate RTL regression continues to instantiate and test
the generic 72-bit storage behavior, including non-`8'hff` keep masks. This
separates reusable module semantics from integrated-protocol reachability.

## 4. Failure behavior

Synthesis proof fails closed if the integrated RAM is absent, has a different
logical size, or is not implemented as physical block memory. It also fails if
any of the other four secure RAMs differs from its exact expected size.

No fitter run may be launched until fresh synthesis passes all five exact RAM
checks and the secure-writer area-collapse gate.

## 5. Implementation and validation

Implementation changes are limited to proof expectations, their tests, and the
parent plan/design documentation. Runtime RTL behavior is not modified.

Validation order:

1. Add a failing checker test that supplies 32,768 bits for the release RAM
   while the old 36,864-bit expectation remains.
2. Change both synthesis- and fit-report checkers to expect 32,768 bits.
3. Run all checker unit tests and the complete secure RTL regression.
4. Run fresh Quartus synthesis from a single process.
5. Require all five secure RAM checks and the area-collapse gate to pass before
   starting fitter seed 1.

## 6. Explicit non-goals

- No end-to-end partial-record protocol support is added.
- No payload padding or wire-format change is introduced.
- No security claim is weakened.
- No constant keep lanes are retained solely to inflate a synthesis metric.

If a later protocol version permits non-64-byte-aligned records, it must add
end-to-end partial-word semantics and restore a physically meaningful keep-mask
storage proof for that version.
