# CXL VCS/VIP System Analysis Design

## Goal

Build a reproducible, fail-closed simulation flow that runs the IA-780I CXL
Type-2 design against the Synopsys CXL Subsystem VIP on `ic2`. The flow must
progress from a bounded vendor baseline to Intel R-Tile PIPE integration and
then to the repository-owned HDM and secure-admission logic. Every run must
leave inspectable logs, a machine-readable result summary, and a clear proof
boundary.

## Scope

The first implementation covers RTL and CXL protocol behavior:

- VCS and CXL VIP license/toolchain preflight.
- A bounded, deterministic VIP Type-3 CXL.mem smoke test.
- A 16-lane PIPE 5.1 host-VIP connection to the generated Intel R-Tile DUT.
- Reset and link training, CXL.io enumeration, and DVSEC inspection.
- HDM decoder programming and in-range/out-of-range CXL.mem traffic.
- Host-CXL and secure PF-split build profiles as separate regressions.
- Secure admission behavior before and after authorization, including negative
  replay, integrity, and reset cases when the corresponding RTL is active.
- Transaction latency, completion, outstanding-depth, error, and functional
  coverage summaries.

The flow does not claim to simulate the Linux CXL driver, QEMU, TDX, physical
SERDES behavior, FPGA timing closure, or real DDR4 calibration. Those require
separate software, hardware, or signoff evidence.

## Approaches Considered

### 1. Full FPGA hierarchy over serial CXL immediately

This gives the broadest apparent coverage, but combines protected Intel IP,
the full physical/link stack, EMIF models, Rocket, and repository RTL before
any boundary is known to work. It is also likely to exceed the 9.5 GiB memory
available on `ic2`. This is not the initial approach.

### 2. Transaction-layer-only behavioral model

This is fast and useful for traffic policy and scoreboards, but it bypasses the
Intel R-Tile, LTSSM, PIPE wiring, configuration space, and link-state behavior.
It remains useful as a fast developer test, but it cannot be the main system
proof.

### 3. Staged PIPE integration

This is the selected approach. First prove the licensed VIP with a bounded
transaction-layer test. Then connect the VIP host to the generated R-Tile over
PIPE 5.1 with behavioral HDM backing. Finally substitute the active repository
top and exercise its security and data-path controls. Each stage has an
independent pass/fail gate, so a failure identifies the boundary that broke.

## Architecture

The implementation has four units with explicit responsibilities.

### Local controller

Repository-owned scripts define tool paths, the remote host, staged files,
test profiles, seeds, timeouts, and expected result markers. They perform only
validated `ssh` and `scp` operations and never edit generated Intel scripts in
place. Configuration is supplied through environment variables so another
licensed VCS host can be used later.

### Remote run workspace

Each run uses a unique directory below `/root/ia780i_cxl_vcs_runs`. It contains
an immutable input manifest, copied RTL/collateral, generated build files,
compile and simulation logs, optional waveforms, and `result.json`. The runner
refuses to reuse a nonempty run directory. Temporary vendor setup work may use
`/tmp`, but accepted regression artifacts live in the run workspace.

### VIP/DUT integration testbench

The Synopsys host agent connects to the Intel endpoint through the endpoint's
16-lane, 40-bit PIPE simulation interface. The first DUT profile instantiates
the generated `intel_rtile_cxl_top_cxltyp2_ed` model and a behavioral HDM
target. The second profile instantiates `rv64_cxl_fpga_top` with
`HDM_SIM_CFG_USE_BASIC_MEM`, avoiding physical EMIF calibration while retaining
the repository-owned bridge, admission, and security logic.

The host-CXL revision and secure PF-split revision are compiled separately.
The host-CXL test expects CXL.mem enumeration and HDM traffic. The secure
PF-split test expects the host-visible CXL.mem path to remain unavailable and
tests the CXL.io/security transport instead. A result from one profile cannot
be used as evidence for the other.

### Scoreboard and result collector

Tests use deterministic seeds and explicit expected transactions. The
scoreboard tracks addresses, byte enables, data, tags, completions, response
codes, and timeouts. The collector writes one `result.json` containing tool
versions, source hashes, profile, seed, compile status, UVM counts, link state,
transaction counts, latency statistics, coverage location, and final status.
Only an explicit `PASS` with zero UVM errors/fatals and all required assertions
satisfied is successful.

## Data Flow

1. The local preflight validates SSH reachability, VCS/VIP versions and
   licenses, remote capacity, local Quartus 25.1 simulation libraries, and all
   generated-IP source dependencies.
