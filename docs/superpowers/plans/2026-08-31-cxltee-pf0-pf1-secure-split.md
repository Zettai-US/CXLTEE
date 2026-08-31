# CXLTEE PF0/PF1 Secure Split Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Keep PF0 host-owned as a deterministic devdax-backed CXL.mem bulk path, assign only PF1 to VFIO, move all sensitive control pages to PF1, and produce a timing-clean PF-split SOF.

**Architecture:** Work proceeds in two independently testable tracks. The software track extends the exact Ubuntu 7.0 replacement bundle with a selective `dax_cxl` policy and makes the VFIO binder PF1-only; it can be developed and validated with the existing timing-met host-CXL SOF. The RTL track moves the three secure MMIO pages from `ip2cafu_avmm_*` to `ip2csr_avmm_*`, removes the active Vortex/example CSR termination, preserves PF0 CXL.mem unchanged, and builds the existing host-CXL Quartus revision as the final artifact.

**Tech Stack:** Linux 7.0 CXL and DAX drivers, Kbuild/modversions, Python `unittest`, Bash/sysfs, SystemVerilog Avalon-MM, Verilator, Quartus Pro 25.1, Intel Agilex 7 R-Tile CXL Type-2.

---

## Scope and file map

The implementation deliberately excludes QEMU/TDX devdax mapping and the GPU zero-copy measurement. Those are the next integration plan after the driver and SOF milestones pass independently.

Driver ownership and devdax policy:

- Modify `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl.h` to add one internal region flag selecting device-dax for the Type-2 auto-region.
- Modify `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl_type2_accel.c` to set that flag before region attachment and clear it on attach failure.
- Create `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/dax_bus.h` from the exact Ubuntu 7.0 DAX private header.
- Create `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/dax_cxl.c` from the exact Ubuntu 7.0 source, changing only the resource flags and `memmap_on_memory` selection for the Type-2 flag.
- Modify the bundle Makefile, manifests, builder, checker, stage script, README, and existing Python contract tests so `dax_cxl.ko` becomes the sixth authenticated replacement module.

PF1-only VFIO ownership:

- Create `scripts/check_cxl_pf_split_state.py` as the read-only, fixture-testable preflight authority.
- Create `scripts/tests/test_cxl_pf_split_state.py` with synthetic sysfs/dev fixtures.
- Modify `scripts/bind_cxl_secured_vfio.sh` to accept a PF1 BDF, derive the sibling PF0, run the preflight before mutation, bind only PF1, verify PF0 again afterward, and roll PF1 back on failure.
- Create `scripts/tests/test_bind_cxl_secured_vfio.sh` with fake sysfs and command shims.

RTL and SOF:

- Create `scripts/check_cxltee_pf_split.py` to pin the intended PF routing structurally and mutation-test the checker.
- Modify `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv` to decode and respond to PF1 secure pages directly.
- Modify `hardware_test_design/ed_top_wrapper_typ2.sv` to remove the active `ex_default_csr`/Vortex termination and the now-unused PF1 pass-through ports.
- Create `scripts/create_pf_split_revision.tcl` and `scripts/check_cxltee_pf_split_profile.py` for a reproducible production revision that does not overwrite the current host-CXL SOF.
- Modify `scripts/check_cxl_preflash_gate.py` and obsolete VFIO-only checks to recognize the PF split as the production path.
- Modify `scripts/build_cxltee_sof.sh` so a restricted revision argument can build `cxltyp2_ed_pf_split` into `output_files/pf_split` without weakening the existing signoff gates.

## Task 1: Pin the selective Type-2 devdax contract in tests

**Files:**
- Modify: `kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py`
- Modify: `kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py`
- Modify: `kernel_driver/ubuntu-7.0.0-30/tests/build_contract_cases.py`

- [ ] **Step 1: Add failing source-contract tests for the region flag and selective DAX policy**

