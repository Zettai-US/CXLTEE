# Secure Datapath Physical Timing Closure Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Close the IA-780i secure CXL datapath at 400 MHz by replacing register-bank record storage with synchronous M20Ks, registering the `mc_top` boundary, localizing lifecycle controls, and segmenting reset fanout without weakening security or AXI behavior.

**Architecture:** All large secure buffers use one reusable, reset-free, synchronous 1R1W RAM primitive. In the generic architecture, encrypt/decrypt operate on 512-bit chunks, the authenticated release gate uses 72-bit words, and the writer stores complete 512-bit lines. The integrated aligned-v1 physical proof uses a 64-bit release RAM because every accepted record is 64-byte aligned and every released word has `keep=8'hff`. Raw lifecycle inputs close external interfaces immediately but only registered local events reach scrub/AES/storage control; custom reset trees are independently synchronized and locally fanned out.

**Tech Stack:** SystemVerilog, Verilator, Python `unittest`, Quartus Pro 25.1 synthesis/Fitter/TimeQuest/Assembler, Bash build gates.

---

## File map

**Create:**

- `hardware_test_design/common/rv64/cxltee_secure_sync_ram.sv` — reusable synchronous M20K template with no reset port.
- `hardware_test_design/common/rv64/hdm_axi_error_responder.sv` — independently testable HDM1 DECERR responder with synchronous state reset.
- `hardware_test_design/common/rv64/tb/tb_cxltee_secure_sync_ram.sv` — RAM latency and collision contract.
- `hardware_test_design/common/rv64/tb/tb_hdm_record_encrypt.sv` — direct encrypt-buffer, output, backpressure, and zeroize tests.
- `hardware_test_design/common/rv64/tb/tb_hdm_axi_error_responder.sv` — AXI error-responder and reset tests.
- `scripts/check_cxltee_secure_datapath_structure.py` — synthesis/fit structural acceptance checker.
- `scripts/test_check_cxltee_secure_datapath_structure.py` — synthetic report tests for the structural checker.
- `scripts/run_cxltee_two_seed_signoff.sh` — two clean fitter-seed sign-off and artifact archive.

**Modify:**

- `hardware_test_design/common/rv64/hdm_authenticated_record.sv` — synchronous 72-bit release RAM and prefetch state.
- `hardware_test_design/common/rv64/hdm_authenticated_decrypt.sv` — 512-bit ciphertext chunk RAM and local zeroize/reset.
- `hardware_test_design/common/rv64/hdm_record_encrypt.sv` — 512-bit plaintext/ciphertext chunk RAM and local zeroize/reset.
- `hardware_test_design/common/rv64/hdm_secure_record_translator.sv` — registered lifecycle control and localized child resets.
- `hardware_test_design/common/rv64/cxltee_hdm_record_axi_writer.sv` — 512-bit output-line RAM, registered downstream line, and registered lifecycle handling.
- `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv` — reset-tree segmentation and extracted error responder.
- `hardware_test_design/common/rv64/tb/tb_hdm_authenticated_record.sv` — synchronous release/backpressure/zeroize coverage.
- `hardware_test_design/common/rv64/tb/tb_hdm_authenticated_decrypt.sv` — maximum chunk and local cancellation coverage.
- `hardware_test_design/common/rv64/tb/tb_hdm_secure_record_translator.sv` — lifecycle latency and immediate fail-closed coverage.
- `hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer_cacheline.sv` — maximum line RAM, registered W, and lifecycle coverage.
- `hardware_test_design/cxltyp2_ed.qsf` — compile the RAM and extracted responder sources.
- `scripts/run_cxltee_security_rtl_tests.py` — register new tests and dependencies.
- `scripts/check_secure_ram_inference.py` — require exact logical block bits for every secure buffer.
- `scripts/check_cxltee_fitted_security_hierarchy.py` — reject register-bank fallbacks after fit.
- `scripts/check_cxltee_ghash_timing.py` — require sign-off margin, secure-path constraints, and routing headroom.
- `scripts/test_check_cxltee_ghash_timing.py` — test the stronger timing/build gate.
- `scripts/build_cxltee_sof.sh` — seed-aware fit, new structural gate, and sign-off metadata.

