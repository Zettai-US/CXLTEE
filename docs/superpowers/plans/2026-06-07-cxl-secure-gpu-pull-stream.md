# CXL Secure GPU Pull Stream Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build the approved no-DDR CXL stream path: TD writes to a CXL.mem ingress stream, FPGA re-encrypts internally, and GPU pulls from an FPGA read aperture.

**Architecture:** Implement this incrementally. First make the CXL.io BAR read aperture real and testable with a fixed-pattern/fifo-capable pull-window module. Then replace the boot-safe HDM DECERR-only path with a write-only stream ingress feeding the pull FIFO. Finally insert the K1-to-K2 crypto stage and keep DDR/EMIF out of the stream path.

**Tech Stack:** SystemVerilog RTL, Intel R-Tile CXL Type-2 wrapper, Avalon-MM BAR path, AXI4 HDM path, Verilator testbenches, Python structural checks, Quartus project-open/analysis where licensing permits.

---

## File Map

- Create `hardware_test_design/common/rv64/cxl_gpu_pull_window.sv`: CXL.io/Avalon-MM read-window primitive with fixed-pattern mode, FIFO-backed stream mode, credits, fill counters, sticky errors, and reset.
- Create `hardware_test_design/common/rv64/tb/tb_cxl_gpu_pull_window.sv`: Verilator self-checking unit test for the pull window.
- Modify `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`: split wrapper CAFU AVMM responses from final R-Tile responses; mux key mailbox, pull window, and wrapper responses by BAR address.
- Modify `hardware_test_design/cxltyp2_ed.qsf`: add the new pull-window RTL file.
- Modify `scripts/check_cxl_bootsafe_topology.py`: keep boot-safety checks while allowing the new CXL.io pull-window mux and requiring the key mailbox/pull window to drive final CAFU AVMM responses.
- Later create `hardware_test_design/common/rv64/hdm_stream_ingress.sv`: write-only HDM AXI ingress that backpressures writes and rejects reads.
- Later create `hardware_test_design/common/rv64/tb/tb_hdm_stream_ingress.sv`: tests for write ordering, read rejection, key-valid gating, and FIFO-full backpressure.
- Later adapt `hdm_bb_interceptor.sv` or create `hdm_crypto_stream_ingress.sv`: K1 decrypt to K2 encrypt stream stage.

## Task 1: BAR Pull Window Primitive

**Files:**
- Create: `hardware_test_design/common/rv64/cxl_gpu_pull_window.sv`
- Create: `hardware_test_design/common/rv64/tb/tb_cxl_gpu_pull_window.sv`

- [ ] **Step 1: Write the failing test**

Create a testbench that expects:

- default fixed-pattern reads return `PATTERN_BASE ^ {addr, 3'b000}`
- control reads expose credits/fill/errors
- FIFO mode consumes queued stream data on pull-window reads
- FIFO empty in stream mode returns zero and sets underrun
- FIFO full deasserts `stream_ready`
- write-1-clear clears error bits

Run:

```bash
cd hardware_test_design/common/rv64
verilator --binary -sv tb/tb_cxl_gpu_pull_window.sv cxl_gpu_pull_window.sv --top-module tb_cxl_gpu_pull_window -o sim_cxl_gpu_pull_window
```

Expected before implementation:

```text
%Error: Cannot find file containing module: cxl_gpu_pull_window
```

- [ ] **Step 2: Implement `cxl_gpu_pull_window.sv`**

Interface:

```systemverilog
module cxl_gpu_pull_window #(
    parameter int ADDR_W = 22,
    parameter int FIFO_DEPTH = 64,
    parameter logic [63:0] PATTERN_BASE = 64'hC0DE_7801_0000_0000
) (
    input  logic        clk,
    input  logic        rst_n,
    input  logic [ADDR_W-1:0] avmm_address,
    input  logic        avmm_write,
    input  logic        avmm_read,
    input  logic [63:0] avmm_writedata,
    input  logic [7:0]  avmm_byteenable,
    output logic        avmm_waitrequest,
    output logic [63:0] avmm_readdata,
    output logic        avmm_readdatavalid,
    input  logic        stream_valid,
    output logic        stream_ready,
    input  logic [63:0] stream_data,
    output logic [31:0] fifo_credits,
    output logic [31:0] fifo_fill,
    output logic [7:0]  error_status
);
```

Register map:

```text
0x000 STREAM_CREDITS
0x008 FIFO_FILL
0x010 CONTROL bit0 pattern_mode
0x018 ERROR_STATUS, write-1-clear
0x020 RESET, write bit0 to clear FIFO/counters/errors
0x100..0xfff PULL_DATA_WINDOW
```

- [ ] **Step 3: Run the pull-window test**

Run:

```bash
cd hardware_test_design/common/rv64
verilator --binary -sv tb/tb_cxl_gpu_pull_window.sv cxl_gpu_pull_window.sv --top-module tb_cxl_gpu_pull_window -o sim_cxl_gpu_pull_window
./obj_dir/sim_cxl_gpu_pull_window
```

Expected:

```text
ALL cxl_gpu_pull_window TESTS PASSED
```

## Task 2: CXL.io BAR Response Mux

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`
- Modify: `hardware_test_design/cxltyp2_ed.qsf`
- Modify: `scripts/check_cxl_bootsafe_topology.py`

- [ ] **Step 1: Write the structural check first**

Extend `scripts/check_cxl_bootsafe_topology.py` to require:

- wrapper CAFU AVMM response ports connect to `wrapper_cafu2ip_avmm_*`
- final `cafu2ip_avmm_*` is assigned by a top-level mux
- `u_key_install_mbox` is selected at BAR page `0x000`
- `u_gpu_pull_window` is selected at BAR page `0x001`
- QSF includes `./common/rv64/cxl_gpu_pull_window.sv`

Run:

```bash
python3 scripts/check_cxl_bootsafe_topology.py
```

Expected before RTL edit:

```text
FAIL: wrapper cafu2ip_avmm_waitrequest must connect to wrapper_cafu2ip_avmm_waitrequest
FAIL: missing u_gpu_pull_window
```

- [ ] **Step 2: Implement the mux**

Top-level address map:

```text
ip2cafu_avmm_address[21:12] == 12'h000 -> key_install_mailbox
ip2cafu_avmm_address[21:12] == 12'h001 -> cxl_gpu_pull_window
otherwise                              -> ed_top_wrapper_typ2 CAFU response
```

Final response behavior:

```systemverilog
assign cafu2ip_avmm_waitrequest =
    cafu_bar_key_hit  ? kim_avmm_waitrequest :
    cafu_bar_pull_hit ? pull_avmm_waitrequest :
                        wrapper_cafu2ip_avmm_waitrequest;
assign cafu2ip_avmm_readdata =
    cafu_bar_key_hit  ? kim_avmm_readdata :
    cafu_bar_pull_hit ? pull_avmm_readdata :
                        wrapper_cafu2ip_avmm_readdata;
assign cafu2ip_avmm_readdatavalid =
    cafu_bar_key_hit  ? kim_avmm_readdatavalid :
    cafu_bar_pull_hit ? pull_avmm_readdatavalid :
                        wrapper_cafu2ip_avmm_readdatavalid;
