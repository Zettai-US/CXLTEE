# Seed-1 Migrated Timing-Closure Design

**Status:** Strengthened design approved in discussion, awaiting written-spec review

**Date:** 2026-08-16

**Branch:** `cxltee`

**Scope:** Close the post-GHASH 400 MHz timing bottlenecks exposed by fitter
seed 1, repair the unconstrained-path proof, and produce a signoff-quality SOF
without weakening the security or timing contract.

## 1. Outcome and Non-Negotiable Gates

The previous physical-timing iteration removed the GHASH recurrence, inferred
the five exact secure M20K memories, and closed the original reset and output
boundary failures. Seed 1 now reaches synthesis, fitting, and TimeQuest, but the
post-STA gate stops before assembly. The remaining work is a targeted iteration
on the migrated critical paths and on the unconstrained-path checker.

Seed 1 is acceptable only when one fresh build proves all of the following:

1. Setup and recovery slack are each at least `+0.200 ns` at the existing
   400 MHz CXL core clock.
2. Hold and removal slack are each at least `0.000 ns`.
3. Every reported directional routing demand is at most `100%`.
4. No worst setup path is an unregistered GHASH recurrence.
5. The previous CXL-BBS request-state to IOPMP to CXL-BBS FIFO feedback path is
   absent from the fitted critical-path set. CXL-facing AWREADY and ARREADY may
   depend only on local registered admission capacity, never on the live IOPMP
   decision or downstream memory-controller ready.
6. The fitted hierarchy and the five secure memories satisfy the existing
   structural and exact-M20K gates.
7. The only permitted unconstrained endpoint pairs are the explicitly
   allowlisted virtual diagnostic/status output ports in Section 3. There are
   no unexpected unconstrained inputs, outputs, clocks, or internal secure
   datapath paths.
8. The build completes assembly and emits a fresh SOF plus a complete seed-1
   signoff archive with hashes and reports.

Seed 17 must not start until seed 1 passes every gate. Seed 17 is independent
confirmation, not a search for a lucky placement.

The iteration must not lower the clock, add a multicycle exception to a
synchronous data path, add wildcard false paths, edit generated Intel CXL RTL,
or weaken fail-closed key zeroization.

## 2. Current Evidence and Diagnosis

The completed seed-1 run reported:

- setup WNS `-1.155 ns`, improved from `-2.129 ns` but still `1.355 ns` short of
  the required margin;
- hold WNS `0.000 ns`;
- recovery WNS `+0.476 ns`, closing the original `-0.774 ns` reset failure;
- removal WNS `+0.108 ns`;
- short-wire demand: right `67%`, left `52%`, up `100%`, down `104%`;
- long high-speed demand: right `100%`, left `100%`, up `109%`, down `144%`.

Eight of the ten worst setup paths are on CXL BBS / `mc_top` request ingress:
three remain within generated BBS request logic and five terminate in the
editable `mc_top` request FIFO. The other two cross the K2 AES key expansion
from `key_round[2]` to `round_keys[4][30]` and `round_keys[10][30]`.

The single worst path is more specific than the original diagnosis. It starts
at the generated CXL BBS read-request state, passes through the combinational
read IOPMP range comparison and admission-ready equation, then returns into the
generated CXL request FIFO control. Enabling only the downstream `mc_top`
request register cannot guarantee removal of this loop: it can shorten the
downstream-ready portion, but the live policy decision still participates in
the CXL-facing ARREADY/AWREADY response. The strengthened design therefore
inserts a transaction-holding admission boundary before relying on the
downstream FIFO register.

The report also contains seven setup and seven hold endpoint pairs associated
with five top-level outputs:

- `pll_lock_o`
- `cxl_cold_rst_n`
- `cxl_warm_rst_n`
- `tee_key_ready`
- `crypto_ready`

All five are declared `VIRTUAL_PIN ON` in the active QSF. The current checker
fails before it can classify them because it has two independent parsing bugs:

1. it sums duplicate unconstrained-path summary blocks in the full STA report,
   producing `14/14` instead of the canonical `7/7`;
2. it tries to parse the Quartus 25.1 `report_ucp` output with the ordinary
   `Report Timing` table parser, although `report_ucp` uses `From`, `To`, and
   `From Clocks` columns.

Parser repair alone is insufficient. The signoff policy must identify exactly
which unconstrained endpoints are intentional and fail on any additional row.

## 3. Workstream A: Exact UCP Parsing and Virtual-Port Policy

### 3.1 Canonical parser