The checkout already contains unrelated user and generated-IP changes. Every
commit in this plan stages only the files explicitly listed for that task. Do
not reset, clean, regenerate unrelated IP, or include broad `git add` patterns.

## Task 1: Pin the new proof gates before changing RTL

**Files:**

- Create: `scripts/test_check_cxltee_secure_datapath_structure.py`
- Modify: `scripts/test_check_cxltee_ghash_timing.py`

- [ ] **Step 1: Add failing timing-margin tests**

Add these cases to `TimingGateTest`:

```python
def test_rejects_setup_below_signoff_margin(self) -> None:
    self.write_reports(setup=0.199)
    self.assert_rejected("setup slack 0.199 ns is below 0.200 ns")

def test_rejects_recovery_below_signoff_margin(self) -> None:
    self.write_reports(recovery=0.199)
    self.assert_rejected("recovery slack 0.199 ns is below 0.200 ns")

def test_accepts_exact_signoff_margin(self) -> None:
    self.write_reports(setup=0.200, recovery=0.200)
    result = self.run_checker()
    self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
```

Change the positive fixture defaults to setup/recovery `0.250` so unrelated
positive tests remain valid.

- [ ] **Step 2: Add failing secure-path and routing tests**

Extend the synthetic STA/Fitter report helpers and add:

```python
def test_rejects_unconstrained_secure_writer_path(self) -> None:
    self.write_reports(unconstrained="u_hdm0_secure_writer|line_hold")
    self.assert_rejected("unconstrained secure datapath")

def test_rejects_secure_false_or_multicycle_exception(self) -> None:
    sdc = self.report_dir / "cxltyp2_ed.sdc"
    sdc.write_text(
        "set_multicycle_path 2 -to [get_cells *u_hdm0_secure_writer*]\n",
        encoding="utf-8",
    )
    self.assert_rejected("timing exception targets secure datapath")

def test_rejects_overfull_routing_region(self) -> None:
    self.write_reports(route_demand=101)
    self.assert_rejected("routing demand 101% exceeds 100%")
```

- [ ] **Step 3: Create the failing structural-checker contract**

The new test file creates synthetic synthesis and fit reports. Require these
logical RAM instances and bit counts:

```python
EXPECTED_SECURE_RAMS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": 512 * 64,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}
```

Test rejection of each missing RAM, zero block bits, `output_words[*]`,
`ciphertext_words[*]~RTM`, `record_data[*]`, `Decoder_2~`, and a setup path from
`secure_zeroize_cxl` or `session_valid_dst` to a secure RAM write endpoint.

- [ ] **Step 4: Run the tests and verify the intended failures**

Run:

```bash
python3 -m unittest scripts.test_check_cxltee_ghash_timing -v
python3 -m unittest scripts.test_check_cxltee_secure_datapath_structure -v
```

Expected: margin/routing/constraint cases fail against the old checker, and the
structural suite fails because its checker does not exist.

- [ ] **Step 5: Commit the failing contracts**

```bash
git add scripts/test_check_cxltee_ghash_timing.py \
  scripts/test_check_cxltee_secure_datapath_structure.py
git commit -m "test: pin secure datapath timing closure gates"
```

## Task 2: Add the synchronous secure-RAM primitive

**Files:**

- Create: `hardware_test_design/common/rv64/cxltee_secure_sync_ram.sv`
- Create: `hardware_test_design/common/rv64/tb/tb_cxltee_secure_sync_ram.sv`
- Modify: `scripts/run_cxltee_security_rtl_tests.py`
- Modify: `hardware_test_design/cxltyp2_ed.qsf`

- [ ] **Step 1: Write the failing RAM test**

Instantiate a 16-entry, 72-bit RAM. Prove that a read is returned only after a
clock edge, the output remains stable without `rd_en`, every address is
independent, and simultaneous read/write of different addresses is correct.
The owners will never request same-address read/write, so the test must not
assign semantics to that collision.

Register the group:

```python
"tb_cxltee_secure_sync_ram": ["cxltee_secure_sync_ram.sv"],
```

- [ ] **Step 2: Verify the missing-module failure**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: elaboration fails naming `cxltee_secure_sync_ram.sv`.

- [ ] **Step 3: Implement the exact 1R1W template**

