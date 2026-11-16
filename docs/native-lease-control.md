# Native lease control and diagnostic probe

The session-status CSR at `0x47fff0070` separates COMMIT readiness (bit 0)
from lease-control readiness (bit 7). COMMIT still requires idle writers.
REFRESH uses bit 7, which reflects availability of the protected control CDC;
an occupied data writer must not block an otherwise authorized renewal.
The destination still checks session, epoch and authority, and the lease
duration stays one second. Firmware and RTL implementing bit 7 must be
deployed together. This repair is in physical compilation, not yet qualified.

The optional `CXLTEE_NATIVE_DEBUG_PROBE` build macro enables a read-only
`NDAT` JTAG probe (also add `cxltee_native_public_probe.sv` to the project).
Its eight saturating 8-bit counters count cycles with accepted HIP AW0/W0,
HIP AW1/W1, admitted AW/W on either port, and MC AW/B handshakes, in that
order from the least-significant byte. Concurrent admitted-port handshakes
count as one cycle. The counters are diagnostic observations, not byte counts
or performance measurements. The remaining fields expose public collector
state and readiness only; no source output is connected to design logic.

Use `scripts/capture_native_progress.tcl` to collect E350 and NDAT together.
It requires the exact cable, an unused local readiness-marker path, and a
duration in milliseconds. The marker is created only after both probes have
returned valid snapshots; a test must wait for it before submitting a record.
`scripts/decode_native_progress.py <transcript>` reports state transitions,
counter saturation and discontinuities. JTAG reads are sequential, and their
host read intervals are not calibrated FPGA timestamps. Neither a K1 status
bit nor a handshake counter proves GPU authentication.
