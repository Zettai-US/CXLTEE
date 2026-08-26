# CXL Training-Ready Status Bridge Design

## Goal

Allow the IA-780i Type-2 R-Tile endpoint to advertise a real, active HDM
range and enter CXL mode (the unified `0000:3b:00.0` device), while keeping
all pre-attestation HDM payload transactions out of DDR.

## Problem

The active `rv64_cxl_fpga_top` owns the real `mc_top` and EMIF because the
QSF defines `DRAM_DISABLE`.  It correctly passes that direct controller's
status to the R-Tile `mc2ip_*_sr_status` ports.

`ed_top_wrapper_typ2` still owns the CAFU/DVSEC configuration responder.
That responder derives `mc_mem_active`, `ddr_mc_status`, and
`mem_dev_status` from the wrapper-local `mc_status`.  The wrapper-local
`mc_top` is omitted by `DRAM_DISABLE`, so this status is not the calibrated
controller status.  The CXL configuration plane can consequently advertise
an inactive memory range during Flex Bus CXL-mode negotiation even though the
real DDR controller is healthy.

The existing `cxltee_axi_admission_gate` is not the source of this problem.
It is downstream of the R-Tile HDM interface and correctly completes denied
reads locally as zero-filled `OKAY` responses and denied writes locally with
`DECERR`.

## Options Considered

1. Restore the wrapper-local `mc_top` and remove `DRAM_DISABLE`.
   This duplicates ownership of the physical DDR pins and risks two memory
   controllers; reject.
2. Assert `mc_mem_active` unconditionally for boot.
   This can advertise memory before EMIF calibration and hides real hardware
   faults; reject.
3. Bridge the calibrated direct-controller status into the wrapper's
   configuration-status calculation only.
   This preserves one DDR owner, reports only real readiness, and keeps the
   secure transaction gate downstream; adopt.

## Architecture

Add a small combinational selector between status vectors already synchronized
to `ip2hdm_clk`, `cxltee_training_ready_bridge`.  It receives the wrapper-local
status vector, the direct `u_mc_top` status vector, and an explicit
`use_external_status` control.  It emits exactly one configuration-status
vector:

```text
normal example design: wrapper mc_top status -> CAFU/DVSEC status
DRAM_DISABLE CXLTEE:  direct mc_top status  -> CAFU/DVSEC status
```

`ed_top_wrapper_typ2` uses the selector output, rather than its raw local
`mc_status`, when it derives:

- `mc_mem_active` used for Flex Bus range `memory_active`;
- `ddr_mc_status` reported by CAFU; and
- `mem_dev_status` reported by CAFU.

The direct controller status is in the `ip2hdm_clk` domain, the same domain
in which the wrapper registers its status, so the bridge requires no clock
domain crossing.

The top-level asserts `use_external_status` only for the active
`DRAM_DISABLE` topology and connects the calibrated `u_mc_top` status vector.
The ordinary example-design topology leaves it deasserted and therefore keeps
its existing wrapper-local behavior.

## Security Boundary

The bridge may advertise capacity and readiness but grants no payload access.
It must not consume a session key, alter `secure_bulk_data_enable`, or bypass
the IOPMP/admission gate.  Until session admission, every host HDM request is
accepted at the AXI boundary: denied reads complete as zero-filled `OKAY`
responses, while denied writes complete with `DECERR`.  Neither denied
operation reaches the secure writer, MEE, or EMIF.

This distinction is intentional:

```text
CXL protocol negotiation: configuration + calibrated-memory status allowed
HDM payload transfer:       denied until attested session admission
```

## Verification

Before production RTL changes, add a focused RTL test for the selector:

1. Normal mode forwards wrapper-local status.
2. External mode forwards the direct controller's status, including the
   memory-active bit.
3. A not-ready direct status remains not-ready; the bridge never fabricates
   readiness.

Add a static integration gate that requires:

- the active QSF to compile the bridge;
- `ed_top_wrapper_typ2` to use it for all three CAFU status values; and
- `rv64_cxl_fpga_top` to connect direct `mc_status` and enable external mode
  only with `DRAM_DISABLE`.

Run the focused RTL test, the existing CXLTEE RTL suite, the HDM-path checker,
and synthesis before making a board claim.  The board acceptance sequence is:

1. Verify the direct EMIF reports calibrated/ready status.
2. Verify both physical functions transition from PCIe fallback to CXL and
   appear as unified `0000:3b:00.0`.
3. Verify `3b` reports the expected CXL DVSECs and active memory range.
4. While no secure session exists, verify denied HDM reads receive zero-filled
   `OKAY` responses, denied writes receive `DECERR`, and the downstream EMIF
   transaction counters remain zero.

Failure at step 2 or 3 after the bridge is a separate R-Tile/host
configuration problem; it must not be hidden by opening the HDM data path.

## Scope

This work fixes only CXL readiness advertisement and preserves fail-closed
payload admission.  It does not add TDX, GPU confidential computing, GPU
doorbells, a CXL region, or a production attestation session.