`scripts/check_cxltee_ghash_timing.py` will gain a dedicated parser for the
Quartus 25.1 unconstrained-path report. It will parse the setup and hold
sections using their native `From`, `To`, and `From Clocks` tables. It will not
reuse the ordinary setup-path parser.

The full STA summary is corroborating evidence. Identical repeated summary
blocks are deduplicated as one canonical summary; conflicting repeated blocks
are an error. The checker compares:

- canonical full-STA setup and hold pair counts;
- parsed `report_ucp` setup and hold rows;
- exact endpoint identities in those rows; and
- the QSF virtual-pin declarations for every allowlisted endpoint.

A missing section, malformed row, count mismatch, duplicate row, conflicting
summary, or unrecognized endpoint fails closed.

### 3.2 Intentional virtual outputs

The five ports above are diagnostic/status outputs without physical board
receivers or output-delay contracts. They remain intentionally unconstrained at
the external virtual-pin boundary. We will not hide them with a broad SDC false
path and will not claim that TimeQuest constrained a nonexistent board
interface.

The checker instead applies this exact allowlist:

| Port | Boundary role | Required proof |
| --- | --- | --- |
| `pll_lock_o` | asynchronous PLL diagnostic | top-level QSF assignment is exactly `VIRTUAL_PIN ON` |
| `cxl_cold_rst_n` | reset-status diagnostic | top-level QSF assignment is exactly `VIRTUAL_PIN ON` |
| `cxl_warm_rst_n` | reset-status diagnostic | top-level QSF assignment is exactly `VIRTUAL_PIN ON` |
| `tee_key_ready` | registered security status | virtual-pin assignment plus source-register evidence from the key-derivation FSM |
| `crypto_ready` | registered-state trust predicate | virtual-pin assignment plus exact vault-valid source evidence |

`tee_key_ready` is a key-derivation FSM output register. `crypto_ready` is the
existing `trust_keys_ready` predicate, implemented as
`gpu_pair_ready && active_producer_valid`; both operands originate in the
registered key vaults. The combinational AND is allowed because this is a
virtual diagnostic boundary and registering it would add a stale-ready cycle
on revocation. More general combinational status logic is not allowlisted.

The checker combines static driver checks with the UCP launch nodes:
`tee_key_ready` must launch from the key-derivation FSM register, and every
`crypto_ready` pair must launch from the reviewed vault-valid register set. If
either source equation or launch set changes, the proof fails until the new
source is reviewed. No exception may target the internal status logic.

The seed-1 fixture pins these seven source roles with hierarchy-suffix matching
only where Quartus may prepend generated hierarchy or append `~SynDup`:

| To port | Required source suffix or register role |
| --- | --- |
| `pll_lock_o` | `tennm_pll~pll_e_reg__nff` |
| `cxl_cold_rst_n` | `cxl_pld_core_cold_sync|dreg[1]` |
| `cxl_warm_rst_n` | `cxl_pld_core_warm_sync|dreg[1]` with optional `~SynDup` |
| `tee_key_ready` | `u_rocket_tee|tee_key_ready` |
| `crypto_ready` | `u_ingress_key_vault|active_valid` |
| `crypto_ready` | `u_key_vault|tx_active_valid` |
| `crypto_ready` | `u_key_vault|rx_active_valid` |

Matching a port name alone is insufficient; the source role must also match.

The signoff output will report both facts explicitly: five allowed virtual
ports account for seven setup and seven hold pairs, and the unexpected UCP
count is zero. If any allowlisted port becomes physical, gains a board timing
contract, or disappears, the allowlist must be revised rather than silently
matching it by wildcard.

### 3.3 Checker tests

Tests will begin with fixtures extracted from the real seed-1 reports. They
will cover:

- the real five-port, seven-pair setup and hold shape;
- identical duplicate summary blocks;
- conflicting duplicate summaries;
- the Quartus 25.1 UCP column format;
- a new, non-allowlisted unconstrained endpoint;
- a missing or non-virtual QSF assignment;
- a wildcard or broadened allowlist;
- a truncated or empty UCP report; and
- count/row disagreements.

These are proof tests, not permissive parsing tests: ambiguous evidence fails.

## 4. Workstream B: Registered CXL Admission and IOPMP Decision

### 4.1 Remove the live policy/ready feedback loop

`cxltee_axi_admission_gate` currently computes CXL-facing AWREADY and ARREADY
from the live IOPMP permit and downstream AWREADY/ARREADY. This allows a path
from generated CXL request state, through the 64-bit range logic, back into
generated CXL FIFO control. The revised gate makes the CXL-facing handshake
depend only on local registered capacity:

