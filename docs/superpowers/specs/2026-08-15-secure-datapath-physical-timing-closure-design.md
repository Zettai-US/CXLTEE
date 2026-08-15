# Secure Datapath Physical Timing Closure Design

**Date:** 2026-08-15  
**Status:** Approved for implementation  
**Target:** Agilex 7 IA-780i, CXL core clock at 400 MHz (2.500 ns)  
**Scope:** Eliminate the four post-fit causes exposed by the 2026-08-14 Quartus run without weakening the secure-record or AXI contracts.

## 1. Outcome and sign-off definition

The current revision is functionally correct but fails TimeQuest with setup WNS
of -2.129 ns and recovery WNS of -0.774 ns. GHASH recurrence is no longer a
critical path. The remaining violations are physical structures created around
record storage, lifecycle control, reset distribution, and the writer-to-memory
boundary.

This work is complete only when all of the following are true:

1. Setup and recovery WNS are at least +0.200 ns at the 400 MHz CXL core clock.
2. Hold and removal slack are non-negative.
3. Multicorner TimeQuest reports no unconstrained secure-datapath paths.
4. No new false-path or multicycle exception hides a synchronous secure path.
5. Two clean fitter seeds independently pass the same gates.
6. The post-fit netlist contains the required secure AES-GCM hierarchy and
   physical M20K record buffers, with no register-bank fallback.
7. All RTL/security regressions remain bit-exact, including cancellation,
   rekey, scrub, bad-tag rejection, AXI backpressure, and response stability.
8. Assembly runs only after these gates pass, and the resulting SOF is fresh
   and content-distinct from the pre-build artifact.

The sign-off is proof for the exact generated bitstream. It is not a claim that
arbitrary later RTL, QSF, IP, or tool-version changes inherit timing closure.

## 2. Evidence and root causes

### 2.1 Secure record buffers did not become timing-friendly RAMs

Quartus extracted `plaintext_words` and `ciphertext_words` during synthesis,
but the fitted critical endpoint is
`u_encrypt|ciphertext_words[139][41]~RTM_..._dff`. The fitted report also shows
large decoder and mux structures. The writer's `output_words` is worse: it has
eight parallel combinational reads to form `m_wdata`, so it is implemented as a
large register bank rather than a block RAM.

The RAM attributes alone are therefore insufficient. The access patterns must
match synchronous M20K templates.

### 2.2 Raw lifecycle controls enter large memory-control cones

The worst setup path launches from `secure_zeroize_cxl`, passes through
`lifecycle_event` and `engine_zeroize`, then reaches an encrypt-buffer write
enable. `session_valid_dst` produces a similar path. Immediate fail-closed
behavior is required at the interface, but raw lifecycle inputs do not need to
drive every storage bit in the same cycle.

### 2.3 One reset net serves too many endpoints

The worst recovery path launches from `u_rst_sync_cxl|sync_chain[2]` and ends at
`u_hdm1_error_responder|rbeats_left`. The reset source has approximately 21,543
endpoints, and 92 percent of this path's data delay is interconnect. This is a
distribution problem, not reset logic depth.

### 2.4 The encrypted output crosses into `mc_top` without a registered line boundary

Most of the top ten setup paths either originate in the encrypt output mux or
end in the `mc_top` request FIFO RAM. A combinational eight-word gather allows
record-buffer selection, writer control, and memory-controller input logic to
occupy one 2.500 ns cycle.

## 3. Chosen architecture

### 3.1 Encrypt-side 512-bit synchronous chunk memories

`hdm_record_encrypt` will replace its 512-entry, 64-bit plaintext and ciphertext
arrays with two 64-entry, 512-bit chunk memories:

- `plaintext_chunks[0:MAX_CHUNKS-1]`
- `ciphertext_chunks[0:MAX_CHUNKS-1]`

Both arrays use a single synchronous read port and one write port with an access
pattern supported by M20K inference.

The 64-bit plaintext stream is accumulated in a 512-bit assembly register. The
eighth accepted word commits one full plaintext chunk to RAM. Record lengths
are already required to be non-zero multiples of 64 bytes, so no partial
plaintext chunk exists.

AES-GCM processing uses explicit read-address, read-enable, and registered
read-data phases. A completed 512-bit AES output is written directly to the
ciphertext chunk RAM. Output uses a synchronous ciphertext read into a 512-bit
holding register, followed by eight 64-bit transfers. No combinational indexed
read from the RAM is permitted.

