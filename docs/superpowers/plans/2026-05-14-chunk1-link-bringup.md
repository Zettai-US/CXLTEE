# Chunk 1: Link Bring-Up Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Restore `rv64_cxl_fpga_top` to a working CXL Type 2 memory expander state by re-instantiating Intel's `ed_top_wrapper_typ2` between the R-Tile IP and the user logic, so that the host's `lspci` enumerates the device.

**Architecture:** Vortex previously removed the Intel-provided `ed_top_wrapper_typ2` and replaced its ~80 driving outputs to the R-Tile with hand-coded constants — half stuck "0" — breaking PCIe link training and CXL DVSEC enumeration. This chunk re-instantiates the wrapper, lets it own the R-Tile config / credit-init / DVSEC drives and the user-master AXI path (`cafu2ip_aximm0_*`), and disconnects RocketChip from that path (Rocket is key-authority, not data-master, in the final TEE architecture). HDM data path goes straight R-Tile ↔ EMIF for now; crypto insertion is deferred to Chunk 2.

**Tech Stack:** Quartus Prime 25.1.0 Pro Edition, Intel Agilex 7 `AGIB023R18A1E2VR0`, Intel R-Tile CXL Type 2 IP, SystemVerilog. Working reference design: `/home/5iri/firesim_qts/relelase/qsys/rv64/cxltyp2_ed.sv:2587` (the canonical `ed_top_wrapper_typ2_inst`).

---

## File Structure

**Files modified by this plan:**
- `hardware_test_design/cxltyp2_ed.qsf` — re-enable two removed source files.
- `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv` — add wrapper instance, rewire R-Tile inputs, sever RocketChip's AXI master to R-Tile, plumb HDM path to EMIF.

**Files read but not modified:**
- `hardware_test_design/ed_top_wrapper_typ2.sv` (2920 lines) — the wrapper.
- `hardware_test_design/common/afu/afu_top.sv` — the AFU sub-module the wrapper instantiates.
- `hardware_test_design/common/afu/axi_mc_arbiter.sv` — supporting AFU module.
- `/home/5iri/firesim_qts/relelase/qsys/rv64/cxltyp2_ed.sv` — canonical wrapper-and-R-Tile instantiation template.

**No new files are created in this chunk.** Crypto-pipe RTL is Chunk 2.

---

## Verification Strategy

This is FPGA RTL, not software — there is no unit-test framework. Verification happens at three levels:

1. **Syntax / elaboration:** `quartus_sh --tcl_eval "project_open cxltyp2_ed; project_close"` re-loads the QSF and checks for parse errors. Fast (~10 s).
2. **Synthesis:** `quartus_syn cxltyp2_ed` runs the analysis & synthesis stages. ~10–15 min. Catches missing signals, multi-driver errors, undeclared module references.
3. **Full compile + flash + lspci:** `quartus_sh --flow compile cxltyp2_ed`. ~1.5 h. Produces SOF. Then flash + `lspci -d 8086:3547` on host.

Commit after each task. Compile only after RTL changes are complete (Task 5). Flash only after compile passes (Task 6).

---

## Task 1: Re-enable `afu_top.sv` and `axi_mc_arbiter.sv` in the QSF

**Why:** `ed_top_wrapper_typ2` instantiates `afu_top` (and `afu_top` instantiates `axi_mc_arbiter`). Both files exist on disk but were removed from the QSF source list. Without them, Task 4 will fail synthesis with "unknown module afu_top".

**Files:**
- Modify: `hardware_test_design/cxltyp2_ed.qsf`

- [ ] **Step 1.1: Find the current location of removed-AFU comments**

Run:
```bash
grep -n "afu_top.sv and axi_mc_arbiter.sv removed" /home/5iri/ia780i_type2_vortex/hardware_test_design/cxltyp2_ed.qsf
```
Expected: one line, around line 270–285.

- [ ] **Step 1.2: Replace the "removed" comment with the actual source assignments**

In `hardware_test_design/cxltyp2_ed.qsf`, find this block:
```
# afu_top.sv and axi_mc_arbiter.sv removed (Vortex GPU AFU, not used by RocketChip)
```
(There may be neighboring `set_global_assignment` lines for nearby SV files.)

Replace with:
```
# AFU files re-enabled for ed_top_wrapper_typ2 (Chunk 1 of TEE bring-up).
# Even though RocketChip doesn't act as the AFU, the wrapper instantiates afu_top
# internally to own the R-Tile's user-master AXI path (cafu2ip_aximm0_*).
set_global_assignment -name SYSTEMVERILOG_FILE ./common/afu/afu_top.sv
set_global_assignment -name SYSTEMVERILOG_FILE ./common/afu/axi_mc_arbiter.sv
```

- [ ] **Step 1.3: Verify QSF still parses**

Run:
```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design
/opt/altera_pro/25.1/quartus/bin/quartus_sh --tcl_eval "project_open cxltyp2_ed; project_close"
```
Expected output ends with: `Info: Quartus Prime Shell was successful. 0 errors`.