- AW acceptance is permitted when the local write-address slot is empty;
- AR acceptance is permitted when the local read-address slot is empty;
- every accepted address/control payload is copied bit-for-bit into its slot;
- the request and the policy state visible at acceptance enter a fixed
  three-edge classification pipeline;
- the resulting decision is stored as the immutable admission decision for the
  transaction;
- an admitted request is held on the downstream AXI interface until its
  READY handshake completes; and
- a denied request is consumed locally and completed with `DECERR` using the
  captured ID and length.

The classification latency is fixed:

1. On edge N, an AW or AR handshake captures the complete request plus
   `policy_locked`, `config_error`, RUN/bulk-enable, keyed/session-ready, and
   any external fail-closed predicate used by the top-level permit equation.
2. On edge N+1, the classifier registers the 65-bit inclusive request end and
   its overflow bit from the captured address and length.
3. On edge N+2, four policy entries are compared in parallel against the
   captured start, registered end, source, and operation. A balanced reduction
   is registered as exactly one decision-valid/grant pair.

If `policy_locked` was false, configuration was erroneous, RUN was false, the
session was not keyed, length was zero, or end-address overflowed at edge N,
the N+2 verdict is deny regardless of later state changes. A true locked-policy
snapshot guarantees that the entry registers cannot change while the request
is in flight.

The gate remains limited to one outstanding read and one outstanding write,
matching the current architectural contract. The new registers add latency,
not a new ordering model. The write side uses the explicit states `EMPTY`,
`CLASSIFY`, `SEND_AW`, `DATA`, and `RESPONSE`. For an admitted write,
`s_wready` remains low until the captured AW completes its downstream
`m_awvalid && m_awready` handshake. For a denied write, no downstream AW or W
valid is asserted; the exact number of W beats is consumed locally before the
captured ID receives `DECERR`. The read side analogously uses `EMPTY`,
`CLASSIFY`, `SEND_AR`, and `RESPONSE`, holding the captured AR fields until the
downstream handshake or synthesizing the exact denied response burst.

CXL-facing READY must not be combinationally dependent on `write_permit`,
`read_permit`, `m_awready`, `m_arready`, FIFO-full, or any range comparator.
This requirement is checked both statically in RTL and in the fitted path
report. No combinational fall-through or ready bypass is allowed.

### 4.2 Policy snapshot and lifecycle behavior

The request and every mutable policy predicate are sampled exactly once for
each accepted AW or AR at edge N. The verdict is produced only from that
snapshot and the locked entry bank. Later policy, session, key-readiness, or
zeroize changes cannot convert a denied transaction into an admitted one. An
admitted transaction may drain after the policy closes, preserving the
existing transaction-boundary atomicity; subsequent transactions observe the
closed policy.

The IOPMP remains fail closed. Its registered decision must include all of the
existing predicates: locked valid configuration, no configuration error, RUN
enabled, keyed state, source authorization, operation authorization, nonzero
length, no end-address overflow, and complete start/end containment in one
entry. The request-end addition and four-entry range comparison are always
separate registered stages; there is no single-cycle fallback. Four entries
are compared in parallel and reduced with a balanced OR before the decision
register.

Reset clears both address slots, all captured metadata, decision-valid state,
and outstanding response state. Zeroize or session revocation denies new
transactions immediately through the policy predicate while preserving the
stored verdict of a transaction already accepted at the defined boundary.

### 4.3 Admission verification

A black-box AXI test will vary CXL-valid, downstream-ready, policy permit,
zeroize, and response backpressure independently. It must prove:

- AW and AR payloads remain stable and bit-exact while downstream stalls;
- no accepted request is lost, duplicated, reordered, or reclassified;
- CXL-facing READY does not change in response to a same-cycle permit or
  downstream-ready toggle when local slot occupancy is unchanged;
- denied reads and writes complete locally with the original ID and `DECERR`;
- policy closure after acceptance does not alter the stored decision;
- policy closure before acceptance prevents forwarding; and
- reset removes every partial transaction without producing an output-valid
  pulse.

The write tests additionally prove that W is blocked until an admitted AW has
handshaken downstream, denied W never reaches `m_wvalid`, and early or stalled
downstream B responses cannot retire the wrong write state.

The test must first fail against the current live-ready implementation before
the RTL is changed.

### 4.4 Targeted post-fit proof