Add the following test method, adapting only the existing file-reading helper name if the test class already provides one:

```python
def test_type2_region_requests_devdax_before_attach(self):
    header = read_source("src/drivers/cxl/cxl.h")
    driver = read_source("src/drivers/cxl/cxl_type2_accel.c")
    dax = read_source("src/drivers/cxl/dax_cxl.c")

    self.assertIn("CXL_REGION_F_TYPE2_DEVDAX", header)
    attach = c_function(driver, "cxl_type2_attach_auto_region")
    self.assertLess(
        attach.index("set_bit(CXL_REGION_F_TYPE2_DEVDAX"),
        attach.index("cxl_add_to_region(cxled)"),
    )
    self.assertIn("clear_bit(CXL_REGION_F_TYPE2_DEVDAX", attach)
    self.assertIn("IORESOURCE_DAX_STATIC", dax)
    self.assertIn("IORESOURCE_DAX_KMEM", dax)
    self.assertRegex(dax, r"type2_devdax\s*\?\s*IORESOURCE_DAX_STATIC")
    self.assertRegex(dax, r"memmap_on_memory\s*=\s*!type2_devdax")
```

Also add a mutation that replaces `IORESOURCE_DAX_STATIC` with `IORESOURCE_DAX_KMEM` in the Type-2 branch and require the test to reject it.

- [ ] **Step 2: Add failing six-module bundle assertions**

Update the expected set everywhere to:

```python
EXPECTED_MODULES = {
    "cxl_core.ko",
    "cxl_port.ko",
    "cxl_acpi.ko",
    "cxl_cache.ko",
    "cxl_type2_accel.ko",
    "dax_cxl.ko",
}
```

Require `dax_cxl.ko` to depend on the replacement `cxl_core.ko`, have no module parameters, and retain `MODULE_IMPORT_NS("CXL")`.

- [ ] **Step 3: Run the focused tests and confirm the new assertions fail**

Run:

```bash
python3 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py
python3 kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py
python3 kernel_driver/ubuntu-7.0.0-30/tests/build_contract_cases.py
```

Expected: failures identify missing `dax_cxl.c`, missing `CXL_REGION_F_TYPE2_DEVDAX`, and an expected-module mismatch. Existing tests must not fail for unrelated reasons.

- [ ] **Step 4: Commit the failing contract tests**

```bash
git add kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py \
        kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py \
        kernel_driver/ubuntu-7.0.0-30/tests/build_contract_cases.py
git commit -m "test: pin Type-2 devdax bundle contract"
```

## Task 2: Implement the Type-2-only devdax policy

**Files:**
- Modify: `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl.h`
- Modify: `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl_type2_accel.c`
- Create: `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/dax_bus.h`
- Create: `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/dax_cxl.c`
- Modify: `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/Makefile`

- [ ] **Step 1: Add one internal CXL region flag**

After `CXL_REGION_F_NORMALIZED_ADDRESSING`, add:

```c
/* Keep an accelerator-owned volatile region in device-dax mode. */
#define CXL_REGION_F_TYPE2_DEVDAX 4
```

This is an internal flag in the replacement module set; do not change an exported function prototype or UAPI structure.

- [ ] **Step 2: Set the flag before automatic region attachment**

In `cxl_type2_attach_auto_region()`, require a non-NULL region, set the flag before `cxl_add_to_region()`, and clear it if attachment fails:

```c
if (!cxled->cxld.region) {
    rc = -ENXIO;
    goto out_put;
}
set_bit(CXL_REGION_F_TYPE2_DEVDAX, &cxled->cxld.region->flags);
rc = cxl_add_to_region(cxled);
if (rc) {
    clear_bit(CXL_REGION_F_TYPE2_DEVDAX,
              &cxled->cxld.region->flags);
    goto out_put;
}
```

Retain the existing committed-state, x1 target, and decoder-position checks.

- [ ] **Step 3: Vendor the exact Ubuntu DAX private interface**