```

Only pass `avmm_write/read` to the selected custom slave. Wrapper still sees all
non-custom accesses.

- [ ] **Step 3: Add QSF source**

Add:

```tcl
set_global_assignment -name SYSTEMVERILOG_FILE ./common/rv64/cxl_gpu_pull_window.sv
```

- [ ] **Step 4: Run checks**

Run:

```bash
python3 scripts/check_cxl_bootsafe_topology.py
python3 -m py_compile scripts/check_cxl_bootsafe_topology.py
git diff --check -- hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv hardware_test_design/cxltyp2_ed.qsf scripts/check_cxl_bootsafe_topology.py
```

Expected:

```text
CXL boot-safe topology checks passed
```

## Task 3: No-DDR Stream FIFO at HDM Boundary

**Files:**
- Create: `hardware_test_design/common/rv64/hdm_stream_ingress.sv`
- Create: `hardware_test_design/common/rv64/tb/tb_hdm_stream_ingress.sv`
- Modify: `hardware_test_design/cxltyp2_ed.qsf`

- [ ] **Step 1: Write the failing ingress test**

Test behaviors:

- reads return DECERR/SLVERR and do not affect FIFO
- writes before `keys_valid` are rejected or backpressured
- in-order writes produce stream beats
- FIFO full deasserts write readiness
- reset clears pending state

- [ ] **Step 2: Implement write-only ingress**

Use AXI write address/data lockstep initially, matching the existing
`stream_router.sv` simplification, then expose `stream_valid/ready/data`.

- [ ] **Step 3: Verify with Verilator**

Run the ingress TB and lint the module.

## Task 4: Top-Level HDM Path Replacement

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`
- Modify: `scripts/check_cxl_bootsafe_topology.py`

- [ ] **Step 1: Extend structural check**

Require HDM0 to connect to `hdm_stream_ingress` instead of `u_hdm0_error`.
Require HDM1 to remain DECERR/tied off.

- [ ] **Step 2: Wire HDM0 writes to ingress**

Connect R-Tile HDM0 AXI write channels to `hdm_stream_ingress`, and connect the
ingress stream to `cxl_gpu_pull_window.stream_*`.

- [ ] **Step 3: Verify no DDR stream path exists**

Check that no stream path connects to EMIF/DDR spill and HDM1 remains safe.

## Task 5: Crypto Stage

**Files:**
- Modify or create: `hardware_test_design/common/rv64/hdm_crypto_stream_ingress.sv`
- Create: `hardware_test_design/common/rv64/tb/tb_hdm_crypto_stream_ingress.sv`
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`

- [ ] **Step 1: Write known-answer crypto test**

Use deterministic K1/K2/IV test vectors and verify output ciphertext differs
from K1 input and matches expected K2 ciphertext.

- [ ] **Step 2: Insert K1-to-K2 path**

Reuse `aes_gcm_256` blocks and `key_sync` outputs. Keep plaintext internal.

- [ ] **Step 3: Verify auth failure handling**

Bad tag stops stream output and sets `crypto_error`.

## Task 6: Runtime Skeleton

**Files:**
- Create: `software/fpga_secure_memcpy/fpga_secure_memcpy.c`
- Create: `software/fpga_secure_memcpy/fpga_secure_memcpy.h`

- [ ] **Step 1: Implement register definitions**

Define offsets matching Task 1/2.

- [ ] **Step 2: Implement credit loop**

Poll credits, perform non-temporal/WC copy hook, fence, ring producer doorbell,
and schedule GPU pull through a provided callback.

- [ ] **Step 3: Add a smoke-test mode**

Read fixed pattern from the pull window and verify values before enabling
crypto mode.

## Verification Gate

Before claiming implementation complete:

```bash
python3 scripts/check_cxl_bootsafe_topology.py
python3 -m py_compile scripts/check_cxl_bootsafe_topology.py
cd hardware_test_design/common/rv64
verilator --binary -sv tb/tb_cxl_gpu_pull_window.sv cxl_gpu_pull_window.sv --top-module tb_cxl_gpu_pull_window -o sim_cxl_gpu_pull_window
./obj_dir/sim_cxl_gpu_pull_window
```

If Quartus is licensed:

```bash
cd hardware_test_design
quartus_sh --tcl_eval project_open cxltyp2_ed
quartus_syn cxltyp2_ed
```
