# CXL HDM to Fabric-Clock CDC Design (Rejected)

**Date:** 2026-08-16  
**Status:** Rejected after fitted-clock investigation; do not implement
**Target:** `hardware_test_design/cxltyp2_ed.qpf` / `rv64_cxl_fpga_top`

> This design was superseded by
> `2026-08-16-cxl-coreclkout-aes-pipeline-design.md`. The fitted R-Tile
> `coreclkout_hip` is the intended exported PLD/application clock for the HDM
> AXI datapath. Moving the security path onto the EMIF user clock would create
> an unnecessary CDC boundary and couple security processing to DDR clocking.
> The selected correction keeps the complete HDM security path on
> `ip2hdm_clk` and pipelines the measured AES cones explicitly.

## 1. Problem

The R-Tile presents the HDM AXI interface on `ip2hdm_clk`. In the fitted
design, TimeQuest resolves that signal to the 400 MHz
`rtile_cxl_ip.coreclkout_hip` clock. The current top-level integration clocks
the entire `cxltee_hdm_record_axi_writer` from `ip2hdm_clk`, which also places
the K1 decryptor, K2 encryptor, AES-256 key expansion, GHASH, replay checks,
and record buffers in the 2.5 ns CXL domain.

This is the wrong architectural boundary. The hardened CXL IP requires a
synchronous endpoint shell, but bulk security processing is fabric logic and
must run behind an explicit clock-domain crossing.

## 2. Chosen Architecture

Insert a full five-channel AXI4 asynchronous bridge immediately after the
R-Tile HDM0 interface. The source side of the bridge runs on the 400 MHz
`ip2hdm_clk`. The destination side and the complete CXLTEE security datapath
run on the channel-0 300 MHz `emif0_usr_clk` fabric/memory clock.

```text
R-Tile CXL IP, 400 MHz coreclkout_hip
  |
  | HDM0 AXI: AW / W / B / AR / R
  v
thin CXL-domain shell
  - reset synchronizer
  - AXI async-FIFO source/response endpoints
  - synchronized mc_status return
  |
  | asynchronous CDC
  v
300 MHz EMIF fabric domain
  - AXI async-FIFO destination/request endpoints
  - registered admission gate
  - write/read IOPMP evaluators
  - secure record writer and on-die record buffers
  - K1 AES-GCM decrypt/authenticate
  - replay and lifecycle enforcement
  - K2 AES-GCM re-encrypt/tag
  - mc_top IP-side request/response logic
  |
  | existing mc_top FIFO boundary
  v
EMIF controller and DDR4
```

The Rocket control plane remains on `sys_clk`. Existing atomic session and
IOPMP-policy CDC blocks change their destination clock from `ip2hdm_clk` to
the fabric clock. Raw keys, policy buses, and lifecycle pulses must never be
sampled independently across clock domains.

## 3. Why This Option

Three placements were considered:

1. Move only the AES primitives behind word-stream FIFOs. This is a smaller
   diff, but leaves record assembly, lifecycle control, and IOPMP in the CXL
   domain and creates a complicated bidirectional lifecycle CDC in the middle
   of an authenticated record.
2. Cross the complete AXI interface once and move the security datapath plus
   the `mc_top` IP side to the fabric domain. This creates one auditable CDC
   boundary and preserves AXI ordering end to end. **Selected.**
3. Insert crypto inside `mc_top` after its private request FIFO. This is a
   good long-term MEE placement but requires invasive changes to the vendor
   request/RMW/response machinery and loses the current record-level AXI
   response contract.

## 4. AXI CDC Contract

The bridge carries all five AXI channels through independent dual-clock
FIFOs:

- CXL to fabric: AW, W, AR.
- Fabric to CXL: B, R.

All payload fields used by the current HDM contract are preserved, including
10-bit `AxLEN` and the one-bit AW/W/B/AR/R user fields. Each source channel
asserts `READY` only when its FIFO can accept the complete packed payload.
Each destination channel asserts `VALID` whenever the corresponding
show-ahead FIFO is non-empty and pops exactly once on `VALID && READY`.

The bridge does not combine AW and W. AXI permits independent channel
arrival, and the existing admission/writer state machines pair them in the
fabric domain. FIFO ordering preserves order within each channel.

### CDC reset behavior

- Assertion is asynchronous and fail-closed on both sides.
- Deassertion is synchronized independently in each clock domain.
- The CXL side advertises no `READY`/`VALID` while its reset is asserted.
- The fabric side remains reset until the EMIF user clock and reset are valid.
- A reset flushes all in-flight FIFO contents; software must retry the
  transaction/session after link or EMIF reset.

## 5. Clock Ownership

Clock ownership is checked against the fitted register clocks, not inferred
from source-level signal names. The build must fail if a required hierarchy is
missing, matches more than one clock, or resolves to the wrong clock.

| Hierarchy | Required fitted clock | Forbidden fitted clock |
| --- | --- | --- |
| R-Tile CXL IP and HDM CDC source endpoints | `rtile_cxl_ip.coreclkout_hip` | EMIF user clock |
| HDM CDC destination endpoints | `emif_ddr4_core_usr_clk` | — |
| `u_hdm0_admission` | `emif_ddr4_core_usr_clk` | `rtile_cxl_ip.coreclkout_hip` |
| `u_hdm0_write_iopmp`, `u_hdm0_read_iopmp` | `emif_ddr4_core_usr_clk` | `rtile_cxl_ip.coreclkout_hip` |
| `u_hdm0_secure_writer` and every descendant | `emif_ddr4_core_usr_clk` | `rtile_cxl_ip.coreclkout_hip` |
| `u_mc_top` IP-side request/response state | `emif_ddr4_core_usr_clk` | `rtile_cxl_ip.coreclkout_hip` |
| Rocket and Stage-1 control plane | `refclk4` / 100 MHz system clock | `rtile_cxl_ip.coreclkout_hip` |

