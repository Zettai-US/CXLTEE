# CXLTEE TMM1 Removal and Admission Response Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Remove stale TMM1 capability residue from the Ubuntu 7 CXLTEE driver bundle and make denied pre-session CXL reads complete locally with zero-filled AXI `OKAY` responses.

**Architecture:** Preserve `cxl_type2_accel` as the PF0-only CXL.mem endpoint driver; its production source already excludes TMM1 and bus mastering, so the driver task tightens regressions and removes stale provenance/test-fixture residue. In RTL, retain the admission gate's local denied-transaction state machine and change only the denied-read response code; denied writes remain `DECERR`, and neither denied path reaches downstream memory.

**Tech Stack:** Python `unittest`, Linux C/Kbuild bundle metadata, SystemVerilog, Verilator 5.028.

**Spec:** `docs/superpowers/specs/2026-08-26-cxltee-tmm1-removal-and-admission-response-design.md`

## Global Constraints

- Modify only `kernel_driver/ubuntu-7.0.0-30`, `hardware_test_design/common/rv64/cxltee_axi_admission_gate.sv`, and their focused tests in this checkout.
- Do not modify `/root/ternary_matmul` or any separately maintained TMM1 driver.
- Preserve the existing dirty worktree and do not include unrelated files in commits.
- Keep `cxl_type2_accel` and its explicitly requested CXL.mem setup.
- Keep `stage-7.0-safe.sh` migration of `/etc/modprobe.d/cxl-type2-tmatmul.conf` so obsolete options cannot block the TMM1-free module.
- Do not load modules, bind devices, modify PCI configuration, program the FPGA, or reboot.
- Treat source/build/simulation results as offline proof only, not live-hardware proof.

---

### Task 1: Remove TMM1 residue from the Ubuntu 7 driver bundle

**Files:**
- Modify: `kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py`
- Modify: `kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py`
- Modify: `kernel_driver/ubuntu-7.0.0-30/series.manifest`
- Verify: `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl_type2_accel.c`
- Verify: `kernel_driver/ubuntu-7.0.0-30/stage-7.0-safe.sh`

**Interfaces:**
- Consumes: the existing `SourceBundleTests`, preload checker, and PF0-only `cxl_type2_probe()` contract.
- Produces: a bundle whose production driver has no TMM1 capability and whose manifest/test fixtures do not imply one; legacy host configuration is still archived during staging.

- [ ] **Step 1: Add a failing bundle-residue regression**

Add this focused test to `SourceBundleTests`:

```python
def test_tmm1_capability_residue_is_absent(self) -> None:
    driver = read(CXL / "cxl_type2_accel.c")
    manifest = read(BUNDLE / "series.manifest")
    checker_cases = read(BUNDLE / "tests" / "module_checker_cases.py")
    stage = read(BUNDLE / "stage-7.0-safe.sh")

    self.assertNotRegex(
        driver,
        r"(?i)tmatmul|TMM1|miscdevice|misc_register|pci_set_master|0x1c0000",
    )
    self.assertNotIn("drivers/cxl/tmatmul_identity.h", manifest)
    self.assertNotIn("TMM1 behavior", manifest)
    self.assertNotIn("tmatmul_program_dpa", checker_cases)
    self.assertIn("/etc/modprobe.d/cxl-type2-tmatmul.conf", stage)
```

- [ ] **Step 2: Run the regression and verify the expected RED state**

Run:

```bash
python3 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py \
  SourceBundleTests.test_tmm1_capability_residue_is_absent
```

Expected: `FAIL`; the manifest still names `drivers/cxl/tmatmul_identity.h` and `TMM1 behavior`, and the checker fixture still uses `tmatmul_program_dpa`.

- [ ] **Step 3: Remove the stale manifest entries**

In `series.manifest`:

- Delete the `drivers/cxl/tmatmul_identity.h` line from `[custom-dirty-reference-sha256]`.
- Replace rationale 09 with this CXLTEE-only statement:

```text
09=Limit the endpoint driver to PF0 CXL.mem lifecycle and HDM safety; no accelerator identity probe, CSR miscdevice, command engine, private accelerator ioctl, or PCI bus-master enable is part of this bundle.
```

- Update `test_manifest_records_exact_provenance_and_port_scope()` to expect the new rationale text `Limit the endpoint driver to PF0 CXL.mem lifecycle`.

- [ ] **Step 4: Replace the TMM1-specific negative checker fixture**

In `test_preload_rejects_unsupported_effective_modprobe_option()`, keep the unsupported-option behavior but use a generic name:

```python
config.write_text(
    "options cxl_type2_accel enable_memdev=0 unsupported_legacy_option=1\n"
    "options cxl_acpi rch_parent_uid=3 type2_override_enable=1\n",
    encoding="utf-8",
)
```

Replace its TMM1-specific assertion with:

```python
self.assertIn("cxl_type2_accel.unsupported_legacy_option", result.stdout)
```

- [ ] **Step 5: Run focused driver tests and verify GREEN**

Run:

```bash
python3 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py \
  SourceBundleTests.test_tmm1_capability_residue_is_absent \
  SourceBundleTests.test_ia780i_probe_rejects_every_function_except_pf0 \
  SourceBundleTests.test_manifest_records_exact_provenance_and_port_scope
python3 kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py \
  ModuleCheckerMutationTests.test_preload_rejects_unsupported_effective_modprobe_option
```

