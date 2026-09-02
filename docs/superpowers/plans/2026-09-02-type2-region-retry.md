# Type-2 Region Retry Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the Linux 7.0 Type-2 driver reconstruct and attach a fresh device-DAX region after the expected pre-upstream bootstrap attach failure.

**Architecture:** The CXL core owns region lifetime and applies the Type-2 device-DAX flag atomically when it constructs a region for a DEVMEM endpoint under a Type-2 root decoder. The accelerator driver adopts or programs the upstream decoder, retries `cxl_add_to_region()` without depending on the failed region object, and validates the new committed Type-2 region before enabling CXL.mem.

**Tech Stack:** Linux 7.0 CXL core and out-of-tree modules in C, Python `unittest` source-contract tests, kbuild, initramfs-tools, and CXL/DAX sysfs inspection.

**Spec:** `docs/superpowers/specs/2026-09-02-type2-region-retry-design.md`

## Global Constraints

- Preserve rollback of failed automatic region attachments; no incomplete region or stale target may survive.
- Set `CXL_REGION_F_TYPE2_DEVDAX` before construction, target attachment, and any possible region driver probe.
- Require both `CXL_DECODER_DEVMEM` and `CXL_DECODER_F_TYPE2` for automatic Type-2 device-DAX policy.
- Keep activation fail-closed: retry or validation failure must occur before CXL.mem enablement.
- Keep `dax_cxl` on `IORESOURCE_DAX_STATIC` with `memmap_on_memory=false` for Type-2 regions.
- Use fixed device ID 0 for the single static Type-2 DAX device; retain dynamic ID `-1` for non-Type-2/kmem regions.
- Supply the static Type-2 device with a one-range `dev_pagemap` covering the
  exact HDM range; retain a null page map for non-Type-2/kmem regions.
- Preserve DVSEC-derived capacity: `type2_hpa_size=0`, expected live size `0x800000000`.
- Live verification is read-only and performs no payload access.

---

### Task 1: Express the retry and policy ordering as a failing test

**Files:**
- Modify: `kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py:1405-1438`
- Test: `kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py`

**Interfaces:**
- Consumes: existing `c_function()` and `assert_in_order()` helpers.
- Produces: contracts for `construct_region()`, `cxl_type2_attach_auto_region()`, and `cxl_type2_validate_auto_region_locked()`.

- [ ] **Step 1: Replace the stale driver-owned tagging assertions**

Update `test_type2_region_requests_devdax_before_attach()` with these assertions while retaining its existing `dax_cxl.c` resource-mode checks:

```python
region = read(CXL / "core" / "region.c")
construct = c_function(region, "construct_region")
attach = c_function(driver, "cxl_type2_attach_auto_region")
validate = c_function(driver, "cxl_type2_validate_auto_region_locked")

self.assertIn("CXL_DECODER_DEVMEM", construct)
self.assertIn("CXL_DECODER_F_TYPE2", construct)
assert_in_order(
    self,
    construct,
    "cxlr = __create_region",
    "set_bit(CXL_REGION_F_TYPE2_DEVDAX",
    "rc = __construct_region",
)
assert_in_order(
    self,
    attach,
    "cxl_add_to_region(cxled)",
    "cxl_type2_validate_auto_region_locked",
)
self.assertNotIn("set_bit(CXL_REGION_F_TYPE2_DEVDAX", attach)
self.assertNotIn("clear_bit(CXL_REGION_F_TYPE2_DEVDAX", attach)
self.assertNotIn("if (!cxled->cxld.region)", attach)
self.assertIn("test_bit(CXL_REGION_F_TYPE2_DEVDAX", validate)
```

- [ ] **Step 2: Run the focused test and verify RED**

Run:

```bash
python3 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py -k test_type2_region_requests_devdax_before_attach
```

Expected: `FAIL` because `construct_region()` does not set the policy bit and the accelerator helper still requires a pre-existing region.

---

### Task 2: Move policy into region construction and repair retry

**Files:**
- Modify: `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/core/region.c:4013-4052`
- Modify: `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl_type2_accel.c:1948-2008`
- Modify: `kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/dax_cxl.c:28-33`
- Modify: `kernel_driver/ubuntu-7.0.0-30/source.sha256`
- Test: `kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py`

