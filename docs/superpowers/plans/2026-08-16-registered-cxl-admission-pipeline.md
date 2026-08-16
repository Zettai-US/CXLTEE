# Registered CXL Admission Pipeline Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Remove the measured CXL-BBS-to-IOPMP-to-CXL-BBS combinational feedback path, then inventory the wider 400 MHz CXL domain so every remaining editable timing-stress family is either cut by a registered boundary or explicitly proven above the signoff margin.

**Architecture:** Separate read and write IOPMP instances accept one-cycle request pulses generated only by CXL address handshakes. Each instance snapshots mutable trust predicates, registers the inclusive request end, then registers a four-entry parallel range decision. The admission gate holds the corresponding AXI metadata until that decision arrives, forwards admitted requests from captured registers, and completes denied requests locally with `DECERR`; CXL-facing READY depends only on registered local state.

**Tech Stack:** SystemVerilog, AXI4, Intel Quartus Pro 25.1 TimeQuest, Verilator, Python `unittest`, Bash signoff launcher.

---

### Task 1: Pipeline the IOPMP request decision

**Files:**
- Modify: `hardware_test_design/common/rv64/tb/tb_cxltee_iopmp.sv`
- Modify: `hardware_test_design/common/rv64/cxltee_iopmp.sv`
- Modify: `hardware_test_design/common/rv64/cxltee_security_boundary.sv`
- Modify: `hardware_test_design/common/rv64/tb/tb_cxltee_security_boundary.sv`

- [ ] **Step 1: Rewrite the test request helper for a fixed two-stage result**

Add `decision_valid` to the testbench signals. Replace the combinational
`request()` helper with a one-cycle pulse that verifies no early result and a
decision exactly two active edges after capture:

```systemverilog
task automatic request_and_wait(
    input logic [3:0] source,
    input logic is_write,
    input logic [63:0] address,
    input logic [31:0] length
);
    @(negedge clk);
    req_source = source;
    req_write = is_write;
    req_address = address;
    req_length_bytes = length;
    req_valid = 1'b1;
    @(posedge clk); #1;
    check(!decision_valid, "decision is not combinational");
    @(negedge clk);
    req_valid = 1'b0;
    req_source = '1;
    req_address = '1;
    req_length_bytes = '0;
    @(posedge clk); #1;
    check(!decision_valid, "end-address stage is registered");
    @(posedge clk); #1;
    check(decision_valid, "decision arrives at fixed N+2 edge");
endtask
```

Convert each existing request/check pair to `request_and_wait(...)`, preserving
the current grant/deny expectations. After every decision, wait one additional
edge and require `!decision_valid && !grant && !deny`.

- [ ] **Step 2: Add snapshot, overflow, and consecutive-request tests**

Before the existing reset sequence, add these cases:

```systemverilog
fork
    begin
        request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
        check(grant && !deny,
              "captured RUN/keyed request keeps its admission verdict");
    end
    begin
        @(posedge req_valid);
        @(posedge clk);
        #1;
        bulk_data_enable = 1'b0;
        keyed = 1'b0;
    end
join

bulk_data_enable = 1'b0;
keyed = 1'b0;
request_and_wait(4'd2, 1'b0, 64'h1000, 32'd64);
check(!grant && deny, "new request observes revoked runtime state");

bulk_data_enable = 1'b1;
keyed = 1'b1;
request_and_wait(4'd2, 1'b0, 64'hffff_ffff_ffff_fff0, 32'd32);
check(!grant && deny, "registered inclusive end overflow denies");
```

Also issue two requests on adjacent cycles with different source/address data
and verify the two decision pulses remain aligned with their inputs. This pins
separate stage-0 and stage-1 payload registers rather than a single overwritten
request register.

- [ ] **Step 3: Run the focused test and observe RED**

Run:

```bash
tmp_dir=$(mktemp -d)
env CCACHE_DISABLE=1 verilator --binary --timing -Wall -Wno-fatal \
  --top-module tb_cxltee_iopmp --Mdir "$tmp_dir/obj" \
  hardware_test_design/common/rv64/cxltee_iopmp.sv \
  hardware_test_design/common/rv64/tb/tb_cxltee_iopmp.sv
"$tmp_dir/obj/Vtb_cxltee_iopmp"
```

Expected: compile failure because `decision_valid` is absent, or the new fixed
latency assertion fails against the combinational implementation.

- [ ] **Step 4: Implement the registered request/end/decision pipeline**

Add the port:

```systemverilog
output logic decision_valid,
```

Replace the combinational request evaluator with these stage classes:

```systemverilog
logic req_valid_q, end_valid_q;
logic req_write_q, eval_write_q;
logic [SOURCE_WIDTH-1:0] req_source_q, eval_source_q;
logic [63:0] req_address_q, eval_address_q;
logic [31:0] req_length_q;
logic req_locked_q, eval_locked_q;
logic req_config_ok_q, eval_config_ok_q;
logic req_bulk_q, eval_bulk_q;
logic req_keyed_q, eval_keyed_q;
logic [64:0] eval_end_q;
logic [ENTRY_COUNT-1:0] entry_match;

always_comb begin
    entry_match = '0;
    if (end_valid_q && eval_locked_q && eval_config_ok_q &&
        eval_bulk_q && eval_keyed_q && !eval_end_q[64]) begin
        for (int idx = 0; idx < ENTRY_COUNT; idx++) begin
            entry_match[idx] = entry_enable[idx] &&
                entry_source_mask[idx][eval_source_q] &&
                (eval_write_q ? entry_allow_write[idx] :
                                entry_allow_read[idx]) &&
                eval_address_q >= entry_base[idx] &&
                eval_end_q[63:0] <= entry_limit[idx];
        end
    end
end

always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
        req_valid_q <= 1'b0;
        end_valid_q <= 1'b0;
        decision_valid <= 1'b0;
        grant <= 1'b0;
        deny <= 1'b0;
        req_write_q <= 1'b0;
        req_source_q <= '0;
        req_address_q <= '0;
        req_length_q <= '0;
        req_locked_q <= 1'b0;
        req_config_ok_q <= 1'b0;
        req_bulk_q <= 1'b0;
        req_keyed_q <= 1'b0;
        eval_write_q <= 1'b0;
        eval_source_q <= '0;
        eval_address_q <= '0;
        eval_locked_q <= 1'b0;
        eval_config_ok_q <= 1'b0;
        eval_bulk_q <= 1'b0;
        eval_keyed_q <= 1'b0;
        eval_end_q <= '0;
    end else begin
        req_valid_q <= req_valid;
        end_valid_q <= req_valid_q;
        decision_valid <= end_valid_q;
        grant <= end_valid_q && (|entry_match);
        deny <= end_valid_q && !(|entry_match);

        if (req_valid) begin
            req_write_q <= req_write;
            req_source_q <= req_source;
            req_address_q <= req_address;
            req_length_q <= req_length_bytes;
            req_locked_q <= policy_locked;
            req_config_ok_q <= !config_error;
            req_bulk_q <= bulk_data_enable;
            req_keyed_q <= keyed;
        end
        if (req_valid_q) begin
            eval_write_q <= req_write_q;
            eval_source_q <= req_source_q;
            eval_address_q <= req_address_q;
            eval_locked_q <= req_locked_q;
            eval_config_ok_q <= req_config_ok_q;
            eval_bulk_q <= req_bulk_q;
            eval_keyed_q <= req_keyed_q;
            if (req_length_q == 0)
                eval_end_q <= {1'b1, 64'h0};
            else
                eval_end_q <= {1'b0, req_address_q} +
                              {33'b0, req_length_q} - 65'd1;
        end
    end
end
```

Keep the lock-once configuration block unchanged. Update the assertion to
require `decision_valid && grant` and the captured stage predicates. Do not add
a combinational grant fallback.

- [ ] **Step 5: Run focused and full RTL tests**

Before the full suite, adapt the existing security-boundary consumer to the
registered decision. It must connect `decision_valid`, expose a public grant
only when that registered decision is valid and the current lifecycle remains
usable, and preserve an immediate fail-closed public deny while a request is
waiting for classification or a session is revoked:

```systemverilog
assign request_grant = iopmp_decision_valid && iopmp_grant &&
                       bulk_data_enable && keys_ready && !security_zeroize;
assign request_deny = req_valid && !request_grant;
```

The boundary test must require deny during the N+2 classification interval,
grant only with the matching registered decision, and immediate deny on
reset/revocation. Do not add a combinational grant fallback to the IOPMP.

Run the focused command from Step 3, then:

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: the IOPMP group and all existing RTL groups pass.

- [ ] **Step 6: Commit Task 1**

```bash
git add hardware_test_design/common/rv64/cxltee_iopmp.sv \
        hardware_test_design/common/rv64/tb/tb_cxltee_iopmp.sv \
        hardware_test_design/common/rv64/cxltee_security_boundary.sv \
        hardware_test_design/common/rv64/tb/tb_cxltee_security_boundary.sv
git diff --cached --check
git commit -m "rtl: pipeline IOPMP admission decisions"
```

