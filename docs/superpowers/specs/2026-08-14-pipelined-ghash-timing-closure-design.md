# Pipelined Four-Way GHASH Timing-Closure Design

## Objective

Close the 400 MHz CXL `coreclkout_hip` timing domain without changing the
external `aes_gcm_256` interface or its AES-256-GCM results. The change replaces
the current four-deep combinational GHASH recurrence with a four-way lookahead
calculation whose carry-less multipliers and reduction network are explicitly
registered.

This is a timing-closure milestone. It does not claim that the existing
iterative AES datapath sustains one 512-bit CXL beat per cycle.

## Evidence and Root Cause

The August 14 v15f fitted image completes synthesis, fitting, timing analysis,
and assembly, but fails setup timing in the 2.500 ns CXL clock domain:

- Worst setup slack: `-10.876 ns`.
- Worst ten setup paths: all within
  `u_hdm0_secure_writer|u_translator|u_decrypt|u_k1_decrypt`.
- Critical recurrence: `ghash_state -> GF(2^128) logic -> ghash_state`.
- Critical path: 23 logic levels and 13.243 ns data delay, of which 10.819 ns
  is interconnect delay.
- Quartus classifies the critical chain as `Insufficient Registers` and notes
  that asynchronous-clear endpoints prevent Hyper-Retimer movement.

The source cause is `ghash_data_blocks()`, which elaborates up to four dependent
calls to `gf128_mult()` in one cycle for a 512-bit beat.

The separate `-1.061 ns` recovery failure terminates in the large
`plaintext_chunks` register bank. Bulk-buffer reset implementation is covered
as a secondary timing action, but it is not part of the GHASH arithmetic.

## Selected Architecture

Add an internal `ghash4_lookahead` engine and use it from `aes_gcm_256` for AAD,
ciphertext, and the final length block.

For four complete 128-bit blocks, the engine computes:

```text
Y4 = (Y0 xor X0) * H^4
   xor X1 * H^3
   xor X2 * H^2
   xor X3 * H
```

The four field products are independent and execute in parallel. Their results
are combined only after each multiplier's registered reduction stages.

For `n` valid blocks, where `1 <= n <= 4`, the generalized calculation is:

```text
Yn = (Y0 xor X0) * H^n
   xor X1 * H^(n-1)
   xor ...
   xor X(n-1) * H
```

Invalid lanes contribute zero. This preserves the existing `data_blocks=1..4`
contract instead of specializing the implementation to the current record
path's four-block payload chunks.

## Module Boundary

`ghash4_lookahead` is a single-context ready/valid engine:

```systemverilog
input  logic         h_valid;
output logic         h_ready;
input  logic [127:0] h;
output logic         powers_valid;

input  logic         req_valid;
output logic         req_ready;
input  logic [127:0] y_in;
input  logic [511:0] blocks;
input  logic [2:0]   block_count;

output logic         rsp_valid;
input  logic         rsp_ready;
output logic [127:0] y_out;
output logic         fault;
```

The engine accepts no second request until the current response is consumed.
That restriction is intentional: the existing iterative AES core produces at
most one 512-bit chunk in approximately fifteen AES-round cycles, so multiple
GHASH contexts would add control and verification cost without improving this
milestone's throughput. `h_ready` is asserted only while the engine has no
active request or response. Accepting `h_valid` invalidates the previous power
table, and `req_ready` remains low until the new `powers_valid` is asserted.

## Multiplier Pipeline

Each of the four lanes implements the same fixed-latency field multiplier.
The intended cut points are:

1. **Operand stage:** register the selected block operand and selected power of
   `H`; reflect bit order by wiring.
2. **Partial-product stage:** calculate balanced 32-by-32 carry-less partial
   products for recursive Karatsuba multiplication and register them.
3. **64-bit combination stage:** combine 32-bit products into the three
   64-by-64 Karatsuba terms and register them.
4. **128-bit product stage:** assemble the 256-bit unreduced field product and
   register it.
5. **First reduction stage:** fold the upper 128 bits through the
   `x^128 + x^7 + x^2 + x + 1` reduction and register the intermediate result
   plus overflow bits.
6. **Final reduction stage:** fold the remaining overflow, reflect the result,
   XOR the four enabled lane results, and register `y_out`.

All XOR reductions must be expressed as balanced trees. A procedural loop that
creates a serial XOR chain is not acceptable even if simulation remains
bit-exact.

The initial implementation uses these six stages because the current fitted
design spends 82% of the critical data delay in routing. Stages may be merged
only if a post-fit report proves non-negative setup slack at 400 MHz.

## Hash-Subkey Powers

After AES produces `H = AES_K(0^128)`, the controller submits it through the
engine's `h_valid/h_ready` handshake. The engine computes and stores:

```text
H2 = H * H
H3 = H2 * H
H4 = H2 * H2
```

Power generation reuses lane zero of the lookahead multiplier rather than
instantiating a fifth multiplier. Key setup therefore gains three fixed-latency
multiplier operations. Data and AAD readiness remain low until `H`, `H2`, `H3`,
and `H4` are valid and `powers_valid` is asserted.

All four values are session-key-derived state and are cleared on zeroization.

## AES-GCM Controller Integration

### AAD

The controller packs up to four accepted 128-bit AAD words into a 512-bit
buffer. It launches one lookahead request when either four words have arrived
or `aad_last` is accepted. `aad_ready` reflects pack-buffer capacity and must
not acknowledge data that cannot be retained.