Scrub writes one entire 512-bit chunk per cycle. On reset it scrubs all
`MAX_CHUNKS` entries. On abort or rekey it scrubs the occupied high-water range.
All valid/count metadata becomes invalid immediately, and the module cannot
assert ready until scrub completion.

The same synchronous-memory rule applies to sibling secure-record banks so the
critical path cannot simply migrate upstream after the encrypt fix:

- `hdm_authenticated_decrypt` packs parser output into 512-bit ciphertext
  chunks, reads one registered chunk per AES operation, and scrubs by chunk.
- `hdm_authenticated_record` combines each 64-bit data word and its 8-bit keep
  mask into a 72-bit synchronous word RAM. Release adds an explicit prefetch
  state and holds the registered word stable under backpressure.

The integrated v1 path accepts only 64-byte-aligned records, so decrypt drives
`keep=8'hff` for every released word. Quartus may constant-fold those eight keep
lanes; therefore, the integrated physical proof for `u_record_word_ram` is
`512x64 = 32768` information-bearing bits. The reusable module remains 72-bit
and retains its standalone partial-keep tests. See the
[aligned-v1 release RAM proof design](2026-08-15-aligned-v1-release-ram-proof-design.md)
for the aligned-v1 proof contract.

These conversions preserve the existing 64-bit module interfaces and generic
authenticated-record length handling.

### 3.2 Writer-side 512-bit authenticated output memory

`cxltee_hdm_record_axi_writer` will replace `output_words` with a cache-line RAM:

- depth: `MAX_OUTPUT_LINES = MAX_RECORD_BYTES/64 + 2`
- width: 512 bits
- storage: synchronous M20K

Translator output remains a 64-bit ready/valid stream. The writer packs eight
words into a line assembly register and writes one 512-bit RAM entry. The final
record line always contains the two GCM tag words; the unused six lanes are
zero and downstream `WSTRB` remains `0x0000_0000_0000_FFFF`.

Emission is divided into registered stages:

1. `WR_FETCH_LINE` presents a synchronous RAM address.
2. `WR_HAVE_LINE` captures the RAM output into a stable 512-bit line register.
3. `WR_EMIT_AW` issues the single-beat address transaction.
4. `WR_EMIT_W` presents only the registered line and holds it stable through
   backpressure.
5. `WR_WAIT_B` retires the response and advances or aborts.

This preserves the existing authenticate-before-commit rule: no downstream AW
is issued until the complete input record authenticates, the complete K2 output
is produced, and the stored word/line counts match the header.

The writer scrubber clears one 512-bit line per cycle. Successful emission may
clear the emitted line after its B response. Abort and lifecycle events clear
the remaining occupied range before a replacement session becomes ready.

### 3.3 Local lifecycle and zeroize requests

Raw session inputs retain only two immediate responsibilities:

- combinationally gate `s_awready`, translator ingress, translator egress, and
  public session-ready low;
- set a small registered lifecycle request at the next clock edge.

All internal FSM transitions, AES cancellation, memory scrub starts, and key
metadata invalidation use registered module-local lifecycle requests. The raw
top-level `secure_zeroize_cxl` and CDC session-valid signals must not appear in
the data or write-enable cones of either chunk RAM or the writer line RAM.

The registered request is distributed hierarchically:

1. The writer captures the external lifecycle event and immediately closes its
   interfaces.
2. The translator converts the captured event into `LC_ZEROIZE` or
   `LC_REVOKED`.
3. Encrypt and decrypt each capture a local zeroize request and run their own
   cancellation/scrub FSM.
4. Translator `LC_REKEY` is unreachable until both child `zeroize_done`
   signals acknowledge completion. Writer-line scrub runs in parallel, and
   public `crypto_session_ready` remains low until both translator readiness
   and writer scrub completion are true.

A level-held zeroize starts exactly one scrub. It cannot restart a counter on
every cycle. A new request is recognized only after the input deasserts and the
edge detector rearms.

### 3.4 Reset segmentation

The asynchronous root remains `ip2hdm_reset_n`. Three `reset_sync` instances in
`rv64_cxl_fpga_top.sv` provide independently replicated, asynchronous-assert and
synchronous-deassert reset trees in the same `ip2hdm_clk` domain:

1. `cxl_rst_n_sync` remains the reset for the existing CXL admission and CDC
   plumbing that already uses it.
2. `secure_writer_rst_n_sync` drives only the secure writer hierarchy.
3. `hdm1_error_rst_n_sync` drives only the HDM1 error responder.

