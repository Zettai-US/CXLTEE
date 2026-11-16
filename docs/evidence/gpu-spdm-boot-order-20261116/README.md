# GPU SPDM startup-order diagnosis

The physical full bootstrap reached GPU_SESSION after signed time, FPGA
identity and operator-approved TD admission, but its first GPU GET_VERSION
request timed out. The FPGA closed the data path. This is not a completed
provisioning or native-record result.

Two diagnostic modules queried only the public GPU version and then always
returned NOT_READY. They never opened the FPGA provider or established a GPU
session. Both used the same TD boot and a GPU FLR before loading. The immediate
query received a 22-byte descriptor response in 190 microseconds. Adding only
a seven-second delay changed the pre-request GPU mailbox from the vendor's
boot-ready token (0x59d3b007) to 0x40000003, followed by a transport timeout.
The proprietary error code has not been decoded. This pair identifies the
bounded initial GPU handshake window as a startup-order problem; it is not a
performance benchmark or coverage of every boot timing.

The repair authenticates signed time and FPGA identity before starting GSP.
Its private PREPARED state has no TD admission, GPU session or RM access. Once
GSP is ready, the same owner, immutable policy and services continue through TD
admission, FPGA-driven GPU authentication and authenticated handoff. A replaced
policy/services object fails and scrubs the preparation. Cancellation and
failed preparation also erase private state. No authentication check or GPU
watchdog is disabled, and the FPGA image is unchanged.

ASan/UBSan protocol tests cover both combined and prepared flows: 306 FPGA
identity checks, 637 bootstrap checks, 996 clock checks and 726 driver-adapter
checks passed. The repaired driver physically receives successful responses
through version, capabilities, algorithms, certificates, key exchange and
encrypted FINISH. The first-request timeout is resolved. The FPGA then fails
closed during GPU verification; the subsequently confirmed partial-certificate
format mismatch is recorded in `../gpu-spdm-chain-20261116/`. Complete GPU
authentication and native-record qualification remain pending.