### Decryption

Ciphertext GHASH starts when a data beat is accepted. AES counter-mode work and
the lookahead hash run concurrently. Candidate plaintext may become internally
available before GHASH completes, but the existing authenticated-record gate
continues to prevent its release before final tag verification. The controller
does not accept the next beat until both AES and the GHASH response are safely
captured.

### Encryption

GHASH consumes ciphertext, so its request launches after the AES keystream is
XORed with the buffered plaintext. The ciphertext output may be captured at
that point, but the controller does not advance to another beat or final-tag
processing until the GHASH response updates the accumulator.

### Final Length Block

The `{aad_len, cipher_len}` value is submitted as a one-block request. Tag
calculation waits for its response before XORing the accumulator with
`AES_K(J0)`.

## Reset, Zeroization, and Retiming

Asynchronous reset remains permitted for small control and valid-state
registers that fail closed. Bulk arithmetic and storage registers use
synchronous clearing so they do not block Hyper-Retimer:

- GHASH pipeline registers and `H` powers.
- AES data-state registers where later timing reports require retiming.
- Plaintext/ciphertext storage arrays.

Output-valid and admission state deassert immediately through the control
reset path. Data and key-derived registers clear synchronously on the first
available clock through `zeroize || !rst_n` handling. A lifecycle event must
therefore make stale data unreachable immediately even if physical scrubbing
takes additional cycles.

Large record buffers should infer M20K storage. Reset and revoke clear their
valid metadata immediately and scrub occupied locations sequentially before a
new session becomes ready. Clearing every data bit in an asynchronous-reset
loop is prohibited because it prevents RAM inference and caused the current
recovery and routing failures.

## Backpressure and Error Behavior

- `req_valid` remains asserted until `req_ready` accepts the request.
- `rsp_valid` remains asserted until `rsp_ready` consumes the result.
- `zeroize` cancels every in-flight request, clears every pipeline-valid bit,
  and prevents a stale response.
- An illegal `block_count` of zero or greater than four is rejected internally,
  sets a sticky error, and does not modify `ghash_state`.
- No failed, cancelled, or partially completed operation advances the GHASH
  accumulator.
- Existing authentication, replay, sequence-exhaustion, and fail-closed output
  behavior remains unchanged.

## Verification

### Unit-Level Arithmetic

Add a testbench for `ghash4_lookahead` that checks:

1. `block_count` values one through four against the existing bit-exact
   `gf128_mult` reference calculation.
2. NIST-derived and independently generated random operands.
3. Correct output under request and response backpressure.
4. No duplicated, reordered, or lost response.
5. Zeroization at every pipeline stage produces no response and clears the
   power state.
6. Illegal block counts leave the prior accumulator unchanged.

### AES-GCM Regression

The existing AES-GCM NIST test must pass without changing expected ciphertext,
plaintext, or tags. Add cycle-insensitive checks for:

- AAD lengths that end after one, two, three, and four blocks.
- Payload beats with one through four valid blocks.
- Bad-tag rejection.
- Zeroization during AAD, data hashing, final-length hashing, and response
  backpressure.

### System Regression

Run the complete security RTL suite. In particular, preserve the cache-line
writer's exact K1-to-K2 output and its negative tests for bad K1 tags,
discontinuous addresses, partial-record revocation, and clean-session restart.

## Quartus Acceptance Gates

A replacement SOF is acceptable only when all of the following hold:

1. Synthesis, fitting, timing analysis, and assembly complete successfully.
2. Worst setup slack for `coreclkout_hip` is at least `0.000 ns` at the current
   2.500 ns requirement.
3. Recovery and removal slack are non-negative.
4. None of the ten worst setup paths is an unregistered GHASH recurrence.
5. Fitted hierarchy retains both `u_k1_decrypt` and `u_k2_encrypt`; neither may
   be constant-folded or bypassed.
6. Total ALM use remains below 85% so later integration retains placement and
   routing margin.
7. The generated SOF is fresh and is not described as hardware-validated until
   it is flashed and the separate CXL enumeration/HDM tests pass.

If GHASH meets timing and the next critical path moves into `aes_round`, the
next design step is a registered AES round boundary. That change is not folded
into this milestone without a new post-fit path demonstrating the need.

## Alternatives Rejected

### Iterative Single-Lane GHASH

One field multiplication at a time would minimize area and could overlap much
of decrypt-side AES latency. It was rejected for this milestone because the
four-way lookahead reorganizes approximately the multiplier work already
present in the current four-deep elaboration while providing a cleaner path to
higher throughput.

### Slower Crypto Clock with CDC

A slower independent crypto clock would make timing easier but would require
new CDC buffering and would lower throughput unless the datapath were widened
or replicated. It also leaves the current arithmetic structure unsuitable for
the project's performance direction.

### Constraint-Only Timing Exception

The failing path is a real same-clock state recurrence. It is neither a CDC nor
a multicycle path under the present controller, so false-path or multicycle
constraints would hide a functional timing violation.

## Out of Scope

- A fully unrolled 14-stage AES-256 pipeline.
- Sustaining one 512-bit beat every CXL clock.
- Multiple simultaneous GHASH contexts or interleaved records.
- Changing CXL, AXI, firmware, mailbox, or key-install register contracts.
- Modifying the record wire format, IV construction, or tag format.
- Flashing the IA-780i or claiming live GPU/CXL interoperability.
