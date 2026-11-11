# IA-780i CXL secure endpoint

This repository contains the IA-780i CXL shell, a Rocket RISC-V security
controller, an authenticated record-processing datapath, boot/runtime firmware,
and host/GPU/TD verification support.

**Start with the [searchable file-by-file source map](docs/source-map.html).**
It describes each inventoried file, its subsystem, its Quartus profile membership,
and its retention/removal reason. The [JSON version](docs/source-map.json) is
searchable directly in an editor. Regenerate both with:

```sh
python3 scripts/source_inventory.py
```

The former README described a Vortex SIMT GPU/delay-buffer architecture. That
is not the current native design. Historical source and documentation remain
recoverable from Git history; the cleanup manifest records removed files.

## Follow the hardware in this order

| File under `hardware_test_design/` | Responsibility |
| --- | --- |
| `cxltyp2_ed.qpf` | Revision selection; the first revision is `cxltyp2_ed_native_mmio`. |
| `cxltyp2_ed_native_mmio.qsf` | Native build inputs, macros, device settings and constraints; selects `rv64_cxl_fpga_top`. |
| `common/rv64/rv64_cxl_fpga_top.sv` | Actual board wiring: R-Tile, DDR wrapper, Rocket, PF1 control and HDM datapath. |
| `common/rv64/cxltee_native_striped_hdm_endpoint.sv` | Collects a 4,352-byte encrypted record across two 64-byte-striped ingress ports. |
| `common/rv64/cxltee_native_hdm_endpoint.sv` | Composes trusted control, record processing, output writer and controller adapter. |
| `common/rv64/cxltee_cxltc001_native_producer.sv` | Authenticates/decrypts K1 input and encrypts K2 output. |
| `common/rv64/aes_gcm_256.sv` | Bulk cryptographic engine, with the two GHASH helper modules. |
| `common/rv64/cxltee_native_two_channel_mc.sv` | Routes native writes and reads to the physical DDR channels. |
| `ed_top_wrapper_typ2.sv`, `common/mc_top/` | CXL shell/configuration integration and DDR controller/PHY integration. |
| `common/rv64/rv64_cxl_top.sv` | Rocket, private Stage1/runtime memories and protected MMIO decode. |
| `common/rv64/cxltee_trust_control.sv` | Boot evidence, admission, IOPMP and key ownership. |
| `common/rv64/cxltee_pf1_secure_teardown_boundary.sv` | Session closure, drain, scrub and restart coordination. |
| `common/rv64/gen_sdm_mailbox.tcl` | Generates the SDM mailbox and private SDOS workspace system. |

The source map provides individual descriptions for the remaining files.

## The memory contract

The native protected aperture accepts a bounded authenticated-record protocol.
It is **not a transparent general-purpose RAM controller**. Two ingress ports
share one crypto context. Plaintext exists temporarily in private FPGA buffers;
the output stored in DDR is ciphertext with a separate authentication tag.
Native reads return the stored ciphertext. The board top currently disables the
GPU pull input stream.

Treat host physical addresses, device memory addresses and Rocket-private
addresses as three separate maps. CXL enumeration, ordinary Linux `system-ram`,
secure-record processing and GPU consumption are distinct validation targets.
The current native endpoint does not establish an end-to-end Mem+ result.

## Why the other directories remain

| Directory | Role |
| --- | --- |
| `firmware/stage0`, `firmware/stage1`, `firmware/runtime` | Boot entry, runtime verification and trusted session/control services. |
| `firmware/cc_host`, `firmware/td_verifier`, `firmware/gpu_verifier` | Host transport and TD/GPU identity, attestation and verification support. |
| `firmware/tools`, `firmware/tests` | Profile/image generation, layout checks and regression tests. |
| `hardware_test_design/common/rv64/gen-collateral` | Generated Rocket implementation; preserve as a dependency package. |
| `intel_rtile_cxl_top_cxltyp2_ed`, generated IP subdirectories | Intel CXL, SDM, DDR and interconnect dependencies, including regeneration metadata. |
| `hardware_test_design/constraints` | Clock, timing, CDC and board pin constraints. |
| `scripts`, `tests`, `benchmarks` | Build preparation, source checks, RTL/firmware simulations and board verification support. |
| `kernel_driver` | CXL/GPU host integration and recovery/diagnostic support. |
| `docs` | Architecture, protocol, runbook and historical engineering evidence. |

Files listed by a QSF are build inputs, not proof that they survive synthesis.
The other registered Quartus revisions remain because build preparation, tests
and recovery workflows still reference them. In particular,
`scripts/prepare_native_mmio_build.py` derives the native profile from Host CXL;
`scripts/build_cxltee_sof.sh` handles the older default/PF-split flow.
Do not mistake either for a successful current board qualification.

## Cleanup and validation

[The cleanup manifest](docs/source-cleanup.json) records each removed file,
its reason and SHA-256. Obsolete Vortex kernels/test harnesses, unused P2P
prototype RTL, a descriptor pointing at a missing top, and generated Verilator
output were removed. Current synthesis inputs, firmware, tests, signed images,
build snapshots and existing unrelated edits were preserved.

A local restore archive is recorded in that manifest. It is intentionally not
committed. Historical tracked files are also recoverable from the cleanup
commit's parent. Existing build snapshots are not rewritten by this cleanup.

Useful source/simulation checks (these do not program the board):

```sh
python3 scripts/check_native_board_wiring.py
python3 scripts/run_cxltee_security_rtl_tests.py --test tb_cxltee_axi_admission_gate --jobs 2
```

These checks establish source/simulation properties only. Timing closure,
Stage1 execution, actual SDOS service support, device enrollment and end-to-end
runtime/GPU behavior require their own evidence. Cleanup does not claim them.