Create `dax_bus.h` from `/usr/src/linux-source-7.0.0/linux-source-7.0.0.tar.bz2`, member `linux-source-7.0.0/drivers/dax/bus.h`. Preserve its declarations and both `IORESOURCE_DAX_STATIC` and `IORESOURCE_DAX_KMEM` definitions byte-for-byte apart from an include-guard rename if required by the bundle.

- [ ] **Step 4: Add the selective replacement `dax_cxl` driver**

Start from the exact Ubuntu 7.0 `drivers/dax/cxl.c` and change the probe body only as follows:

```c
bool type2_devdax = test_bit(CXL_REGION_F_TYPE2_DEVDAX, &cxlr->flags);
unsigned long flags = type2_devdax ? IORESOURCE_DAX_STATIC
                                   : IORESOURCE_DAX_KMEM;

dax_region = alloc_dax_region(dev, cxlr->id, &cxlr_dax->hpa_range, nid,
                              PMD_SIZE, flags);
if (!dax_region)
    return -ENOMEM;

data = (struct dev_dax_data) {
    .dax_region = dax_region,
    .id = -1,
    .size = range_len(&cxlr_dax->hpa_range),
    .memmap_on_memory = !type2_devdax,
};
```

Use `#include "cxl.h"` and `#include "dax_bus.h"` for the bundle-local paths. All non-Type-2 CXL regions must retain the stock KMEM behavior.

- [ ] **Step 5: Add `dax_cxl.ko` to external Kbuild**

Append:

```make
obj-m += dax_cxl.o
```

Do not add `dax_kmem`, `device_dax`, or unrelated DAX sources to this bundle.

- [ ] **Step 6: Run the source tests**

Run `python3 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py`.

Expected: zero exit, including the static-vs-kmem mutation test.

- [ ] **Step 7: Commit the selective policy**

```bash
git add kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl.h \
        kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl_type2_accel.c \
        kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/dax_bus.h \
        kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/dax_cxl.c \
        kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/Makefile
git commit -m "feat: keep Type-2 CXL regions in devdax mode"
```

## Task 3: Extend the authenticated bundle and staging flow to six modules

**Files:**
- Modify: `kernel_driver/ubuntu-7.0.0-30/series.manifest`
- Modify: `kernel_driver/ubuntu-7.0.0-30/source.sha256`
- Modify: `kernel_driver/ubuntu-7.0.0-30/build.sh`
- Modify: `kernel_driver/ubuntu-7.0.0-30/tools/check_modules.py`
- Modify: `kernel_driver/ubuntu-7.0.0-30/stage-7.0-safe.sh`
- Modify: `kernel_driver/ubuntu-7.0.0-30/README.md`

- [ ] **Step 1: Extend provenance without hiding the policy delta**

Add official baseline hashes for `drivers/dax/cxl.c` and `drivers/dax/bus.h`, add a ported-change rationale stating that only Type-2 auto-regions select device-dax, and change the module-set declaration to:

```text
replacement=cxl_core,cxl_port,cxl_acpi,cxl_cache,cxl_type2_accel,dax_cxl
external_existing_dependencies=cxl_mem,cxl_pmem
```

Recompute `source.sha256` only after all driver sources are final. Then run `(cd kernel_driver/ubuntu-7.0.0-30 && sha256sum -c source.sha256)` and expect every source to report `OK`.

- [ ] **Step 2: Publish exactly six modules**

Change `build.sh`'s ordered array to:

```bash
expected_modules=(
  cxl_core.ko cxl_port.ko cxl_acpi.ko cxl_cache.ko
  cxl_type2_accel.ko dax_cxl.ko
)
```

Update verification text from “five” to “six”. Preserve atomic publication, reproducibility comparison, and exact-ABI preflight behavior.

- [ ] **Step 3: Teach the ELF checker the new module contract**