```systemverilog
module cxltee_secure_sync_ram #(
    parameter int WIDTH = 512,
    parameter int DEPTH = 64,
    parameter int ADDR_W = DEPTH <= 1 ? 1 : $clog2(DEPTH)
) (
    input  logic                 clk,
    input  logic                 wr_en,
    input  logic [ADDR_W-1:0]    wr_addr,
    input  logic [WIDTH-1:0]     wr_data,
    input  logic                 rd_en,
    input  logic [ADDR_W-1:0]    rd_addr,
    output logic [WIDTH-1:0]     rd_data
);
    (* ramstyle = "M20K, no_rw_check" *)
    logic [WIDTH-1:0] mem [0:DEPTH-1];

    always_ff @(posedge clk) begin
        if (wr_en)
            mem[wr_addr] <= wr_data;
        if (rd_en)
            rd_data <= mem[rd_addr];
    end
endmodule
```

The module deliberately has no reset or zeroize input. Owners invalidate
metadata and scrub through the write port.

- [ ] **Step 4: Add the QSF source before all buffer owners**

```tcl
set_global_assignment -name SYSTEMVERILOG_FILE ./common/rv64/cxltee_secure_sync_ram.sv
```

- [ ] **Step 5: Run focused and full RTL tests**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: the RAM test and all existing 19 groups pass, followed by trust-control lint.

- [ ] **Step 6: Commit**

```bash
git add hardware_test_design/common/rv64/cxltee_secure_sync_ram.sv \
  hardware_test_design/common/rv64/tb/tb_cxltee_secure_sync_ram.sv \
  hardware_test_design/cxltyp2_ed.qsf scripts/run_cxltee_security_rtl_tests.py
git commit -m "rtl: add synchronous secure record RAM"
```

## Task 3: Convert the authenticated release gate to synchronous RAM

**Files:**

- Modify: `hardware_test_design/common/rv64/hdm_authenticated_record.sv`
- Modify: `hardware_test_design/common/rv64/tb/tb_hdm_authenticated_record.sv`
- Modify: `scripts/run_cxltee_security_rtl_tests.py`

- [ ] **Step 1: Extend the release-gate tests**

Add a maximum 4096-byte authenticated record, stall `out_ready` for eight cycles
on word 0, word 255, and word 511, and require stable `out_valid`, `out_data`,
`out_keep`, and `out_last`. Pulse zeroize during each prefetch point and require
immediate output suppression, no acceptance pulse, full scrub delay, and exact
fresh-session reuse.

- [ ] **Step 2: Run the structural test and record the old failure**

```bash
python3 -m unittest scripts.test_check_cxltee_secure_datapath_structure -v
```

Expected: missing `u_record_word_ram` and forbidden `record_data[*]`/`record_keep[*]`.

- [ ] **Step 3: Replace the two arrays with one 72-bit RAM**

Instantiate:

```systemverilog
cxltee_secure_sync_ram #(
    .WIDTH(72), .DEPTH(MAX_RECORD_BEATS)
) u_record_word_ram (
    .clk(clk),
    .wr_en(record_ram_wr_en), .wr_addr(record_ram_wr_addr),
    .wr_data(record_ram_wr_data),
    .rd_en(record_ram_rd_en), .rd_addr(record_ram_rd_addr),
    .rd_data(record_ram_rd_data)
);
```

Writes use `{data_keep, data}`. Add `ST_PREFETCH` between authentication success
and `ST_RELEASE`, and between accepted output words. Latch the 72-bit read result
into an output holding register before asserting `out_valid`. Hold it unchanged
until `out_ready`.

Scrub writes `72'b0` from index zero through the occupied high-water count. A
zeroize during prefetch or release immediately gates output low and starts the
same scrub sequence.

- [ ] **Step 4: Run focused and full tests**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: `ALL hdm_authenticated_record TESTS PASSED` and the entire suite passes.

- [ ] **Step 5: Commit**

```bash
git add hardware_test_design/common/rv64/hdm_authenticated_record.sv \
  hardware_test_design/common/rv64/tb/tb_hdm_authenticated_record.sv \
  scripts/run_cxltee_security_rtl_tests.py
git commit -m "rtl: move authenticated release storage to M20K"
```

## Task 4: Convert decrypt ciphertext storage to 512-bit chunks

**Files:**