### Task 2: Register and hold AXI admission transactions

**Files:**
- Modify: `hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv`
- Modify: `hardware_test_design/common/rv64/cxltee_axi_admission_gate.sv`

- [ ] **Step 1: Add failing CXL-facing READY isolation tests**

Replace `write_permit/read_permit` in the testbench with
`write_decision_valid/write_decision_grant` and
`read_decision_valid/read_decision_grant`. While both state machines are idle,
toggle all decision and downstream-ready inputs and require READY to stay high:

```systemverilog
check(s_awready && s_arready, "empty gate advertises local capacity");
m_awready = 1'b0;
m_arready = 1'b0;
write_decision_valid = 1'b1;
write_decision_grant = 1'b0;
read_decision_valid = 1'b1;
read_decision_grant = 1'b0;
#1;
check(s_awready && s_arready,
      "CXL READY is independent of policy and downstream READY");
```

- [ ] **Step 2: Add captured-payload and write-order tests**

Accept an AW while `m_awready=0`, overwrite every live `s_aw*` field, pulse an
admit decision, and require `m_awvalid` plus the original fields to remain
stable for three cycles. Require `s_wready==0 && m_wvalid==0` until the captured
AW handshakes. Then transfer an exact two-beat W burst and response.

Repeat with a deny decision and require no downstream AW/W valid, exact local W
beat consumption, and captured-ID `DECERR`. Add the analogous admitted and
denied AR tests, including downstream AR stall and exact denied burst length.

- [ ] **Step 3: Run the focused admission test and observe RED**

Run:

```bash
tmp_dir=$(mktemp -d)
env CCACHE_DISABLE=1 verilator --binary --timing -Wall -Wno-fatal \
  --top-module tb_cxltee_axi_admission_gate --Mdir "$tmp_dir/obj" \
  hardware_test_design/common/rv64/cxltee_axi_admission_gate.sv \
  hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv
"$tmp_dir/obj/Vtb_cxltee_axi_admission_gate"
```

Expected: compile failure on the new decision ports or READY/payload/order
assertion failures against the combinational pass-through implementation.

- [ ] **Step 4: Implement explicit write and read state machines**

Use these states:

```systemverilog
typedef enum logic [2:0] {
    WR_EMPTY, WR_CLASSIFY, WR_SEND_AW, WR_DATA, WR_RESPONSE
} write_state_t;
typedef enum logic [2:0] {
    RD_EMPTY, RD_CLASSIFY, RD_SEND_AR, RD_RESPONSE
} read_state_t;
```

Set CXL-facing ready only from state:

```systemverilog
assign s_awready = rst_n && (write_state == WR_EMPTY);
assign s_arready = rst_n && (read_state == RD_EMPTY);
assign write_busy = write_state != WR_EMPTY;
assign read_busy = read_state != RD_EMPTY;
```

Capture every AW/AR field on its handshake. In `WR_CLASSIFY` and
`RD_CLASSIFY`, wait for the matching `*_decision_valid`; latch grant and enter
SEND or local response/data. Drive downstream address channels exclusively
from captured registers and hold VALID until READY. For admitted writes, enter
WR_DATA only after the AW handshake. For denied writes, enter WR_DATA directly,
keep `m_wvalid=0`, consume exactly `AWLEN+1` source beats, then produce local
`DECERR`. Keep the existing WLAST mismatch-to-DECERR rule for admitted writes.

Reset every state, captured payload, counter, admission bit, and protocol-error
bit. Rewrite the SVA properties to reference captured fields and state; remove
properties that require live `s_*valid` while downstream valid is held.

- [ ] **Step 5: Run focused and full RTL tests**

Run the Step 3 command, followed by:

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: exact admitted/denied read/write tests and all RTL groups pass.

- [ ] **Step 6: Commit Task 2**

```bash
git add hardware_test_design/common/rv64/cxltee_axi_admission_gate.sv \
        hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv
git diff --cached --check
git commit -m "rtl: register CXL admission transactions"
```

### Task 3: Join CXL handshakes to pipelined policy decisions