Add `dax_cxl.ko` to `EXPECTED_MODULES`, set its parameter contract to `{}`, require its dependency closure to include the replacement `cxl_core`, and require the CXL namespace import. Do not loosen existing CRC or export checks.

- [ ] **Step 4: Stage the replacement `dax_cxl` transactionally**

Add `dax_cxl` to both module loops in `stage-7.0-safe.sh`. Before installing, copy the resolved stock `dax_cxl.ko.zst` into the unique backup. After `depmod`, require `/usr/sbin/modinfo -k "$target" -n dax_cxl` to resolve to `/lib/modules/$target/updates/cxltee/dax_cxl.ko`, and require the rebuilt initramfs to contain that replacement path.

- [ ] **Step 5: Run all bundle contract tests**

```bash
./kernel_driver/ubuntu-7.0.0-30/tests/verify_kernel_cases.sh
python3 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py
python3 kernel_driver/ubuntu-7.0.0-30/tests/module_checker_cases.py
python3 kernel_driver/ubuntu-7.0.0-30/tests/build_contract_cases.py
```

Expected: all suites exit zero.

- [ ] **Step 6: Build and verify the exact-ABI bundle**

```bash
./kernel_driver/ubuntu-7.0.0-30/build.sh
./kernel_driver/ubuntu-7.0.0-30/check-modules.sh
```

Expected: six modules are published, every hash and modversion check passes, and `verification.txt` says `NOT INSTALLED / NOT LOADED`.

- [ ] **Step 7: Commit the bundle extension**

```bash
git add kernel_driver/ubuntu-7.0.0-30/series.manifest \
        kernel_driver/ubuntu-7.0.0-30/source.sha256 \
        kernel_driver/ubuntu-7.0.0-30/build.sh \
        kernel_driver/ubuntu-7.0.0-30/tools/check_modules.py \
        kernel_driver/ubuntu-7.0.0-30/stage-7.0-safe.sh \
        kernel_driver/ubuntu-7.0.0-30/README.md
git commit -m "build: publish selective dax_cxl replacement"
```

## Task 4: Make VFIO assignment PF1-only and fail closed

**Files:**
- Create: `scripts/check_cxl_pf_split_state.py`
- Create: `scripts/tests/test_cxl_pf_split_state.py`
- Modify: `scripts/bind_cxl_secured_vfio.sh`
- Create: `scripts/tests/test_bind_cxl_secured_vfio.sh`

- [ ] **Step 1: Write fixture tests for the read-only preflight**

Build temporary sysfs fixtures for sibling functions `.0` and `.1` and assert:

Create separate methods named `test_accepts_pf0_driver_devdax_and_unbound_pf1`,
`test_rejects_pf0_not_bound_to_type2_driver`,
`test_rejects_missing_pf0_memdev_region_or_dax`,
`test_rejects_pf1_function_number_zero`, `test_rejects_identity_mismatch`,
`test_rejects_missing_pf1_iommu_group`, and
`test_rejects_pf0_and_pf1_in_same_iommu_group`. The acceptance case expects
exit zero and a JSON object containing both BDFs, the devdax name, base, size,
and distinct IOMMU groups. Each rejection case expects nonzero exit and its
specific invariant in stderr.

The fixture must model the real ownership chain with symlinks from PF0 to its `memN`, committed `regionN`, `dax_regionN`, and `daxN.M` character device.

- [ ] **Step 2: Run the preflight tests and confirm failure**

Run `python3 -m unittest -v scripts.tests.test_cxl_pf_split_state`.

Expected: import/file-not-found failure for `check_cxl_pf_split_state.py`.

- [ ] **Step 3: Implement the read-only preflight**

Provide this CLI contract:

```text
check_cxl_pf_split_state.py --pf1 0000:15:00.1 \
  [--expected-bytes 0x800000000] [--sysfs-root /sys] [--dev-root /dev]
```