- Modify: `hardware_test_design/common/rv64/hdm_authenticated_decrypt.sv`
- Modify: `hardware_test_design/common/rv64/tb/tb_hdm_authenticated_decrypt.sv`
- Modify: `scripts/run_cxltee_security_rtl_tests.py`

- [ ] **Step 1: Extend the decrypt test**

Send a 4096-byte record with deterministic ciphertext, check all 64 chunk
boundaries, and cancel once while packing chunk 63 and once while waiting for a
synchronous RAM read. In both cases require `!in_ready`, `!out_valid`, no
`record_accepted`, scrub completion, and a bit-exact fresh record afterward.

- [ ] **Step 2: Replace `cipher_words` with a chunk RAM**

Use a 512-bit `ciphertext_assemble` register and word index. On the eighth parser
word, write:

```systemverilog
cipher_ram_wr_data <= {
    parser_cipher_data,
    ciphertext_assemble[447:0]
};
```

Instantiate `u_ciphertext_chunk_ram` with depth `MAX_CHUNKS`. Replace the
eight-cycle `ST_LOAD_CIPHER` loop with `ST_READ_CIPHER` and
`ST_LATCH_CIPHER`; the registered RAM output becomes `cipher_chunk_reg` before
`ST_SEND_CIPHER`.

Scrub one 512-bit chunk per cycle up to the occupied chunk count. Remove all
`cipher_words` references and every data-array assignment from reset branches.

- [ ] **Step 3: Run the decrypt and full suites**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: decrypt, translator, cache-line writer, AES-GCM, and every unrelated group pass.

- [ ] **Step 4: Commit**

```bash
git add hardware_test_design/common/rv64/hdm_authenticated_decrypt.sv \
  hardware_test_design/common/rv64/tb/tb_hdm_authenticated_decrypt.sv \
  scripts/run_cxltee_security_rtl_tests.py
git commit -m "rtl: store decrypt ciphertext in M20K chunks"
```

## Task 5: Convert encrypt storage to 512-bit chunks

**Files:**

- Create: `hardware_test_design/common/rv64/tb/tb_hdm_record_encrypt.sv`
- Modify: `hardware_test_design/common/rv64/hdm_record_encrypt.sv`
- Modify: `scripts/run_cxltee_security_rtl_tests.py`

- [ ] **Step 1: Write the direct encrypt test**

Register this group with RAM, GHASH, and AES dependencies:

```python
"tb_hdm_record_encrypt": [
    "cxltee_secure_sync_ram.sv", "ghash_gf128_mul_pipe.sv",
    "ghash4_lookahead.sv", "aes_gcm_256.sv",
    "hdm_record_encrypt.sv",
],
```

Cover a 64-byte record and a 4096-byte record. Compare every header,
ciphertext, and tag word with the existing independent AES-GCM expected values.
Stall output at chunk boundaries, zeroize during plaintext packing, plaintext
read, ciphertext write, ciphertext read, and held output, then rerun exactly.

- [ ] **Step 2: Verify the old structure fails the structural contract**

Expected failures: missing `u_plaintext_chunk_ram` and
`u_ciphertext_chunk_ram`, plus fitted `ciphertext_words[*]~RTM`.

- [ ] **Step 3: Implement chunk packing and registered reads**

Instantiate two 512-bit, `MAX_CHUNKS` RAMs. Pack eight input words into
`plaintext_assemble`; commit on word seven. Use explicit
`ST_READ_PLAIN`/`ST_LATCH_PLAIN` phases before AES. Write `aes_data_out`
directly to the ciphertext RAM on `aes_data_out_valid`.

For output, replace the combinational indexed word read with:

```text
ST_READ_CIPHER -> ST_LATCH_CIPHER -> ST_OUT_CIPHER_WORDS
```

`ST_OUT_CIPHER_WORDS` selects only among eight words in the registered
`ciphertext_output_chunk`, never among 512 RAM entries. Scrub one complete
plaintext and ciphertext chunk per clock.

- [ ] **Step 4: Run all RTL tests**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: the new direct encrypt test and all existing tests pass.

- [ ] **Step 5: Commit**

```bash
git add hardware_test_design/common/rv64/hdm_record_encrypt.sv \
  hardware_test_design/common/rv64/tb/tb_hdm_record_encrypt.sv \
  scripts/run_cxltee_security_rtl_tests.py
git commit -m "rtl: store encrypt records in M20K chunks"
```

