# Two-phase GPU bootstrap

The physical chain repair reaches authenticated SPDM FINISH, but a measurement
request in the polling boot window times out. A separate public signed-measurement
request before KEY_EXCHANGE also timed out. Vendor `spdm_gh100.c` documents that
polling serves session establishment and expects no SPDM messages until GSP RPC
is available. `kernel_gsp_gh100.c` requires the session-derived global keys before
releasing the GSP secrets-derived mailbox token.

The implementation now gives the boot phase only GSP global keys and INFO.
A distinct authenticated BOOT_HANDOFF cannot be mistaken for a full handoff.
After GSP RM initialization, the FPGA obtains and verifies a fresh signed report
via the encrypted relay and the real GPU RPC backend. Channel/native/K1 data
interfaces remain closed until that verification and the hardware policy commit.
The trust anchor, measurement allowlist, signed-time checks and laboratory TD
policy are unchanged.

Hosted tests use modeled GPU hardware and actual cryptographic protocol code.
They are not paper measurements or physical security injections. RM service:
1,228 assertions for each of three admission fixtures; maintenance: 4,453 each;
laboratory bootstrap: 1,169; NVIDIA adapter: 782; hardware admission model: 65.
ASan/UBSan were enabled. RV64 emulation also passed 81 encrypted RM exchanges
and its negative stack-guard case. Its measured stack use was 12,120 of 16,384
bytes; that replay does not execute runtime_main or a physical GPU backend.
The actual signed runtime passed its RX/RW/NX and private-workspace layout checks.

Candidate packaging reuses the prior 350 MHz placement/routing and Stage1.
Only the signed runtime ROM and matching TD driver change. Physical qualification
is pending; no full CXLTEE performance result is claimed here.
