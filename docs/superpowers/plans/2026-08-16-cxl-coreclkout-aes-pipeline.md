# CXL Core-Clock AES Pipeline Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the authenticated HDM AES-GCM datapath meet the 400 MHz R-Tile `coreclkout_hip` timing contract while preserving bit-exact AES-256-GCM and fail-closed lifecycle behavior.

**Architecture:** Keep all HDM security logic on `ip2hdm_clk`. Replace the one-cycle two-key AES-256 expansion with registered even/odd rolling phases, replace wide one-cycle key-bank scrubbing with an immediately unusable bounded scrub FSM, and split each iterative AES round at a registered SubBytes/ShiftRows boundary.

**Tech Stack:** SystemVerilog, Verilator timing simulation, Python structural checks, Quartus Prime Pro 25.1 synthesis/fitter/TimeQuest/assembler.

---

## File Structure

- Modify `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv`: pin expansion latency, bounded scrub, cancellation, and longer round latency.
- Modify `scripts/run_cxltee_security_rtl_tests.py`: audit the new key/round/scrub structure before simulation.
- Modify `hardware_test_design/common/rv64/aes_gcm_256.sv`: implement the registered key schedule, scrub FSM, and two-phase AES round.
- Modify `scripts/test_check_cxltee_ghash_timing.py`: require editable 400 MHz paths to meet the existing physical margin and preserve report parsing coverage if fitted node names change.
- Use `scripts/build_cxltee_sof.sh`: run the final guarded Quartus flow without weakening timing or structural gates.

### Task 1: Pin the new timing architecture with failing tests

**Files:**
- Modify: `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv`
- Modify: `scripts/run_cxltee_security_rtl_tests.py`

- [ ] **Step 1: Add an exact key-expansion latency test**

Add a task that presents `key_valid` at edge E0, samples `dut.key_expanded` after each edge, rejects assertion through E12, and requires assertion at E13:

```systemverilog
task automatic test_key_expansion_latency;
    @(negedge clk);
    key = KAT_KEY;
    key_valid = 1'b1;
    @(posedge clk); // E0
    @(negedge clk);
    key_valid = 1'b0;
    for (int edge = 1; edge <= 12; edge++) begin
        @(posedge clk); #1;
        check($sformatf("key expansion remains private at E%0d", edge),
              !dut.key_expanded);
    end
    @(posedge clk); #1;
    check("key expansion commits at E13", dut.key_expanded);
endtask
```

- [ ] **Step 2: Replace immediate physical key-bank clearing checks with the approved bounded contract**

At the zeroize edge require `!ready`, `!key_expanded`, no public valid output, and cleared rolling/intermediate key state. Then inspect all fifteen `round_keys` for up to fifteen cycles and require every slot to become zero while `ready` remains low.

- [ ] **Step 3: Strengthen the structural audit**

Extend `audit_aes_key_schedule_structure()` to reject:

```python
for forbidden in (
    "round_keys[key_round-2]",
    "round_keys[key_round-1]",
    "round_keys[key_round+1]",
):
    if forbidden in key_schedule:
        raise RuntimeError(f"AES dynamic key schedule cone remains: {forbidden}")
```

Require the source markers `KEY_EXPAND_EVEN`, `KEY_EXPAND_ODD`,
`KEY_SCRUB`, `sub_shift_state`, `ROUND_SUB_SHIFT`, and `ROUND_MIX_KEY`.

- [ ] **Step 4: Run RED tests**

Run the focused AES simulation and structural audit. The current implementation must fail because it asserts `key_expanded` before E13 and still contains dynamic two-key expansion:

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected initial failure: `AES dynamic key schedule cone remains` or an E1-E12 expansion-latency assertion, before any production RTL edit.

### Task 2: Implement two-phase rolling AES-256 key expansion

**Files:**
- Modify: `hardware_test_design/common/rv64/aes_gcm_256.sv:161-166,342-394`
- Test: `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv`

- [ ] **Step 1: Add fixed phase and rolling state**

Define an expansion phase enum and registers:

```systemverilog
typedef enum logic [1:0] {
    KEY_EXPAND_IDLE,
    KEY_EXPAND_EVEN,
    KEY_EXPAND_ODD,
    KEY_SCRUB
} key_expand_phase_t;
key_expand_phase_t key_expand_phase;
logic [127:0] key_prev_even, key_prev_odd, key_pending_even;
logic [3:0] key_dest_round;
logic [3:0] key_scrub_index;
```

- [ ] **Step 2: Add one-key helper functions**

Create `expand_even_key(previous_even, previous_odd, rcon_byte)` and
`expand_odd_key(previous_odd, next_even)`. Each helper performs one SubWord and
one cumulative four-word XOR cascade; neither helper calls the other.

- [ ] **Step 3: Replace dynamic source reads with the phase FSM**

On `key_valid`, load keys 0/1 and rolling registers. In `KEY_EXPAND_EVEN`,
compute and register one even key. In `KEY_EXPAND_ODD`, compute one odd key,
update the rolling pair, and advance by two. Commit key 14 and
`key_expanded` at E13. Use an explicit `case (key_dest_round)` with fixed
`round_keys[N]` assignments.

- [ ] **Step 4: Run the focused AES test**

Build and run only the AES group with the same Verilator options used by the
suite:

```bash
tmpdir=$(mktemp -d)
verilator --binary --timing -Wall -Wno-fatal \
  --top-module tb_aes_gcm_256_nist --Mdir "$tmpdir" \
  hardware_test_design/common/rv64/ghash_gf128_mul_pipe.sv \
  hardware_test_design/common/rv64/ghash4_lookahead.sv \
  hardware_test_design/common/rv64/aes_gcm_256.sv \
  hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv
"$tmpdir/Vtb_aes_gcm_256_nist"
```

Expected: expansion-latency test passes; functional failures caused by the not-yet-updated round/scrub logic are allowed only until Tasks 3-4.

### Task 3: Implement immediately unusable bounded key scrubbing

**Files:**
- Modify: `hardware_test_design/common/rv64/aes_gcm_256.sv:220-225,342-520`
- Test: `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv`

- [ ] **Step 1: Make zeroize enter `KEY_SCRUB`**

At the first zeroize edge clear `key_expanded`, `key_expand_active`, rolling
keys, pending keys, `ready_q`, outputs, counters, and authentication state.
Set `key_scrub_index` to zero and block `key_valid`, `start`, AAD, and data
handshakes while scrubbing.

- [ ] **Step 2: Clear one fixed slot per scrub cycle**

Use an explicit `case (key_scrub_index)` to clear exactly one
`round_keys[N]` per cycle, increment through slot 14, then return to
`KEY_EXPAND_IDLE`. Do not place `for (int i=0; i<15; i++) round_keys[i] <= '0`
under the runtime zeroize branch.

- [ ] **Step 3: Run the focused AES test**

Expected: immediate-unusable and bounded-erasure tests pass, simultaneous
`zeroize + key_valid` cannot create latent readiness, and recovery with a new
key still produces the exact NIST vector.

### Task 4: Split the iterative AES round

**Files:**
- Modify: `hardware_test_design/common/rv64/aes_gcm_256.sv:180-190,526-745`
- Test: `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv`

- [ ] **Step 1: Add round-phase state and intermediate registers**

```systemverilog
typedef enum logic {ROUND_SUB_SHIFT, ROUND_MIX_KEY} round_phase_t;
round_phase_t round_phase;
logic [127:0] sub_shift_state [0:3];
logic [127:0] round_key_q;
logic round_is_final_q;
```

- [ ] **Step 2: Capture SubBytes/ShiftRows in phase A**

For every active lane, register
`shift_rows(sub_bytes(aes_state[lane]))`, capture the selected round key and
final-round flag, and advance to `ROUND_MIX_KEY` without incrementing the AES
round counter.

- [ ] **Step 3: Complete MixColumns/AddRoundKey in phase B**

Use the captured key and flag. Non-final rounds write
`mix_columns(sub_shift_state[lane]) ^ round_key_q`; final rounds write
`sub_shift_state[lane] ^ round_key_q`. Increment the round counter only after
phase B and preserve existing four-lane block ordering.

- [ ] **Step 4: Run the focused AES test until green**

Expected terminal line:

```text
ALL aes_gcm_256 NIST TESTS PASSED
```

### Task 5: Run complete RTL and structural regressions

**Files:**
- Modify if required by intentional fitted naming only: `scripts/test_check_cxltee_ghash_timing.py`

- [ ] **Step 1: Run the full security RTL suite**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: all 22 RTL groups and trust-control lint pass.

- [ ] **Step 2: Run timing-checker unit tests**

```bash
python3 -m unittest scripts.test_check_cxltee_ghash_timing
```

Expected: all checker tests pass with no weakened `+0.200 ns` editable-path
margin.

- [ ] **Step 3: Run source and whitespace checks**

```bash
git diff --check
python3 scripts/check_cxltee_secure_datapath_structure.py --report-dir hardware_test_design/output_files
```

Expected: no whitespace error; the structural checker recognizes the complete
K1/K2 hierarchy. Old fitted reports may still fail the timing margin and are
not treated as proof of the new RTL.

### Task 6: Run final guarded Quartus and publish proof

**Files:**
- Generated: `hardware_test_design/output_files/cxltyp2_ed.{syn,fit,sta,sof}`
- Generated: `hardware_test_design/output_files/cxltyp2_ed.sta.cxl-domain.rpt`
- Generated: detached build log/status and signoff bundle

- [ ] **Step 1: Launch seed 1 using the guarded script**

Launch with the repository's existing detached `setsid`/`nohup` wrapper and
`CXLTEE_FITTER_SEED=1`. The command must invoke `scripts/build_cxltee_sof.sh`
without bypassing firmware, hierarchy, timing, or freshness gates.

- [ ] **Step 2: Monitor each stage**

Confirm synthesis, fitter, hierarchy proof, final STA, timing checker, and
assembler in order. If timing fails, inspect the new fitted worst paths and
make only evidence-directed RTL changes; do not add false paths or multicycle
exceptions to security logic.

- [ ] **Step 3: Require final physical acceptance**

Record:

```text
coreclkout_hip setup WNS
editable CXLTEE minimum setup/recovery slack
hold/removal minima
ALM utilization
SOF modification time
SOF SHA-256
signoff bundle path
```

Expected: editable setup/recovery `>= +0.200 ns`, hold/removal nonnegative,
guarded build status PASS, and a fresh SOF newer than final STA.

- [ ] **Step 4: Run seed 17 if seed 1 passes**

Repeat the same guarded flow with seed 17. Both seeds must satisfy the same
functional, structural, timing, and artifact-freshness gates before claiming
robust physical closure.