If any `Error (12161)` about missing search-path for Vortex GPU files appears (afu_top may depend on Vortex packages that were also removed), STOP and flag — Task 1 must complete before Task 4. Inspect `afu_top.sv` imports and add any required SEARCH_PATH lines back to the QSF. Likely candidates from prior QSF backups: `./common/rv64/vortex/`, `./common/rv64/vortex/cache/`, `./common/rv64/vortex/core/`, etc. — **but only add SEARCH_PATH entries that `afu_top.sv` and `axi_mc_arbiter.sv` actually need**, not all of them.

- [ ] **Step 1.4: Commit**

```bash
cd /home/5iri/ia780i_type2_vortex
git add hardware_test_design/cxltyp2_ed.qsf
git commit -m "$(cat <<'EOF'
qsf: re-enable afu_top.sv and axi_mc_arbiter.sv for ed_top_wrapper_typ2

Chunk 1 of TEE bring-up. The wrapper instantiates afu_top internally
to own the R-Tile's user-master AXI path; vortex's prior removal of
the wrapper made these sources look unused, but they are required
once the wrapper is reinstated.

Co-Authored-By: Claude Opus 4.7 (1M context) <noreply@anthropic.com>
EOF
)"
```

---

## Task 2: Read and document the canonical wrapper port wiring

**Why:** Task 4 wires `ed_top_wrapper_typ2_inst` with ~80 R-Tile-side connections plus user-side AVMM/CSR interfaces. The wrapper has 600+ ports total. The only reliable source of truth for which signal maps where is firesim_qts's working `cxltyp2_ed.sv:2587`. This task produces a working reference doc so Task 4 can be done correctly the first time.

**Files:**
- Read: `/home/5iri/firesim_qts/relelase/qsys/rv64/cxltyp2_ed.sv:2587` onward (the 583-line `ed_top_wrapper_typ2_inst` block)
- Read: `/home/5iri/ia780i_type2_vortex/hardware_test_design/ed_top_wrapper_typ2.sv:38` onward (module declaration)
- Create (notes, not committed): mental model or scratch notes — no file output needed.

- [ ] **Step 2.1: Dump the firesim_qts wrapper instantiation block**

Run:
```bash
awk '/ed_top_wrapper_typ2 ed_top_wrapper_typ2_inst/,/^[[:space:]]*\)[[:space:]]*;[[:space:]]*$/' /home/5iri/firesim_qts/relelase/qsys/rv64/cxltyp2_ed.sv > /tmp/wrapper_inst_canonical.txt
wc -l /tmp/wrapper_inst_canonical.txt
```
Expected: 583 lines.

- [ ] **Step 2.2: Identify the categories of signals**

Group the 583 lines by category (use grep on `/tmp/wrapper_inst_canonical.txt`). You should find:

- **Clocks/resets in:** `.ip2hdm_clk`, `.ip2cafu_avmm_clk`, `.ip2csr_avmm_clk`, `.ip2hdm_reset_n`, `.ip2cafu_avmm_rstn`, `.ip2csr_avmm_rstn`.
- **AVST RX from R-Tile to wrapper:** `.ed_rx_st{0,1,2,3}_*` (~50 signals).
- **AVST TX from wrapper to R-Tile:** `.ed_tx_st{0,1,2,3}_*` (~50 signals).
- **Credit interfaces (both directions):** `.rx_st_{h,d}crdt_*`, `.tx_st_{h,d}crdt_*`.
- **CSR / AVMM:** `.csr_avmm_*`, `.cafu_avmm_*`.
- **AFU AXI master (wrapper drives R-Tile):** `.cafu2ip_aximm0_*` (~30 signals).
- **HDM AXI slave (R-Tile drives wrapper, wrapper drives EMIF):** `.ip2hdm_aximm0_*`, `.hdm2ip_aximm0_*` (~40 signals).
- **Config bits:** `.cafu2ip_csr0_cfg_if`, `.usr2ip_*`, `.dev_serial_num`, etc.
- **Memory size status:** `.mc2ip_memsize`, `.mc2ip_0_sr_status`, `.mc2ip_1_sr_status`.

- [ ] **Step 2.3: Note which signals already exist in `rv64_cxl_fpga_top.sv` vs need to be declared**

Run:
```bash
for sig in ed_rx_st0_eop_i ed_tx_st0_eop_o rx_st_hcrdt_init_o tx_st_hcrdt_init_ack_o cafu_avmm_address csr_avmm_address ip2hdm_aximm0_awvalid; do
  echo -n "  $sig: "
  grep -c "$sig" /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv
done
```
For each: `0` means we need to declare a `wire`/`logic` for it in `rv64_cxl_fpga_top.sv` (Task 3); `>0` means it already exists and we'll reuse it.

This task has no commit — it's investigation that feeds Task 3 and Task 4.