It shall derive `.0` from `.1`, require identity `8086:0ddb`, require PF0's driver basename `cxl_type2_accel`, verify the full PF0-to-devdax ownership chain and exact byte size, verify both IOMMU groups, and print one machine-readable JSON object only on success. Any missing or ambiguous relationship is an error.

- [ ] **Step 4: Write binder transaction tests**

Use fake `modprobe`, `tee`, `readlink`, and `lspci` commands plus a synthetic sysfs tree to prove:

- preflight failure performs no write or unbind;
- success writes only PF1 `driver_override` and PF1 `driver/unbind`;
- no path containing the PF0 BDF is ever a mutation target;
- post-bind preflight failure restores PF1's prior override/binding; and
- default invocation selects `.1`, never both functions.

- [ ] **Step 5: Replace the two-function binder with a PF1-only transaction**

The script shall accept exactly zero or one BDF, reject any BDF not ending in `.1`, invoke the Python preflight before and after binding, capture PF1's prior driver and override, and install an `ERR` trap that restores PF1. Remove the loop over arbitrary BDFs. The mutation sequence is:

```bash
preflight --pf1 "$pf1"
modprobe vfio-pci
write PF1 driver_override=vfio-pci
unbind PF1 only when its current driver is not vfio-pci
write PF1 BDF to drivers_probe
verify PF1 driver is vfio-pci
postflight --pf1 "$pf1" --require-pf1-vfio
```

- [ ] **Step 6: Run both script suites**

```bash
python3 -m unittest -v scripts.tests.test_cxl_pf_split_state
bash scripts/tests/test_bind_cxl_secured_vfio.sh
```

Expected: all cases pass and mutation logs contain no PF0 write target.

- [ ] **Step 7: Commit the PF1-only handoff**

```bash
git add scripts/check_cxl_pf_split_state.py \
        scripts/tests/test_cxl_pf_split_state.py \
        scripts/bind_cxl_secured_vfio.sh \
        scripts/tests/test_bind_cxl_secured_vfio.sh
git commit -m "feat: bind only CXLTEE PF1 to VFIO"
```

## Task 5: Prove the PF split structurally before editing RTL

**Files:**
- Create: `scripts/check_cxltee_pf_split.py`
- Create: `scripts/check_cxltee_pf_split_profile.py`

- [ ] **Step 1: Write the structural audit and its mutations**

Require the key, control, and attestation pages at `10'h000`, `10'h001`, and `10'h002` to decode from `ip2csr_avmm_address`. Require block-side clocks/resets and read/write signals from PF1. Reject secure-page connections to `ip2cafu_avmm_*`, an active `ex_default_csr_top`, and all `vx_*` placeholder state. Require PF0's raw CAFU interface to reach the wrapper.

Mutation-test changing one address decode, clock, or read signal back to PF0; reinserting `ex_default_csr_top`; and making a reserved PF1 read produce no completion.

- [ ] **Step 2: Add the dedicated PF-split build-profile gate**

Require `CXL_SECURED_BOOTSTRAP`, reject `CXL_SECURED_VFIO_ONLY` and `DIAG_MASK_DVSEC_HDM`, call the PF-split audit, and require revision `cxltyp2_ed_pf_split` with output directory `output_files/pf_split`.

- [ ] **Step 3: Run the gates and confirm failure on current RTL**

```bash
python3 scripts/check_cxltee_pf_split.py
python3 scripts/check_cxltee_pf_split_profile.py
```

Expected: failures report PF0 secure-page ownership and the active `ex_default_csr_top`/Vortex block.

- [ ] **Step 4: Commit the failing structural gates**

```bash
git add scripts/check_cxltee_pf_split.py scripts/check_cxltee_pf_split_profile.py
git commit -m "test: pin CXLTEE PF0 PF1 RTL split"
```

## Task 6: Move the secure control pages to PF1

