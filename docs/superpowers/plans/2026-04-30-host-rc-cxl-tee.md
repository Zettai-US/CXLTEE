# Host-RC CXL TEE Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Refactor the FPGA TEE so the host CPU is the PCIe Root Complex and the host application orchestrates SPDM/key-derivation/GPU-DMA, while the FPGA stays passive on the PCIe master side with an inline-re-encryption data plane and an elastic on-chip-FIFO + DDR4-spill that uses DDR4 only on rate mismatch.

**Architecture:** Host writes 152-byte HMAC-authenticated key-install messages over CXL.io BAR into a 4 KB on-chip mailbox; Rocket installs keys into the existing AES-GCM CSRs and PMP-locks them. TD's CXL.mem writes flow through `hdm_bb_interceptor` (K1-decrypt → K2-encrypt inline) into a new `stream_router` whose write-side is a small SRAM FIFO and whose spill-side is DDR4. GPU pulls via standard `cudaMemcpy` against the same FPGA BAR; the router serves reads from FIFO (fast) or DDR4 (slow). FPGA-initiated PCIe writes (`p2p_dma_engine` family + R-Tile slice-1) are deleted.

**Tech Stack:**
- SystemVerilog + Quartus Prime Pro 25.1.0 Build 129 SC Pro
- Intel R-Tile CXL Type-2 IP on Agilex 7 `AGIB027R29A1E2VR2`
- Chipyard / RocketChip RV64imac (no FPU)
- `riscv64-linux-gnu-gcc` for firmware; host `gcc` for firmware unit tests
- Modelsim/Questa via `qsys-generate --simulation` for co-sim
- Reference spec: `docs/superpowers/specs/2026-04-30-host-rc-cxl-tee-design.md`

**File map (every file touched in this plan):**

NEW:
- `hardware_test_design/common/rv64/stream_router.sv` — elastic FIFO + DDR4 spill, ~400 LOC
- `hardware_test_design/common/rv64/key_install_mailbox.sv` — 4 KB BAR mailbox, ~150 LOC
- `hardware_test_design/common/rv64/tb/tb_stream_router.sv` — unit TB
- `hardware_test_design/common/rv64/tb/tb_key_install_mailbox.sv` — unit TB
- `hardware_test_design/common/rv64/tb/tb_full_path.sv` — co-sim
- `firmware/install_key.h` — HMAC install-key constant
- `firmware/test/test_hmac_verify.c` — host-built unit test

REWRITTEN:
- `firmware/boot_stub.c` — ~120 LOC, replaces existing 793 LOC (full TEE flow with SPDM removed)

MODIFIED:
- `firmware/Makefile` — add `install_key.h` include + host test target
- `intel_rtile_cxl_top_cxltyp2_ed.ip` — `NUM_OF_SLICES` 2 → 1
- `hardware_test_design/common/rv64/rv64_cxl_top.sv` — drop DMA reg block + AVMM mbox; add mailbox slave on `cafu2ip_aximm0` decode
- `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv` — drop slice-1 wiring + `p2p_dma_engine`/`p2p_reencrypt_pipe`/`bb_tag_store` + AVMM transport; instantiate `stream_router` + `key_install_mailbox`
- `hardware_test_design/common/rv64/hdm_bb_interceptor.sv` — downstream port drives `stream_router.write_in` not the EMIF master directly

DELETED (after their references vanish):
- `hardware_test_design/common/rv64/p2p_dma_engine.sv` (685 LOC)
- `hardware_test_design/common/rv64/p2p_reencrypt_pipe.sv` (257 LOC)
- `hardware_test_design/common/rv64/bb_tag_store.sv` (77 LOC)

REGENERATED:
- `intel_rtile_cxl_top_cxltyp2_ed/*` (Quartus IP collateral, ≥ 700 files)

---

## Phase 0 — Unblock the Quartus build

The earlier compile attempt hung in `quartus_syn --quick_elab` with `NUM_OF_SLICES=2`. Restoring 1-slice IP collateral both matches the redesigned wrapper (which only uses slice-0) and unblocks the elaborator.

### Task 0.1: Kill the stuck Quartus process

**Files:** none

- [ ] **Step 1: Find the hung quartus_sh + quartus_syn**

```bash
pgrep -af "quartus_sh.*compile|quartus_syn|quartus_fit|quartus_asm|quartus_sta" | grep -v pgrep
```

Expected: shows `quartus_sh --flow compile cxltyp2_ed` and `quartus_syn ... --quick_elab` PIDs.

- [ ] **Step 2: Kill them gently, then forcibly if needed**

```bash
pgrep -f "quartus_sh.*compile" | xargs -r kill
sleep 2
pgrep -af "quartus_sh|quartus_syn" | grep -v pgrep
# If still alive:
pgrep -f "quartus_sh|quartus_syn" | xargs -r kill -9
```

Expected: no quartus processes alive.

- [ ] **Step 3: Verify QSF integrity**

```bash
diff /home/5iri/ia780i_type2_vortex/hardware_test_design/cxltyp2_ed.qsf \
     /home/5iri/ia780i_type2_vortex/hardware_test_design/cxltyp2_ed.qsf.backup | wc -l
```

Expected: `0` (QSF identical to backup; no Quartus mid-write damage).

### Task 0.2: Revert `NUM_OF_SLICES` 2 → 1

**Files:**
- Modify: `intel_rtile_cxl_top_cxltyp2_ed.ip` lines 21841–21845

- [ ] **Step 1: Inspect current value**

```bash
grep -n -A 4 'parameterId="NUM_OF_SLICES"' /home/5iri/ia780i_type2_vortex/intel_rtile_cxl_top_cxltyp2_ed.ip
```

Expected: shows `<ipxact:value>2</ipxact:value>` from our earlier 1→2 edit.

- [ ] **Step 2: Edit value to 1**

Use the Edit tool to replace exactly:

```
        <ipxact:parameter parameterId="NUM_OF_SLICES" type="int">
          <ipxact:name>NUM_OF_SLICES</ipxact:name>
          <ipxact:displayName>Number of Slices</ipxact:displayName>
          <ipxact:value>2</ipxact:value>
        </ipxact:parameter>
```

with:

```
        <ipxact:parameter parameterId="NUM_OF_SLICES" type="int">
          <ipxact:name>NUM_OF_SLICES</ipxact:name>
          <ipxact:displayName>Number of Slices</ipxact:displayName>
          <ipxact:value>1</ipxact:value>
        </ipxact:parameter>
```

- [ ] **Step 3: Verify**

```bash
grep -A 3 'parameterId="NUM_OF_SLICES"' /home/5iri/ia780i_type2_vortex/intel_rtile_cxl_top_cxltyp2_ed.ip | grep value
```

Expected: `<ipxact:value>1</ipxact:value>`.

### Task 0.3: Regenerate IP collateral for 1 slice

**Files:** regenerates `intel_rtile_cxl_top_cxltyp2_ed/*`

- [ ] **Step 1: Run qsys-generate**