The build emits a dedicated TimeQuest report for paths launched by the
generated BBS AW/AR request-state registers and captured by the generated
`fifo_requests_to_mc_top` control registers. The report script uses exact
hierarchical suffixes discovered in the fitted database, requests full path
detail, and fails if either endpoint collection is empty.

The timing checker rejects the build if any reported path contains
`u_hdm0_read_iopmp`, `u_hdm0_write_iopmp`, or the admission permit equations.
It also rejects a missing, stale, truncated, or endpoint-empty report. This is
independent of the ordinary worst-ten table: the old feedback topology cannot
pass merely because another path becomes worse. Global setup/recovery margin
and hold/removal checks remain mandatory after this structural proof.

## 5. Workstream C: Register the `mc_top` Request-FIFO Input

The active common package currently sets
`MCTOP_REG_ON_REQFIFO_INPUT_EN = 0`. The implementation will enable the
existing supported register stage by setting this parameter to `1`. This is
preferred over modifying generated BBS logic because five of the worst ten
paths terminate at the editable request FIFO, and the register is already part
of the supplied `mc_top` architecture.

The change adds one request-ingress pipeline stage. It must preserve:

- the accepted request sequence and payload bit-for-bit;
- valid/payload alignment;
- no request loss or duplication;
- FIFO-full and downstream-backpressure behavior;
- ordering between requests;
- reset and RAM-initialization behavior; and
- the existing CDC contract.

The targeted verification model compares an unregistered reference stream
with the registered configuration. Their acceptance and emission times may
differ by the designed latency, but their accepted and emitted request
sequences must be identical under continuous traffic, bubbles, FIFO-full
events, and reset.

A static check will pin the production parameter to `1`. Before editing, the
implementation step must inspect the existing dirty worktree diff for
`ddr_mc_top_common_pkg.sv` and preserve any user-owned changes.

This register directly targets five of the ten worst paths and complements the
CXL-facing admission boundary. It is not relied upon to remove the live
IOPMP-ready loop. If request paths remain critical after both boundaries are
fitted, Section 8 governs the next action.

## 6. Workstream D: Retimeable K2 Key Expansion with Fail-Closed Zeroization

### 6.1 State split

The K2 AES key-expansion registers are currently held under asynchronous clear,
and the fitter reports that `HAS_ASYNCH_CLEAR` prevents useful retiming. We will
split the state into two security classes:

1. **Access/control state:** `key_expanded`, expansion-valid state, output-valid
   state, and any state that authorizes consumption of round keys. This small
   state remains immediately fail-closed on reset or zeroize.
2. **Bulk key-schedule state:** `round_keys`, `key_round`, and expansion working
   storage. This state uses synchronous clearing so Hyper-Retimer can move it.

On reset or zeroize assertion, access/control state makes the key schedule
unusable immediately, in the same cycle. At the next active clock edge, the
bulk state is overwritten with zeros. No encryption or authenticated output
may be accepted or asserted while access/control state is invalid, regardless
of stale bits that exist transiently in the inaccessible bulk bank.

This is not delayed security revocation: authorization is revoked immediately;
only physical erasure of already-inaccessible flip-flops completes on the next
clock. The local core clock is therefore a reset/zeroize availability
requirement. If the clock is stopped, access remains denied by the asynchronous
control gate and scrub completes when the clock resumes.

### 6.2 Functional requirements

The revised key expansion must preserve:

- exact AES-256 round-key generation;
- existing request/ready/valid behavior outside the intentional scrub state;
- cancellation of a partial expansion;
- rekey after scrub;
- no output-valid pulse after reset or zeroize;
- no ciphertext release from an invalid or partially expanded key; and
- the existing NIST/KAT bit-exact encryption, decryption, tag, and bad-tag
  behavior.

The implementation must not add an SDC exception to the K2 path. Success is a
real register/retiming result in the same 400 MHz domain.

### 6.3 Verification and physical proof

Targeted tests will assert reset and zeroize:

- before key expansion;
- during expansion;
- after expansion but before use;
- during a data operation; and
- immediately before a would-be output handshake.

They will prove immediate key unavailability and output suppression, bulk-bank
zeroization by the next active edge, successful rekey, and bit-exact normal
operation. Static/fitter evidence must show that the K2 round-key storage no
longer carries the asynchronous-clear retiming restriction. If the fitter still
reports `HAS_ASYNCH_CLEAR` on these registers, this workstream has not passed.

## 7. Implementation Boundaries

The intended files are narrowly scoped:

- `scripts/check_cxltee_ghash_timing.py` and its tests for UCP proof;
- the active QSF only as an input to exact virtual-pin validation, not for new
  wildcard exceptions;