## Task 6: Replace the writer register bank with a line RAM

**Files:**

- Modify: `hardware_test_design/common/rv64/cxltee_hdm_record_axi_writer.sv`
- Modify: `hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer_cacheline.sv`

- [ ] **Step 1: Strengthen the writer test before implementation**

For the 4096-byte case require exactly 66 downstream single-beat lines. Check
all 512 bits and all strobes. Stall `m_awready` and `m_wready` independently for
eight cycles on lines 0, 32, and 65; require the complete AW or W payload to
remain stable. Revoke during fetch, held line, AW stall, W stall, and B stall.

- [ ] **Step 2: Replace `output_words` with `u_output_line_ram`**

Set:

```systemverilog
localparam int MAX_OUTPUT_LINES = MAX_RECORD_BYTES / 64 + 2;
```

Pack translator words into `output_line_assemble`. Write a full line on lane
seven. The final tag line is committed on lane one with lanes two through seven
zero. Track `output_line_count`; compare it with `expected_lines` before any AW.

- [ ] **Step 3: Add the registered output states**

Extend `write_state_t` with `WR_FETCH_LINE` and `WR_HAVE_LINE`. A RAM read is
requested only in `WR_FETCH_LINE`; `WR_HAVE_LINE` captures the synchronous
output into `m_wdata_hold`. Drive:

```systemverilog
assign m_wdata  = m_wdata_hold;
assign m_wvalid = state == WR_EMIT_W;
```

No expression on `m_wdata` may index RAM or use `emit_line_index`. Clear the
held line after B and fetch the next line. Scrub RAM by line, not word.

- [ ] **Step 4: Add assertions**

```systemverilog
assert property (@(posedge clk) disable iff (!rst_n)
    m_wvalid && !m_wready |=> m_wvalid && $stable({m_wdata, m_wstrb, m_wlast, m_wuser}));
assert property (@(posedge clk)
    m_awvalid |-> output_line_count == expected_lines);
```

- [ ] **Step 5: Run the complete suite and commit**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
git add hardware_test_design/common/rv64/cxltee_hdm_record_axi_writer.sv \
  hardware_test_design/common/rv64/tb/tb_cxltee_hdm_record_axi_writer_cacheline.sv
git commit -m "rtl: register secure writer cache-line output"
```

## Task 7: Localize lifecycle and zeroize control

**Files:**

- Modify: `hardware_test_design/common/rv64/cxltee_hdm_record_axi_writer.sv`
- Modify: `hardware_test_design/common/rv64/hdm_secure_record_translator.sv`
- Modify: `hardware_test_design/common/rv64/hdm_authenticated_decrypt.sv`
- Modify: `hardware_test_design/common/rv64/hdm_record_encrypt.sv`
- Modify: `hardware_test_design/common/rv64/hdm_authenticated_record.sv`
- Modify: the four associated testbenches.

- [ ] **Step 1: Add immediate-gating and held-level tests**

For update, revoke, `!session_valid`, and `!keys_valid`, assert in the driving
half-cycle and require public ready/valid low before the next edge. Hold each
event for 32 cycles and prove each scrub counter starts once, advances
monotonically, and acknowledges once. Attempt a new session every cycle and
require readiness only after translator and writer scrub completion.

- [ ] **Step 2: Split raw gating from registered work in the writer**

Define:

```systemverilog
wire lifecycle_event_raw = session_update || session_revoke ||
                           !session_valid || !keys_valid;
logic lifecycle_event_pending;
```

Use `_raw` only in public ready/valid gates and to set
`lifecycle_event_pending`. FSM abort decisions, translator restart, scrub
starts, and counters use only the registered pending bit. Clear it only after
the owed AXI response is retired and the writer scrub is armed.

- [ ] **Step 3: Make translator zeroize state-derived**

Replace the current combinational expression with:

```systemverilog
assign engine_zeroize = lifecycle_state == LC_REVOKED ||
                        lifecycle_state == LC_ZEROIZE;