**Files:**
- Modify: `hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv`
- Modify: `hardware_test_design/ed_top_wrapper_typ2.sv`
- Modify: `hardware_test_design/cxltyp2_ed.qsf`
- Create: `scripts/create_pf_split_revision.tcl`

- [ ] **Step 1: Remove PF1 termination from the wrapper interface**

Delete the wrapper's `csr2ip_avmm_*` outputs and `ip2csr_avmm_*` inputs, remove their top-level instance connections, and delete the active `ex_default_csr_top`, `read_delay`, `vx_*`, and synthetic completion state from `ed_top_wrapper_typ2.sv`. Remove the two now-unused `ex_default_csr` source assignments from the authoritative QSF.

- [ ] **Step 2: Decode the three pages from PF1 in the active top**

```systemverilog
assign pf1_bar_key_hit =
    (ip2csr_avmm_address[21:12] == 10'h000);
assign pf1_bar_control_hit =
    (ip2csr_avmm_address[21:12] == 10'h001);
assign pf1_bar_attest_hit =
    (ip2csr_avmm_address[21:12] == 10'h002);
assign pf1_bar_reserved = !(pf1_bar_key_hit ||
                            pf1_bar_control_hit ||
                            pf1_bar_attest_hit);
```

Connect key mailbox and control window directly to the PF1 clock, reset, address, data, byte-enable, read, and write signals. Connect the attestation CDC master side to the same PF1 interface.

- [ ] **Step 3: Add a total PF1 response mux**

```systemverilog
assign csr2ip_avmm_waitrequest =
    pf1_bar_key_hit     ? kim_avmm_waitrequest :
    pf1_bar_control_hit ? pull_avmm_waitrequest :
    pf1_bar_attest_hit  ? !attest_cdc_ready : 1'b0;

assign csr2ip_avmm_readdata =
    pf1_bar_key_hit     ? kim_avmm_readdata :
    pf1_bar_control_hit ? pull_avmm_readdata :
    pf1_bar_attest_hit  ? attest_cdc_readdata : 64'h0;

assign csr2ip_avmm_readdatavalid =
    pf1_bar_key_hit     ? kim_avmm_readdatavalid :
    pf1_bar_control_hit ? pull_avmm_readdatavalid :
    pf1_bar_attest_hit  ? attest_cdc_readdatavalid :
                          (ip2csr_avmm_read && pf1_bar_reserved);
```

Reserved writes have no side effects. Poisoned or malformed requests must not reach a sensitive block.

- [ ] **Step 4: Restore PF0 as an unintercepted CXL control path**

Pass `ip2cafu_avmm_write` and `ip2cafu_avmm_read` directly to the wrapper. The PF0 return path remains exclusively `wrapper_cafu2ip_avmm_*`. Do not modify HDM AXI, DDR, AES-GCM, admission, or memory-controller wiring.

- [ ] **Step 5: Generate and validate the dedicated PF-split revision**

```bash
/opt/altera_pro/25.1/quartus/bin/quartus_sh \
  -t scripts/create_pf_split_revision.tcl
python3 scripts/check_cxltee_pf_split.py
python3 scripts/check_cxltee_pf_split_profile.py
```

The generator shall clone `cxltyp2_ed`, replace the inherited macro list with
`IA780I`, `SYNTHESIS`, and `CXL_SECURED_BOOTSTRAP`, set the output directory to
`output_files/pf_split`, and register `cxltyp2_ed_pf_split` in the QPF. Expected:
both checks print `PASS`; the existing `output_files/host_cxl` artifact is
unchanged.

- [ ] **Step 6: Run the complete local RTL/security suite**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
python3 scripts/check_cxltee_secure_datapath_structure.py
python3 scripts/check_secure_session_control.py
python3 scripts/check_two_slice_32g_contract.py
```

Expected: all tests pass. Existing HDM datapath checks must be unchanged because PF0 bulk wiring did not move.

- [ ] **Step 7: Commit the RTL split**

```bash
git add hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv \
        hardware_test_design/ed_top_wrapper_typ2.sv \
        hardware_test_design/cxltyp2_ed.qsf \
        scripts/create_pf_split_revision.tcl