**Interfaces:**
- Consumes: existing CXL decoder/region types and flag definitions.
- Produces: a new region marked Type-2 device-DAX before probing, plus a retry returning a referenced endpoint decoder only after validation.

- [ ] **Step 1: Tag a newly created Type-2 region before construction**

Immediately after the `IS_ERR(cxlr)` block and before `__construct_region()` in `construct_region()`, add:

```c
	if (cxled->cxld.target_type == CXL_DECODER_DEVMEM &&
	    (cxlrd->cxlsd.cxld.flags & CXL_DECODER_F_TYPE2))
		set_bit(CXL_REGION_F_TYPE2_DEVDAX, &cxlr->flags);
```

Keep the existing rejection of DEVMEM under a root decoder lacking `CXL_DECODER_F_TYPE2`.

- [ ] **Step 2: Make the retry reconstruct a missing region**

Replace the pre-existing-region check and driver-owned flag manipulation in `cxl_type2_attach_auto_region()` with:

```c
	cxled = to_cxl_endpoint_decoder(decoder_dev);
	rc = cxl_add_to_region(cxled);
	if (rc)
		goto out_put;
```

- [ ] **Step 3: Strengthen post-retry validation**

Add the policy-bit requirement to `cxl_type2_validate_auto_region_locked()`:

```c
	    !device_is_registered(&cxlr->dev) ||
	    !test_bit(CXL_REGION_F_TYPE2_DEVDAX, &cxlr->flags) ||
	    cxled->pos != 0 ||
```

Keep all existing endpoint, parent, committed-state, single-target, and target-identity checks.

- [ ] **Step 4: Run focused and complete tests**

Set `.id = type2_devdax ? 0 : -1` in the `dev_dax_data` initializer so the
static Type-2 region satisfies the DAX bus contract without changing the
dynamic/kmem path.

Initialize a local `struct dev_pagemap` with `.nr_range = 1` and `.range =
cxlr_dax->hpa_range`, then set `.pgmap = type2_devdax ? &pgmap : NULL`. The DAX
bus copies the page map for static devices, so the local lifetime is sufficient.

First regenerate the two changed entries in `source.sha256`, using the exact
SHA-256 output for `src/drivers/cxl/core/region.c` and
`src/drivers/cxl/cxl_type2_accel.c`, plus the changed entry for
`src/drivers/cxl/dax_cxl.c`. Then run:

```bash
python3 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py -k test_type2_region_requests_devdax_before_attach
python3 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py
```

Expected: focused test `OK`; complete suite `OK`, including `test_failed_auto_attach_rolls_back_the_new_target_and_region`.

- [ ] **Step 5: Check formatting and scope**

```bash
git diff --check -- kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/core/region.c kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl_type2_accel.c kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py
git diff --stat -- kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/core/region.c kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl_type2_accel.c kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py
```

Expected: no whitespace errors and only the intended source/test files.

- [ ] **Step 6: Commit the source and test change**

```bash
git add kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/core/region.c kernel_driver/ubuntu-7.0.0-30/src/drivers/cxl/cxl_type2_accel.c kernel_driver/ubuntu-7.0.0-30/source.sha256 kernel_driver/ubuntu-7.0.0-30/tests/source_bundle_cases.py
git commit -m "fix: reconstruct Type-2 region after decoder adoption"
```

Do not stage unrelated dirty hardware files or generated module artifacts.

---

### Task 3: Build and validate the matched six-module bundle

**Files:**
- Regenerate: `kernel_driver/ubuntu-7.0.0-30/out/`
- Verify: `kernel_driver/ubuntu-7.0.0-30/out/verification.txt`
- Verify: `kernel_driver/ubuntu-7.0.0-30/out/SHA256SUMS`

**Interfaces:**
- Consumes: patched CXL core and accelerator sources.
- Produces: matched `cxl_core`, `cxl_port`, `cxl_acpi`, `cxl_cache`, `cxl_type2_accel`, and `dax_cxl` modules for `7.0.0-30-generic`.

- [ ] **Step 1: Rebuild the bundle**

```bash
bash kernel_driver/ubuntu-7.0.0-30/build.sh
```

Expected: exit 0 and `PASS: persistent matched module bundle published atomically`.

- [ ] **Step 2: Validate and hash the bundle**

