# Type-2 Region Retry and Device-DAX Ordering

**Date:** 2026-09-02  
**Scope:** `kernel_driver/ubuntu-7.0.0-30` only

## Problem

The Type-2 probe has a deliberate bootstrap dependency: `devm_cxl_add_memdev()`
must run before the endpoint port and its switch decoder exist.  The endpoint
port driver immediately performs opportunistic region discovery, however, so
its first `cxl_add_to_region()` call can run before the Type-2 driver has
adopted the firmware-owned upstream decoder.

Linux correctly rolls back that failed auto-attach and unregisters the newly
created empty region.  The Type-2 retry helper incorrectly assumes the failed
region still exists:

```text
register mem0
  -> first auto-attach fails: upstream mapping absent
  -> core rolls back target and unregisters region0
adopt firmware upstream decoder1.0
  -> Type-2 helper requires cxled->cxld.region != NULL
  -> -ENXIO
```

On the live 7.0.0-30 boot this leaves PF0 unbound after the FPGA endpoint HDM
decoder has successfully reported `base=0x2080000000` and `size=0x800000000`.

## Design

Region lifetime and the Type-2 device-DAX policy belong in the CXL core:

1. Preserve the existing fail-closed rollback of an unsuccessful automatic
   attach.  No incomplete region or stale target may survive merely to make a
   later retry possible.
2. When `construct_region()` accepts a `CXL_DECODER_DEVMEM` endpoint through a
   root decoder carrying `CXL_DECODER_F_TYPE2`, set
   `CXL_REGION_F_TYPE2_DEVDAX` on the new region immediately after creation and
   before construction, target attachment, or region-driver probing.
3. After the Type-2 driver adopts or programs the upstream decoder, its retry
   helper calls `cxl_add_to_region(cxled)` without requiring a pre-existing
   `cxled->cxld.region`.  The CXL core may therefore construct a fresh region.
4. After the retry returns, require the endpoint decoder to reference a
   registered, committed, single-target Type-2 device-DAX region.  Any missing
   flag or invalid region state fails the probe before CXL.mem is enabled.
5. Keep `dax_cxl` behavior unchanged: a region carrying
   `CXL_REGION_F_TYPE2_DEVDAX` receives `IORESOURCE_DAX_STATIC` and
   `memmap_on_memory=false`, preventing automatic System-RAM onlining. Its
   single device uses fixed ID 0 because the DAX core rejects a dynamic ID
   (`-1`) for a static region. The static device also supplies a copied
   `dev_pagemap` with one range equal to the complete CXL HDM range, as required
   by `device_dax`; non-Type-2/kmem regions retain dynamic IDs and a null page
   map so their stock dynamic behavior is unchanged.

This makes the policy atomic with region creation and avoids a window in which
`device_attach()` could bind `dax_cxl` before the Type-2 flag is visible.

## Rejected Alternatives

- **Retain the failed region for the retry.** This weakens the existing rollback
  guarantee and can expose stale target pointers or partial region state.
- **Set the Type-2 flag after `cxl_add_to_region()`.** A committed region can be
  driver-probed inside `cxl_add_to_region()`, so post-return tagging is too late
  to prevent the System-RAM path.
- **Create the upstream decoder before registering the memdev.** The required
  switch-port objects are created as a consequence of endpoint registration;
  reversing that dependency would require a broad topology redesign.

## Failure Handling and Teardown

- A first opportunistic attach failure remains non-fatal to endpoint-port
  enumeration and is fully rolled back by the CXL core.
- A failed explicit retry remains fatal to Type-2 activation and leaves
  CXL.mem disabled.
- A newly constructed region is unregistered if target attachment fails.
- Existing devres cleanup continues to restore the adopted software decoder
  mirror and endpoint HDM state only after ownership and inactivity checks.

## Verification

Automated source-contract tests must prove:

- Type-2 device-DAX tagging occurs in `construct_region()` before
  `__construct_region()` and before any possible region `device_attach()`.
- Tagging requires both a DEVMEM endpoint and a Type-2-capable root decoder.
- The retry calls `cxl_add_to_region()` before inspecting
  `cxled->cxld.region`.
- Post-retry validation requires `CXL_REGION_F_TYPE2_DEVDAX` in addition to the
  existing registered/committed/single-target checks.
- The Type-2 static device uses ID 0 while non-Type-2/kmem devices retain ID
  `-1`.
- Failed automatic attachment still rolls back its target and unregisters a
  newly created region.

Build verification must rebuild and validate the matched six-module bundle.
After staging and reboot, live verification must show:

- PF0 bound to `cxl_type2_accel`; an initial `-ENXIO` attach warning is
  acceptable only before upstream-decoder adoption and must be followed by
  successful Type-2 registration, with no terminal serialized-validation
  failure, oops, or panic;
- endpoint and upstream decoders mapped to
  `0x2080000000-0x287fffffff` (32 GiB);
- a committed region and a device-DAX instance of exactly `0x800000000` bytes;
- no automatic System-RAM/NUMA node created from this Type-2 range.

No payload reads or writes are part of this verification.
