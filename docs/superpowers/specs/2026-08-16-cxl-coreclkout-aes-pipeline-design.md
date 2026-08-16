# CXL Core-Clock AES Timing-Closure Design

**Date:** 2026-08-16
**Status:** Approved architecture, pending implementation
**Target:** `hardware_test_design/cxltyp2_ed.qpf` / `rv64_cxl_fpga_top`

## 1. Decision

Keep the HDM admission, IOPMP, authenticated-record translator, AES-GCM, and
`mc_top` IP-side logic on `ip2hdm_clk`. In the fitted design this signal is the
R-Tile's exported 400 MHz `rtile_cxl_ip.coreclkout_hip` PLD/application clock.
Do not move the security datapath onto an EMIF clock and do not introduce a
new crypto PLL.

Close timing by inserting explicit RTL state boundaries in the three measured
custom-AES cones:

1. AES-256 key expansion;
2. synchronous zeroization/scrubbing control;
3. the iterative AES data round.

The existing CXL-to-EMIF CDC inside `mc_top` remains the only clock crossing
between the R-Tile application path and DDR.

## 2. Fitted Evidence

The seed-1 fitted image resolves `coreclkout_hip` to a 2.500 ns period. Its
worst editable setup path is `-0.656 ns` with 3.177 ns data delay and eight
logic levels. The path is wholly inside
`u_hdm0_secure_writer|u_translator|u_encrypt|u_k2_encrypt` and runs between
retimed `round_keys` registers.

The CXL-domain worst-250 report contains:

- 238 paths in `u_k2_encrypt`;
- 12 paths in `u_k1_decrypt`;
- 214 paths with an explicitly named `round_keys` endpoint;
- no GHASH path.

Two secondary editable cones are already visible: `secure_zeroize_cxl` fanout
at approximately `-0.632 ns`, and AES round paths ending in `aes_state` at
approximately `-0.621 ns`. A key-schedule-only edit is therefore not a valid
full-build iteration.

## 3. Considered Approaches

### 3.1 Multi-cycle iterative AES with explicit registers — selected

Split work that is currently performed in one cycle into small registered
phases. Key installation and record latency increase, but the design remains
compact and the bulk interface stays latency-insensitive through its existing
ready/valid handshakes. This directly removes every currently measured custom
combinational cone.

### 3.2 Fully unrolled/pipelined AES

Instantiate pipeline state for all AES rounds to preserve or improve
throughput. This consumes substantially more ALMs and routing, duplicates the
four-lane state at every round, and raises placement risk on an already dense
device. It is not required to prove the no-bounce mechanism and is deferred.

### 3.3 Slower crypto clock behind CDC

Move security processing to EMIF or a new PLL domain. This relaxes timing but
adds a five-channel AXI CDC, creates reset and lifecycle crossings, and ties
security behavior to an unrelated clock. Fitted clock ownership and the old
accelerator integration show that `coreclkout_hip` is the correct application
clock, so this approach is rejected.

## 4. Key-Expansion Pipeline

The current AES-256 expansion dynamically reads
`round_keys[key_round-2]` and `round_keys[key_round-1]`, generates two complete
128-bit round keys, and dynamically writes `round_keys[key_round]` and
`round_keys[key_round+1]` in one cycle. The second new key depends on the first
new key's last word, putting two SubWord transformations and cumulative XOR
chains in series.

Replace that operation with rolling source registers and two phases:

```text
key_valid:
  round_keys[0] <- key[255:128]
  round_keys[1] <- key[127:0]
  prev_even     <- key[255:128]
  prev_odd      <- key[127:0]
  destination   <- 2

EVEN phase:
  next_even <- expand_even(prev_even, prev_odd, rcon)
  store next_even
  pending_even <- next_even

ODD phase, except after round key 14:
  next_odd <- expand_odd(prev_odd, pending_even)
  store next_odd
  prev_even <- pending_even
  prev_odd  <- next_odd
  destination <- destination + 2
```

Each phase contains at most one four-byte SubWord operation plus one 128-bit
key-word XOR cascade. No phase may combinationally generate both the even and
odd round key. If the edge accepting `key_valid` is E0, round key 2 is stored
at E1, keys 3 through 13 are stored at E2 through E12, and key 14 plus
`key_expanded` are committed at E13. Keys change only at session setup, so this
six-cycle increase over the current expansion has no steady-state record
throughput cost.

