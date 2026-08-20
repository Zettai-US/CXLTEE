# Chunk 1: Link Bring-Up Design Spec
**Date:** 2026-05-14
**Repo:** `/home/5iri/ia780i_type2_vortex/`
**Target board:** BittWare IA-780i, Intel Agilex 7 `AGIB023R18A1E2VR0`
**Top entity:** `rv64_cxl_fpga_top`

## Goal

Make `rv64_cxl_fpga_top` behave as a plain, working **CXL Type 2 memory expander** so that:

- The host's PCIe enumeration sees the device (`lspci` returns a non-empty entry at the slot).
- The CXL.mem range is host-addressable.
- Host writes and reads to the HDM region round-trip correctly through the device's DDR4.

Crypto / TEE behavior is **out of scope for this chunk**. RocketChip stays in the tree but is dormant.

## Why this chunk exists separately

The full design is a confidential CXL memory expander (TEE): inline AES on the HDM path, RocketChip as the key authority. Debugging "is the link broken or is the AES broken?" in one compile is wasteful. Get the boring expander working first; add AES on top.

## Root cause being fixed

`rv64_cxl_fpga_top` removed Intel's example-design wrapper `ed_top_wrapper_typ2` and replaced ~80 R-Tile input ports with hand-coded constants. Two classes of R-Tile inputs are wrong:

1. **Pre-LTSSM "ready" handshakes** stuck at `0` → the R-Tile never starts PCIe link training. Manifests as `lspci` showing nothing.
2. **Post-L0 config/credit-init signals** (UIO RX credit init, DVSEC `cafu2ip_csr0_cfg_if`, `ccv_afu_conf_base_addr_*`) stuck at `0` or open → even if the link trained, the host couldn't enumerate it as a CXL Type 2 device.

