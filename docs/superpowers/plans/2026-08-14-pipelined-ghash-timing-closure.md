# Pipelined Four-Way GHASH Timing Closure Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Replace the failing four-deep combinational GHASH recurrence with a bit-exact six-stage four-way lookahead engine, integrate it into AES-GCM, remove bulk-buffer asynchronous reset, and produce a timing-clean Quartus SOF or an exact next-path report.

**Architecture:** A reusable six-stage `ghash_gf128_mul_pipe` performs one reflected GCM field multiplication. `ghash4_lookahead` instantiates four lanes, generates `H2/H3/H4` through lane zero, and evaluates one to four GHASH blocks. `aes_gcm_256` packs AAD, overlaps decrypt hashing with iterative AES, and waits for encrypt/final hashing. Record buffers become sequentially scrubbed 64-bit memories.

**Tech Stack:** SystemVerilog, Verilator, Python 3, Intel Quartus Prime Pro 25.1, Agilex 7.

---

## File Map

- Create `hardware_test_design/common/rv64/ghash_gf128_mul_pipe.sv`: one six-stage multiply lane.
- Create `hardware_test_design/common/rv64/ghash4_lookahead.sv`: four lanes, subkey powers, and control.
- Create `hardware_test_design/common/rv64/tb/tb_ghash_gf128_mul_pipe.sv`: independent reference tests.
- Create `hardware_test_design/common/rv64/tb/tb_ghash4_lookahead.sv`: lookahead and lifecycle tests.
- Modify `hardware_test_design/common/rv64/aes_gcm_256.sv`: replace combinational GHASH.
- Modify `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv`: pipeline cancellation tests.
- Modify the secure record decrypt/encrypt/gate/translator/writer RTL: sequential memory scrub.
- Modify `hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer_cacheline.sv`: scrub/rekey test.
- Modify `hardware_test_design/cxltyp2_ed.qsf`: compile new GHASH modules.
- Modify `scripts/run_cxltee_security_rtl_tests.py`: focused tests and dependencies.
- Create `scripts/check_cxltee_ghash_timing.py`: enforce STA/resource gates.
- Create `scripts/test_check_cxltee_ghash_timing.py`: parser unit tests with synthetic reports.
- Modify `scripts/build_cxltee_sof.sh`: stop before assembly on timing failure.

### Task 1: Pin the Single-Lane Multiplier Contract

**Files:**
- Create: `hardware_test_design/common/rv64/tb/tb_ghash_gf128_mul_pipe.sv`
- Modify: `scripts/run_cxltee_security_rtl_tests.py`

- [ ] **Step 1: Write the failing test using an independent NIST reference**

```systemverilog
function automatic [127:0] gf_ref(input logic [127:0] x, y);
    logic [127:0] z, v;
    z = '0;
    v = y;
    for (int i = 0; i < 128; i++) begin
        if (x[127-i]) z ^= v;
        v = v[0] ? ((v >> 1) ^ 128'he1000000000000000000000000000000)
                 : (v >> 1);
    end
    return z;
endfunction
```

Instantiate missing `ghash_gf128_mul_pipe`. Check zero, one, all-ones, alternating bits, and 64 deterministic LFSR pairs. At offsets zero through five, assert `zeroize`, require no `done`, then require a fresh request to succeed.

- [ ] **Step 2: Register the test before implementation**

```python
"tb_ghash_gf128_mul_pipe": ["ghash_gf128_mul_pipe.sv"],
```

- [ ] **Step 3: Verify the intended failure**

```bash
env CCACHE_DISABLE=1 verilator --binary --timing -Wall -Wno-fatal \
  --top-module tb_ghash_gf128_mul_pipe \
  --Mdir /tmp/cxltee-ghash-mul-fail \
  hardware_test_design/common/rv64/ghash_gf128_mul_pipe.sv \
  hardware_test_design/common/rv64/tb/tb_ghash_gf128_mul_pipe.sv
```

Expected: non-zero exit naming the missing module file.

- [ ] **Step 4: Commit the failing contract**

```bash
git add hardware_test_design/common/rv64/tb/tb_ghash_gf128_mul_pipe.sv scripts/run_cxltee_security_rtl_tests.py
git commit -m "test: pin pipelined GHASH multiplier contract"
```

### Task 2: Implement the Six-Stage GF Multiplier

