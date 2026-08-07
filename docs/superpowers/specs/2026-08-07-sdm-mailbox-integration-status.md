# Agilex 7 SDM Mailbox Integration Status

## Implemented safety boundary

`common/rv64/sdm_mailbox.sv` no longer emits LFSR bytes in its production
configuration. Its default reports `STATUS.error=1` and returns zero data, so
firmware entropy acquisition fails closed. The deterministic LFSR is available
only when a testbench explicitly sets `ALLOW_INSECURE_SIMULATION=1`.

`common/rv64/gen_sdm_mailbox.tcl` composes the Agilex-7-compatible
`altera_s10_mailbox_client_core` with `altera_config_stream_endpoint`, matching
the internal structure of Quartus's Mailbox Client IP. It exports the existing
clock, reset, AVMM, and IRQ boundary.

## Current production blocker

Quartus Pro 25.1 build 129 discovers all required components, but the installed
device database does not recognize project part `AGIB023R18A1E2VR0`.
Generation therefore fails with:

```text
Unknown device part AGIB023R18A1E2VR0
deviceFamily "Agilex 7" is out of range
```

This is an installed-device-package blocker, not an RTL fallback condition.
Production entropy remains unavailable until the matching Agilex 7 device
support is installed and `sdm_mailbox_hw.qsys` is generated and integrated.

## Acceptance gate

The SDM task is complete only when:

1. the generator produces synthesis HDL for the exact project part;
2. the production top instantiates that generated mailbox, not the shim;
3. firmware reads the real mailbox response format and rejects short/error
   responses;
4. repeated hardware samples pass health checks and are not the deterministic
   simulation sequence.