```

Raw lifecycle inputs still gate `session_ready`, `in_ready`, and `out_valid`,
but they only change child control through the registered lifecycle state.

- [ ] **Step 4: Add one local zeroize edge detector per storage owner**

Each owner captures `zeroize` into a local request, immediately invalidates
metadata, and starts one scrub. A held level cannot reload the scrub limit or
index. Only deassertion rearms the detector. The local request, not raw
`zeroize`, drives AES/parser/release-gate cancellation.

- [ ] **Step 5: Run all regressions and commit**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
git add hardware_test_design/common/rv64/{cxltee_hdm_record_axi_writer.sv,hdm_secure_record_translator.sv,hdm_authenticated_decrypt.sv,hdm_record_encrypt.sv,hdm_authenticated_record.sv} \
  hardware_test_design/common/rv64/tb/{tb_cxltee_hdm_record_axi_writer_cacheline.sv,tb_hdm_secure_record_translator.sv,tb_hdm_authenticated_decrypt.sv,tb_hdm_authenticated_record.sv,tb_hdm_record_encrypt.sv}
git commit -m "rtl: localize secure lifecycle control"
```

## Task 8: Segment reset fanout and extract the error responder

**Files:**

- Create: `hardware_test_design/common/rv64/hdm_axi_error_responder.sv`
- Create: `hardware_test_design/common/rv64/tb/tb_hdm_axi_error_responder.sv`
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`
- Modify: secure writer hierarchy modules.
- Modify: `hardware_test_design/cxltyp2_ed.qsf`
- Modify: `scripts/run_cxltee_security_rtl_tests.py`

- [ ] **Step 1: Extract and test the responder**

Move `hdm_axi_error_responder` verbatim into its own file, then change both
state blocks to synchronous reset:

```systemverilog
always_ff @(posedge clk) begin
    if (!rst_n) begin
        // existing scalar state reset
    end else begin
        // existing AXI behavior
    end
end
```

Test independent AW/W arrival, B backpressure, multibeat DECERR reads, and reset
during every channel state. Outputs must return quiescent on the first clock
with reset low.

- [ ] **Step 2: Add independent top-level reset synchronizers**

Declare and instantiate:

```systemverilog
logic secure_writer_rst_n_sync;
logic hdm1_error_rst_n_sync;

reset_sync u_rst_sync_secure_writer (
    .clk(ip2hdm_clk), .rst_n_async(ip2hdm_reset_n),
    .rst_n_sync(secure_writer_rst_n_sync)
);
reset_sync u_rst_sync_hdm1_error (
    .clk(ip2hdm_clk), .rst_n_async(ip2hdm_reset_n),
    .rst_n_sync(hdm1_error_rst_n_sync)
);
```

Connect the writer only to `secure_writer_rst_n_sync` and the responder only to
`hdm1_error_rst_n_sync`. Leave existing CXL/CDC plumbing on `cxl_rst_n_sync`.

- [ ] **Step 3: Add hierarchical local reset capture**

In translator, decrypt, encrypt, and release gate, instantiate a local
`reset_sync` from the parent reset and use the local output for internal state
and immediate interface gating. Pass the parent reset only to the local
synchronizer. This creates low-fanout reset sources per physical cluster;
deassertion latency is acceptable because session readiness already waits for
scrub and key expansion.

- [ ] **Step 4: Update QSF and runner dependencies**

Compile `hdm_axi_error_responder.sv` before the top and add `reset_sync.sv` plus
`cxltee_secure_sync_ram.sv` to every affected standalone RTL-test group.

- [ ] **Step 5: Run all tests and commit**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
git add hardware_test_design/common/rv64/hdm_axi_error_responder.sv \
  hardware_test_design/common/rv64/tb/tb_hdm_axi_error_responder.sv \
  hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv \
  hardware_test_design/common/rv64/{cxltee_hdm_record_axi_writer.sv,hdm_secure_record_translator.sv,hdm_authenticated_decrypt.sv,hdm_record_encrypt.sv,hdm_authenticated_record.sv} \
  hardware_test_design/cxltyp2_ed.qsf scripts/run_cxltee_security_rtl_tests.py
git commit -m "rtl: segment CXL secure reset fanout"
```

## Task 9: Implement structural, timing-margin, and seed gates

**Files:**

- Create: `scripts/check_cxltee_secure_datapath_structure.py`
- Create: `scripts/run_cxltee_two_seed_signoff.sh`
- Modify: `scripts/check_secure_ram_inference.py`
- Modify: `scripts/check_cxltee_fitted_security_hierarchy.py`
- Modify: `scripts/check_cxltee_ghash_timing.py`
- Modify: `scripts/build_cxltee_sof.sh`
- Modify: both checker test files.