**Files:**
- Create: `hardware_test_design/common/rv64/ghash_gf128_mul_pipe.sv`
- Test: `hardware_test_design/common/rv64/tb/tb_ghash_gf128_mul_pipe.sv`

- [ ] **Step 1: Define the fixed interface**

```systemverilog
module ghash_gf128_mul_pipe (
    input logic clk, rst_n, zeroize, start,
    output logic ready,
    input logic [127:0] x, y,
    output logic done,
    output logic [127:0] result
);
```

Use asynchronous assertion only for valid bits and `done`. Put arithmetic data in `always_ff @(posedge clk)` with synchronous `if (!rst_n || zeroize)` clearing. Define `ready = !(|valid_pipe)`.

- [ ] **Step 2: Implement balanced `clmul32`**

```systemverilog
for (int i = 0; i < 32; i++) pp[i] = b[i] ? ({32'b0, a} << i) : 64'b0;
for (int i = 0; i < 16; i++) l1[i] = pp[2*i] ^ pp[2*i+1];
for (int i = 0; i < 8; i++)  l2[i] = l1[2*i] ^ l1[2*i+1];
for (int i = 0; i < 4; i++)  l3[i] = l2[2*i] ^ l2[2*i+1];
for (int i = 0; i < 2; i++)  l4[i] = l3[2*i] ^ l3[2*i+1];
clmul32 = l4[0] ^ l4[1];
```

- [ ] **Step 3: Register the six stages**

```text
S0 reflected operands and Karatsuba XOR operands
S1 nine clmul32 results
S2 three assembled clmul64 results
S3 assembled 256-bit clmul128 product
S4 first polynomial fold and overflow[6:0]
S5 second fold, reflection, and result
```

Gate every stage with its valid bit. Assert that zeroize cancels output and `start` implies `ready`.

- [ ] **Step 4: Run the focused test**

Compile with `/tmp/cxltee-ghash-mul-pass`, run the binary, and require `ALL ghash_gf128_mul_pipe TESTS PASSED`.

- [ ] **Step 5: Commit**

```bash
git add hardware_test_design/common/rv64/ghash_gf128_mul_pipe.sv
git commit -m "rtl: add six-stage GHASH field multiplier"
```

### Task 3: Build the Four-Way Lookahead Engine

**Files:**
- Create: `hardware_test_design/common/rv64/ghash4_lookahead.sv`
- Create: `hardware_test_design/common/rv64/tb/tb_ghash4_lookahead.sv`
- Modify: `scripts/run_cxltee_security_rtl_tests.py`

- [ ] **Step 1: Write the failing lookahead test**

```systemverilog
expected = y_in;
for (int i = 0; i < block_count; i++)
    expected = gf_ref(expected ^ blocks[i*128 +: 128], h);
```

Cover counts one through four, response backpressure, illegal zero/five, reloading `H`, and zeroize during every power/data stage.

- [ ] **Step 2: Register dependencies and verify failure**

```python
"tb_ghash4_lookahead": ["ghash_gf128_mul_pipe.sv", "ghash4_lookahead.sv"],
```

Run focused Verilator with top `tb_ghash4_lookahead`. Expected: missing lookahead module.

- [ ] **Step 3: Implement power generation and four lanes**

Use states `EMPTY`, `H2_START/WAIT`, `H3_START/WAIT`, `H4_START/WAIT`, `READY`, `DATA_WAIT`, and `RESPONSE`. Compute `H2=H*H`, `H3=H2*H`, `H4=H2*H2` through lane zero.

```text
lane0 = (Y xor X0) * H^n
lane1 = X1 * H^(n-1), enabled when n >= 2
lane2 = X2 * H^(n-2), enabled when n >= 3
lane3 = X3 * H,       enabled when n == 4
```

Register `(r0 xor r1) xor (r2 xor r3)`. Hold `rsp_valid/y_out` through backpressure. Make `fault` sticky until zeroize. `h_valid` wins over a simultaneous request.

- [ ] **Step 4: Run all RTL groups**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: both GHASH groups and every existing group pass.

- [ ] **Step 5: Commit**

```bash
git add hardware_test_design/common/rv64/ghash4_lookahead.sv hardware_test_design/common/rv64/tb/tb_ghash4_lookahead.sv scripts/run_cxltee_security_rtl_tests.py
git commit -m "rtl: add four-way GHASH lookahead engine"
```