The reset trees need no CDC crossing because they share the same clock and
asynchronous root. Their separate synchronizer chains give the fitter local,
low-fanout reset sources instead of one 21,543-endpoint recovery net.

- `hdm_axi_error_responder` will use synchronous state reset from
  `hdm1_error_rst_n_sync`; it contains no state requiring asynchronous clearing.
- The secure writer, translator, encrypt, and decrypt hierarchy receives only
  `secure_writer_rst_n_sync`.
- Large inferred RAMs are never reset through reset pins or array-wide loops;
  reset invalidates metadata and launches the sequential full-depth scrub.
- AES and key-valid state remain fail-closed during reset and scrub.

Post-fit recovery analysis must show that no custom reset source has the former
high-fanout recovery path. A new negative endpoint is a failure, not grounds for
a timing exception.

### 3.5 Registered `mc_top` boundary

All downstream AXI write payload and control fields must be registered before
they reach `mc_top`. `m_wdata` is driven exclusively from the held line
register. `m_aw*`, `m_w*`, and upstream B-channel payloads retain the existing
stability obligations during backpressure.

No register slice may acknowledge or discard a transaction independently of
the writer FSM. The writer remains the sole owner of AW/W/B lifecycle state.

## 4. Security and correctness invariants

The redesign must preserve these invariants:

1. No downstream write occurs before complete K1 authentication and complete
   K2 output generation.
2. A bad tag, malformed line, discontinuous address, replay, overflow, or
   lifecycle abort commits no new plaintext or unauthenticated output.
3. Raw lifecycle events close public ingress and egress in the same cycle.
4. Old-session metadata becomes invalid before any new-session key becomes
   usable.
5. New-session readiness waits for decrypt, encrypt, and writer scrub
   acknowledgements.
6. A stalled AXI AW, W, or B payload is stable until handshake.
7. M20K contents are never host-addressable; only the trusted RTL FSMs own
   their ports.
8. Reset, zeroize, and authentication failure never expose RAM contents through
   an unqualified output register.

## 5. Verification strategy

### 5.1 RTL tests

Extend the current Verilator suite with tests that cover:

- maximum 4096-byte records through the new chunk and line memories;
- every plaintext/ciphertext chunk boundary and the two-word final tag line;
- RAM read latency under translator and downstream backpressure;
- zeroize during pack, RAM write, RAM read, line hold, AW stall, W stall, and B
  stall;
- held-high zeroize and immediate replacement-session attempts;
- reset followed by full-depth scrub before readiness;
- exact K1-to-K2 output and existing negative cases.

### 5.2 Structural synthesis and fit checks

The build gate will require:

- synthesis messages extracting all secure chunk/line RAMs;
- physical M20K instances under encrypt and writer hierarchy;
- absence of fitted `output_words[*]` register banks, per-entry writer decoders,
  and `ciphertext_words[*]~RTM` endpoints;
- no raw `secure_zeroize_cxl` or session-valid path terminating at a secure RAM
  write enable;
- zero residual GHASH recurrence paths;
- ALM utilization below 85 percent and no fitter region above 100 percent
  routing demand.

### 5.3 Timing and artifact gates

Each clean build runs synthesis, fit, multicorner TimeQuest, structural checks,
and only then assembly. The first passing build is repeated with an independent
fitter seed. Both reports must satisfy the margin in Section 1. The selected
SOF is recorded with its seed, SHA-256, complete input inventory hash, timing
summary, and resource summary.

## 6. Rejected alternatives

### 6.1 Separate slower crypto clock

A slower clock would ease timing but reduce throughput and add CDC queues to a
security-sensitive path. It remains a fallback only if the structural 400 MHz
design cannot close after evidence-driven iterations.

### 6.2 Floorplanning or seed search without RTL changes

The current paths contain real register-bank decoders, asynchronous RAM reads,
raw lifecycle cones, and reset fanout. Placement may move the symptom but cannot
remove these structures. Seed exploration is a robustness check after the RTL
fix, not the primary fix.

### 6.3 Timing exceptions

False-path or multicycle constraints on the secure record, lifecycle, or reset
paths would conceal functional timing requirements. They are prohibited unless
a path is independently proven asynchronous and protected by a correct CDC
primitive; none of the four failing paths meet that condition.

## 7. Implementation boundary

The change is limited to the secure HDM writer hierarchy, its custom reset
endpoint, associated tests/checkers, and build sign-off scripts. It does not
change the external secure-record format, AES-GCM algorithm, SPDM firmware
contract, CXL IP configuration, HDM aperture, or public AXI interfaces.