```bash
bash kernel_driver/ubuntu-7.0.0-30/check-modules.sh --pre-load
sha256sum kernel_driver/ubuntu-7.0.0-30/out/modules/7.0.0-30-generic/{cxl_core,cxl_port,cxl_acpi,cxl_cache,cxl_type2_accel,dax_cxl}.ko
```

Expected: all six artifacts pass provenance, dependency, parameter, and hash checks; hashes match `out/SHA256SUMS`.

---

### Task 4: Stage the coherent replacement and rebuild initramfs

**Files:**
- Install: `/lib/modules/7.0.0-30-generic/updates/cxltee/*.ko`
- Install: `/etc/modprobe.d/cxltee-7.0-safe.conf`
- Regenerate: `/boot/initrd.img-7.0.0-30-generic`
- Create: `/var/backups/cxltee-7.0-preinstall-*`

**Interfaces:**
- Consumes: validated six-module bundle.
- Produces: bootable matched set with `type2_hpa_size=0`.

- [ ] **Step 1: Stage with the transactional installer**

```bash
bash kernel_driver/ubuntu-7.0.0-30/stage-7.0-safe.sh
```

Expected: exit 0, explicit backup path, successful `depmod`, and successful initramfs generation.

- [ ] **Step 2: Verify installed files and effective options**

```bash
for module in cxl_core cxl_port cxl_acpi cxl_cache cxl_type2_accel dax_cxl; do cmp -s "kernel_driver/ubuntu-7.0.0-30/out/modules/7.0.0-30-generic/${module}.ko" "/lib/modules/7.0.0-30-generic/updates/cxltee/${module}.ko" || exit 1; done
modprobe -c | grep '^options cxl_type2_accel'
```

Expected: every comparison succeeds; effective options include `type2_hpa_size=0`.

- [ ] **Step 3: Stop before replacing the live CXL dependency graph**

Do not unload the running `cxl_core`. Report staging complete and request a reboot so all six modules enter the kernel coherently.

---

### Task 5: Verify rebooted Type-2 and DAX state without payload access

**Files:**
- Read: `/sys/bus/pci/devices/0000:15:00.0/driver`
- Read: `/sys/bus/cxl/devices/`
- Read: `/sys/bus/dax/devices/`
- Read: current-boot kernel journal

**Interfaces:**
- Consumes: user reboot into `7.0.0-30-generic` with staged bundle.
- Produces: proof of successful 32 GiB enumeration or an exact fail-closed error boundary.

- [ ] **Step 1: Verify kernel and module provenance**

```bash
uname -r
for module in cxl_core cxl_port cxl_acpi cxl_cache cxl_type2_accel dax_cxl; do modinfo -k "$(uname -r)" -n "$module"; done
```

Expected: `7.0.0-30-generic`, with all six paths under `updates/cxltee`.

- [ ] **Step 2: Verify binding and topology**

```bash
readlink /sys/bus/pci/devices/0000:15:00.0/driver
cxl list -vvv
daxctl list -vvv
```

Expected: PF0 bound to `cxl_type2_accel`; endpoint/upstream ranges `0x2080000000-0x287fffffff`; one committed region and device-DAX instance of `0x800000000` bytes.

- [ ] **Step 3: Verify boot health**

```bash
journalctl -b -k --no-pager | grep -Ei 'cxl_type2_accel|cxl_mem mem|dax|BUG:|Oops:|panic|NULL pointer|failed to attach|ENXIO'
```

Expected: the first opportunistic attach may report `-ENXIO`, but it must
precede `upstream decoder1.0 adopted` and be followed by `registered Type-2
mem0`. There must be no terminal `serialized upstream, region, or pre-enable
validation failed`, CXL-related oops, NULL dereference, or panic. Label
pre-existing unrelated `xocl` warnings separately.

- [ ] **Step 4: Verify the range was not onlined as System RAM**

Run:

```bash
for region in /sys/bus/cxl/devices/region*; do printf '%s ' "$(basename "$region")"; cat "$region/resource" "$region/size" "$region/state"; done
for dax in /sys/bus/dax/devices/dax*; do printf '%s ' "$(basename "$dax")"; cat "$dax/resource" "$dax/size" "$dax/target_node"; done
numactl --hardware
grep -Ei '2080000000-287fffffff|System RAM' /proc/iomem
```

Expected: device-DAX owns `0x2080000000-0x287fffffff`; no `System RAM` entry
or NUMA memory node covers that interval.