- [ ] **Step 1: Implement the structural checker**

Accept `--report-dir`, defaulting to `hardware_test_design/output_files`.
Parse synthesis hierarchy resource rows and require the five exact logical bit
counts from Task 1. Parse the fit report and reject the old register-bank names,
large per-entry decoders, or missing physical RAM nodes under the secure writer.
Parse the ten worst setup paths and reject raw lifecycle endpoints into any
secure RAM control.

Print one line per accepted RAM:

```text
CXLTEE_SECURE_RAM=<hierarchy> block_bits=<bits> PASS
```

- [ ] **Step 2: Enforce margins and constraint integrity**

Set:

```python
MIN_SIGNOFF_SLACK = {"setup": 0.200, "recovery": 0.200,
                     "hold": 0.000, "removal": 0.000}
```

Reject secure-writer names in the STA unconstrained-path tables. Reject
project-owned `set_false_path` or `set_multicycle_path` commands targeting
`u_hdm0_secure_writer`, `u_translator`, `u_encrypt`, `u_decrypt`, `u_k1_decrypt`,
or `u_k2_encrypt`. Parse fitter congestion messages supplied through
`--build-log` and reject any directional routing demand over 100 percent.

- [ ] **Step 3: Make the build seed-aware and fail closed**

In `build_cxltee_sof.sh`:

```bash
fitter_seed="${CXLTEE_FITTER_SEED:-1}"
run_stage fitter "${quartus_bin_dir}/quartus_fit" \
    --read_settings_files=on --write_settings_files=off \
    --seed="${fitter_seed}" "${project}" -c "${revision}"
python3 "${repo_root}/scripts/check_cxltee_secure_datapath_structure.py"
python3 "${repo_root}/scripts/check_cxltee_ghash_timing.py" \
    --build-log "${CXLTEE_BUILD_LOG:?CXLTEE_BUILD_LOG is required}"
```

Record `CXLTEE_FITTER_SEED` alongside the final artifact output and
security-input hash.

- [ ] **Step 4: Implement the two-seed orchestrator**

Accept an optional list of seed arguments, defaulting to `1 17`, and run them
sequentially. After each passing build, copy `.fit.rpt`,
`.fit.summary`, `.sta.rpt`, `.sta.summary`, and `.sof` into
`hardware_test_design/signoff/seed-<seed>/`, then write `sha256sum.txt`. Stop on
the first failed seed and do not call the second build.

- [ ] **Step 5: Run all checker and fake-build tests**

```bash
python3 -m unittest scripts.test_check_cxltee_ghash_timing -v
python3 -m unittest scripts.test_check_cxltee_secure_datapath_structure -v
shellcheck scripts/build_cxltee_sof.sh scripts/run_cxltee_two_seed_signoff.sh
git diff --check
```

Expected: all tests pass, a below-margin fake report blocks assembly, missing
RAMs block fit acceptance, an unchanged SOF is rejected, and both fake seeds are
archived only after independent passes.

- [ ] **Step 6: Commit**

```bash
git add scripts/check_cxltee_secure_datapath_structure.py \
  scripts/test_check_cxltee_secure_datapath_structure.py \
  scripts/check_secure_ram_inference.py \
  scripts/check_cxltee_fitted_security_hierarchy.py \
  scripts/check_cxltee_ghash_timing.py \
  scripts/test_check_cxltee_ghash_timing.py \
  scripts/build_cxltee_sof.sh scripts/run_cxltee_two_seed_signoff.sh
git commit -m "build: enforce secure datapath timing signoff"
```

## Task 10: Prove RTL and synthesis structure before spending a fit

**Files:** Verification only unless a structural check exposes a defect.

- [ ] **Step 1: Run every software and RTL preflight**

```bash
make -C firmware all
make -C firmware stage1-host-test runtime-host-test runtime-layout-test stage1-runtime-image-test
python3 firmware/tools/check_runtime_elf.py firmware/runtime.elf
python3 scripts/check_secure_boot_wiring.py
python3 scripts/check_stage1_tcm.py
python3 scripts/check_secure_local_memory.py
python3 scripts/run_cxltee_security_rtl_tests.py
python3 scripts/check_secure_session_control.py
python3 scripts/check_cxltee_rocket_mmio.py
python3 scripts/update_cxltee_rocket_qsf.py --check
python3 scripts/check_one_slice_pin_contract.py
```