### Task 4: Integrate Lookahead GHASH into AES-GCM

**Files:**
- Modify: `hardware_test_design/common/rv64/aes_gcm_256.sv`
- Modify: `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv`
- Modify: `scripts/run_cxltee_security_rtl_tests.py`
- Modify: `hardware_test_design/cxltyp2_ed.qsf`

- [ ] **Step 1: Add the NIST KAT to the standard runner**

```python
"tb_aes_gcm_256_nist": [
    "ghash_gf128_mul_pipe.sv", "ghash4_lookahead.sv", "aes_gcm_256.sv",
],
```

Run it before changing AES and record the passing baseline.

- [ ] **Step 2: Make integration fail structurally**

Check `dut.u_ghash4.powers_valid` after operation start. Expected: elaboration fails because current AES lacks `u_ghash4`.

- [ ] **Step 3: Add QSF sources before AES**

```tcl
set_global_assignment -name SYSTEMVERILOG_FILE ./common/rv64/ghash_gf128_mul_pipe.sv
set_global_assignment -name SYSTEMVERILOG_FILE ./common/rv64/ghash4_lookahead.sv
set_global_assignment -name SYSTEMVERILOG_FILE ./common/rv64/aes_gcm_256.sv
```

- [ ] **Step 4: Replace combinational GHASH**

Delete `clmul64`, `gf128_mult`, and `ghash_data_blocks`. Instantiate `u_ghash4`. Add phases:

```text
KEY_EXPAND -> WAIT_H_POWERS -> INIT_CTR
PROC_AAD -> ISSUE_AAD_HASH -> WAIT_AAD_HASH
WAIT_DATA -> ENCRYPT_DATA/DECRYPT_DATA -> WAIT_DATA_HASH when required
FINAL_BLOCK -> WAIT_FINAL_HASH -> CALC_TAG
```

Pack AAD low-to-high. Overlap decrypt hashing with AES; advance only after both results. Hash encryption ciphertext after it is registered. Hash `{aad_len,cipher_len}` as one block before the tag.

- [ ] **Step 5: Preserve accounting and interfaces**

Increment `aad_len` by 128 per accepted AAD word and `cipher_len` by `data_blocks*128` per accepted beat. Never advance the accumulator after fault or cancellation. Add no external AES-GCM port.