Cited evidence (this session's parallel-agent investigation):
- 82 R-Tile inputs in `rv64_cxl_fpga_top.sv:646` (`u_cxl_ip` instance) are tied to literal constants.
- The working firesim_qts design uses `ed_top_wrapper_typ2_inst` to drive those same inputs from real logic.
- `hardware_test_design/cxltyp2_ed.qsf:275` explicitly says: *"RocketChip FPGA top-level (replaces ed_top_wrapper_typ2 + cxltyp2_ed)"* — the wrapper was deliberately removed.

## Architecture (target state)

```
rv64_cxl_fpga_top (existing top, rewired)
├── intel_reset_release u_reset_release           (existing)
├── intel_rtile_cxl_top_cxltyp2_ed u_cxl_ip       (existing R-Tile IP)
├── ed_top_wrapper_typ2 ed_top_wrapper_typ2_inst  [NEW]
│   ├── ex_default_csr_top                        (drives DVSEC csr0_cfg_if)
│   ├── intel_cxl_default_config                  (drives credit init)
│   ├── intel_cxl_pf_checker, intel_cxl_aer       (function checker, AER)
│   ├── intel_cxl_tx_crdt_intf, axi_to_avst_bridge
│   ├── afu_top                                   (idle AFU — owns the cafu2ip_aximm0_* path)
│   └── intel_cxl_afu_cache_io_demux
├── emif u_emif_0                                 (existing — DDR4 channel 0)
├── HDM straight-through: u_cxl_ip.hdm2ip_aximm0_* ⟷ u_emif_0 AVMM   [NEW wiring, NO crypto in middle]
└── RocketChip + crypto orchestration             (existing — dormant in this chunk)
    └── DISCONNECTED from cafu2ip_aximm0_* (wrapper owns it now)
```

EMIF channel 1 stays unused (`mc2ip_1_sr_status = 5'b0`), mirroring firesim_qts.

## Changes (concrete steps)

### Step 1.1 — Re-add removed source files to QSF
- Add to `hardware_test_design/cxltyp2_ed.qsf`:
  ```
  set_global_assignment -name SYSTEMVERILOG_FILE ./common/afu/afu_top.sv
  set_global_assignment -name SYSTEMVERILOG_FILE ./common/afu/axi_mc_arbiter.sv
  ```
- These files exist on disk; they were removed from the source list when the wrapper was deleted. They're dependencies of `ed_top_wrapper_typ2`.

### Step 1.2 — Instantiate `ed_top_wrapper_typ2` in `rv64_cxl_fpga_top.sv`
- Add the instance using firesim_qts's `cxltyp2_ed.sv` line-2587-onward block as the reference for connectivity.
- All AVST `ed_rx_st*` / `ed_tx_st*` segments flow between `u_cxl_ip` and `ed_top_wrapper_typ2_inst`.
- All credit interfaces (`rx_st_*crdt_*`, `tx_st_*crdt_*`) flow between them.
- `ed_top_wrapper_typ2_inst` drives R-Tile inputs that are currently const-tied.

### Step 1.3 — Disconnect RocketChip from R-Tile master path
- In `rv64_cxl_fpga_top.sv`, remove the wiring of RocketChip's AXI master signals (`axi_aw*`, `axi_w*`, `axi_b*`, `axi_ar*`, `axi_r*`) into `u_cxl_ip.cafu2ip_aximm0_*`. Those `cafu2ip_aximm0_*` inputs are now driven by `afu_top` inside the wrapper.
- **No stub.** Rocket's AXI master is dead in the final architecture (Rocket is key-authority, not data-path) — adding a stub for Chunk 1 just creates code to delete later. Leave the master output ports of `u_rocket_tee` unconnected; let the corresponding ready-side inputs float (Quartus ties to 0). If Rocket's firmware never issues a transaction on that port — which it shouldn't, since key-flow uses the mailbox — nothing hangs. If we discover the firmware does issue, we revisit by either fixing the firmware or removing the master from RocketChip's Chisel config.
- Same principle applies to any other Rocket-side bus we discover isn't part of the final crypto/key path: delete the wiring, don't stub.

### Step 1.4 — Wire HDM path straight-through (no crypto)
- Pipe `u_cxl_ip.ip2hdm_aximm0_*` (host-initiated AXI to device) directly into `u_emif_0` AVMM signals via the existing AXI-to-AVMM bridge (or whatever pattern firesim_qts uses for HDM↔EMIF).
- **No crypto block between them in this chunk.** A placeholder comment marks the future insertion point.
- Channel 1 unused.

### Step 1.5 — Compile, flash, verify
- `quartus_sh --flow compile cxltyp2_ed`
- `scp` SOF to `shu`, flash.
- Check `lspci` on the host. Expected: device entry appears with Vendor `0x8086`, Device `0x3547` (per the IP's PF0_VID/PF0_DEVICE_ID).
- (Optional, deeper check) `lspci -vvv` shows CXL DVSEC capabilities.

## Out of scope (Chunk 2 territory)

- Crypto engine RTL.
- RocketChip wiring to crypto key input.
- TEE attestation flow.
- Data correctness testing through encryption round-trip.
- P2P / GPU re-encryption.

## Risks

| Risk | Likelihood | Mitigation |
|---|---|---|
| Wrapper's port surface doesn't match what vortex's R-Tile IP exposes (IP regen drift) | Medium | The IP `.ip` is byte-identical to firesim_qts's IP per the H1 agent's analysis — so the wrapper's port assumptions should match. If they don't, fix the offending connections one at a time. |
| HDM-path AXI-to-AVMM bridge has different signal naming in vortex vs firesim_qts | Medium | Read firesim_qts's HDM bridge code; if vortex's doesn't have a matching bridge, port it. |
| RocketChip's removed AXI master driving floating inputs into rest of design | Low | Drive RocketChip's read/write ready signals from local stubs (`1'b1` idle responder) if Rocket asserts valid without anyone ready. |
| `afu_top` being a "Vortex GPU AFU" still has Vortex-specific dependencies that block compile | Medium-high | The QSF comment claims this; need to verify. If true, may need to stub `afu_top` to a minimal idle module. |
| Re-adding `afu_top` brings back the Vortex GPU search paths that were intentionally removed | Medium | Compile and watch errors; add SEARCH_PATH back if needed, or stub. |

## Success criteria

1. Compile completes with 0 errors.
2. SOF flashes onto the IA-780i.
3. On the host: `lspci -d 8086:3547` returns at least one device entry.
4. (Stretch) The device's CXL.mem region is readable via `cat /sys/bus/cxl/devices/.../...` or the equivalent host CXL probe.

## Failure handling

If `lspci` still shows nothing after this chunk:
- Capture LTSSM state via JTAG / System Console at the R-Tile.
- Compare the post-fit netlist's actually-driven values on the previously-const-tied R-Tile inputs against the firesim_qts post-fit values.
- Do NOT proceed to Chunk 2 until link bring-up is verified.