The structural checker must enumerate sequential cells below each required
hierarchy and query their launch/latch clocks. A textual search for `.clk(...)`
is useful as an early gate but is not sufficient evidence because synthesis
can propagate, duplicate, or rename clocked logic.

### 400 MHz CXL domain

Only the hardened R-Tile hierarchy, its required wrapper logic, the AXI CDC
FIFO endpoints, and small synchronized status return logic may use
`ip2hdm_clk`. No instance below any of these hierarchies may be clocked by
`ip2hdm_clk`:

- `cxltee_axi_admission_gate`
- `cxltee_iopmp`
- `cxltee_hdm_record_axi_writer`
- `hdm_secure_record_translator`
- `hdm_authenticated_decrypt`
- `hdm_authenticated_encrypt`
- `aes_gcm_256`

### 300 MHz fabric domain

The security datapath and `mc_top.ipclk` use `emif0_usr_clk`. This avoids a
second AXI CDC before `mc_top`; its existing internal request/response FIFOs
remain the boundary to the EMIF-side machinery. Naming with an old `_cxl`
suffix may remain temporarily to constrain diff size, but clock wiring and
structural tests are authoritative.

## 6. Status and Control CDC

`mc_top` status and error counters become fabric-domain outputs when its
`ipclk` changes. The R-Tile-facing `mc2ip_*` status must therefore use explicit
destination-domain synchronization. Stable level/status bits use two-flop
synchronizers. Multi-bit event counters are diagnostic only and cross using a
coherent snapshot or Gray-coded counter; they must not be sampled bitwise.

Session snapshots and IOPMP policy updates continue to use their existing
request/acknowledge CDC protocols, now targeting the fabric domain. Writer
busy and crypto-ready return to the Rocket domain through the existing
two-flop status paths.

## 7. Security and Correctness Invariants

1. No plaintext, key schedule, or authenticated-record state is stored in the
   400 MHz CXL domain.
2. An AXI payload is accepted into a CDC FIFO at most once and emitted from
   that FIFO at most once.
3. Destination payload remains stable while `VALID && !READY`.
4. FIFO reset cannot produce a phantom AW, W, AR, B, or R transaction.
5. `grant` still implies `RUN && keyed && range_ok` in the fabric domain.
6. Session update/revoke remains atomic with respect to the writer; no policy
   or key field is independently synchronized.
7. R-Tile status returns are synchronized; no fabric-domain combinational
   path terminates directly in the CXL domain.

## 8. Verification

### Focused RTL tests

- Exercise unrelated 400 MHz and 300 MHz clocks with drifting phase.
- Send AW-before-W, W-before-AW, simultaneous AW/W, and independent AR.
- Apply destination backpressure on all five channels.
- Fill each request FIFO and prove source backpressure without loss.
- Reset either domain with transactions pending and prove fail-closed flush.
- Maintain payload stability under stalls and compare an ordered scoreboard.
- Run existing admission, IOPMP, secure-writer, NIST AES-GCM, bad-tag,
  replay, lifecycle, and zeroize tests unchanged after clock migration.

### Structural checks

- Reject any fitted AES/security register launched by
  `rtile_cxl_ip.coreclkout_hip`.
- Require the expected async FIFO hierarchy between R-Tile HDM0 and admission.
- Require `mc_top.ipclk`, admission, IOPMP, and writer to resolve to
  `emif_ddr4_core_usr_clk`.
- Require the fitted CXL core clock and EMIF user clock collections to each
  resolve exactly once before applying clock-domain checks.
- Report register counts per required hierarchy and fail on a zero-count
  hierarchy so optimization or misspelled patterns cannot create a false pass.
- Report and reject all setup/recovery paths crossing directly between the CXL
  core and fabric clocks outside the named async FIFOs and synchronizers.
- Permit negative timing under vendor-owned `u_cxl_ip` only; editable CXLTEE
  RTL must satisfy the configured slack margin in its actual fabric domain.

### Physical acceptance

1. Seed 1 synthesis, fit, timing analysis, and assembly complete.
2. Fitted clock-ownership reports prove every required hierarchy is on its
   assigned clock and no forbidden CXLTEE hierarchy remains on 400 MHz.
3. No CXLTEE AES/security path appears in the 400 MHz worst-path report.
4. Fabric-domain setup/recovery slack satisfies the project margin.
5. Seed 17 repeats the same gates.
6. The new `.sof` timestamp and SHA-256 correspond to the passing build.

## 9. Honest Completion Boundary

The CDC correction removes an incorrect 400 MHz timing requirement from the
security datapath, but it does not by itself guarantee timing closure. Any
remaining editable 300 MHz AES path must still be pipelined based on fitted
evidence. A generated SOF proves compilation and assembly; live CXL
enumeration, HDM mapping, GPU DMA, and confidential-record correctness remain
separate board-level acceptance gates.