```bash
cd /home/5iri/ia780i_type2_vortex && \
/opt/altera_pro/25.1/quartus/sopc_builder/bin/qsys-generate \
  intel_rtile_cxl_top_cxltyp2_ed.ip \
  --synthesis=VERILOG \
  --part=AGIB027R29A1E2VR2 \
  --family="Agilex 7" \
  --quartus-project=hardware_test_design/cxltyp2_ed \
  --output-directory=intel_rtile_cxl_top_cxltyp2_ed \
  --jvm-max-heap-size=8g 2>&1 | tail -20
```

Expected: `Done "intel_rtile_cxl_top_cxltyp2_ed" with 10 modules, ~717 files` and exit 0 in ~70 s.

- [ ] **Step 2: Verify collateral targets 1 slice (no axistd1/aximm1 ports in blackbox)**

```bash
grep -cE "axistd1_|axisth1_|mc2ip_1|aximm1_" \
  /home/5iri/ia780i_type2_vortex/intel_rtile_cxl_top_cxltyp2_ed/intel_rtile_cxl_top_cxltyp2_ed_bb.v
```

Expected: `0`.

- [ ] **Step 3: Verify .qip targets the right device**

```bash
grep "AGIB" /home/5iri/ia780i_type2_vortex/intel_rtile_cxl_top_cxltyp2_ed/intel_rtile_cxl_top_cxltyp2_ed.qip | head -1
```

Expected: `... IP_TARGETED_PART_TRAIT "DEVICE::AGIB027R29A1E2VR2"`.

### Task 0.4: Smoke-test elaboration alone

**Files:** none (read-only flow check)