---

## Task 3: Add internal signal declarations in `rv64_cxl_fpga_top.sv` for wrapper ↔ R-Tile bridge

**Why:** Before adding the wrapper instance, declare every `logic` / `wire` that goes between `u_cxl_ip` (R-Tile) and `ed_top_wrapper_typ2_inst`. Doing this in a separate task keeps the diff readable.

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`

- [ ] **Step 3.1: Find the existing internal-signal-declaration block**

Run:
```bash
grep -n "^[[:space:]]*logic[[:space:]]" /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv | head -30
```
You should see a block around line 560–700 where the existing internal signals (`ip2hdm_clk`, `ip2hdm_reset_n`, `nInit_done`, AXI master signals, etc.) are declared. Pick the line just BEFORE the existing `intel_reset_release u_reset_release (...)` instance — that's where the new declarations go.

- [ ] **Step 3.2: Add the bridge-signal declarations**

Insert the following block immediately before the `intel_reset_release u_reset_release (...)` instance (around line 585):

```systemverilog
    // ====================================================================
    // Bridge signals between R-Tile (u_cxl_ip) and ed_top_wrapper_typ2_inst.
    // Copy of the canonical declarations from firesim_qts cxltyp2_ed.sv.
    // Grouped by interface for readability.
    // ====================================================================

    // --- AVST RX from R-Tile to wrapper (4 segments) ---
    logic         ed_rx_st0_eop, ed_rx_st1_eop, ed_rx_st2_eop, ed_rx_st3_eop;
    logic         ed_rx_st0_sop, ed_rx_st1_sop, ed_rx_st2_sop, ed_rx_st3_sop;
    logic         ed_rx_st0_hvalid, ed_rx_st1_hvalid, ed_rx_st2_hvalid, ed_rx_st3_hvalid;
    logic         ed_rx_st0_dvalid, ed_rx_st1_dvalid, ed_rx_st2_dvalid, ed_rx_st3_dvalid;
    logic         ed_rx_st0_pvalid, ed_rx_st1_pvalid, ed_rx_st2_pvalid, ed_rx_st3_pvalid;
    logic [127:0] ed_rx_st0_header, ed_rx_st1_header, ed_rx_st2_header, ed_rx_st3_header;
    logic [255:0] ed_rx_st0_payload, ed_rx_st1_payload, ed_rx_st2_payload, ed_rx_st3_payload;
    logic [2:0]   ed_rx_st0_empty, ed_rx_st1_empty, ed_rx_st2_empty, ed_rx_st3_empty;
    logic [2:0]   ed_rx_st0_pfnum, ed_rx_st1_pfnum, ed_rx_st2_pfnum, ed_rx_st3_pfnum;
    logic [31:0]  ed_rx_st0_tlp_prfx, ed_rx_st1_tlp_prfx, ed_rx_st2_tlp_prfx, ed_rx_st3_tlp_prfx;
    logic [7:0]   ed_rx_st0_data_parity, ed_rx_st1_data_parity, ed_rx_st2_data_parity, ed_rx_st3_data_parity;
    logic [3:0]   ed_rx_st0_hdr_parity, ed_rx_st1_hdr_parity, ed_rx_st2_hdr_parity, ed_rx_st3_hdr_parity;
    logic         ed_rx_st0_tlp_prfx_parity, ed_rx_st1_tlp_prfx_parity, ed_rx_st2_tlp_prfx_parity, ed_rx_st3_tlp_prfx_parity;
    logic         ed_rx_st0_misc_parity, ed_rx_st1_misc_parity, ed_rx_st2_misc_parity, ed_rx_st3_misc_parity;
    logic         ed_rx_st0_passthrough, ed_rx_st1_passthrough, ed_rx_st2_passthrough, ed_rx_st3_passthrough;
    logic [2:0]   ed_rx_st0_bar, ed_rx_st1_bar, ed_rx_st2_bar, ed_rx_st3_bar;
    logic [7:0]   ed_rx_bus_number;
    logic [4:0]   ed_rx_device_number;
    logic [2:0]   ed_rx_function_number;
    logic         ed_rx_st_ready;
    logic         ed_clk, ed_rst_n;

    // --- AVST TX from wrapper to R-Tile (4 segments) ---
    logic         ed_tx_st0_eop, ed_tx_st1_eop, ed_tx_st2_eop, ed_tx_st3_eop;
    logic         ed_tx_st0_sop, ed_tx_st1_sop, ed_tx_st2_sop, ed_tx_st3_sop;
    logic         ed_tx_st0_hvalid, ed_tx_st1_hvalid, ed_tx_st2_hvalid, ed_tx_st3_hvalid;
    logic         ed_tx_st0_dvalid, ed_tx_st1_dvalid, ed_tx_st2_dvalid, ed_tx_st3_dvalid;
    logic         ed_tx_st0_pvalid, ed_tx_st1_pvalid, ed_tx_st2_pvalid, ed_tx_st3_pvalid;
    logic [127:0] ed_tx_st0_header, ed_tx_st1_header, ed_tx_st2_header, ed_tx_st3_header;
    logic [31:0]  ed_tx_st0_prefix, ed_tx_st1_prefix, ed_tx_st2_prefix, ed_tx_st3_prefix;
    logic [255:0] ed_tx_st0_payload, ed_tx_st1_payload, ed_tx_st2_payload, ed_tx_st3_payload;
    logic [2:0]   ed_tx_st0_empty, ed_tx_st1_empty, ed_tx_st2_empty, ed_tx_st3_empty;
    logic [7:0]   ed_tx_st0_data_parity, ed_tx_st1_data_parity, ed_tx_st2_data_parity, ed_tx_st3_data_parity;
    logic [3:0]   ed_tx_st0_hdr_parity, ed_tx_st1_hdr_parity, ed_tx_st2_hdr_parity, ed_tx_st3_hdr_parity;
    logic         ed_tx_st0_prefix_parity, ed_tx_st1_prefix_parity, ed_tx_st2_prefix_parity, ed_tx_st3_prefix_parity;
    logic         ed_tx_st0_misc_parity, ed_tx_st1_misc_parity, ed_tx_st2_misc_parity, ed_tx_st3_misc_parity;
    logic         ed_tx_st_ready;

    // --- RX credit interface (R-Tile drives wrapper rx-credit-init-ack; wrapper drives rx-credit-init/update) ---
    logic [2:0]   rx_st_hcrdt_update, rx_st_hcrdt_init;
    logic [5:0]   rx_st_hcrdt_update_cnt;
    logic [2:0]   rx_st_hcrdt_init_ack;
    logic [2:0]   rx_st_dcrdt_update, rx_st_dcrdt_init;
    logic [11:0]  rx_st_dcrdt_update_cnt;
    logic [2:0]   rx_st_dcrdt_init_ack;

    // --- TX credit interface (mirror) ---
    logic [2:0]   tx_st_hcrdt_update, tx_st_hcrdt_init_ack;
    logic [5:0]   tx_st_hcrdt_update_cnt;
    logic [2:0]   tx_st_hcrdt_init;
    logic [2:0]   tx_st_dcrdt_update, tx_st_dcrdt_init_ack;
    logic [11:0]  tx_st_dcrdt_update_cnt;
    logic [2:0]   tx_st_dcrdt_init;

    // --- CSR / cafu AVMM bridge ---
    logic         ip2cafu_avmm_clk, ip2cafu_avmm_rstn;
    logic         ip2csr_avmm_clk,  ip2csr_avmm_rstn;
    // (csr_avmm_* signals already declared elsewhere in this file — reuse them.)

    // --- HDM AXI (R-Tile master to wrapper, wrapper-side EMIF responder) ---
    // ip2hdm_aximm0_* are already declared in the existing file — reuse them
    // and let the wrapper own the upstream side. Task 5 wires HDM to EMIF.

    // (cafu2ip_aximm0_* are currently driven by RocketChip — Task 6 reassigns them
    // to be wrapper-driven; this comment exists as a marker for the reviewer.)
