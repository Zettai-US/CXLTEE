# TD mailbox transport

This module carries bounded protocol messages between a trusted TD and the
FPGA runtime. It supplies transport, not authentication. The TD's SPDM and
admission code must verify every security-sensitive response.

`mailbox.c` binds only the explicitly named Intel `8086:0ddb` accelerator
function. It maps BAR2 byte offsets `0x2000..0x2fff`, the attestation page in
`rv64_cxl_fpga_top.sv`, and requires an enumerated 2 MiB BAR2. R-Tile Type2
routes `ip2csr_avmm` through PF1 BAR2; BAR0 serves the separate PIO path.
`PF1_BAR01_SIZE` describes that PIO BAR, not the CSR aperture. The driver does
not map the key/control pages or CXL memory, enable bus mastering, or reset
either function. A single owner holds the transport across the whole
authenticated session, including nested GPU RPC callbacks.

`transport.c` implements the RTL's 3840-byte frame protocol with an 8192-byte
logical-message limit. It checks lengths, offsets, flags, stable response
metadata and a whole-message deadline. An operational failure wipes partial
output and poisons the transport. Callers must close the cryptographic session
and quarantine uncertain GPU work; a transport error is not a drain receipt.
Rebinding/reloading this module does not reset firmware or stop GPU DMA.

`mailbox_api.h` exposes private kernel acquire/release/send/receive functions
for the TD driver adapter. The root-only `/dev/cxltee_mailbox` implements the
same bounded messages with read/write. It provides no mmap, ioctl, arbitrary
register access or plaintext key interface. Its owner is mutually exclusive
with a kernel client. Kernel callers serialize access and keep their buffers
private and disjoint from transport state.

`check_contract.py` compares register addresses and sizes with the actual RTL
and checks consistent BAR2 selection in the driver. `test_transport.c` exercises fragmentation, deadlines,
cancellation, malformed responses, response revocation and partial I/O failure.

Build against the intended guest's kernel headers:

```sh
make KDIR=/lib/modules/$(uname -r)/build
make test
```

Loading requires an independently verified PF1 guest BDF, a matching live
bitstream and exclusive board ownership. Do not substitute a guessed BDF or
the memory function.

On 2026-11-16 a controlled host read of PF1 BAR0 + `0x2ff0` reproduced a fatal
PCI SERR. After warm recovery, the same single 64-bit read through BAR2 returned
mailbox status zero and the host remained responsive. This identified the
incorrect driver BAR selection. It does not qualify SPDM admission,
provisioning, native GPU execution or CC-on E2E performance.
# Public authorization channel

The same module provides root-only `/dev/cxltee_authority`. An independent
operator may relay a signed boot-time response and a laboratory TD admission
signature through this device. It never accepts GPU keys, exporters, approval
booleans, BAR offsets or DMA commands. The kernel caller must already own the
exclusive FPGA mailbox; signatures remain untrusted until the TD and FPGA
protocol engines verify their bindings and signatures.

`authority.h` specifies the canonical byte protocol. One read (capacity at least
369 bytes) returns one complete request. One write returns its complete reply.
`poll` supports readiness. A single operator descriptor and a single kernel
owner serialize exchanges. Delivery, reply and receipt are each once-only;
replayed sequence numbers, malformed replies, disconnects, owner loss,
cancellation and a 1–30000 ms logical-message deadline fail closed (default
5000 ms). The longer opt-in bound accommodates firmware certificate/report
verification during bootstrap; it does not change signed-time freshness,
the authenticated TD lease or GPU approval policy. Fragments share one
deadline, and no timeout retries a submission. Re-probing the
device is required after terminal failure; there is no automatic retry.
Userspace copies occur outside the state lock, so a faulting operator buffer
cannot hold the lock past the kernel wait deadline.

The parser/state machine is tested with ASan/UBSan, including both packet
types, lengths, binding mutations, replay, duplicate reply, cancellation,
counter overflow and capacity errors. These tests do not prove live Linux
scheduling, real operator signatures, FPGA provisioning or GPU completion.