- [ ] **Step 2: Run fresh IP generation and synthesis only**

```bash
cd hardware_test_design
/opt/altera_pro/25.1/quartus/bin/quartus_ipgenerate cxltyp2_ed -c cxltyp2_ed --run_default_mode_op
/opt/altera_pro/25.1/quartus/bin/quartus_syn --read_settings_files=on \
  --write_settings_files=off cxltyp2_ed -c cxltyp2_ed
cd ..
python3 scripts/check_secure_ram_inference.py hardware_test_design/output_files/cxltyp2_ed.syn.rpt
```

Expected: each of the five secure RAMs reports its exact logical block bits and
none reports register implementation. For
`u_decrypt|u_release_gate|u_record_word_ram`, exact means `512x64 = 32768`
integrated physical bits; constant generic keep lanes are not part of the
physical proof.

- [ ] **Step 3: Verify the synthesis-area collapse**

Record the secure-writer hierarchy combinational/register counts. They must be
materially below the old `325,597 comb / 200,915 regs`, and each storage owner
must report non-zero block bits. Do not launch fit if this fails.

## Task 11: Run first-seed fit and classify every remaining path

**Files:** Quartus artifacts and logs.

- [ ] **Step 1: Launch seed 1 detached**

```bash
CXLTEE_FITTER_SEED=1 \
CXLTEE_BUILD_LOG="$PWD/hardware_test_design/quartus_cxltee_20260815_seed1.log" \
setsid nohup bash scripts/run_detached_cxltee_build.sh \
  "$PWD" \
  "$PWD/hardware_test_design/quartus_cxltee_20260815_seed1.log" \
  "$PWD/hardware_test_design/quartus_cxltee_20260815_seed1.status" \
  </dev/null >/dev/null 2>&1 &
```

- [ ] **Step 2: Require the hard result**

The seed passes only with setup/recovery at least +0.200 ns, non-negative
hold/removal, zero GHASH recurrence, all secure RAM structure checks, routing
demand at most 100 percent, and a fresh SOF. If it fails, extract the exact top
ten endpoints and return to the owner module responsible for the new path; do
not relax the clock or add an exception.

- [ ] **Step 3: Archive the passing seed**

Copy all four reports, the log, the SOF, the input hash, and SHA-256 into
`hardware_test_design/signoff/seed-1/`.

## Task 12: Run independent seed 17 and finalize the SOF

**Files:** Quartus artifacts, logs, and final sign-off record.

- [ ] **Step 1: Run the two-seed sign-off wrapper**

If seed 1 was run and archived manually, invoke the wrapper with only seed 17;
otherwise invoke it with both seeds:

```bash
setsid nohup bash scripts/run_cxltee_two_seed_signoff.sh 17 \
  </dev/null >hardware_test_design/quartus_cxltee_20260815_signoff.launch.log 2>&1 &
```

For both seeds from scratch, replace `17` with `1 17`.

- [ ] **Step 2: Verify both archived results independently**

Run the timing and structural checkers against both seed directories. Require
the hashes to differ, because each seed must produce an independently placed
artifact, and require both inventories to match the same source hash.

- [ ] **Step 3: Select and record the final artifact**

Choose the seed with the larger `min(setup_slack, recovery_slack)` only if both pass.
Copy its SOF to the normal `output_files/cxltyp2_ed.sof`, record seed, SHA-256,
source hash, setup/hold/recovery/removal, ALM usage, RAM usage, and maximum route
demand in `hardware_test_design/signoff/SIGNOFF.md`.

- [ ] **Step 4: Run final verification**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
python3 -m unittest scripts.test_check_cxltee_ghash_timing -v
python3 -m unittest scripts.test_check_cxltee_secure_datapath_structure -v
python3 scripts/check_one_slice_pin_contract.py --artifact
git diff --check
sha256sum hardware_test_design/output_files/cxltyp2_ed.sof
```

Expected: all functional, structural, timing, artifact-freshness, and pin gates pass.
