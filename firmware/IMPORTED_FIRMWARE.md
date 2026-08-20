# Imported confidential-GPU firmware stack

The following source trees are the user's almost-complete firmware
implementation. They were imported on 2026-08-08 from the clean
`stash_recovery` branch of `/home/jcsu/Dev/ia780i_type2_vortex` at commit
`03314a6`:

- `cc_host/`: SPDM requester/responder, NVIDIA CC key schedules, secured
  records, GSP RPC/message-queue code, KATs, fuzz targets, and RV64 probes;
- `gpu_verifier/`: Hopper/Blackwell report parsing, certificate/signature/FWID
  verification, RIM comparison, composed verdict, fixtures, and KATs;
- `baremetal/`: the shared freestanding libc shims.

Only source, test fixtures, certificates, and build metadata were copied.
Generated KAT executables, fuzz corpora, object archives, and RV64 build output
are excluded. BearSSL is vendored at the source repository's pinned submodule
revision `7bea48e5e850ab4cafbe68d3765cdaba13a86d6f` so this checkout remains
self-contained.

Local validation after import:

- `ASAN_OPTIONS=detect_leaks=0 make -C firmware/gpu_verifier all`
- `ASAN_OPTIONS=detect_leaks=0 make -C firmware/cc_host all`
- `make -C firmware/gpu_verifier rv64`
- `make -C firmware/cc_host rv64-size rv64-stack`

These are local KAT, captured-report, and cross-build results. They do not by
themselves prove live NVIDIA GPU interoperability or an on-board TEE path.