```

Cross-check each width against `/tmp/wrapper_inst_canonical.txt` (the dump from Task 2.1) and against `hardware_test_design/ed_top_wrapper_typ2.sv:53` onward (module declaration). If any width disagrees, fix to match the wrapper.

- [ ] **Step 3.3: Verify QSF still parses (sanity check — no synthesis yet)**

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design
/opt/altera_pro/25.1/quartus/bin/quartus_sh --tcl_eval "project_open cxltyp2_ed; project_close"
```
Expected: `0 errors`.

- [ ] **Step 3.4: Commit**

```bash
cd /home/5iri/ia780i_type2_vortex
git add hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv
git commit -m "$(cat <<'EOF'
rv64_cxl_fpga_top: declare bridge signals for ed_top_wrapper_typ2

Declaration-only commit. AVST 4-segment RX/TX, RX/TX credit interfaces,
CSR/cafu AVMM clocks/resets. Widths cross-checked against
ed_top_wrapper_typ2.sv module declaration. No instances added yet —
that's Task 4.

Co-Authored-By: Claude Opus 4.7 (1M context) <noreply@anthropic.com>
EOF
)"
```

---

## Task 4: Instantiate `ed_top_wrapper_typ2_inst` and rewire R-Tile inputs

**Why:** This is the core change. The wrapper now drives the R-Tile inputs that were previously const-tied (UIO credit init, DVSEC `cafu2ip_csr0_cfg_if`, `ccv_afu_conf_base_addr_*`, etc.). The wrapper also owns the R-Tile's user-master AXI path (`cafu2ip_aximm0_*`), which RocketChip currently squats on; Task 5 will remove RocketChip's side.

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`

- [ ] **Step 4.1: Update the `u_cxl_ip` instance — replace const-tied R-Tile inputs with bridge wires**

In `rv64_cxl_fpga_top.sv` around line 646–1624 (`intel_rtile_cxl_top_cxltyp2_ed u_cxl_ip (...)`), replace the const-tied inputs with the bridge wires from Task 3. The substitutions are mechanical — see firesim_qts `cxltyp2_ed.sv` for the canonical mapping. Examples:

Before (current vortex):
```systemverilog
        .uio2ip_rx_st_Hcrdt_init           (3'b0),
        .uio2ip_rx_st_Dcrdt_init           (3'b0),
        .uio2ip_rx_st_Hcrdt_update         (3'b0),
        .uio2ip_rx_st_Hcrdt_update_cnt     (6'b0),
        .uio2ip_rx_st_Dcrdt_update         (3'b0),
        .uio2ip_rx_st_Dcrdt_update_cnt     (12'b0),
        .cafu2ip_csr0_cfg_if               (96'hc2df0000_00000000_00000006),
        .ccv_afu_conf_base_addr_high       (),
        .ccv_afu_conf_base_addr_low        (),
        .ccv_afu_conf_base_addr_valid      (),
        // ...AVST ed_rx_st* ports currently going to local-stub names...
```

After:
```systemverilog
        .uio2ip_rx_st_Hcrdt_init           (rx_st_hcrdt_init),
        .uio2ip_rx_st_Dcrdt_init           (rx_st_dcrdt_init),
        .uio2ip_rx_st_Hcrdt_update         (rx_st_hcrdt_update),
        .uio2ip_rx_st_Hcrdt_update_cnt     (rx_st_hcrdt_update_cnt),
        .uio2ip_rx_st_Dcrdt_update         (rx_st_dcrdt_update),
        .uio2ip_rx_st_Dcrdt_update_cnt    (rx_st_dcrdt_update_cnt),
        .cafu2ip_csr0_cfg_if               (cafu2ip_csr0_cfg_if_wrapper),
        .ccv_afu_conf_base_addr_high       (ccv_afu_conf_base_addr_high),
        .ccv_afu_conf_base_addr_low        (ccv_afu_conf_base_addr_low),
        .ccv_afu_conf_base_addr_valid      (ccv_afu_conf_base_addr_valid),
        // ed_rx_st* / ed_tx_st* wired to bridge signals from Task 3:
        .ed_rx_st0_eop_o                   (ed_rx_st0_eop),
        // ...
```

**Method:** For each `u_cxl_ip` port that the wrapper port list also names (with the `_i`/`_o` suffix flipped to match direction), wire it to the bridge signal. For ports the wrapper does NOT touch (the ones we already know are correct: `refclk0/1/4`, `resetn`, `nInit_done`, `cxl_rx/tx_*`, `mc2ip_*`, the existing HDM AXI block, the existing `cafu2ip_aximm0_*` from RocketChip), leave them alone — Tasks 5 and 6 handle those.

Use `/tmp/wrapper_inst_canonical.txt` as the authoritative mapping. For every wrapper port `.foo (something)`, find the corresponding R-Tile instance port in vortex's `u_cxl_ip` and ensure it's wired to the SAME bridge signal name.

This is a careful, mechanical edit. Suggested approach: open the file, scroll through `u_cxl_ip` line by line, and for each port either (a) leave it (refclks/PERST/lanes/HDM/mc2ip/RocketChip-axi-master) or (b) replace its const/empty binding with the bridge wire matching the wrapper canonical.

- [ ] **Step 4.2: Insert the `ed_top_wrapper_typ2_inst` instance**

Insert immediately after the `u_cxl_ip` instance closes (the line containing `);` that ends `intel_rtile_cxl_top_cxltyp2_ed u_cxl_ip (...)`), and BEFORE any AXI-/AVMM-bridge / RocketChip / EMIF instantiation.

Copy the 583-line `ed_top_wrapper_typ2 ed_top_wrapper_typ2_inst (` block from `/tmp/wrapper_inst_canonical.txt` verbatim. Make ONE adjustment: ensure every signal name on the right-hand side of `.port_name(signal_name)` matches a signal that exists in `rv64_cxl_fpga_top.sv` (either declared in Task 3 or already present). For the small number that don't match (firesim_qts internal naming differences), rename the right-hand side to the vortex name.

Likely renames to watch for:
- firesim_qts uses `ip2hdm_axi*_*` slightly differently from vortex — match vortex's existing wire names.
- firesim_qts may use `csr_avmm_address_emif` etc. — vortex has `csr_avmm_address` (etc.) without the suffix.

- [ ] **Step 4.3: Drive the AVMM clocks/resets feeding the wrapper**

The wrapper takes `ip2cafu_avmm_clk`, `ip2cafu_avmm_rstn`, `ip2csr_avmm_clk`, `ip2csr_avmm_rstn` as inputs. In firesim_qts these come from the R-Tile's outputs. Add to `rv64_cxl_fpga_top.sv` (near the existing `assign sys_clk = refclk4;` block):

```systemverilog
    // AVMM clock/reset feeds for ed_top_wrapper_typ2 (matches firesim_qts pattern).
    // R-Tile is the source of these in cxltyp2_ed.sv; both csr and cafu AVMMs run
    // off the same R-Tile-provided 125 MHz clock.
    assign ip2cafu_avmm_clk  = ip2hdm_clk;     // or the dedicated u_cxl_ip output if firesim_qts uses one
    assign ip2cafu_avmm_rstn = ip2hdm_reset_n;
    assign ip2csr_avmm_clk   = ip2hdm_clk;
    assign ip2csr_avmm_rstn  = ip2hdm_reset_n;
```

Verify against firesim_qts: `grep -n "ip2cafu_avmm_clk\|ip2csr_avmm_clk" /home/5iri/firesim_qts/relelase/qsys/rv64/cxltyp2_ed.sv` — if firesim_qts uses different clocks (e.g., a dedicated AVMM clock output from u_cxl_ip), match exactly.

- [ ] **Step 4.4: Verify QSF still parses + try a fast syntax check via synthesis run-up**

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design
/opt/altera_pro/25.1/quartus/bin/quartus_sh --tcl_eval "project_open cxltyp2_ed; project_close"
```
Expected: `0 errors`. If errors here, fix typos / missing signals before running full synthesis.

- [ ] **Step 4.5: Commit**

```bash
cd /home/5iri/ia780i_type2_vortex
git add hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv
git commit -m "$(cat <<'EOF'
rv64_cxl_fpga_top: instantiate ed_top_wrapper_typ2 (Chunk 1 core)

Restores Intel example-design wrapper between R-Tile and user logic.
Replaces ~80 const-tied R-Tile inputs (UIO credit init, DVSEC csr0_cfg,
ccv_afu_conf_base_addr_*, AVST 4-segment glue) with wrapper-driven
signals. Cross-referenced against firesim_qts/relelase/qsys/rv64/cxltyp2_ed.sv:2587.

RocketChip's AXI master to cafu2ip_aximm0_* is still wired in this
commit; Task 5 will sever it. That intermediate state will fail
synthesis (multi-driver on cafu2ip_aximm0_*); commit anyway because
keeping the wrapper-instantiation diff atomic is more important than
intermediate compilability.

Co-Authored-By: Claude Opus 4.7 (1M context) <noreply@anthropic.com>
EOF
)"
```

---

## Task 5: Sever RocketChip → R-Tile AXI master wiring

**Why:** With Task 4 done, both `afu_top` (inside the wrapper) and RocketChip drive `u_cxl_ip.cafu2ip_aximm0_*`. That's a multi-driver synthesis error. Per the spec: don't stub. Just delete RocketChip's wiring.

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`

- [ ] **Step 5.1: Locate RocketChip AXI master wiring to R-Tile**

```bash
grep -n "\.cafu2ip_aximm0_" /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv | head -30
```
You should see ~30 lines around line 690–770 inside `u_cxl_ip (...)` where the `.cafu2ip_aximm0_*` ports are bound to `axi_*` signals.

- [ ] **Step 5.2: Locate where RocketChip's AXI master is connected up TO those `axi_*` signals**

```bash
grep -n "^[[:space:]]*\.m_axi_aw\|^[[:space:]]*\.m_axi_ar\|^[[:space:]]*\.m_axi_w\|^[[:space:]]*\.m_axi_b\|^[[:space:]]*\.m_axi_r" /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv | head -20
```
You should find these inside `rv64_cxl_top u_rocket_tee (...)` around line 2050 onward.

- [ ] **Step 5.3: Disconnect — option A (preferred): remove the bindings from u_rocket_tee**

For each `.m_axi_aw*`, `.m_axi_w*`, `.m_axi_b*`, `.m_axi_ar*`, `.m_axi_r*` line in the `u_rocket_tee` instance, change `( axi_signal_name )` to `()` (empty binding). The corresponding RocketChip-side outputs become dangling (Quartus optimizes them out); RocketChip-side inputs (the ready signals) default to 0 (Quartus convention for unbound input).

- [ ] **Step 5.4: Remove the `axi_*` wire declarations that are now unused**

In `rv64_cxl_fpga_top.sv` find the block of `logic m_axi_aw*`, `logic m_axi_w*` etc. declarations (around line 1990–2020) and delete them. They have no consumers anymore.

If Quartus warns that the corresponding wires at the `u_cxl_ip.cafu2ip_aximm0_*` side are now driven by the wrapper but also referenced by removed RocketChip — that's expected; the references go away with the wire deletions.

- [ ] **Step 5.5: Verify**

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design
/opt/altera_pro/25.1/quartus/bin/quartus_sh --tcl_eval "project_open cxltyp2_ed; project_close"
```
Expected: 0 errors.

- [ ] **Step 5.6: Commit**

```bash
cd /home/5iri/ia780i_type2_vortex
git add hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv
git commit -m "$(cat <<'EOF'
rv64_cxl_fpga_top: sever RocketChip AXI master from R-Tile

RocketChip is the key-authority in the final TEE design, not a data
master. ed_top_wrapper_typ2's afu_top now owns the cafu2ip_aximm0_*
path; RocketChip's master ports are left unbound (no stub, per the
"don't scaffold what we don't need" principle).

Co-Authored-By: Claude Opus 4.7 (1M context) <noreply@anthropic.com>
EOF
)"
```

---

## Task 6: Wire HDM path R-Tile → EMIF (straight-through, no crypto)

**Why:** Host writes/reads to the HDM range come out of the R-Tile on `ip2hdm_aximm0_*` and need to reach DDR4 via `emif u_emif_0`. In Chunk 1 there is NO crypto in between — this is the "boring CXL.mem expander" baseline. Chunk 2 will insert the AES pipe here.

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`

- [ ] **Step 6.1: Find how firesim_qts does HDM ↔ EMIF**

```bash
grep -n -B2 -A30 "u_emif_0\|emif u_emif" /home/5iri/firesim_qts/relelase/qsys/rv64/cxltyp2_ed.sv | head -80
```
Identify whether firesim_qts uses an explicit AXI-to-AVMM bridge module, a `mc_devmem_top`, or direct wiring.

- [ ] **Step 6.2: Compare with the current vortex `emif u_emif_0` instance**

```bash
grep -n -B2 -A50 "emif u_emif_0" /home/5iri/ia780i_type2_vortex/hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv | head -80
```
Note whether vortex's current EMIF wiring takes its AVMM inputs from a bridge or from a custom interconnect.

- [ ] **Step 6.3: Wire HDM AXI to EMIF AVMM**

Two sub-cases:

**Case A — vortex already has a usable AXI-to-AVMM bridge in the tree** (e.g., it instantiates `mc_emif_avmm` or similar that takes AXI in / drives EMIF AVMM out): wire `u_cxl_ip.ip2hdm_aximm0_*` and `u_cxl_ip.hdm2ip_aximm0_*` to that bridge's AXI slave port; leave its AVMM master side connected to `u_emif_0` as it already is.

**Case B — vortex has the EMIF instance but no AXI-to-AVMM bridge between it and the R-Tile** (the wrapper used to provide that bridge): port `mc_emif_avmm.sv` from `hardware_test_design/common/mc_top/mc_emif_avmm.sv` into the design — instantiate it inside `rv64_cxl_fpga_top` between `u_cxl_ip` and `u_emif_0`.

The investigation in Step 6.1–6.2 determines which sub-case applies. Document the chosen path in the commit message.

- [ ] **Step 6.4: Verify QSF still parses**

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design
/opt/altera_pro/25.1/quartus/bin/quartus_sh --tcl_eval "project_open cxltyp2_ed; project_close"
```
Expected: 0 errors.

- [ ] **Step 6.5: Commit**

```bash
cd /home/5iri/ia780i_type2_vortex
git add hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv
git commit -m "$(cat <<'EOF'
rv64_cxl_fpga_top: wire HDM AXI path R-Tile -> EMIF (no crypto)

Chunk 1 baseline: straight-through HDM data path so host loads/stores
reach DDR4 directly. Crypto insertion point marked with comment for
Chunk 2.

Co-Authored-By: Claude Opus 4.7 (1M context) <noreply@anthropic.com>
EOF
)"
```

---

## Task 7: Full compile

**Files:** none modified.

- [ ] **Step 7.1: Pre-flight check — any other Quartus jobs running on this host?**

```bash
pgrep -af "quartus_(syn|fit|asm|sta|sh).*cxltyp2_ed"
```
If there's an unrelated long-running job, decide whether to let it finish first or kill it (compile will be much slower with two going).

- [ ] **Step 7.2: Launch compile in background**

```bash
cd /home/5iri/ia780i_type2_vortex/hardware_test_design
LOG="quartus_compile_chunk1_$(date +%Y%m%d_%H%M%S).log"
nohup /opt/altera_pro/25.1/quartus/bin/quartus_sh --flow compile cxltyp2_ed > "$LOG" 2>&1 &
echo "PID: $!"
echo "Log: $LOG"
```

- [ ] **Step 7.3: Wait for the compile to complete (~1.5 h)**

Periodically:
```bash
tail -20 /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_compile_chunk1_*.log
```

Final-success signature:
```
Info (21793): Quartus Prime Full Compilation was successful. 0 errors, N warnings
Info: Quartus Prime Shell was successful. 0 errors, M warnings
```

- [ ] **Step 7.4: Inspect for new errors or critical warnings**

```bash
LOG=$(ls -1t /home/5iri/ia780i_type2_vortex/hardware_test_design/quartus_compile_chunk1_*.log | head -1)
grep -cE "^Error" "$LOG"        # should be 0
grep -E "^Critical Warning" "$LOG" | sort -u
```
The 20 ECC pin Critical Warnings (12677 / 15714) are EXPECTED and accepted (cosmetic; not link-training).
Any NEW Critical Warning is a regression and needs investigation before moving on.

- [ ] **Step 7.5: Inspect timing summary**

```bash
sed -n '1,12p' /home/5iri/ia780i_type2_vortex/hardware_test_design/output_files/cxltyp2_ed.fit.summary
```
Confirm: Fitter Successful, ALMs within budget, R-Tiles 1/1, PLLs sane.

```bash
grep -B1 "; Slack +; +-" /home/5iri/ia780i_type2_vortex/hardware_test_design/output_files/cxltyp2_ed.sta.rpt | head -10
```
No negative slack expected.

- [ ] **Step 7.6: Confirm SOF exists and is fresh**

```bash
ls -la /home/5iri/ia780i_type2_vortex/hardware_test_design/output_files/cxltyp2_ed.sof
```

---

## Task 8: Flash and verify `lspci` sees the device

**Files:** none modified.

These steps require board access on the remote host `shu` (the system that hosts the IA-780i).

- [ ] **Step 8.1: scp SOF to shu**

```bash
scp /home/5iri/ia780i_type2_vortex/hardware_test_design/output_files/cxltyp2_ed.sof \
    shu:~/cxltyp2_ed_chunk1_$(date +%Y%m%d_%H%M).sof
```
Verify on shu:
```bash
ssh shu "ls -la ~/cxltyp2_ed_chunk1_*.sof | tail -3"
```

- [ ] **Step 8.2: Flash via JTAG (user-driven step)**

This requires a USB-Blaster connection to the IA-780i and Quartus Programmer (`quartus_pgm`). User-driven — ask the user to either flash from their side or describe the available toolchain on `shu`.

Typical command:
```bash
ssh shu "/opt/altera_pro/25.1/quartus/bin/quartus_pgm --mode=jtag -o 'p;~/cxltyp2_ed_chunk1_<timestamp>.sof@1'"
```
(Adjust JTAG chain position `@1` as needed.)

- [ ] **Step 8.3: Power-cycle the host that contains the IA-780i**

So the host BIOS performs PCIe enumeration with the new bitstream.

- [ ] **Step 8.4: Check `lspci` on the host**

```bash
ssh <host-where-IA-780i-is-installed> "lspci -d 8086:3547"
```
Expected: at least one line like
```
xx:xx.x Memory controller: Intel Corporation Device 3547
```
or similar (vendor ID 0x8086, device ID 0x3547 per `intel_rtile_cxl_top_cxltyp2_ed.ip` PF0_VID/PF0_DEVICE_ID).

- [ ] **Step 8.5: Deeper check — CXL DVSEC capabilities visible?**

```bash
ssh <host> "sudo lspci -vvv -d 8086:3547 | grep -A20 'DVSEC'"
```
Expected: CXL DVSEC entries (Designated Vendor-Specific Extended Capability) present.

If steps 8.4 / 8.5 succeed → **Chunk 1 done**. Move to Chunk 2.

If `lspci` still shows nothing → debugging mode:
1. Confirm SOF was actually flashed (CONF_DONE LED on the IA-780i).
2. Capture LTSSM state via JTAG / System Console at the R-Tile.
3. Compare post-fit netlist values on previously-const-tied R-Tile inputs vs firesim_qts post-fit values.
4. Do **not** start Chunk 2 until Chunk 1 verifies.

---

## Self-Review Notes

- **Spec coverage:** every step in the spec (`1.1`–`1.5`) maps to one or more tasks (`1` → Task 1, `1.2` → Tasks 2–4, `1.3` → Task 5, `1.4` → Task 6, `1.5` → Tasks 7–8). Success criteria from spec → Task 8.4. Failure handling from spec → Task 8.5 deepening.
- **Placeholder scan:** Task 2 has investigation steps without a commit; Task 6.3 has a Case A / Case B branch that depends on what's actually in the tree. Both are intentional — Task 2 is research-only and Task 6.3 can't be resolved without reading vortex's current EMIF wiring. Engineer chooses at the keyboard.
- **Type consistency:** signal names (`ed_rx_st0_eop`, `rx_st_hcrdt_init`, `cafu2ip_csr0_cfg_if_wrapper`) are used consistently across tasks. Widths come from `ed_top_wrapper_typ2.sv` module declaration which I cite. The plan does not invent any name not present in either the wrapper, the R-Tile black box, or the existing vortex file.
- **Known intentional intermediate state:** between Tasks 4 and 5, the design will have a multi-driver on `cafu2ip_aximm0_*` and fail synthesis. This is called out in Task 4.5's commit message. Task 5 resolves it. The git history will show the design synthesizable from Task 5 onward.