The implementation must avoid full-array dynamic source reads in the expansion
cone. An explicit destination `case` writes one fixed storage slot per phase;
source data comes only from the rolling registers. Round-key storage remains
scrub-capable and inaccessible outside the AES instance.

## 5. Bounded Zeroization

The raw `zeroize` input currently selects the next value of a large fraction of
the AES state and key registers in one cycle. The fitter duplicates that control
across a wide physical region, producing a routing-dominated setup cone.

On the first clock edge observing `zeroize`:

- deassert `ready`, `key_expanded`, and every output-valid signal;
- enter a non-operational scrub state;
- clear live datapath state, authentication state, pending outputs, and rolling
  key-expansion registers;
- prevent all new input handshakes.

Stored round keys may then be cleared through a bounded scrub sequencer rather
than one global 1920-bit mux. The sequencer clears at least one 128-bit slot per
cycle and completes within fifteen cycles. Until completion the engine remains
unready and its outputs remain zero/invalid. `key_valid` cannot interrupt a
scrub; a new key is accepted only after scrub completion.

This changes physical erasure from one edge to a bounded interval while making
cryptographic use impossible immediately. Tests and documentation must state
both properties explicitly.

## 6. AES Data-Round Pipeline

The current `aes_round` function performs SubBytes, ShiftRows, MixColumns, and
AddRoundKey combinationally between `aes_state` registers. Split each iterative
round into two registered phases for all four lanes:

```text
ROUND_SUB_SHIFT:
  sub_shift[i] <- ShiftRows(SubBytes(aes_state[i]))

ROUND_MIX_KEY:
  if final round:
      aes_state/aes_out[i] <- sub_shift[i] XOR round_key
  else:
      aes_state[i] <- MixColumns(sub_shift[i]) XOR round_key
```

The round-key index is captured alongside the intermediate state so stalls,
zeroization, and final-round selection cannot mismatch state and key. Four
lanes continue to operate in parallel. A complete CTR batch takes additional
cycles, but no external ready/valid contract changes.

The first physical objective is correctness plus 400 MHz closure. Restoring
throughput through interleaving or additional lanes is a separate optimization
and requires its own measured design.

## 7. Reset, Fault, and Replacement Semantics

- Asynchronous reset remains assertion-safe and clears externally visible
  validity immediately through the existing reset structure.
- `zeroize` and session revoke fail closed even if asserted during key
  expansion, a data round, GHASH, or output backpressure.
- `key_valid` during an active operation cancels the old operation and begins
  the defined replacement/scrub sequence before the new schedule becomes
  usable.
- No partially expanded key may assert `ready`.
- GHASH behavior and its existing arithmetic pipeline are unchanged.

## 8. Verification

### 8.1 Test-first functional gates

Before production RTL changes, add tests that fail against the present design:

1. internal `key_expanded` must stay low through E12 and assert at E13;
2. ciphertext and tags remain bit-exact with AES-256-GCM NIST vectors;
3. decrypt, bad-tag rejection, replay handling, and IV exhaustion remain
   unchanged;
4. zeroize immediately removes usability and externally visible validity;
5. every key slot and intermediate key register reaches zero within the bounded
   scrub interval;
6. zeroize injected in each key/round phase cannot produce a late output;
7. backpressure around the longer AES latency neither duplicates nor drops a
   block.

### 8.2 Structural gates

- Reject dynamic expansion source expressions of the form
  `round_keys[key_round +/- constant]`.
- Require distinct registered even and odd expansion phases.
- Require a registered SubBytes/ShiftRows intermediate for every active lane.
- Require bounded scrub state and reject direct wide-array zeroization in one
  cycle.
- Preserve both fitted `u_k1_decrypt` and `u_k2_encrypt` hierarchies.

### 8.3 Physical gates

1. Seed 1 completes synthesis, fit, final STA, and assembly.
2. All editable CXLTEE setup and recovery paths meet the project margin of at
   least `+0.200 ns` at 400 MHz.
3. No negative AES, key-expansion, zeroize, IOPMP, admission, or record-writer
   path appears in the CXL-domain worst-path report.
4. Hold/removal checks remain nonnegative.
5. Seed 17 repeats the same gates.
6. A fresh SOF is newer than the final STA report and its SHA-256 is recorded.

## 9. Completion Boundary

Passing RTL tests proves bit-exact crypto and lifecycle behavior. Passing final
STA proves that the fitted editable design meets the 400 MHz timing contract.
A fresh SOF proves assembly from that fitted database. CXL enumeration, HDM
mapping, GPU DMA, and confidential-record transfer remain separate board-level
acceptance gates.