- [ ] **Step 6: Run exact regressions and commit**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
git add hardware_test_design/common/rv64/aes_gcm_256.sv hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv hardware_test_design/cxltyp2_ed.qsf scripts/run_cxltee_security_rtl_tests.py
git commit -m "rtl: pipeline AES-GCM authentication"
```

Expected markers: NIST AES-GCM passes, cache-line secure writer passes, and trust-control lint passes.

### Task 5: Test Integrated Cancellation and Backpressure

**Files:**
- Modify: `hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv`
- Modify: `hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer_cacheline.sv`

- [ ] **Step 1: Zeroize every hashing phase**

Run separate operations and assert zeroize during power generation, AAD hashing, decrypt hashing, encrypt hashing, and final-length hashing. Each cancelled operation must emit no data, tag, done, or authentication result. Reload the key and rerun the NIST vector after every case.

- [ ] **Step 2: Prove response stability**

Use a synthesis-disabled test parameter to hold lookahead `rsp_ready` low for eight cycles. Require stable `rsp_valid/y_out` and exactly one accumulator update when released. Production behavior consumes immediately.

- [ ] **Step 3: Run all security groups**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: exact K1-to-K2 output and the bad-tag, discontinuous-address, partial-revoke, and fresh-session tests all pass.

- [ ] **Step 4: Commit**

```bash
git add hardware_test_design/common/rv64/tb/tb_aes_gcm_256_nist.sv hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer_cacheline.sv
git commit -m "test: harden pipelined GHASH lifecycle coverage"
```

### Task 6: Replace Bulk Reset with Sequential Scrub

**Files:**
- Modify: `hardware_test_design/common/rv64/hdm_authenticated_decrypt.sv`
- Modify: `hardware_test_design/common/rv64/hdm_record_encrypt.sv`
- Modify: `hardware_test_design/common/rv64/hdm_authenticated_record.sv`
- Modify: `hardware_test_design/common/rv64/hdm_secure_record_translator.sv`
- Modify: `hardware_test_design/common/rv64/cxltee_hdm_record_axi_writer.sv`
- Modify: `hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer_cacheline.sv`

- [ ] **Step 1: Add a failing maximum-record scrub test**

Revoke during a partially collected maximum-sized record. Require immediate `!in_ready && !out_valid`, require a new update to remain unready until scrub completes, then require a new known record to produce exact K2 output. The current one-cycle `LC_ZEROIZE` must fail the readiness-delay check.

- [ ] **Step 2: Convert decrypt storage to 64-bit words**

Replace 512-bit `cipher_chunks` with 64-bit `cipher_words`. Parser writes directly. Add `LOAD_CIPHER` to read and pack eight words before AES and `SCRUB_CIPHER` to clear one occupied word per clock. Zeroize invalidates metadata immediately and starts scrub; remove every array-wide reset loop.

- [ ] **Step 3: Convert encrypt storage to 64-bit words**

Replace both chunk arrays with `plaintext_words` and `ciphertext_words`. Add `LOAD_PLAIN`, `STORE_CIPHER`, and sequential scrub states. Output reads one ciphertext word. Do not assign data memories in an asynchronous reset branch.

- [ ] **Step 4: Make the release gate report scrub completion**

Reuse `ST_SCRUB` on zeroize, invalidate session/output metadata immediately, and add an internal `zeroize_active` latch so a level-held `zeroize` starts exactly one scrub rather than resetting the scrub index every cycle. Export `zeroize_done` only when the occupied range is clear. Remove reset loops over `record_data` and `record_keep`; reset clears only metadata, and the first lifecycle update cannot become ready until this scrub acknowledgement completes.

- [ ] **Step 5: Propagate scrub completion through decrypt and encrypt**

Add `zeroize_done` outputs to `hdm_authenticated_decrypt` and `hdm_record_encrypt`. Decrypt asserts it only after its `cipher_words`, its nested `hdm_authenticated_record`, and the AES-GCM operation have all been cancelled/scrubbed. Encrypt asserts it only after both `plaintext_words` and `ciphertext_words` are clear and AES-GCM has been cancelled. In both modules, a held-high `zeroize` must not restart an index; deassertion only rearms detection of the next zeroize request.

- [ ] **Step 6: Hold translator lifecycle zeroize until both children finish**

```systemverilog
LC_ZEROIZE: begin
    if (decrypt_zeroize_done && encrypt_zeroize_done)
        lifecycle_state <= LC_REKEY;