git commit -m "feat: move CXLTEE security control to PF1"
```

## Task 7: Make the signoff build revision-aware and generate the SOF

**Files:**
- Modify: `scripts/build_cxltee_sof.sh`
- Modify: `scripts/check_cxl_preflash_gate.py`
- Modify: `scripts/check_cxl_secured_bootstrap.py`
- Modify: `scripts/check_cxl_vfio_only_bootstrap.py`
- Modify: `scripts/check_hdm_memory_path.py`

- [ ] **Step 1: Add failing build-profile tests**

Add assertions that `CXLTEE_REVISION` accepts only `cxltyp2_ed` or `cxltyp2_ed_pf_split`, derives the QSF/output paths from that allowlist, and runs `check_cxltee_pf_split.py` for the PF-split production revision. Reject arbitrary names and path separators.

- [ ] **Step 2: Implement the restricted revision selector**

```bash
revision="${CXLTEE_REVISION:-cxltyp2_ed}"
case "$revision" in
  cxltyp2_ed)
    output_subdir="output_files"
    ;;
  cxltyp2_ed_pf_split)
    output_subdir="output_files/pf_split"
    ;;
  *)
    echo "ERROR: unsupported CXLTEE_REVISION: $revision" >&2
    exit 64
    ;;
esac
```

Set SOF/report paths from `output_subdir`, include the PF-split audit in the security-input hash, and run the PF-split profile check before synthesis for `cxltyp2_ed_pf_split`.

- [ ] **Step 3: Supersede VFIO-only assumptions in preflash checks**

For `cxltyp2_ed_pf_split`, require host CXL.mem advertisement, PF0/PF1 split, and absence of `CXL_SECURED_VFIO_ONLY`. Keep the old VFIO-only checker only for the legacy base image and make its output explicitly say it is not the PF-split production artifact.

- [ ] **Step 4: Run all pre-build gates**

```bash
python3 scripts/check_cxltee_pf_split.py
python3 scripts/check_cxltee_pf_split_profile.py
python3 scripts/check_cxl_preflash_gate.py \
  --qsf hardware_test_design/cxltyp2_ed_pf_split.qsf
```

Expected: all report `PASS` for the host-CXL revision.

- [ ] **Step 5: Launch one clean full Quartus compile**

```bash
env CXLTEE_REVISION=cxltyp2_ed_pf_split \
    CXLTEE_SIGNOFF_STAGING_DIR=/tmp/cxltee-pf-split-signoff \
    QUARTUS_BIN_DIR=/opt/altera_pro/25.1/quartus/bin \
    scripts/build_cxltee_sof.sh
