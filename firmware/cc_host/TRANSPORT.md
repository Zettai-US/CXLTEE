# GPU SPDM transport boundary

The FPGA requester must preserve the NVIDIA message class when forwarding GPU
SPDM through trusted TD-side RM. NVIDIA 590.48.01 defines a 12-byte descriptor:
three little-endian 32-bit values for message type, payload length and version
`0x10`. Types are NORMAL=0, SECURED=1 and APPLICATION=2. Total capacity is `0x1200`
bytes, leaving 4596 payload bytes. The existing requester has its own smaller
message/record bounds; this codec does not enlarge those bounds.

`cc_nv_spdm_header` emits the descriptor. `cc_nv_spdm_parse` checks exact size,
version, type and expected response type, then returns a borrowed payload view
into an immutable private frame. Invalid outputs are cleared; overlapping
frame/view arguments are rejected without writes. These are framing checks,
not a cryptographic trust decision. Outer TD records and inner GPU SPDM still
need their full authentication and policy checks.

`cc_session_set_spdm_transport` selects an explicit typed callback on a RESET
session before `cc_session_open`. The session routes ordinary negotiation,
certificate fetching and KEY_EXCHANGE as NORMAL, encrypted FINISH and
GET_MEASUREMENTS as SECURED, and `cc_session_exchange` as APPLICATION. The type
is selected by the operation, never guessed from plaintext or ciphertext.
The callback must report the response type; absent/mismatched type, empty or
oversized response and transport failure terminate the operation/session.
There is no retry or legacy fallback after a typed callback is selected.

The selection is cleared by close. The existing `cc_platform_t` layout and
mandatory services are unchanged. Its byte-only callback remains available to
existing callers and the separate generic RPC component; selecting typed SPDM
does not reroute unrelated RPCs. Callback state is trusted private code/state,
serialized for the whole session and forbidden from reentering or mutating it.

`make test-transport` runs ASan/UBSan C tests for type routing across a real
software handshake, measurement and application exchanges, then an independent
Python `struct` oracle for the NVIDIA descriptor. Hosted loopback identities and
measurement bytes are TEST fixtures. The oracle's small C library is not sanitizer
instrumented; the C KAT is. Full CC/runtime/TD regressions remain required after
changes to session layout or transport semantics.

The pinned primary source is `src/nvidia/arch/nvalloc/common/inc/spdm/rmspdmtransport.h`
and `src/nvidia/src/kernel/gpu/spdm/arch/hopper/spdm_gh100.c` in the local NVIDIA
590.48.01 tree; hashes are saved in `/home/5iri/cxltee-nv-transport-20261026`.
This component does not yet implement encrypted TD relay framing, stock RM
hooks, GSP boot ownership, key delivery, real SDM identity or physical CXL DMA.