- [ ] **Step 1: Run quick_elab in foreground with timeout**

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design && \
timeout 600 quartus_syn --read_settings_files=on --quick_elab cxltyp2_ed -c cxltyp2_ed 2>&1 | tail -40
```

Expected: completes in < 5 min with port errors expected on `mc2ip_1_sr_status` and `*_axistd1_*` (those references are still in `rv64_cxl_fpga_top.sv` and will be removed in Phase 4). What we're verifying is that elaboration **terminates** rather than hanging — confirms the `NUM_OF_SLICES=2` regression is fixed.

- [ ] **Step 2: Commit nothing yet**

Phase 0 leaves `intel_rtile_cxl_top_cxltyp2_ed.ip` modified and `intel_rtile_cxl_top_cxltyp2_ed/*` regenerated, but does not commit. Subsequent phases will land their changes in coherent commits.

---

## Phase 1 — `stream_router.sv` (TDD)

The router is the new core data-plane element. It has three interfaces:

- **Write-in (AXI4 slave)** — driven by `hdm_bb_interceptor`'s downstream master. 512-bit data, 52-bit addr, AXI ID width matches HDM.
- **Read-serve (AXI4 slave)** — driven by `cafu2ip_aximm0` for the OUT_BAR window. Same widths.
- **Spill (AXI4 master)** — to one EMIF for DDR4 spillover. Same widths.

Internally: a parameterised on-chip BRAM FIFO (default 256 × 512-bit beats ≈ 16 KB) plus a "spill region" allocated in DDR4. Both backing stores hold data tagged by `(offset_in_log)` from a monotonic 64-bit log pointer. The dispatcher uses two watermarks: `FIFO_HI` (start spill) and `FIFO_LO` (start drain).

### Task 1.1: Create unit-TB skeleton

**Files:**
- Create: `hardware_test_design/common/rv64/tb/tb_stream_router.sv`

- [ ] **Step 1: Write skeleton**

Create `hardware_test_design/common/rv64/tb/tb_stream_router.sv` with the following:

```systemverilog
// SPDX-License-Identifier: ...
// Self-checking testbench for stream_router.sv

`timescale 1ns/1ps

module tb_stream_router;

    localparam int ADDR_W = 52;
    localparam int DATA_W = 512;
    localparam int ID_W   = 12;
    localparam int FIFO_DEPTH = 16;        // small for testing
    localparam int SPILL_BYTES_LOG2 = 20;  // 1 MB DDR4 spill region

    logic clk = 0; always #2 clk = ~clk;   // 250 MHz
    logic rst_n = 0;

    // Write-in side (driven by us, mimicking hdm_bb_interceptor downstream)
    logic            wi_awvalid; logic wi_awready;
    logic [ID_W-1:0] wi_awid;    logic [ADDR_W-1:0] wi_awaddr;
    logic [7:0]      wi_awlen;
    logic            wi_wvalid;  logic wi_wready;
    logic [DATA_W-1:0] wi_wdata; logic wi_wlast;
    logic            wi_bvalid;  logic wi_bready; logic [1:0] wi_bresp;

    // Read-serve side (driven by us, mimicking GPU MRd via cafu2ip_aximm0)
    logic            rs_arvalid; logic rs_arready;
    logic [ID_W-1:0] rs_arid;    logic [ADDR_W-1:0] rs_araddr;
    logic [7:0]      rs_arlen;
    logic            rs_rvalid;  logic rs_rready;
    logic [DATA_W-1:0] rs_rdata; logic rs_rlast; logic [1:0] rs_rresp;

    // Spill side (driven by stream_router, observed by us as a behavioural DDR model)
    logic            sp_awvalid; logic sp_awready;
    logic [ADDR_W-1:0] sp_awaddr; logic [7:0] sp_awlen;
    logic            sp_wvalid;  logic sp_wready;
    logic [DATA_W-1:0] sp_wdata; logic sp_wlast;
    logic            sp_bvalid;  logic sp_bready;
    logic [DATA_W-1:0] sp_mem [int]; // sparse model

    int spill_writes = 0;
    int errors = 0;

    // Behavioural DDR model (always-ready, sparse storage)
    assign sp_awready = 1;
    assign sp_wready  = 1;
    assign sp_bvalid  = 1;
    always_ff @(posedge clk) if (sp_wvalid) begin
        sp_mem[sp_awaddr >> 6] = sp_wdata;
        spill_writes++;
    end

    stream_router #(
        .ADDR_W(ADDR_W), .DATA_W(DATA_W), .ID_W(ID_W),
        .FIFO_DEPTH(FIFO_DEPTH), .SPILL_BYTES_LOG2(SPILL_BYTES_LOG2)
    ) dut (
        .clk(clk), .rst_n(rst_n),
        // ports map 1:1 to the wires above (define in the module per spec)
        .* // SystemVerilog wildcard; module port names must match the wires
    );

    // Tasks for the tests
    task automatic write_beat(input [ADDR_W-1:0] a, input [DATA_W-1:0] d);
        @(posedge clk);
        wi_awvalid <= 1; wi_awid <= 0; wi_awaddr <= a; wi_awlen <= 0;
        wi_wvalid  <= 1; wi_wdata <= d; wi_wlast <= 1;
        wait (wi_awready && wi_wready);
        @(posedge clk);
        wi_awvalid <= 0; wi_wvalid <= 0;
        wi_bready <= 1;
        wait (wi_bvalid);
        @(posedge clk);
        wi_bready <= 0;
    endtask

    task automatic read_beat(input [ADDR_W-1:0] a, output [DATA_W-1:0] d);
        @(posedge clk);
        rs_arvalid <= 1; rs_arid <= 0; rs_araddr <= a; rs_arlen <= 0;
        wait (rs_arready);
        @(posedge clk);
        rs_arvalid <= 0;
        rs_rready <= 1;
        wait (rs_rvalid);
        d = rs_rdata;
        @(posedge clk);
        rs_rready <= 0;
    endtask

    task automatic check(input string name, input bit cond);
        if (!cond) begin $display("FAIL: %s", name); errors++; end
        else $display("PASS: %s", name);
    endtask

    initial begin
        wi_awvalid=0; wi_wvalid=0; wi_bready=0;
        rs_arvalid=0; rs_rready=0;
        repeat (10) @(posedge clk); rst_n = 1;

        run_tests();

        if (errors == 0) $display("ALL TESTS PASSED");
        else             $display("FAILED %0d", errors);
        $finish;
    end

    task automatic run_tests;
        // Tests will be added by subsequent tasks.
        $display("(no tests yet)");
    endtask

endmodule
```

- [ ] **Step 2: Compile-only check (sanity)**

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64 && \
vlog -sv tb/tb_stream_router.sv 2>&1 | tail -20
```

Expected: errors about `stream_router` module being undefined — fine, that's what we'll write next.

### Task 1.2: First test — pure-FIFO fast path (rates match)

**Files:**
- Modify: `hardware_test_design/common/rv64/tb/tb_stream_router.sv`

- [ ] **Step 1: Add the test inside `run_tests`**

Replace the `run_tests` body:

```systemverilog
    task automatic run_tests;
        logic [DATA_W-1:0] d_in, d_out;
        spill_writes = 0;
        // Equal rates: produce 8 beats, consume each before producing the next
        for (int i = 0; i < 8; i++) begin
            d_in = {DATA_W{1'b0}};
            d_in[31:0] = 32'hCAFE_0000 | i;
            write_beat(i * 64, d_in);                 // write at log offset i*64
            read_beat(i * 64, d_out);                 // pull immediately
            check($sformatf("pure FIFO beat %0d", i), d_out == d_in);
        end
        check("pure FIFO did not spill", spill_writes == 0);
    endtask
```

- [ ] **Step 2: Compile + run; expect FAIL because module is missing**

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64 && \
vlog -sv tb/tb_stream_router.sv stream_router.sv 2>&1 | tail -10
```

Expected: error `Module 'stream_router' not found` (the module doesn't exist yet).

### Task 1.3: Implement `stream_router.sv` minimally — pure FIFO only (no spill)

**Files:**
- Create: `hardware_test_design/common/rv64/stream_router.sv`

- [ ] **Step 1: Create the module skeleton**

Create the file with:
- Parameterised AXI widths.
- Three port groups exactly matching the TB wires (so `.*` works).
- One `xpm_fifo_sync` (or a behavioural FIFO) of depth `FIFO_DEPTH`, width `(ADDR_W + DATA_W)`. Push on accepted write-in beat; pop on read-serve match.
- Read-serve handler: peek FIFO head, if `araddr == fifo_head_addr` pop and return; else stall (this is good enough for the in-order test).
- Spill master tied off (`awvalid=0`, `wvalid=0`, `bready=1`).
- Backpressure: deassert `wi_awready` and `wi_wready` when FIFO full.

**Key code skeleton** (fill in port list and rest from spec):

```systemverilog
module stream_router #(
    parameter int ADDR_W = 52,
    parameter int DATA_W = 512,
    parameter int ID_W   = 12,
    parameter int FIFO_DEPTH = 256,
    parameter int SPILL_BYTES_LOG2 = 22
) (
    input  logic clk, input logic rst_n,

    // Write-in slave (full AXI4 write channels)
    input  logic               wi_awvalid, output logic wi_awready,
    input  logic [ID_W-1:0]    wi_awid,
    input  logic [ADDR_W-1:0]  wi_awaddr,
    input  logic [7:0]         wi_awlen,
    input  logic               wi_wvalid,  output logic wi_wready,
    input  logic [DATA_W-1:0]  wi_wdata,
    input  logic               wi_wlast,
    output logic               wi_bvalid,  input logic wi_bready,
    output logic [1:0]         wi_bresp,

    // Read-serve slave (full AXI4 read channels)
    input  logic               rs_arvalid, output logic rs_arready,
    input  logic [ID_W-1:0]    rs_arid,
    input  logic [ADDR_W-1:0]  rs_araddr,
    input  logic [7:0]         rs_arlen,
    output logic               rs_rvalid,  input logic rs_rready,
    output logic [DATA_W-1:0]  rs_rdata,
    output logic               rs_rlast,
    output logic [1:0]         rs_rresp,

    // Spill master (to EMIF AXI slave)
    output logic               sp_awvalid, input logic sp_awready,
    output logic [ADDR_W-1:0]  sp_awaddr,
    output logic [7:0]         sp_awlen,
    output logic               sp_wvalid,  input logic sp_wready,
    output logic [DATA_W-1:0]  sp_wdata,
    output logic               sp_wlast,
    input  logic               sp_bvalid,  output logic sp_bready
);

    typedef struct packed {
        logic [ADDR_W-1:0] addr;
        logic [DATA_W-1:0] data;
    } entry_t;

    entry_t fifo [FIFO_DEPTH];
    logic [$clog2(FIFO_DEPTH):0] head, tail, count;
    wire full  = (count == FIFO_DEPTH);
    wire empty = (count == 0);

    // Phase-1 minimal: spill tied off
    assign sp_awvalid = 0; assign sp_wvalid = 0; assign sp_bready = 1;
    assign sp_awaddr = 0; assign sp_awlen = 0; assign sp_wdata = 0; assign sp_wlast = 0;

    // Write-in: accept when not full
    assign wi_awready = !full;
    assign wi_wready  = !full;
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            tail <= 0; head <= 0; count <= 0;
            wi_bvalid <= 0; wi_bresp <= 0;
        end else begin
            if (wi_awvalid && wi_awready && wi_wvalid && wi_wready) begin
                fifo[tail] <= '{addr: wi_awaddr, data: wi_wdata};
                tail <= (tail + 1) % FIFO_DEPTH;
                count <= count + 1;
                wi_bvalid <= 1; wi_bresp <= 2'b00;
            end else if (wi_bvalid && wi_bready) begin
                wi_bvalid <= 0;
            end
        end
    end

    // Read-serve: head-only match
    assign rs_arready = !empty && rs_arvalid && (rs_araddr == fifo[head].addr);
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            rs_rvalid <= 0; rs_rdata <= 0; rs_rlast <= 0; rs_rresp <= 0;
        end else begin
            if (rs_arvalid && rs_arready) begin
                rs_rdata  <= fifo[head].data;
                rs_rvalid <= 1; rs_rlast <= 1; rs_rresp <= 2'b00;
                head <= (head + 1) % FIFO_DEPTH;
                count <= count - 1;
            end else if (rs_rvalid && rs_rready) begin
                rs_rvalid <= 0;
            end
        end
    end

endmodule
```

(Note: the count++/-- in two always_ff blocks is wrong — collapse into one. Implementer should fix; this is illustrative skeleton.)

- [ ] **Step 2: Compile + run TB**

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64 && \
vlog -sv stream_router.sv tb/tb_stream_router.sv 2>&1 | tail -5 && \
vsim -c -do 'run -all; quit' tb_stream_router 2>&1 | tail -20
```

Expected: `ALL TESTS PASSED`.

- [ ] **Step 3: Commit (skip if user-set policy says don't auto-commit)**

```bash
git add hardware_test_design/common/rv64/stream_router.sv \
        hardware_test_design/common/rv64/tb/tb_stream_router.sv
git status -s   # just show, don't commit unless user agreed
```

Then ask user before committing.

### Task 1.4: Add spill-trigger test (FIFO fills, must spill)

**Files:**
- Modify: `hardware_test_design/common/rv64/tb/tb_stream_router.sv` `run_tests`

- [ ] **Step 1: Append test**

```systemverilog
        // Spill: write FIFO_DEPTH+4 beats with no reads → 4 must go to DDR4
        spill_writes = 0;
        for (int i = 0; i < FIFO_DEPTH + 4; i++) begin
            d_in[31:0] = 32'hBEEF_0000 | i;
            write_beat(i * 64, d_in);
        end
        check("spill triggered after FIFO full", spill_writes >= 4);
```

- [ ] **Step 2: Run TB, expect FAIL** (`spill_writes == 0` because module ties off spill)

```bash
vlog -sv stream_router.sv tb/tb_stream_router.sv && \
vsim -c -do 'run -all; quit' tb_stream_router 2>&1 | grep -E "PASS|FAIL"
```

Expected: `FAIL: spill triggered after FIFO full`.

### Task 1.5: Implement spill logic

**Files:**
- Modify: `hardware_test_design/common/rv64/stream_router.sv`

- [ ] **Step 1: Replace spill tie-offs with logic**

Replace the `assign sp_awvalid = 0` block with a small spill FSM:

- On write-in accept while FIFO is at `FIFO_HI` (e.g. `count >= FIFO_DEPTH-2`): instead of pushing into FIFO, route the beat onto the spill master. Allocate a monotonic spill addr `spill_wptr` mod `2^SPILL_BYTES_LOG2`.
- Drive `sp_awvalid/sp_awaddr/sp_awlen=0/sp_wvalid/sp_wdata/sp_wlast=1`.
- Track `spill_count` so reads know how many beats live in DDR4.
- Maintain `spill_addr_log[i]` table (BRAM) so read-serve can look up by `(offset_in_log)`.

Pseudocode:

```systemverilog
logic spill_in_progress;
logic [ADDR_W-1:0] spill_wptr;
logic [ADDR_W-1:0] spill_log_addr [int]; // sparse; replace with BRAM in synth

always_ff @(posedge clk) begin
    if (write_in_accept && count >= FIFO_HI) begin
        sp_awvalid <= 1; sp_awaddr <= spill_wptr; sp_awlen <= 0;
        sp_wvalid  <= 1; sp_wdata  <= wi_wdata; sp_wlast <= 1;
        spill_log_addr[wi_awaddr >> 6] <= spill_wptr;
        spill_wptr <= (spill_wptr + 64) & ((1 << SPILL_BYTES_LOG2) - 1);
    end else if (sp_awvalid && sp_awready && sp_wvalid && sp_wready) begin
        sp_awvalid <= 0; sp_wvalid <= 0;
    end
end
```

- [ ] **Step 2: Re-run TB**

```bash
vlog -sv stream_router.sv tb/tb_stream_router.sv && vsim -c -do 'run -all; quit' tb_stream_router 2>&1 | grep -E "PASS|FAIL"
```

Expected: both prior tests pass, `spill triggered` passes.

### Task 1.6: Add drain-from-DRAM test

**Files:**
- Modify: `tb/tb_stream_router.sv`

- [ ] **Step 1: Append**

```systemverilog
        // After spill, GPU pulls all FIFO_DEPTH+4 beats — last 4 must come from DRAM
        for (int i = 0; i < FIFO_DEPTH + 4; i++) begin
            read_beat(i * 64, d_out);
            check($sformatf("drain beat %0d", i), d_out[31:0] == (32'hBEEF_0000 | i));
        end
```

- [ ] **Step 2: Run TB, expect FAIL on the last 4 beats**

`FAIL: drain beat 16..19`.

### Task 1.7: Implement drain logic

**Files:**
- Modify: `stream_router.sv`

- [ ] **Step 1: Read-serve also checks DRAM map**

In the read-serve always_ff:
```
if (FIFO has matching addr at head) pop FIFO
else if (spill_log_addr.exists(rs_araddr >> 6)) issue spill master read, return data
else stall
```

For the test, the behavioural DDR `sp_mem` returns the data on read (add a master read channel mock).

- [ ] **Step 2: Re-run; all PASS**

### Task 1.8: Add backpressure test (FIFO + spill saturated)

**Files:**
- Modify: `tb/tb_stream_router.sv`

- [ ] **Step 1: Append**

```systemverilog
        // Saturate spill: drive enough writes that spill region wraps
        // Verify wi_awready deasserts during saturation
```

- [ ] **Step 2: Run, expect FAIL until backpressure logic exists**

### Task 1.9: Implement backpressure

**Files:**
- Modify: `stream_router.sv`

- [ ] Track `spill_in_use_count`; deassert `wi_awready/wi_wready` when both `count == FIFO_DEPTH` and `spill_in_use_count == (1 << SPILL_BYTES_LOG2) >> 6`.

### Task 1.10: Add underrun test (read past write watermark)

**Files:**
- Modify: `tb/tb_stream_router.sv`

- [ ] **Step 1: Read at an offset that has not been written. Expected: `rdata == 0`, with a status flag set.**

### Task 1.11: Implement underrun policy (default: zero + status bit)

**Files:**
- Modify: `stream_router.sv`

- [ ] Compare `rs_araddr` against `write_high_watermark`; if beyond, return zeros + set `error_status[UNDERRUN]`. Add an output port `error_status[7:0]` for the wrapper to wire to `DEBUG_REG`.

### Task 1.12: Final TB run, all green; clean up

**Files:** none

- [ ] **Step 1: Re-run all tests**

```bash
vlog -sv stream_router.sv tb/tb_stream_router.sv && vsim -c -do 'run -all; quit' tb_stream_router 2>&1 | grep -E "PASS|FAIL"
```

Expected: all PASS, no FAIL.

- [ ] **Step 2: Suggest commit (do not auto-commit per project policy)**

```
git add hardware_test_design/common/rv64/stream_router.sv \
        hardware_test_design/common/rv64/tb/tb_stream_router.sv
```

Tell user: "stream_router.sv ready; tests green. Ready to commit when you are."

---

## Phase 2 — `key_install_mailbox.sv` (TDD)

Small AXI4 slave on `cafu2ip_aximm0` BAR window 0. Stores 152 bytes of payload + a `msg_ready` output that pulses when the full 152 bytes have been written and `awvalid` has gone idle for 2 cycles. Rocket reads payload + clears `msg_ready` by writing 1 to a "consume" bit at BAR offset `0xFF0`.

### Task 2.1: TB skeleton + first test (write 152 B → msg_ready=1)

**Files:**
- Create: `hardware_test_design/common/rv64/tb/tb_key_install_mailbox.sv`

- [ ] **Step 1: Create TB**

The TB instantiates the DUT, drives an AXI write of 152 bytes (across 5 × 32-byte beats or 19 × 8-byte beats), waits 2 cycles, and asserts `msg_ready == 1`.

```systemverilog
`timescale 1ns/1ps
module tb_key_install_mailbox;
    logic clk = 0; always #2 clk = ~clk;
    logic rst_n = 0;

    logic        s_awvalid; logic s_awready; logic [11:0] s_awaddr; logic [7:0] s_awlen;
    logic        s_wvalid;  logic s_wready;  logic [63:0]  s_wdata;  logic [7:0] s_wstrb; logic s_wlast;
    logic        s_bvalid;  logic s_bready;  logic [1:0]   s_bresp;
    logic        s_arvalid; logic s_arready; logic [11:0] s_araddr;
    logic        s_rvalid;  logic s_rready;  logic [63:0]  s_rdata;  logic [1:0] s_rresp;

    logic        msg_ready;
    logic [63:0] msg_data [0:18]; // 152 B / 8

    int errors = 0;

    key_install_mailbox dut (.*);

    task automatic axi_write_8B(input [11:0] a, input [63:0] d);
        @(posedge clk);
        s_awvalid<=1; s_awaddr<=a; s_awlen<=0;
        s_wvalid<=1; s_wdata<=d; s_wstrb<=8'hFF; s_wlast<=1;
        wait(s_awready && s_wready);
        @(posedge clk); s_awvalid<=0; s_wvalid<=0;
        s_bready<=1; wait(s_bvalid); @(posedge clk); s_bready<=0;
    endtask

    task automatic check(string n, bit c);
        if (!c) begin $display("FAIL %s", n); errors++; end else $display("PASS %s", n);
    endtask

    initial begin
        s_awvalid=0; s_wvalid=0; s_bready=0; s_arvalid=0; s_rready=0;
        repeat (4) @(posedge clk); rst_n = 1;
        // write 19 × 8B
        for (int i=0;i<19;i++) axi_write_8B(i*8, 64'hAA00_0000_0000_0000 + i);
        repeat (4) @(posedge clk);
        check("msg_ready after 152 B", msg_ready == 1);
        if (errors==0) $display("ALL PASSED"); else $display("FAILED");
        $finish;
    end
endmodule
```

- [ ] **Step 2: Run, expect "module not found"**

### Task 2.2: Implement `key_install_mailbox.sv` minimally

**Files:**
- Create: `hardware_test_design/common/rv64/key_install_mailbox.sv`

- [ ] **Step 1: Create module**

```systemverilog
module key_install_mailbox (
    input  logic clk, input logic rst_n,
    // AXI4 slave (8-byte data, 12-bit addr — covers 4 KB window)
    input  logic        s_awvalid, output logic s_awready,
    input  logic [11:0] s_awaddr,
    input  logic [7:0]  s_awlen,
    input  logic        s_wvalid,  output logic s_wready,
    input  logic [63:0] s_wdata,
    input  logic [7:0]  s_wstrb,
    input  logic        s_wlast,
    output logic        s_bvalid,  input logic s_bready,
    output logic [1:0]  s_bresp,
    input  logic        s_arvalid, output logic s_arready,
    input  logic [11:0] s_araddr,
    output logic        s_rvalid,  input logic s_rready,
    output logic [63:0] s_rdata,
    output logic [1:0]  s_rresp,
    // Rocket-side
    output logic        msg_ready,            // pulses when 152 B written
    output logic [63:0] msg_data [0:18],      // 152 B = 19 × 8B
    input  logic        msg_consume           // Rocket writes 1 to clear
);
    logic [4:0]  word_idx;        // 0..18
    logic        all_written;
    logic [3:0]  idle_cnt;        // cycles awvalid has been low

    assign s_awready = !msg_ready;
    assign s_wready  = !msg_ready;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            for (int i=0;i<19;i++) msg_data[i] <= 0;
            word_idx <= 0; all_written <= 0; idle_cnt <= 0;
            msg_ready <= 0; s_bvalid <= 0; s_bresp <= 0;
        end else begin
            // accept write
            if (s_awvalid && s_awready && s_wvalid && s_wready) begin
                msg_data[s_awaddr[7:3]] <= s_wdata;
                if (s_awaddr[7:3] >= 18) all_written <= 1;
                s_bvalid <= 1; s_bresp <= 2'b00;
            end else if (s_bvalid && s_bready) begin
                s_bvalid <= 0;
            end
            // idle detector for "go quiet for 2 cycles"
            if (!s_awvalid) idle_cnt <= idle_cnt + 1; else idle_cnt <= 0;
            if (all_written && idle_cnt >= 2) begin
                msg_ready <= 1;
                all_written <= 0; idle_cnt <= 0;
            end
            if (msg_consume) begin
                msg_ready <= 0;
                word_idx  <= 0;
            end
        end
    end

    // Read path: status at offset 0xFF0..0xFFF — return msg_consumed mirror
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin s_arready<=0; s_rvalid<=0; s_rdata<=0; s_rresp<=0; end
        else begin
            if (s_arvalid && !s_rvalid) begin
                s_arready <= 1;
                if (s_araddr == 12'hFF0) s_rdata <= {63'b0, msg_ready};
                else                      s_rdata <= 64'h0;
                s_rvalid <= 1;
            end else begin s_arready <= 0; end
            if (s_rvalid && s_rready) s_rvalid <= 0;
        end
    end
endmodule
```

- [ ] **Step 2: Run TB, expect PASS**

### Task 2.3: Add partial-write test (only 100 B → msg_ready stays 0)

- [ ] Append test, run, confirm `msg_ready` stays 0 when only 12 of 19 words written.

### Task 2.4: Add consume test (Rocket clears, host can re-write)

- [ ] Append test: write full msg → msg_ready=1 → assert `msg_consume` for 1 cycle → msg_ready=0 → write next msg → msg_ready=1 again.

### Task 2.5: Add concurrent-write-stall test

- [ ] If `msg_ready=1` and host issues an AXI write, `s_awready` must stay 0 (host stalls).

### Task 2.6: All TB green; suggest commit

---

## Phase 3 — Rocket SoC integration (`rv64_cxl_top.sv`)

### Task 3.1: Read existing `rv64_cxl_top.sv` to identify edits

**Files:**
- Reference: `hardware_test_design/common/rv64/rv64_cxl_top.sv`

- [ ] **Step 1:** `grep -n "DMA\|dma_\|AVMM_MBOX\|mbox_\|TEE_CSR" hardware_test_design/common/rv64/rv64_cxl_top.sv` to enumerate touch sites.

- [ ] **Step 2:** Confirm MMIO map line 185-186 (`MMIO_BASE/END`) and identify the DMA register block.

### Task 3.2: Remove DMA register block from MMIO decoder

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_top.sv`

- [ ] **Step 1:** Delete the `DMA_BASE`-related case arms in the MMIO read/write FSM.

- [ ] **Step 2:** Delete the `fw_dma_*` outputs from the module port list (they connected to `p2p_dma_engine` which is being removed).

- [ ] **Step 3:** Compile-only sanity:

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64 && vlog -sv rv64_cxl_top.sv 2>&1 | tail -10
```

Expected: clean compile (or only errors about referenced packages — ignore those at this stage).

### Task 3.3: Remove AVMM mailbox port group + plumbing

- [ ] Delete `mbox_tx_*`, `mbox_rx_*` from the port list. Remove the AVMM mailbox FSM handler.

### Task 3.4: Add `key_install_mailbox` ports

- [ ] Add to port list:

```systemverilog
input  logic        kim_msg_ready,
input  logic [63:0] kim_msg_data [0:18],
output logic        kim_msg_consume,
```

- [ ] Drive `kim_msg_consume` from a Rocket MMIO write to a new TEE_CSR offset (e.g. `TEE_CSR_BASE + 0x50`).

- [ ] Make `kim_msg_data` readable by Rocket via TEE_CSR offsets `0x60..0x60+8*19=0x108` (one 64-bit word per offset).

### Task 3.5: Smoke compile

- [ ] Compile entire `rv64_cxl_top.sv` + dependencies. Resolve any port-mismatch errors.

---

## Phase 4 — `rv64_cxl_fpga_top.sv` integration

The biggest single edit. The current file has 2658 LOC and wires both slices and the `p2p_dma_engine`. We're removing roughly half its instantiations.

### Task 4.1: Identify all slice-1 references

- [ ] **Step 1:**

```bash
grep -nE "axistd1|axisth1|aximm1|mc2ip_1|emif1|emif_1\b" \
  hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv | wc -l
```

Expected: ~50-100 lines.

- [ ] **Step 2:** `grep -nE "p2p_dma_engine|p2p_reencrypt_pipe|bb_tag_store" hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv` — note instantiation lines.

### Task 4.2: Remove all slice-1 wiring and instances of p2p_dma_engine family

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`

- [ ] **Step 1:** Delete lines that mention `axistd1`, `axisth1`, `aximm1`, `mc2ip_1_*`. Delete the second EMIF instance and its ports (or comment them out behind a parameter — see spec §7).

- [ ] **Step 2:** Delete the `p2p_dma_engine`/`p2p_reencrypt_pipe`/`bb_tag_store` instances. Delete their connecting signals.

- [ ] **Step 3:** Compile. Expect errors about now-dangling signals; chase them down.

### Task 4.3: Wire up `stream_router` between `hdm_bb_interceptor` and EMIF + `cafu2ip_aximm0`

- [ ] **Step 1:** Instantiate `stream_router` with the parameters from the spec (FIFO_DEPTH default 256, SPILL_BYTES_LOG2 default 22).

- [ ] **Step 2:** Replace `hdm_bb_interceptor`'s downstream master tie-off (currently goes to EMIF AXI slave) with `stream_router.write_in`.

- [ ] **Step 3:** Wire `stream_router.spill_*` to the EMIF[0] AXI slave.

- [ ] **Step 4:** Decode `cafu2ip_aximm0` reads:
  - `addr ∈ [0x0000, 0x0FFF]` → `key_install_mailbox` (handles both writes and status reads)
  - `addr == 0x1000` → DEBUG_REG read
  - `addr ∈ [0x2000, +OUT_BAR_SIZE)` → `stream_router.read_serve`
  - others → return zeros + slverr

### Task 4.4: Add `key_install_mailbox` instance

- [ ] Wire its slave port to the appropriate slice of `cafu2ip_aximm0` decode. Wire `msg_ready/msg_data/msg_consume` into the new ports on `rv64_cxl_top`.

### Task 4.5: Update top-level port list

- [ ] Remove `mem_*[1]` if dropping the second EMIF (per spec §7); else keep for now.

- [ ] Remove `axistd1/axisth1/aximm1` references since they don't exist on the 1-slice IP.

### Task 4.6: Run elaboration to convergence

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design && \
quartus_syn --read_settings_files=on --quick_elab cxltyp2_ed -c cxltyp2_ed 2>&1 | tail -40
```

Expected: no errors. If errors persist, fix and re-run.

---

## Phase 5 — Tiny `hdm_bb_interceptor` change

### Task 5.1: Add port handoff to `stream_router`

**Files:**
- Modify: `hardware_test_design/common/rv64/hdm_bb_interceptor.sv`

- [ ] **Step 1:** Identify the existing downstream AXI master block (currently drives EMIF). Rename or alias the ports to `to_router_*`.

- [ ] **Step 2:** Re-run the existing TB for `hdm_bb_interceptor` (if any) and confirm regression-clean.

---

## Phase 6 — Firmware rewrite

### Task 6.1: Create `firmware/install_key.h`

**Files:**
- Create: `firmware/install_key.h`

- [ ] Body:

```c
#ifndef INSTALL_KEY_H
#define INSTALL_KEY_H
#include <stdint.h>

// Build-time install key. PRODUCTION MUST replace this with a fuse-derived value.
static const uint8_t INSTALL_KEY[32] = {
    0xDE, 0xAD, 0xBE, 0xEF, 0xCA, 0xFE, 0xBA, 0xBE,
    0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
    0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF
};
#endif
```

### Task 6.2: Update `firmware/Makefile`

**Files:**
- Modify: `firmware/Makefile`

- [ ] **Step 1:** Ensure `boot_stub.c` includes `install_key.h` indirectly — `Makefile` doesn't need a special rule (header is included via `#include`). But add a host-test target:

```make
HOST_CC = gcc
HOST_CFLAGS = -O2 -Wall -fsanitize=undefined,address -DTEST_MODE
test_hmac: test/test_hmac_verify.c boot_stub_test_helpers.c
	$(HOST_CC) $(HOST_CFLAGS) -o $@ $^
```

Where `boot_stub_test_helpers.c` is a host-build extract of the HMAC verify routines (split out so target builds don't grow).

### Task 6.3: Write `firmware/test/test_hmac_verify.c`

**Files:**
- Create: `firmware/test/test_hmac_verify.c`

- [ ] Implement RFC 4231 HMAC-SHA256 known-answer tests + a single-bit-flip rejection test. Use SHA256 from a small known C reference (e.g., the public-domain "tiny SHA256" included in firmware).

- [ ] **Step 2:**

```bash
cd /home/5iri/ia780i_type2_vortex/firmware && make test_hmac && ./test_hmac
```

Expected: `OK: all HMAC vectors pass`.

### Task 6.4: Rewrite `firmware/boot_stub.c`

**Files:**
- Modify: `firmware/boot_stub.c` (replace contents)

- [ ] **Step 1:** New file outline (~120 LOC):

```c
// boot_stub.c — host-RC variant, ~120 LOC
//
// Polls key_install_mailbox; HMAC-verify; install K1/K2/salt/bb cfg;
// drop fence; PMP-lock; halt.

#include <stdint.h>
#include "install_key.h"

#define TEE_CSR_BASE 0x47FFF0000ULL
#define TEE_KEY(i)    (*(volatile uint32_t *)(TEE_CSR_BASE + (i)*4))
#define TEE_TRIGGER   (*(volatile uint32_t *)(TEE_CSR_BASE + 0x20))
#define TEE_STATUS    (*(volatile uint32_t *)(TEE_CSR_BASE + 0x24))
#define TEE_SALT(i)   (*(volatile uint32_t *)(TEE_CSR_BASE + 0x28 + (i)*4))
#define TEE_MEM_FENCE (*(volatile uint32_t *)(TEE_CSR_BASE + 0x48))
#define KIM_MSG(i)    (*(volatile uint64_t *)(TEE_CSR_BASE + 0x60 + (i)*8))
#define KIM_READY     (*(volatile uint32_t *)(TEE_CSR_BASE + 0x4C))
#define KIM_CONSUME   (*(volatile uint32_t *)(TEE_CSR_BASE + 0x50))
#define DEBUG_REG     (*(volatile uint32_t *)(TEE_CSR_BASE + 0x30))
#define BB_BASE_ADDR  (*(volatile uint64_t *)(TEE_CSR_BASE + 0x80))
#define BB_SIZE_LOG2  (*(volatile uint32_t *)(TEE_CSR_BASE + 0x88))

static uint64_t last_seq = 0;

void hmac_sha256(const uint8_t *key, size_t klen,
                 const uint8_t *msg, size_t mlen, uint8_t out[32]);

static int constant_time_eq(const uint8_t *a, const uint8_t *b, size_t n) {
    uint8_t r = 0; for (size_t i=0;i<n;i++) r |= a[i] ^ b[i]; return r == 0;
}

void main(void) {
    DEBUG_REG = 0x02; // STATUS_HOST_CFG_WAIT
    while (!(KIM_READY & 1)) ;

    // Read 152 B (19 × 8B) from mailbox
    uint64_t buf[19];
    for (int i=0;i<19;i++) buf[i] = KIM_MSG(i);

    // HMAC over offsets 32..152 (i.e., buf[4..18] = 120 bytes)
    uint8_t expected[32]; uint8_t actual[32];
    hmac_sha256(INSTALL_KEY, 32, (uint8_t*)&buf[4], 120, expected);
    for (int i=0;i<4;i++) ((uint64_t*)actual)[i] = buf[i];

    if (!constant_time_eq(actual, expected, 32)) {
        DEBUG_REG = 0xFF; goto halt;
    }

    uint64_t seq = buf[4];
    if (seq <= last_seq) { DEBUG_REG = 0xFF; goto halt; }
    last_seq = seq;

    // Install K1
    uint32_t *k1 = (uint32_t*)&buf[5];   // bytes 40..71
    for (int i=0;i<8;i++) TEE_KEY(i) = k1[i];

    // Salt
    uint32_t *salt = (uint32_t*)&buf[13]; // bytes 104..135
    for (int i=0;i<8;i++) TEE_SALT(i) = salt[i];

    // bb cfg
    BB_BASE_ADDR = buf[17];
    BB_SIZE_LOG2 = (uint32_t)buf[18];

    // K2 install: either HKDF or verbatim
    uint32_t flags = (uint32_t)(buf[18] >> 32);
    if (flags & 1) {
        // USE_HKDF: trigger HW
        TEE_TRIGGER = 1;
        while (!(TEE_STATUS & 1)) ;
    } else {
        // verbatim K2
        uint32_t *k2 = (uint32_t*)&buf[9]; // bytes 72..103
        // (need separate K2 reg block; if only one key reg, skip this branch)
        // For simplicity in v1, require USE_HKDF=1.
        DEBUG_REG = 0xFF; goto halt;
    }

    // Drop fence
    TEE_MEM_FENCE = 0;

    // PMP-lock TEE_CSR + KIM region
    pmp_lockdown();

    // Acknowledge
    KIM_CONSUME = 1;
    DEBUG_REG = 0x0B; // STATUS_RUNNING

halt:
    while (1) asm volatile("wfi");
}
```

Plus `start.S` unchanged, plus `hmac_sha256` + `pmp_lockdown` helpers (split into separate `.c` files for testability).

- [ ] **Step 2:** Build:

```bash
cd /home/5iri/ia780i_type2_vortex/firmware && make
```

Expected: `boot_stub.elf`, `boot_stub.hex` rebuilt, `boot_stub.hex` line count ≤ 257 (target 4 KB ROM still fits).

- [ ] **Step 3:** Copy hex into the RTL location:

```bash
cp /home/5iri/ia780i_type2_vortex/firmware/boot_stub.hex \
   /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64/boot_stub.hex
```

### Task 6.5: Run host HMAC tests

```bash
cd /home/5iri/ia780i_type2_vortex/firmware && make test_hmac && ./test_hmac
```

Expected: `OK`.

---

## Phase 7 — Delete obsolete RTL

### Task 7.1: Confirm no references

```bash
grep -rEn "p2p_dma_engine|p2p_reencrypt_pipe|bb_tag_store" \
  /home/5iri/ia780i_type2_vortex/hardware_test_design/ \
  | grep -v "\.qsf\|\.qpf\|generation_previous"
```

Expected: zero hits in `.sv` files (all refs removed in Phases 4/5). If hits remain, fix Phase 4.

### Task 7.2: Delete the files

```bash
rm /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64/p2p_dma_engine.sv
rm /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64/p2p_reencrypt_pipe.sv
rm /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64/bb_tag_store.sv
```

### Task 7.3: Update QSF if file lists are explicit

```bash
grep -nE "p2p_dma_engine|p2p_reencrypt_pipe|bb_tag_store" \
  /home/5iri/ia780i_type2_vortex/hardware_test_design/cxltyp2_ed.qsf
```

If hits, remove those `set_global_assignment -name SYSTEMVERILOG_FILE` lines. Re-run elaboration.

---

## Phase 8 — Co-simulation TB

### Task 8.1: Create `tb_full_path.sv`

**Files:**
- Create: `hardware_test_design/common/rv64/tb/tb_full_path.sv`

- [ ] Drives:
  1. AXI master at `cafu2ip_aximm0` writes a known install msg to mailbox; wait for Rocket to install (or force `keys_valid=1` directly to skip Rocket boot).
  2. CXL.mem write BFM streams 64 KB of K1-cipher data → `hdm_bb_interceptor` → `stream_router`.
  3. AXI master at `cafu2ip_aximm0` read-side issues MRds against OUT_BAR window.
  4. Reverse-decrypt with K2; compare against original plaintext.

- [ ] Pass criterion: byte-exact match + `spill_writes==0` when rates match.

### Task 8.2: Run + iterate until green

```bash
qsys-generate intel_rtile_cxl_top_cxltyp2_ed.ip --simulation=VERILOG ...
vlog -sv tb/tb_full_path.sv stream_router.sv key_install_mailbox.sv hdm_bb_interceptor.sv aes_gcm_256.sv ...
vsim -c -do 'run -all; quit' tb_full_path
```

---

## Phase 9 — Quartus full compile

### Task 9.1: Run full flow

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design && \
quartus_sh --flow compile cxltyp2_ed > /home/5iri/ia780i_type2_vortex/quartus_redesign.log 2>&1 &
```

Watch `quartus_redesign.log` with a Monitor:
```
tail -F quartus_redesign.log | grep --line-buffered -E "Run task:|Error|Quartus.*successful|Elapsed time"
```

Expected: synthesis ~30 min, fitter ~45 min, assembler ~5 min. Output `output_files/cxltyp2_ed.sof` exists.

### Task 9.2: Verify SOF + reports

```bash
ls -la /home/5iri/ia780i_type2_vortex/hardware_test_design/output_files/cxltyp2_ed.sof
grep "Device" /home/5iri/ia780i_type2_vortex/hardware_test_design/output_files/cxltyp2_ed.fit.summary | head -1
grep "VID Operation Mode" /home/5iri/ia780i_type2_vortex/hardware_test_design/output_files/cxltyp2_ed.asm.rpt
grep "PMBus device 0 slave address" /home/5iri/ia780i_type2_vortex/hardware_test_design/output_files/cxltyp2_ed.asm.rpt
```

Expected:
- `Device : AGIB027R29A1E2VR2`
- `VID Operation Mode = PMBUS Master`
- `PMBus device 0 slave address = 47`

---

## Phase 10 — Lab bring-up gates (G1–G5 from spec §6.4)

Each gate gets a `.sof` and a recorded test outcome. These tasks are lab-side and require physical access; document but defer execution to the user.

### Task 10.1 (G1): Link bring-up

- [ ] Build with `BRINGUP_MODE` defined in `firmware/Makefile`. Generate `.sof`. Program FPGA via JTAG. Confirm:
  - Host PCIe enumeration sees the FPGA BAR
  - `lspci -vv` shows the CXL Type-2 capability
  - JTAG SignalTap shows `cxl_warm_rst_n=1` and `mc2ip_0_sr_status.cal_success=1`

### Task 10.2 (G2): Mailbox

- [ ] Production firmware build (`BRINGUP_MODE` undefined). Host writes a valid install msg → `cat /sys/.../resource1` (or equivalent) read of `BAR + 0x1000` → `DEBUG_REG[7:0] == 0x06` (KEYS_INSTALLED). Bad HMAC → `0xFF`.

### Task 10.3 (G3): Re-encrypt loop

- [ ] Host writes K1-cipher to CXL.mem; host reads back via the existing TD-side read path (still through `hdm_bb_interceptor`); plaintext is recovered. Validates the `K1↔K2` core unchanged.

### Task 10.4 (G4): GPU pull

- [ ] Sample app:

```c
int fd = open("/dev/mem", O_RDWR);
void *bar = mmap(NULL, OUT_BAR_SIZE, PROT_READ, MAP_SHARED, fd, FPGA_BAR_PHYS + 0x2000);
cudaMemcpyAsync(gpu_dst, bar, N, cudaMemcpyHostToDevice, stream);
cudaStreamSynchronize(stream);
// GPU kernel decrypts with K2; compares against original plaintext
```

### Task 10.5 (G5): Rate mismatch

- [ ] Throttle the GPU consumer; observe `DEBUG_REG[23:16]` (`spill_in_use_pct`) rise + fall. Record traces.

---

## Self-Review

Spec coverage check:
- §1 Goals — covered: host orchestrates (Phase 6), inline re-encrypt preserved (Phase 5), DRAM as spillover (Phases 1, 4), keys not in DRAM (Phase 2), smaller FPGA (Phases 4, 7).
- §2 Architecture — covered by Phases 1–4.
- §3 Components — every NEW/MODIFIED/DELETED file has a Task.
- §3.5 BAR layout — Task 4.3.
- §3.6 Install msg format — Task 6.4 (firmware reads exact offsets).
- §4 Data flow — exercised by Phase 8 co-sim.
- §5 Error handling — partially covered (HMAC verify in Task 6.4, underrun in Task 1.10–1.11). **Gap:** WDT, ECC poisoning, and crypto-error-forces-keys-invalid are not yet implemented as separate tasks. Adding **Task 5.2** below.
- §6 Testing — Phases 1, 2, 6, 8 cover unit + cosim; Phase 10 covers G1–G5.

### Task 5.2: Defensive error-handling polish (added during self-review)

**Files:**
- Modify: `hardware_test_design/common/rv64/hdm_bb_interceptor.sv` (or wrapper) — on `crypto_error`, force `keys_valid=0` to fail safe.
- Modify: `hardware_test_design/common/rv64/rv64_cxl_top.sv` — add a watchdog timer fed by Rocket; expire raises `wdt_expired` and clears `keys_valid`.
- Modify: `stream_router.sv` — propagate EMIF ECC poison bit into `error_status[2]`; serve poisoned reads with `RRESP=2'b10` (slverr).

- [ ] Add three small tasks (one per file) following the same TDD pattern. Each ~30 min.

Type-consistency check:
- `msg_ready` / `msg_consume` / `msg_data[0:18]` — same names in TB (Task 2.1), module (2.2), Rocket SoC (3.4), firmware (6.4). ✓
- `bb_base_addr_cfg` / `bb_size_log2_cfg` — match existing names in `hdm_bb_interceptor.sv`. ✓
- BAR offsets — `0x0000`, `0x0FF0`, `0x1000`, `0x2000` consistent across spec §3.5, Task 4.3, Task 6.4. ✓

Placeholder check: no "TBD/TODO" left after Phase-7 sweep cleans up the second EMIF question (which spec §7 explicitly flags as a parameter, not a placeholder).

---

## Execution

Plan saved to `docs/superpowers/plans/2026-04-30-host-rc-cxl-tee.md` (uncommitted, per project policy).

Two execution options:

1. **Subagent-Driven (recommended)** — I dispatch a fresh subagent per task, review between tasks, fast iteration.

2. **Inline Execution** — I execute tasks in this session using executing-plans, batch with checkpoints for review.

Which approach?