2. The staging step copies a manifest-selected subset of Quartus simulation
   libraries, R-Tile simulation collateral, repository RTL, and testbench
   sources into a unique remote run directory.
3. The remote runner generates a wrapper around the unmodified Intel-generated
   `vcs_setup.sh`, overriding `QUARTUS_INSTALL_DIR`, `QSYS_SIMDIR`, top name,
   file list, and simulation options.
4. VCS compiles and elaborates the selected profile with waveform dumping off
   by default. The run stops immediately on a compile, elaboration, license, or
   assertion failure.
5. UVM sequences perform reset/link initialization and the selected test
   matrix. Monitors feed the scoreboard and latency collector.
6. The collector writes the final summary, and the local controller retrieves
   only the small manifest, logs, result, and coverage summary unless waveform
   retrieval is explicitly requested.

## Test Matrix

### Gate 0: Platform preflight

- Confirm VCS `W-2024.09-SP1` and CXL VIP `W-2024.09`.
- Confirm the VCS and `VIP-CXL-IIPPACK` features can be checked out.
- Confirm required Quartus 25.1 simulation-library files and protected model
  dependencies exist before transfer.
- Confirm at least 12 GiB of remote free disk space and no conflicting active
  run in the selected directory.

### Gate 1: Bounded vendor baseline

- Run a deterministic Type-3 TL-only sequence with a small fixed number of
  reads, writes, partial writes, and invalidates.
- Require completed responses for every request.
- Require zero UVM errors and fatals and an explicit `TEST_PASS` marker.

### Gate 2: Intel R-Tile PIPE integration

- Drive cold reset, release reset, and wait for the negotiated link to reach
  the expected active state within a bounded cycle count.
- Enumerate configuration space and read the CXL DVSEC capability structure.
- Program the HDM decoder and verify committed/read-back state.
- Run aligned and unaligned-edge reads/writes at the beginning, interleave
  boundary, and end of the advertised range.
- Require out-of-range and disabled-decoder requests to fail with the expected
  response and without corrupting in-range data.

### Gate 3: Repository system profiles

- Host-CXL profile: prove that the advertised capacity matches the configured
  behavioral backing contract and that both HDM slices receive correctly
  interleaved traffic.
- Secure PF-split profile: prove that host CXL.mem remains masked, unauthorized
  traffic is rejected, authorized traffic follows the permitted transport,
  and reset/revocation returns the design to a denied state.
- Where the secure-record path is active, check sequence monotonicity and
  rejection of replayed, modified, or incorrectly tagged records.

### Gate 4: Stress and measurements

- Run three deterministic seeds of mixed reads/writes with randomized legal
  backpressure and bounded outstanding transactions.
- Record link-up cycles, request-to-completion latency distribution, achieved
  payload bytes per simulated cycle, peak outstanding depth, retries, protocol
  errors, and scoreboard mismatches.
- Pass only if all seeds finish without timeout, mismatch, UVM error, or fatal.

## Resource Controls

The default flow disables FSDB/VPD generation and broad debug-access options.
Waveforms are enabled only for a named failing seed and a bounded time window.
Only one heavy VCS compile or simulation runs on `ic2` at a time. The first
milestone uses transaction-layer and PIPE profiles with behavioral memory; full
EMIF and whole-board simulation are deferred unless measured peak memory leaves
at least 2 GiB available.

## Error Handling

- Missing tools, licenses, source files, or incompatible versions fail during
  preflight before compilation.
- Every remote command is logged with its exit status; shell pipelines use
  `pipefail`.
- Compile success, elaboration success, and simulation success are recorded as
  separate fields.
- A timeout, killed process, incomplete UVM summary, absent `TEST_PASS`, or
  nonzero UVM error/fatal count is a failure, never a partial pass.
- The controller preserves failed-run artifacts and prints their exact remote
  paths. It does not delete prior runs automatically.

## Deliverables

- Local preflight, staging, remote-run, and result-validation scripts.
- A bounded VIP smoke test and its self-checking scoreboard.
- A PIPE 5.1 Intel R-Tile integration wrapper and test sequences.
- Separate host-CXL and secure PF-split regression profiles.
- Unit tests for manifest generation and result validation.
- Remote compile/simulation logs, machine-readable summaries, and a concise
  system-analysis report describing proven behavior and remaining boundaries.

## Acceptance Criteria

The initial feature is complete when Gates 0 through 3 produce explicit,
repeatable results on `ic2`, all local controller tests pass, and each remote
run has a source manifest and `result.json`. Gate 4 measurements are required
for the final system-analysis report. Full EMIF, Linux, QEMU, TDX, hardware
timing, and physical-link claims remain outside this acceptance boundary.