- `hardware_test_design/common/rv64/cxltee_axi_admission_gate.sv`, its focused
  testbench, and the top-level policy/request wiring for the registered
  admission boundary;
- `hardware_test_design/common/rv64/cxltee_iopmp.sv` only where required to
  express a captured-request decision; the lock-once policy register contract
  is unchanged;
- `hardware_test_design/common/mc_top/ddr_mc_top_common_pkg.sv` for the existing
  FIFO-register enable;
- request-FIFO / `mc_top` tests and static checks;
- `hardware_test_design/common/rv64/aes_gcm_256.sv` plus focused AES lifecycle
  tests; and
- signoff wrappers only where necessary to carry the stronger checker inputs.

Generated CXL/BBS RTL, clock frequency, secure-memory geometry, public register
maps, firmware ABI, SPDM behavior, and no-bounce-buffer data semantics are out
of scope.

## 8. Congestion and Escalation Policy

The first fit uses only the four logical changes above. It does not add a
LogicLock region or placement assignment speculatively.

After a fresh seed-1 fit:

1. If timing and routing pass, no floorplan is added.
2. If the old CXL-to-IOPMP-to-CXL path remains, the structural checker or
   admission boundary is wrong; fix that before any placement study.
3. If the request ingress remains critical but the endpoint has moved entirely
   between editable registered stages, a narrow placement study may cover only
   the admission and request-FIFO neighborhoods.
4. If K2 remains critical and its asynchronous-clear restriction is gone, a
   narrow placement study may cover only that AES instance and its local key
   schedule.
5. If the remaining worst path is wholly within generated BBS logic, we collect
   the path and congestion evidence and stop before editing generated IP or
   inventing an exception.

Any floorplan proposal requires a separate evidence-backed design amendment.
Seed changes are not an escalation mechanism; seed 17 begins only after seed 1
already passes.

## 9. Validation Order

Validation proceeds in this order so cheap semantic failures stop expensive
Quartus runs:

1. Add failing UCP parser/policy tests from the real report, then make them
   pass.
2. Add failing registered-admission tests, remove the live policy/ready loop,
   and make the AXI preservation and local-`DECERR` tests pass.
3. Add failing request-FIFO register tests, enable the existing register, and
   make the sequence/backpressure tests pass.
4. Add failing K2 lifecycle tests, implement the state split, and make all AES
   KATs and zeroization tests pass.
5. Run the complete RTL suite, trust-control lint, firmware checks, secure-boot
   checks, memory checks, MMIO checks, and QSF/pin checks.
6. Run fresh synthesis and re-prove hierarchy, exact secure M20Ks, release-RAM
   geometry, and area.
7. Launch the official detached seed-1 build. Run the structural, timing,
   routing, UCP, and freshness gates before accepting assembly output.
8. Only after seed 1 passes, run seed 17 through the same gates.
9. Record the selected SOF SHA-256, seed, input inventory hash, timing summary,
   routing demand, UCP classification, exact memory rows, and signoff archive.

No existing SOF is relabeled as fresh, and a synthesis success is not reported
as a timing or hardware success.

## 10. Alternatives Considered

### Recommended: registered admission plus all existing targeted changes

Registering and snapshotting admission removes the measured CXL/IOPMP feedback
path by construction. Repairing the proof checker, enabling the downstream
request register, and restructuring K2 zeroization address the remaining
observed failures while keeping the 400 MHz and security contracts intact.

### Downstream FIFO register without registered admission

This is smaller, but it only shortens the memory-controller side. It does not
guarantee removal of the live IOPMP decision from CXL-facing READY and may spend
another full Quartus run rediscovering the same feedback topology. It is
rejected as the sole request-path fix.

### Floorplan or seed search only

Placement may move slack, but it leaves the UCP parser defective and the K2
bank structurally hostile to retiming. A lucky seed would not be a robust
second-seed proof. This is rejected as the first action.

### Relax clock or add timing exceptions

Lowering the clock, applying multicycle constraints, or masking synchronous
data paths would change or weaken the signoff contract without fixing the
logic. This is rejected.

## 11. Completion Boundary

This iteration is complete only after both seed 1 and seed 17 independently
pass the same semantic, structural, timing, routing, UCP, and freshness gates,
and the resulting fresh SOF is traceable to the recorded source inventory.

Until that point, the honest status remains: offline RTL and Quartus evidence
are improving, but no newly generated timing-clean SOF exists and no live board
acceptance has been performed.
