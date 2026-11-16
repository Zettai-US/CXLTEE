# TD startup rendezvous and bounded mailbox waits

The runtime previously started its signed-time challenge before the TD driver
was ready. VM startup could consume the entire accepted round trip. The TD
now first sends `CTREADY1` with its pinned runtime and policy hashes. Firmware
waits while unadmitted, continues checking teardown, checks those public
bindings, and only then creates a fresh signed-time challenge. READY grants
no identity, key, clock or data authorization. The existing signed-time,
device-certificate, admission and GPU handshake checks remain in effect.

The deployed mailbox's one-million-poll limit was also unrelated to the
configured ten-second exchange bound. Its optional private counter deadline
now covers one entire logical exchange, including all TX/RX fragments and
copies. The runtime enables it after READY and retains an independent poll
ceiling. Counter failure, rollback and expiry fail closed. A later-frame
hardware error now erases already copied bytes, matching the transport API's
existing failure contract. Legacy Stage1 callers retain poll-based behavior.

`receipt.json` and the adjacent logs record hosted real-crypto tests with
modeled hardware, sanitizer checks and a freestanding RV64 link/policy check.
The runtime build used the pre-existing SDOS working tree too. No new runtime
or driver was loaded onto the board by these tests. The changed TD client and
firmware must be deployed together; the earlier compile-only NVIDIA module
does not contain this new protocol. Physical timing and E2E remain unqualified.

The paper campaign is defined in `benchmarks/rq_eval/`. It requests 36 paired
CC-on performance configurations and eight physical fault cases. The two
128K Qwen configurations exceed the fixed 16-GiB CXL capacity before crypto
overhead. No hosted test in this directory counts as an RQ4 physical case.