**Files:**
- Modify: `scripts/check_secure_boot_wiring.py`
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`

- [ ] **Step 1: Strengthen the static wiring requirements first**

Replace the obsolete permit needles with these exact requirements:

```python
".write_decision_valid     (iopmp_write_decision_valid_cxl)",
".write_decision_grant     (iopmp_write_grant_cxl)",
".read_decision_valid      (iopmp_read_decision_valid_cxl)",
".read_decision_grant      (iopmp_read_grant_cxl)",
"assign iopmp_write_req_valid_cxl = hdm0_awvalid && hdm0_awready;",
"assign iopmp_read_req_valid_cxl = hdm0_arvalid && hdm0_arready;",
```

Add forbidden bypass checks for the old `.write_permit`/`.read_permit` gate
wiring and for any assignment of `hdm0_awready` or `hdm0_arready` outside the
admission instance.

- [ ] **Step 2: Run the checker and observe RED**

Run:

```bash
python3 scripts/check_secure_boot_wiring.py
```

Expected: missing registered-decision integration requirements.

- [ ] **Step 3: Wire handshake pulses and decisions in the top**

Add separate write/read request and decision-valid signals. Feed IOPMP request
valid only from the address handshakes:

```systemverilog
assign iopmp_write_req_valid_cxl = hdm0_awvalid && hdm0_awready;
assign iopmp_read_req_valid_cxl  = hdm0_arvalid && hdm0_arready;
```

Connect each IOPMP `req_valid` to its pulse and each new `decision_valid` to
the corresponding admission-gate port. Keep live request address/source/length
on the IOPMP input because the module snapshots them on the handshake edge.

Fold every top-level fail-closed predicate into the value snapshotted by the
IOPMP:

```systemverilog
.bulk_data_enable(
    secure_bulk_enable_cxl && secure_session_valid_cxl &&
    !iopmp_mirror_overflow_cxl
),
.keyed(secure_session_crypto_ready_cxl),
```

The IOPMP already snapshots its internal `policy_locked` and `config_error`.
Delete the old combinational `hdm0_*_permit_cxl` equations. Connect registered
decision-valid/grant outputs directly to the gate; `deny` remains diagnostic.

- [ ] **Step 4: Run static and full RTL checks**

Run:

```bash
python3 scripts/check_secure_boot_wiring.py
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: wiring requirements and all RTL groups pass.

- [ ] **Step 5: Commit Task 3**

```bash
git add scripts/check_secure_boot_wiring.py \
        hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv
git diff --cached --check
git commit -m "rtl: integrate registered CXL policy admission"
```

### Task 4: Require targeted and whole-domain post-fit path audits

**Files:**
- Modify: `scripts/test_check_cxltee_ghash_timing.py`
- Modify: `scripts/check_cxltee_ghash_timing.py`
- Modify: `scripts/build_cxltee_sof.sh`

- [ ] **Step 1: Add the synthetic admission report fixture**

Add `ADMISSION_SUFFIX = "sta.admission.rpt"` and
`CXL_DOMAIN_SUFFIX = "sta.cxl-domain.rpt"`. The admission fixture contains:

```text
CXLTEE_ADMISSION_PATH_AUDIT_V1
source_count=4
target_count=6
; From Node ; top|aw_req_state.AW_IDLE ;
; To Node ; top|fifo_requests_to_mc_top|valid[1] ;
; 0.400 ; IC ; top|u_registered_admission|write_state[1] ;
CXLTEE_ADMISSION_PATH_AUDIT_END
```

Write it with the other fake reports. Add tests that reject:

- missing report;
- zero source or target count;
- missing end marker/truncation;
- stale report;
- any `u_hdm0_read_iopmp` or `u_hdm0_write_iopmp` path node;
- `write_permit` or `read_permit` in a path node; and
- a launcher that omits the targeted report command or signoff archive entry.

Add a second fixture containing the 250 worst setup paths to the 400 MHz CXL
core clock. Require a versioned start/end marker, the exact resolved clock
name, a positive endpoint count, and at least 100 parseable rows when TimeQuest
reports that many. Reject missing, stale, truncated, or empty evidence.

- [ ] **Step 2: Run checker tests and observe RED**

Run:

```bash
python3 scripts/test_check_cxltee_ghash_timing.py
```

Expected: new missing-report and launcher assertions fail.

- [ ] **Step 3: Generate the targeted report in the STA report script**

Extend the generated Tcl script in `build_cxltee_sof.sh` to collect fitted BBS
request-state launchers and request-FIFO targets with hierarchical suffixes.
Use `add_to_collection` for AW and AR launchers, fail Tcl when either collection
is empty, run `report_timing -detail full_path -npaths 100` into a temporary
file, then wrap it with the version marker and collection counts in
`${revision}.sta.admission.rpt`. Remove the temporary file in the Tcl script.

The required Tcl shape is:

```tcl
set aw_sources [get_keepers -hierarchical *aw_req_state.*]
set ar_sources [get_keepers -hierarchical *ar_req_state.AR_VALIDS*]
set sources [add_to_collection $aw_sources $ar_sources]
set targets [get_keepers -hierarchical *fifo_requests_to_mc_top*valid*]
set source_count [get_collection_size $sources]
set target_count [get_collection_size $targets]
if {$source_count == 0 || $target_count == 0} {
    error "CXLTEE admission audit endpoint collection is empty"
}
report_timing -from $sources -to $targets -npaths 100 \
    -detail full_path -file $temporary_path
```

The shell writes absolute braced paths into the Tcl script, as it already does
for the UCP report. Add the final admission report to cleanup/freshness,
`gated_artifacts`, and the signoff archive manifest.

In the same final TimeQuest invocation, resolve the exact
`rtile_cxl_ip.coreclkout_hip` clock and emit a second full-path report with
`-setup -npaths 250 -detail full_path`. Fail if the clock collection is not
exactly one clock. This report is the discovery net for timing families that
the ordinary worst-ten table can hide.

- [ ] **Step 4: Parse and reject the old feedback topology**

Add `ADMISSION_SUFFIX` to `REPORT_SUFFIXES`. Implement a strict parser that
requires exactly one start/end marker, positive integer counts, and rejects any
case-insensitive occurrence of:

```python
FORBIDDEN_ADMISSION_PATH_TOKENS = (
    "u_hdm0_read_iopmp",
    "u_hdm0_write_iopmp",
    "write_permit",
    "read_permit",
)
```

Treat a missing/stale/truncated report exactly like the existing UCP evidence.
Print:

```text
CXLTEE_ADMISSION_AUDIT sources=<N> targets=<N> feedback_paths=0
```

only after validation passes.

Add `CXL_DOMAIN_SUFFIX` to `REPORT_SUFFIXES` and classify every path that
touches editable project hierarchy (`u_hdm0_admission`, either HDM0 IOPMP,
`u_hdm0_secure_writer`, `u_mc_top`, or `u_rocket_tee`). Print one normalized
record per unique source/cone/target family. The checker must fail if an
editable path below the `+0.200 ns` setup margin is present, even if it is
outside the ordinary worst-ten sample. Vendor-only paths remain subject to
the same global slack gate but are not hidden with RTL timing exceptions.

- [ ] **Step 5: Run the complete checker test suite**

Run:

```bash
python3 scripts/test_check_cxltee_ghash_timing.py
```

Expected: every checker, fake-build, two-seed, and launcher test passes.

After the first fresh seed-1 report, inspect every classified editable family.
If any family remains below `+0.200 ns`, return to RED with a focused
protocol/latency test and insert the smallest safe elastic register at that
module boundary before rerunning seed 1. Seed 17 starts only after this list
is empty.

- [ ] **Step 6: Commit Task 4**

```bash
git add scripts/test_check_cxltee_ghash_timing.py \
        scripts/check_cxltee_ghash_timing.py \
        scripts/build_cxltee_sof.sh
git diff --cached --check
git commit -m "build: prove registered CXL admission paths"
```

### Task 5: Integrate and return to the seed-1 closure plan

**Files:**
- Modify: `scripts/run_cxltee_security_rtl_tests.py` only if its fixed test-group count changes
- Verify: `docs/superpowers/plans/2026-08-16-seed1-migrated-timing-closure.md`

- [ ] **Step 1: Run all cheap gates from a clean process**

Run:

```bash
python3 scripts/check_secure_boot_wiring.py
python3 scripts/run_cxltee_security_rtl_tests.py
python3 scripts/test_check_cxltee_ghash_timing.py
git diff --check
```

Every offline RTL and unit-test command must pass. Do not run fitted-structure
or timing gates against the now-stale seed-1 reports and misreport their
expected freshness rejection as new physical proof.

- [ ] **Step 2: Inspect the staged scope and preserve user changes**

Run:

```bash
git status --short
git log --oneline -8
git diff -- hardware_test_design/common/mc_top/ddr_mc_top_common_pkg.sv
```

Do not stage the existing IA780I width changes. The next task resumes at Task 3
of `2026-08-16-seed1-migrated-timing-closure.md`: enable and repair the
stall-safe `mc_top` request register, followed by the K2 synchronous scrub and
fresh seed-1/seed-17 builds.

- [ ] **Step 3: Commit runner-count changes only if required**

If a new RTL test group was added to `TESTS`, update the exact count and commit:

```bash
git add scripts/run_cxltee_security_rtl_tests.py
git diff --cached --check
git commit -m "test: integrate registered admission regression"
```

If the existing IOPMP and admission test groups were modified in place, make no
empty commit.