end
```

Connect both acknowledgements in `hdm_secure_record_translator`. Keep `session_ready`, ingress, and output gated low throughout `LC_ZEROIZE`; do not expose a new session while either child still owns stale storage.

- [ ] **Step 7: Scrub and gate the writer-owned output buffer**

Rename the translator's direct output to `translator_session_ready`. Add a writer-local scrub FSM/counter for `output_words`: on reset, lifecycle change, rejected record, or restart, invalidate `output_word_count` immediately, latch the occupied count, and clear one 64-bit location per cycle. Remove every whole-array reset/clear loop; normal successful emission may retain the existing eight-word-per-cache-line clear because it is on the non-critical sequential datapath. Drive the public contract as:

```systemverilog
assign crypto_session_ready = translator_session_ready && writer_scrub_done;
```

Keep `s_awready`, `translator_out_ready`, and downstream emission closed until the writer scrub is done. If an update arrives while a downstream AXI write is already committed, finish the AXI response fail-closed, then scrub, and only then expose the new session.

- [ ] **Step 8: Run regressions**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: scrub-delay, bit-exact, and all fail-closed tests pass.

- [ ] **Step 9: Commit**

```bash
git add hardware_test_design/common/rv64/hdm_authenticated_decrypt.sv hardware_test_design/common/rv64/hdm_record_encrypt.sv hardware_test_design/common/rv64/hdm_authenticated_record.sv hardware_test_design/common/rv64/hdm_secure_record_translator.sv hardware_test_design/common/rv64/cxltee_hdm_record_axi_writer.sv hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer_cacheline.sv
git commit -m "rtl: scrub secure record memories sequentially"
```

### Task 7: Add the Timing Acceptance Gate

**Files:**
- Create: `scripts/check_cxltee_ghash_timing.py`
- Create: `scripts/test_check_cxltee_ghash_timing.py`
- Modify: `scripts/build_cxltee_sof.sh`

- [ ] **Step 1: Write parser tests from v15f failures**

In `scripts/test_check_cxltee_ghash_timing.py`, create temporary `.sta.summary`, `.sta.rpt`, `.fit.summary`, and `.fit.rpt` fixtures. Require rejection of setup `-10.876`, recovery `-1.061`, any setup path whose endpoints are both GHASH state, reports older than security RTL inputs, and ALM use at or above 85%. Require a synthetic all-positive report to pass. Run this test first and require it to fail because the checker is absent.

- [ ] **Step 2: Parse the final reports**

Read `cxltyp2_ed.sta.summary`, `.sta.rpt`, `.fit.summary`, and `.fit.rpt`. Print setup, hold, recovery, removal, ALM percentage, and residual GHASH recurrence count. Exit non-zero on any violation.

Run `python3 scripts/test_check_cxltee_ghash_timing.py` and require all synthetic cases to pass.

- [ ] **Step 3: Gate assembly after STA**

Add immediately after the timing stage:

```bash
python3 "${repo_root}/scripts/check_cxltee_ghash_timing.py"
```

- [ ] **Step 4: Prove rejection of v15f**

```bash
python3 scripts/check_cxltee_ghash_timing.py
```

Expected before rebuilding: non-zero exit naming both negative slacks and the residual GHASH recurrence.

- [ ] **Step 5: Commit**

```bash
git add scripts/check_cxltee_ghash_timing.py scripts/test_check_cxltee_ghash_timing.py scripts/build_cxltee_sof.sh
git commit -m "build: enforce CXLTEE GHASH timing closure"
```

### Task 8: Run Quartus and Establish the New Proof Boundary

**Files:**
- Verify: `hardware_test_design/output_files/cxltyp2_ed.syn.rpt`
- Verify: `hardware_test_design/output_files/cxltyp2_ed.fit.rpt`
- Verify: `hardware_test_design/output_files/cxltyp2_ed.sta.rpt`
- Produce: `hardware_test_design/output_files/cxltyp2_ed.sof`

- [ ] **Step 1: Run all pre-build gates**

```bash
make -C firmware all
python3 scripts/run_cxltee_security_rtl_tests.py
python3 scripts/update_cxltee_rocket_qsf.py --check
python3 scripts/check_one_slice_pin_contract.py
```

Expected: all commands exit zero.

- [ ] **Step 2: Launch one detached build**

```bash
setsid nohup bash scripts/run_detached_cxltee_build.sh \
  /home/5iri/ia780i_type2_vortex \
  /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_cxltee_20260814_ghash_pipe.log \
  /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_cxltee_20260814_ghash_pipe.status \
  </dev/null \
  >/home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_cxltee_20260814_ghash_pipe.launch.log 2>&1 &
```

Do not launch a duplicate while status is `running` or the Quartus lock is held.

- [ ] **Step 3: Verify the terminal result**

```bash
python3 scripts/check_cxltee_ghash_timing.py
python3 scripts/check_cxltee_fitted_security_hierarchy.py
python3 scripts/check_one_slice_pin_contract.py --artifact
sha256sum hardware_test_design/output_files/cxltyp2_ed.sof
stat -c '%s %y %n' hardware_test_design/output_files/cxltyp2_ed.sof
```

Expected: setup/recovery/removal non-negative, ALMs below 85%, crypto retained, pin artifact check passing, and a fresh SOF.

- [ ] **Step 4: Stop at an evidence-triggered next path**

If timing moves into `aes_round`, record exact endpoints, logic levels, data delay, and slack; do not hide it with an exception or split AES without a follow-up design. If GHASH still fails, identify the named multiplier stage and add a register only there while preserving arithmetic tests.

## Completion Evidence

```text
ALL ghash_gf128_mul_pipe TESTS PASSED
ALL ghash4_lookahead TESTS PASSED
ALL aes_gcm_256 NIST TESTS PASSED
ALL cache-line secure writer TESTS PASSED
RTL_LINT=cxltee_trust_control PASS
cxltee-ghash-timing: PASS
cxltee-fitted-security-hierarchy: PASS
fresh cxltyp2_ed.sof SHA-256 and timestamp
```

The SOF remains offline evidence until separately flashed and validated through CXL enumeration and FPGA-HDM traffic.