Expected: all four tests report `OK`; the production driver remains free of TMM1/bus-master code and the staging script still archives the obsolete configuration.

- [ ] **Step 6: Commit the driver-bundle change**

```bash
git add kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py \
  kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py \
  kernel_driver/ubuntu-7.0.0-30/series.manifest
git commit -m "fix: remove TMM1 residue from CXLTEE driver bundle"
```

### Task 2: Return zero-filled OKAY responses for denied reads

**Files:**
- Modify: `hardware_test_design/common/rv64/cxltee_axi_admission_gate.sv`
- Test: `hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv`

**Interfaces:**
- Consumes: the existing AXI admission decision inputs and registered denied-read state machine.
- Produces: locally generated zero-filled read bursts with the captured AXI ID, correct length/`RLAST`, `RRESP=2'b00`, and no downstream `m_arvalid`; denied writes still return `2'b11`.

- [ ] **Step 1: Confirm the existing failing RTL regression**

The testbench already requires `s_rresp == 2'b00`, zero data, the original ID and burst length, and `!m_arvalid` for a denied read. Run:

```bash
build_dir=$(mktemp -d /tmp/cxltee-admission.XXXXXX)
CCACHE_DISABLE=1 verilator --binary --timing -Wall -Wno-fatal \
  --top-module tb_cxltee_axi_admission_gate --Mdir "$build_dir" \
  hardware_test_design/common/rv64/cxltee_axi_admission_gate.sv \
  hardware_test_design/common/rv64/tb/tb_cxltee_axi_admission_gate.sv
"$build_dir/Vtb_cxltee_axi_admission_gate"
```

Expected: `FAIL: pre-session read synthesizes zero-filled OKAY burst locally` because denied reads currently return `AXI_DECERR`.

- [ ] **Step 2: Implement the minimal response-code change**

In `cxltee_axi_admission_gate.sv`, define both response constants and use `AXI_OKAY` only for locally denied reads:

```systemverilog
localparam logic [1:0] AXI_OKAY   = 2'b00;
localparam logic [1:0] AXI_DECERR = 2'b11;
```

```systemverilog
assign s_rresp = read_admitted ? m_rresp : AXI_OKAY;
```

Update the module comment so it says denied reads complete locally with zero-filled `OKAY`, while denied writes complete with `DECERR`.

- [ ] **Step 3: Rerun the focused RTL regression**

Repeat the Step 1 Verilator commands with a new temporary build directory.

Expected: `ALL cxltee_axi_admission_gate TESTS PASSED`; admitted traffic still passes through, denied reads never assert `m_arvalid`, and denied writes remain `DECERR`.

- [ ] **Step 4: Commit the RTL change without absorbing other testbench edits**

The testbench expectation predates this implementation and is already dirty. Stage only the production RTL file unless the final diff proves a testbench hunk belongs exclusively to this task:

```bash
git add hardware_test_design/common/rv64/cxltee_axi_admission_gate.sv
git commit -m "fix: zero-fill denied CXLTEE reads"
```

### Task 3: Run offline regression gates and review the final scope

**Files:**
- Verify: `kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py`
- Verify: `kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py`
- Verify: `kernel_driver/ubuntu-7.0.0-30/tests/build_contract_cases.py`
- Verify: `scripts/run_cxltee_security_rtl_tests.py`
- Verify: final path-limited Git diff and status

**Interfaces:**
- Consumes: the Task 1 driver-bundle contract and Task 2 RTL behavior.
- Produces: offline evidence that both requested fixes pass focused and broader regression gates without modifying live hardware.

- [ ] **Step 1: Run the complete driver-bundle test suites**

```bash
python3 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py
python3 kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py
python3 kernel_driver/ubuntu-7.0.0-30/tests/build_contract_cases.py
```

Expected: every suite reports `OK`; skips are acceptable only when the suite explicitly identifies an unavailable external prerequisite.

- [ ] **Step 2: Run the complete CXLTEE security RTL suite**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: all 24 RTL groups and the trust-control lint gate pass, including `RTL_TEST=tb_cxltee_axi_admission_gate PASS`.

- [ ] **Step 3: Verify TMM1 absence and preserved migration behavior**

```bash
rg -n -i "tmm1|tmatmul|miscdevice|misc_register|pci_set_master|0x1c0000" \
  kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl_type2_accel.c \
  kernel_driver/ubuntu-7.0.0-30/series.manifest \
  kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py
rg -n "cxl-type2-tmatmul.conf" \
  kernel_driver/ubuntu-7.0.0-30/stage-7.0-safe.sh
```

Expected: the first search has no matches; the second finds exactly the intentional legacy-config migration entry.

- [ ] **Step 4: Review only the intended paths**

```bash
git status --short
git diff --check HEAD^ -- \
  kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py \
  kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py \
  kernel_driver/ubuntu-7.0.0-30/series.manifest \
  hardware_test_design/common/rv64/cxltee_axi_admission_gate.sv
```

Expected: no whitespace errors; unrelated pre-existing dirty/generated files remain untouched and uncommitted.