```

Expected terminal markers:

```text
CXLTEE_BUILD_STAGE=synthesis PASS
CXLTEE_BUILD_STAGE=fitter PASS
CXLTEE_BUILD_STAGE=timing PASS
CXLTEE_BUILD_STAGE=assembler PASS
```

The compile log must also contain `Timing requirements were met`, `Quartus Prime Assembler was successful`, and `Quartus Prime Full Compilation was successful` with zero errors.

- [ ] **Step 6: Hash and record the artifact**

```bash
stat hardware_test_design/output_files/pf_split/cxltyp2_ed_pf_split.sof
sha256sum hardware_test_design/output_files/pf_split/cxltyp2_ed_pf_split.sof
rg -n "Timing requirements were met|Assembler was successful|Full Compilation was successful|Error \(" \
  hardware_test_design/output_files/pf_split/*.log \
  hardware_test_design/*.log
```

Expected: the SOF timestamp is newer than build start, its hash differs from the pre-split image, all three success markers are present, and no Quartus error is present. Record the exact path, byte size, UTC timestamp, SHA-256, compile log, and reviewed critical warnings in the handoff.

- [ ] **Step 7: Commit the reproducible build changes**

```bash
git add scripts/build_cxltee_sof.sh \
        scripts/check_cxl_preflash_gate.py \
        scripts/check_cxl_secured_bootstrap.py \
        scripts/check_cxl_vfio_only_bootstrap.py \
        scripts/check_hdm_memory_path.py
git commit -m "build: generate host-CXL PF-split SOF"
```

## Task 8: Validate the driver with the current SOF, then validate the split SOF

**Files:**
- Modify: `kernel_driver/ubuntu-7.0.0-30/README.md`
- Modify: `docs/HW-HANDOFF.md`

- [ ] **Step 1: Preserve the current timing-met SOF identity**

Record:

```text
hardware_test_design/output_files/host_cxl/cxltyp2_ed_host_cxl.sof
SHA-256 d00f9aeb8fe38cbc351160f6f6348ca00a5d170e41b5d831475eae84b108a86f
```

Use it only for PF0 advertisement, driver/devdax, PF1 isolation, and mapping experiments. Do not call it proof of the final PF1 security boundary.

- [ ] **Step 2: Stage the six-module bundle at a controlled reboot checkpoint**

After explicit confirmation that the host is ready for an initramfs-changing operation, run:

```bash
sudo kernel_driver/ubuntu-7.0.0-30/stage-7.0-safe.sh
```

Expected: the script prints a unique recovery backup; all six modules resolve to `updates/cxltee`; it does not load modules, bind devices, flash, or reboot.

- [ ] **Step 3: Boot the current host-CXL SOF and prove PF0 devdax ownership**

After the controlled reboot, collect:

```bash
uname -r
lspci -nnk -s 15:00.0
lspci -nnk -s 15:00.1
cxl list -vv
daxctl list -vv
ls -l /dev/dax*
dmesg | rg -i "cxl|dax|15:00|0ddb|hdm|decoder|region"
```

Expected: PF0 is bound to `cxl_type2_accel`, PF1 is separately available, `mem0` and a committed region exist, `/dev/daxN.M` exists, and no memory block from that range is onlined as System RAM.

- [ ] **Step 4: Bind only PF1 and revalidate PF0**

```bash
sudo scripts/bind_cxl_secured_vfio.sh 0000:15:00.1
python3 scripts/check_cxl_pf_split_state.py \
  --pf1 0000:15:00.1 --require-pf1-vfio
```

Expected: PF1 uses `vfio-pci`; PF0 remains on `cxl_type2_accel`; the same region and devdax node remain registered. Do not issue payload writes during this ownership-only checkpoint.

- [ ] **Step 5: Flash the new PF-split SOF and repeat the same topology proof**

After the new SOF is delivered and explicitly selected for flashing, repeat Steps 3 and 4. Then use a bounded write/readback/restore test only after an authenticated PF1 session authorizes the exact test range.

- [ ] **Step 6: Document evidence and commit**

Update the README and hardware handoff with the module hashes, recovery backup, SOF hash, BDFs, IOMMU groups, HDM base/size, devdax identity, and the exact boundary between current-SOF driver proof and new-SOF security proof.

```bash
git add kernel_driver/ubuntu-7.0.0-30/README.md docs/HW-HANDOFF.md
git commit -m "docs: record PF-split driver and board evidence"
```

## Final verification

- [ ] Run every driver source, build, checker, and binder test again.
- [ ] Run the complete CXLTEE RTL/security suite and PF-split structural audit.
- [ ] Confirm the six-module bundle hashes and exact ABI.
- [ ] Confirm the final Quartus log has zero errors and all three success markers.
- [ ] Confirm the final SOF is fresh and record its SHA-256.
- [ ] Confirm PF0 remains host-driver-owned and devdax-backed after PF1 VFIO bind.
- [ ] Confirm no result is described as TD zero-copy proof until the separate QEMU/TDX mapping plan passes.
