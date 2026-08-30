# CXLTEE 32 GiB Capacity Contract Design

## Goal

Make every capacity value presented by the active IA-780I two-slice CXL Type-2
image describe the same physically backed memory: two 16 GiB DDR4 channels,
for 32 GiB total.

## Current defect

The active source geometry uses two channels, a 28-bit AVMM word address, and
64-byte words. That produces 16 GiB per channel and 32 GiB total. However,
`ed_top_wrapper_typ2.sv` independently assigns `hdm_size_256mb = 36'h010`,
which advertises only 4 GiB through the CAFU Device DVSEC.

The existing per-channel expression also starts with an unsized `2`:
`(2**MCTOP_EMIF_AMM_ADDR_WIDTH) << 6`. Its expression width is not an adequate
capacity contract for a result larger than 32 bits.

## Selected design

Define one 64-bit wrapper-local total-capacity constant from the physical
geometry:

```
HDM_TOTAL_BYTES =
    (64'd1 << (MCTOP_EMIF_AMM_ADDR_WIDTH + 6)) * MCTOP_MC_CHANNEL
```

For the active IA-780I configuration this evaluates to 32 GiB. Use that same
constant for both externally consumed capacity forms:

- `mc2ip_memsize = HDM_TOTAL_BYTES`, consumed by the R-Tile CXL IP;
- `hdm_size_256mb = HDM_TOTAL_BYTES >> 28`, consumed by the CAFU Device
  DVSEC, yielding `36'h080` for 32 GiB.

Keep per-channel address truncation and physical DDR ownership unchanged. This
change reconciles reported capacity only; it does not alter address
interleaving, security admission, DDR calibration, or link/reset sequencing.

## Regression contract

Extend the existing two-slice 32 GiB source-level checker so that it rejects:

- a capacity expression that is not explicitly 64-bit;
- a R-Tile `mc2ip_memsize` source other than the canonical total;
- a DVSEC `hdm_size_256mb` source other than the canonical total shifted by
  28 bits;
- a geometry that does not evaluate to exactly 32 GiB and `0x80` 256-MiB
  units.

The regression must fail against the current mismatched source before the RTL
change and pass afterward. Existing CXL preflash and HDM-path checks must also
pass after being updated to require the derived capacity rather than the stale
4 GiB literal.

## Verification boundary

Source tests and RTL compilation can prove that both capacity interfaces are
consistent and that the expression elaborates safely. A successful Quartus
compile proves the new logic is present in an artifact. Neither is live proof
of DDR capacity, FPGA activation, CXL enumeration, or host memory access; those
remain separate cold-boot hardware checks.
