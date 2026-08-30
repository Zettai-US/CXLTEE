# CXLTEE 32 GiB Capacity Contract Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the active IA-780I two-channel design advertise its physically backed 32 GiB capacity consistently through both the R-Tile `mc2ip_memsize` input and the CAFU Device DVSEC.

**Architecture:** Define one explicitly 64-bit total-capacity constant from the two-channel, 28-bit, 64-byte-beat DDR geometry. Derive both CXL capacity interfaces and the per-channel size from that constant, and teach the existing source gates to reject literals, narrow arithmetic, or divergent capacity sources.

**Tech Stack:** SystemVerilog, Python 3 source-contract checks, Quartus Prime Pro 25.1 project collateral

---

## File map

- `hardware_test_design/ed_top_wrapper_typ2.sv`: owns the physical DDR geometry-to-capacity conversion and drives both CXL capacity interfaces.
- `scripts/check_two_slice_32g_contract.py`: primary regression for the two-channel physical and advertised 32 GiB contract.
- `scripts/check_cxl_preflash_gate.py`: broad preflash structural gate; rejects a CXL image whose two capacity interfaces do not use the canonical total.
- `scripts/check_hdm_memory_path.py`: focused HDM topology gate; reports 32 GiB only after verifying the derived capacity wiring.

### Task 1: Pin the mismatch with failing source-contract checks

**Files:**
- Modify: `scripts/check_two_slice_32g_contract.py:130-233`
- Modify: `scripts/check_cxl_preflash_gate.py:230-275`
- Modify: `scripts/check_hdm_memory_path.py:125-165`

- [ ] **Step 1: Add the primary 32 GiB capacity assertions**

In `scripts/check_two_slice_32g_contract.py`, after the existing 28-bit AVMM-address assertion, add explicit numerical and structural checks:

```python
    channel_count = 2
    avmm_addr_width = 28
    bytes_per_beat = 64
    bytes_per_channel = (1 << avmm_addr_width) * bytes_per_beat
    total_hdm_bytes = bytes_per_channel * channel_count
    hdm_size_256mb = total_hdm_bytes >> 28

    require(bytes_per_channel == 16 * 1024**3,
            "each IA-780i DDR channel must provide 16 GiB", failures)
    require(total_hdm_bytes == 32 * 1024**3,
            "two IA-780i DDR channels must provide 32 GiB total", failures)
    require(hdm_size_256mb == 0x80,
            "32 GiB must encode as 0x80 units of 256 MiB", failures)

    capacity_patterns = {
        r"localparam\s+logic\s+\[63:0\]\s+HDM_BYTES_PER_CHANNEL\s*=\s*"
        r"64'd1\s*<<\s*\(ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_ADDR_WIDTH\s*\+\s*6\)\s*;":
            "per-channel HDM capacity must use explicit 64-bit geometry arithmetic",
        r"localparam\s+logic\s+\[63:0\]\s+HDM_TOTAL_BYTES\s*=\s*"
        r"HDM_BYTES_PER_CHANNEL\s*\*\s*ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL\s*;":
            "total HDM capacity must derive from channel geometry",
        r"localparam\s+logic\s+\[35:0\]\s+HDM_TOTAL_256MB\s*=\s*"
        r"HDM_TOTAL_BYTES\s*>>\s*28\s*;":
            "DVSEC capacity units must derive from total HDM bytes",
        r"assign\s+hdm_size_256mb\s*=\s*HDM_TOTAL_256MB\s*;":
            "CAFU DVSEC capacity must use the canonical total",
        r"assign\s+mc2ip_memsize\s*=\s*HDM_TOTAL_BYTES\s*;":
            "R-Tile capacity must use the canonical total",
        r"assign\s+mc_chan_memsize\[chanCount\]\s*=\s*HDM_BYTES_PER_CHANNEL\s*;":
            "per-channel size must use the canonical channel value",
    }
    for pattern, message in capacity_patterns.items():
        require(re.search(pattern, wrapper) is not None, message, failures)

    require("36'h010" not in wrapper,
            "stale 4 GiB DVSEC capacity literal must be absent", failures)
    require("(2**(ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_ADDR_WIDTH)) << 6" not in wrapper,
            "unsized capacity arithmetic must be absent", failures)
```

- [ ] **Step 2: Update the broad preflash assertions**

Replace the two stale capacity entries in `wrapper_required` inside
`scripts/check_cxl_preflash_gate.py` with:

```python
        r"localparam\s+logic\s+\[63:0\]\s+HDM_TOTAL_BYTES\s*=\s*HDM_BYTES_PER_CHANNEL\s*\*\s*ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL":
            "HDM total must derive from physical channel geometry",
        r"localparam\s+logic\s+\[35:0\]\s+HDM_TOTAL_256MB\s*=\s*HDM_TOTAL_BYTES\s*>>\s*28":
            "DVSEC units must derive from the canonical HDM total",
        r"assign\s+hdm_size_256mb\s*=\s*HDM_TOTAL_256MB":
            "CAFU DVSEC must advertise the canonical HDM total",
        r"assign\s+mc2ip_memsize\s*=\s*HDM_TOTAL_BYTES":
            "R-Tile must receive the canonical HDM total",
```

Add explicit rejection checks after the `wrapper_required` loop:

```python
    require("36'h010" not in wrapper,
            "HDM boot image must not retain the stale 4 GiB DVSEC literal", failures)
    require("(2**(ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_ADDR_WIDTH)) << 6" not in wrapper,
            "HDM capacity arithmetic must not use an unsized base", failures)
```

Replace the capacity-reporting branch near the end of the preflash checker
with:

```python
    if secured_bootstrap and vfio_only:
        print("  hdm_size: internal 32 GiB bootstrap aperture; host HDM capability disabled")
    elif secured_bootstrap and diag_mask_dvsec_hdm:
        print("  hdm_size: 32 GiB advertised for bootstrap; DVSEC HDM range masked for diagnostic boot")
    elif secured_bootstrap:
        print("  hdm_size: 32 GiB advertised for secured bootstrap")
    elif diag_mask_dvsec_hdm:
        print("  hdm_size: 32 GiB DDR-backed, DVSEC HDM range masked for diagnostic boot")
    else:
        print("  hdm_size: 32 GiB DDR-backed, CXL memory DVSEC enabled")
```

- [ ] **Step 3: Update the focused HDM-path assertions and message**

Replace the two capacity checks in `scripts/check_hdm_memory_path.py` with:

```python
    require(
        r"localparam\s+logic\s+\[63:0\]\s+HDM_TOTAL_BYTES\s*=\s*HDM_BYTES_PER_CHANNEL\s*\*\s*ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL\s*;",
        wrapper,
        "wrapper must derive total HDM bytes from physical channel geometry",
        failures,
    )
    require(
        r"localparam\s+logic\s+\[35:0\]\s+HDM_TOTAL_256MB\s*=\s*HDM_TOTAL_BYTES\s*>>\s*28\s*;",
        wrapper,
        "wrapper must derive DVSEC units from total HDM bytes",
        failures,
    )
    require(
        r"assign\s+hdm_size_256mb\s*=\s*HDM_TOTAL_256MB\s*;",
        wrapper,
        "wrapper DVSEC capacity must use the canonical 32 GiB total",
        failures,
    )
    require(
        r"assign\s+mc2ip_memsize\s*=\s*HDM_TOTAL_BYTES\s*;",
        wrapper,
        "wrapper R-Tile capacity must use the canonical 32 GiB total",
        failures,
    )
```

Change the non-secured success message from `advertises 4 GiB` to
`advertises 32 GiB`.

- [ ] **Step 4: Run all three checks and verify RED**

Run:

```bash
python3 scripts/check_two_slice_32g_contract.py
python3 scripts/check_cxl_preflash_gate.py
python3 scripts/check_hdm_memory_path.py
```

Expected: all three exit nonzero because `HDM_TOTAL_BYTES`,
`HDM_TOTAL_256MB`, and their canonical assignments do not yet exist; the
primary checker must also report the stale `36'h010` and unsized expression.

- [ ] **Step 5: Commit the failing regression contract**

```bash
git add scripts/check_two_slice_32g_contract.py \
        scripts/check_cxl_preflash_gate.py \
        scripts/check_hdm_memory_path.py
git commit -m "test: reject divergent CXL HDM capacity"
```

### Task 2: Derive both CXL capacity interfaces from physical geometry

**Files:**
- Modify: `hardware_test_design/ed_top_wrapper_typ2.sv:1460-1557`
- Test: `scripts/check_two_slice_32g_contract.py`
- Test: `scripts/check_cxl_preflash_gate.py`
- Test: `scripts/check_hdm_memory_path.py`

- [ ] **Step 1: Define the canonical capacity values**

Immediately above the HDM-size table in `ed_top_wrapper_typ2.sv`, add:

```systemverilog
  localparam logic [63:0] HDM_BYTES_PER_CHANNEL =
      64'd1 << (ddr_mc_top_common_pkg::MCTOP_EMIF_AMM_ADDR_WIDTH + 6);
  localparam logic [63:0] HDM_TOTAL_BYTES =
      HDM_BYTES_PER_CHANNEL * ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL;
  localparam logic [35:0] HDM_TOTAL_256MB = HDM_TOTAL_BYTES >> 28;
```

The explicit `64'd1` ensures the 16 GiB per-channel intermediate cannot
overflow a 32-bit unsized expression.

- [ ] **Step 2: Drive every capacity consumer from the canonical values**

Replace the 4 GiB DVSEC assignment with:

```systemverilog
  // Two physically backed 16 GiB channels, expressed in 256 MiB units.
  assign hdm_size_256mb = HDM_TOTAL_256MB;
```

Inside `GEN_CHAN_MEMSIZE_BURSTCOUNT`, replace the unsized expression with:

```systemverilog
    assign mc_chan_memsize[chanCount] = HDM_BYTES_PER_CHANNEL;
```

Replace the `always_comb` accumulation and `DRAM_DISABLE` literal with the
single continuous assignment:

```systemverilog
  // Size in bytes exposed to the R-Tile; identical to the Device DVSEC range.
  assign mc2ip_memsize = HDM_TOTAL_BYTES;
```

- [ ] **Step 3: Run the focused checks and verify GREEN**

Run:

```bash
python3 scripts/check_two_slice_32g_contract.py
python3 scripts/check_cxl_preflash_gate.py
python3 scripts/check_hdm_memory_path.py
```

Expected:

```text
two-slice-32g-contract: PASS
CXL bootable preflash gate passed
PASS: CXL-Secured VFIO-only bootstrap active; host CXL.mem/HDM caps are disabled and internal HDM0 is key-gated
```

- [ ] **Step 4: Commit the RTL correction**

```bash
git add hardware_test_design/ed_top_wrapper_typ2.sv
git commit -m "fix: derive CXL capacity from two-channel DDR"
```

### Task 3: Verify the integrated source contract

**Files:**
- Verify: `hardware_test_design/ed_top_wrapper_typ2.sv`
- Verify: `scripts/check_two_slice_32g_contract.py`
- Verify: `scripts/check_cxl_preflash_gate.py`
- Verify: `scripts/check_hdm_memory_path.py`

- [ ] **Step 1: Run adjacent two-channel and wiring gates**

Run:

```bash
python3 scripts/check_two_slice_calibration_binding.py
python3 scripts/check_two_slice_emif_generation.py
python3 scripts/check_secure_boot_wiring.py
```

Expected: each exits zero with its existing PASS marker. These checks ensure
the capacity change did not weaken two-channel generated collateral,
calibration binding, or secure boot wiring.

- [ ] **Step 2: Run the build's source/RTL preflight sequence without launching Quartus**

Run:

```bash
python3 scripts/check_secure_boot_wiring.py
python3 scripts/check_stage1_tcm.py
python3 scripts/check_secure_local_memory.py
python3 scripts/run_cxltee_security_rtl_tests.py
python3 scripts/run_mc_reqfifo_input_register_test.py
python3 scripts/check_secure_session_control.py
python3 scripts/check_cxltee_rocket_mmio.py
python3 scripts/update_cxltee_rocket_qsf.py --check
```

Expected: every command exits zero with its existing PASS marker. This is the
same source/RTL gate sequence invoked by `build_cxltee_sof.sh` before Quartus;
running it directly avoids launching synthesis or replacing
`hardware_test_design/output_files/cxltyp2_ed.sof`.

- [ ] **Step 3: Check patch hygiene and artifact provenance**

Run:

```bash
git diff --check HEAD~2..HEAD
git status --short
stat -c '%y %s %n' hardware_test_design/output_files/cxltyp2_ed.sof
```

Expected: no whitespace errors; unrelated pre-existing dirty files remain
untouched; the old SOF timestamp is unchanged because this plan corrects and
verifies source but does not claim a new FPGA artifact.

- [ ] **Step 4: Record the verification boundary**

Report that the source-level 4 GiB/32 GiB mismatch is fixed and covered by
regressions. Do not claim a rebuilt SOF, programmed FPGA, stable cold boot, or
live 32 GiB memory until those separate operations are explicitly performed
and verified.
