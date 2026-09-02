# CXL VCS/VIP System Analysis Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Produce repeatable, fail-closed VCS simulations on `ic2` that progress from a bounded Synopsys CXL VIP baseline through Intel R-Tile PIPE integration to the repository's host-CXL and secure PF-split behavior, with machine-readable evidence for every claim.

**Architecture:** A Python controller runs locally and treats the current source tree as immutable input. It creates a content-addressed manifest, stages only declared files into a unique remote directory, invokes a version-locked remote Bash runner, and retrieves compact evidence. Remote SystemVerilog/UVM tests reuse the installed Synopsys VIP without copying proprietary sources into the repository. A single result collector separates compile, elaboration, link, protocol, scoreboard, and coverage outcomes so no lower-level success can be reported as a system pass.

**Tech Stack:** Python 3.10+ standard library and `unittest`, Bash, SystemVerilog/UVM 1.2, Synopsys VCS `W-2024.09-SP1`, Synopsys CXL Subsystem VIP `W-2024.09`, Intel Quartus Pro 25.1 simulation libraries and generated R-Tile CXL collateral, SSH/SCP through `giga`.

**Spec:** `docs/superpowers/specs/2026-09-02-cxl-vcs-vip-system-analysis-design.md`

## Global Constraints

- Preserve the existing dirty checkout. Develop in `/tmp/ia780i-vcs-system-analysis` on branch `codex/cxl-vcs-system-analysis`; take DUT inputs from an explicit `--source-root` and hash their exact contents.
- Keep Synopsys proprietary VIP sources on `ic2`. Repository files may reference public VIP class names but must not contain copied Synopsys source or documentation text.
- Never edit Intel-generated `vcs_setup.sh`; pass overrides through its supported command-line assignments or a separate options file.
- Disable FSDB/VPD and broad debug access by default. Permit a bounded waveform rerun only for one named failing seed.
- Never infer `PASS` from process exit alone. Require `result.json`, zero UVM errors/fatals, all required gate assertions, and an explicit `IA780I_TEST_PASS` marker.
- Keep host-CXL and secure PF-split profiles separate. A pass from one profile is not evidence for the other.
- Do not claim Linux-driver, QEMU/TDX, physical SERDES, DDR4 calibration, FPGA timing, or hardware behavior from these simulations.
- Use unique remote directories below `/root/ia780i_cxl_vcs_runs`; never delete or reuse a nonempty run directory.

---

### Task 1: Pin the result contract and fail-closed validator

**Files:**
- Create: `scripts/cxl_vcs_system/__init__.py`
- Create: `scripts/cxl_vcs_system/result.py`
- Create: `scripts/tests/test_cxl_vcs_result.py`

**Interfaces:**
- Consumes: one remote `result.json` and the requested gate/profile/seed.
- Produces: exit 0 only for a complete matching pass; otherwise a concise list of failed invariants.

- [ ] **Step 1: Add failing validator tests**

Create fixtures in the test module with the complete schema:

```python
PASS = {
    "schema_version": 1,
    "run_id": "20260902T120000Z-gate1-vendor_tl-seed1-deadbeef",
    "gate": 1,
    "profile": "vendor_tl",
    "seed": 1,
    "status": "PASS",
    "tool_versions": {"vcs": "W-2024.09-SP1", "cxl_vip": "W-2024.09"},
    "source_manifest_sha256": "a" * 64,
    "phases": {"compile": "PASS", "elaborate": "PASS", "simulate": "PASS"},
    "uvm": {"warnings": 0, "errors": 0, "fatals": 0, "summary_seen": True},
    "assertions": {"explicit_pass_marker": True, "all_required": True},
    "link": {"required": False, "up": False, "up_cycle": None},
    "transactions": {"issued": 16, "completed": 16, "mismatches": 0,
                     "timeouts": 0, "peak_outstanding": 4},
    "latency_cycles": {"min": 2, "p50": 3, "p95": 5, "max": 6},
    "coverage": {"enabled": False, "summary": None},
    "artifacts": {"compile_log": "logs/compile.log",
                  "simulate_log": "logs/simulate.log"},
}
```

Test rejection of missing fields, malformed SHA-256, wrong gate/profile/seed, any failed phase, absent UVM summary, any UVM error/fatal, missing pass marker, incomplete transactions, mismatch/timeout, and `status != PASS`. Test that gates 2-4 additionally reject `link.required != True`, `link.up != True`, or a missing positive `up_cycle`.

- [ ] **Step 2: Run the tests and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_result -v
```

Expected: import failure because `scripts.cxl_vcs_system.result` does not exist.

- [ ] **Step 3: Implement the schema validator and CLI**

Implement `validate_result(result, expected_gate, expected_profile, expected_seed) -> list[str]` and:

```python
def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("result", type=Path)
    parser.add_argument("--gate", type=int, required=True, choices=range(1, 5))
    parser.add_argument("--profile", required=True)
    parser.add_argument("--seed", type=int, required=True)
    args = parser.parse_args(argv)
    failures = validate_result(
        json.loads(args.result.read_text(encoding="utf-8")),
        args.gate, args.profile, args.seed,
    )
    for failure in failures:
        print(f"FAIL: {failure}", file=sys.stderr)
    if failures:
        return 1
    print(f"PASS: validated gate {args.gate} profile {args.profile} seed {args.seed}")
    return 0
```

Validate exact types as well as values; in Python, explicitly reject `bool` where an integer is required.

- [ ] **Step 4: Run the tests and verify GREEN**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_result -v
```

Expected: all validator cases pass.

- [ ] **Step 5: Commit the result contract**

```bash
git add scripts/cxl_vcs_system/__init__.py scripts/cxl_vcs_system/result.py scripts/tests/test_cxl_vcs_result.py
git commit -m "test: define fail-closed CXL VCS result contract"
```

---

### Task 2: Implement source manifests and local/remote preflight

**Files:**
- Create: `scripts/cxl_vcs_system/manifest.py`
- Create: `scripts/cxl_vcs_system/preflight.py`
- Create: `scripts/cxl_vcs_system/profiles.py`
- Create: `scripts/cxl_vcs_system/profiles/vendor_tl.json`
- Create: `scripts/cxl_vcs_system/profiles/rtile_pipe.json`
- Create: `scripts/cxl_vcs_system/profiles/host_cxl.json`
- Create: `scripts/cxl_vcs_system/profiles/secure_pf_split.json`
- Create: `scripts/tests/test_cxl_vcs_manifest.py`
- Create: `scripts/tests/test_cxl_vcs_preflight.py`

**Interfaces:**
- Consumes: explicit source root, profile, seed, remote host, local Quartus root, and remote VIP root.
- Produces: a deterministic manifest and Gate-0 JSON report without changing either source tree or remote tool installation.

- [ ] **Step 1: Add failing manifest/profile tests**

Require sorted POSIX-relative paths, per-file byte size and SHA-256, an aggregate SHA-256 over canonical compact JSON, rejection of symlinks escaping the source root, rejection of duplicate destinations, and rejection of unknown profile keys. Define these required profile fields:

```python
REQUIRED_PROFILE_KEYS = {
    "name", "gate", "top", "source_sets", "defines", "testname",
    "seeds", "timeout_seconds", "requires_quartus", "requires_link",
}
```

Set default seeds to `[1]` for gates 1-3 and `[1, 7, 23]` for gate 4. Set timeouts to 900 seconds for vendor TL, 1800 seconds for R-Tile PIPE, and 3600 seconds for repository profiles.

- [ ] **Step 2: Add failing preflight tests with a fake command runner**

Cover exact checks for:

```text
local: git, ssh, scp, sha256sum, tclsh
local Quartus: /opt/altera_pro/25.1/quartus/eda/sim_lib/altera_primitives.v
               /opt/altera_pro/25.1/quartus/eda/sim_lib/altera_mf.v
               /opt/altera_pro/25.1/quartus/eda/sim_lib/tennm_atoms.sv
               /opt/altera_pro/25.1/quartus/eda/sim_lib/tennm_hssi_atoms.sv
               /opt/altera_pro/25.1/quartus/eda/sim_lib/simsf_dpi.cpp
               /opt/altera_pro/25.1/quartus/eda/sim_lib/libdb_gdr_fec.so
remote VCS: /home/edatools/synopsys/vcs/W-2024.09-SP1/bin/vcs
remote VIP: /home/edatools/VIP/vip_cxl_subsystem_svt_W-2024.09
remote disk: at least 12 GiB free under /root
license evidence: successful bounded VCS invocation and VIP-CXL-IIPPACK checkout text
```

The fake runner must prove failures are accumulated without attempting staging.

- [ ] **Step 3: Run focused tests and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_manifest scripts.tests.test_cxl_vcs_preflight -v
```

Expected: missing-module failures.

- [ ] **Step 4: Implement profiles, canonical manifests, and preflight**

Use this SSH vector by default, allowing `--ssh-host` and `--proxy-jump` overrides:

```python
SSH_BASE = [
    "ssh", "-o", "BatchMode=yes", "-o", "ConnectTimeout=15",
    "-o", "StrictHostKeyChecking=accept-new",
    "-o", "UserKnownHostsFile=/tmp/codex_ic2_known_hosts",
    "-J", "giga", "root@172.16.47.130",
]
```

Return exit 2 for missing prerequisites and write the preflight report locally even on failure. Do not print environment-variable values or license-server addresses.

- [ ] **Step 5: Run tests and a read-only live preflight**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_manifest scripts.tests.test_cxl_vcs_preflight -v
python3 -m scripts.cxl_vcs_system.preflight \
  --source-root /home/5iri/ia780i_type2_vortex \
  --profile vendor_tl --output /tmp/cxl-vcs-preflight.json
```

Expected: unit tests pass; live report records VCS `W-2024.09-SP1`, VIP `W-2024.09`, adequate disk, and local Quartus 25.1 collateral. The command fails closed if any item is absent.

- [ ] **Step 6: Commit profile and preflight support**

```bash
git add scripts/cxl_vcs_system scripts/tests/test_cxl_vcs_manifest.py scripts/tests/test_cxl_vcs_preflight.py
git commit -m "feat: add CXL VCS manifest and preflight gates"
```

---

### Task 3: Add the remote runner and evidence collector

**Files:**
- Create: `sim/vcs_cxl_system/remote/run_gate.sh`
- Create: `sim/vcs_cxl_system/remote/collect_result.py`
- Create: `scripts/cxl_vcs_system/controller.py`
- Create: `scripts/tests/test_cxl_vcs_controller.py`
- Create: `sim/vcs_cxl_system/remote/tests/test_collect_result.py`

**Interfaces:**
- Consumes: staged `manifest.json`, `profile.json`, source archive, gate, and seed.
- Produces: immutable remote run directory with phase logs and an atomically written `result.json`, then retrieves only compact evidence.

- [ ] **Step 1: Test run-ID and remote-path validation**

Require the format:

```python
RUN_ID_RE = re.compile(
    r"^[0-9]{8}T[0-9]{6}Z-gate[1-4]-[a-z0-9_]+-seed[0-9]+-[0-9a-f]{8}$"
)
```

Test rejection of slashes, shell metacharacters, absolute input paths, reused run IDs, and profile/gate mismatches. Test that SCP destinations remain children of `/root/ia780i_cxl_vcs_runs/<run-id>/inputs`.

- [ ] **Step 2: Test result collection from log fixtures**

Create synthetic compile/simulation logs and require parsing of VCS version, UVM warning/error/fatal counts, `IA780I_METRIC key=value` lines, `IA780I_ASSERT name=PASS|FAIL`, and `IA780I_TEST_PASS`. An incomplete log, timeout exit 124, signal exit, absent UVM summary, or duplicate contradictory marker must produce `status: FAIL`.

- [ ] **Step 3: Run the tests and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_controller sim.vcs_cxl_system.remote.tests.test_collect_result -v
```

Expected: missing controller/collector failures.

- [ ] **Step 4: Implement atomic remote execution**

In `run_gate.sh`, use:

```bash
set -euo pipefail
umask 077
test -n "${RUN_ID:?}"
run_root="/root/ia780i_cxl_vcs_runs/$RUN_ID"
test ! -e "$run_root" || { echo "run directory exists" >&2; exit 2; }
mkdir -p "$run_root"/{inputs,work,logs,artifacts}
trap 'status=$?; python3 "$run_root/inputs/collect_result.py" --run-root "$run_root" --exit-status "$status"; exit "$status"' EXIT
```

Write `result.json.tmp`, `fsync`, then rename it to `result.json`. Record `/usr/bin/time -v` output separately. Do not install packages, change remote shell startup files, or delete prior runs.

- [ ] **Step 5: Implement controller subcommands**

Expose:

```text
preflight --profile PROFILE
stage     --profile PROFILE --seed SEED
run       --profile PROFILE --seed SEED
fetch     --run-id RUN_ID --output-dir PATH
validate  --result PATH --profile PROFILE --seed SEED
```

`run` must call preflight, stage, remote execution, fetch, and local validation in order. Add `--dry-run` that prints `subprocess` argument vectors as JSON without executing them.

- [ ] **Step 6: Run unit tests and dry-run**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_controller sim.vcs_cxl_system.remote.tests.test_collect_result -v
python3 -m scripts.cxl_vcs_system.controller run --profile vendor_tl --seed 1 \
  --source-root /home/5iri/ia780i_type2_vortex --dry-run
```

Expected: all tests pass; dry-run contains no shell-interpolated command strings and no destructive command.

- [ ] **Step 7: Commit the orchestration layer**

```bash
git add scripts/cxl_vcs_system/controller.py scripts/tests/test_cxl_vcs_controller.py sim/vcs_cxl_system/remote
git commit -m "feat: orchestrate immutable remote CXL VCS runs"
```

---

### Task 4: Make the vendor Type-3 baseline bounded and self-checking

**Files:**
- Create: `sim/vcs_cxl_system/tests/ts.ia780i_bounded_type3.sv`
- Create: `sim/vcs_cxl_system/remote/run_vendor_tl.sh`
- Create: `scripts/tests/test_cxl_vcs_vendor_tl_contract.py`

**Interfaces:**
- Consumes: the installed vendor basic-system example copied to the unique remote work directory.
- Produces: Gate-1 evidence for exactly 16 issued and completed CXL.mem requests with a deterministic seed.

- [ ] **Step 1: Add a source-contract test for bounded traffic**

Require the test to extend `cxl_tl_type3_mem_wr_rd`, use the vendor public sequence class, constrain exactly eight `num_mem_req` and eight `num_mem_rwd`, emit the standard result markers, and never enable FSDB/VPD or objection tracing.

- [ ] **Step 2: Run the contract test and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_vendor_tl_contract -v
```

Expected: missing SystemVerilog test failure.

- [ ] **Step 3: Implement the bounded UVM test**

Override `cxl_test_main_phase()` from the vendor test. Keep the vendor response sequence, but replace its unconstrained request sequence with:

```systemverilog
tl_mem_seq = svt_cxl_subsystem_ts_tl_mem_req_sequence::type_id::create("tl_mem_seq");
tl_mem_seq.set_sequencer(env.cxl_link_seqr);
tl_mem_seq.cache_mem_link_num = 0;
assert (tl_mem_seq.randomize() with {
  sequence_length == 16;
  num_cache_req == 0;
  num_mem_req == 8;
  num_mem_rwd == 8;
}) else `uvm_fatal("IA780I_RANDOMIZE", "bounded Type-3 sequence randomization failed")
tl_mem_seq.start(env.cxl_link_seqr);
```

In `report_phase`, inspect `uvm_report_server` counts and emit `IA780I_METRIC issued=16`, `IA780I_METRIC completed=16`, and `IA780I_TEST_PASS` only when both counts match and UVM error/fatal counts are zero. Register the test as `ia780i_bounded_type3`.

- [ ] **Step 4: Implement the remote vendor wrapper**

Copy, never modify, this installed example into the run work directory:

```text
/home/edatools/VIP/vip_cxl_subsystem_svt_W-2024.09/design/examples/sverilog/cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys
```

Copy the repository-owned test into its `tests/` directory, add one include to the copied `env/cxl_cache_mem_testlist.svi`, compile with `compile_snps_vip_cxl_cache_mem_tl.f`, and run `simv` with `+UVM_TESTNAME=ia780i_bounded_type3 +ntb_random_seed=1 +UVM_VERBOSITY=UVM_LOW`. Do not pass `+UVM_OBJECTION_TRACE`, `+UVM_TR_RECORD`, `+UVM_VERDI_TRACE`, or waveform options.

- [ ] **Step 5: Run Gate 1 on `ic2` and validate it**

```bash
python3 -m scripts.cxl_vcs_system.controller run \
  --profile vendor_tl --seed 1 \
  --source-root /home/5iri/ia780i_type2_vortex \
  --output-dir sim_results/vcs/vendor_tl_seed1
python3 -m scripts.cxl_vcs_system.result \
  sim_results/vcs/vendor_tl_seed1/result.json \
  --gate 1 --profile vendor_tl --seed 1
```

Expected: explicit validated pass; 16 issued, 16 completed, zero mismatch/timeout, zero UVM errors/fatals. Preserve the remote run path printed by the controller.

- [ ] **Step 6: Commit Gate 1**

```bash
git add sim/vcs_cxl_system/tests/ts.ia780i_bounded_type3.sv sim/vcs_cxl_system/remote/run_vendor_tl.sh scripts/tests/test_cxl_vcs_vendor_tl_contract.py
git commit -m "test: add bounded Synopsys CXL VIP baseline"
```

---

### Task 5: Stage exact Quartus 25.1 and Intel R-Tile dependencies

**Files:**
- Create: `scripts/cxl_vcs_system/quartus_collateral.py`
- Create: `scripts/tests/test_cxl_vcs_quartus_collateral.py`
- Create: `sim/vcs_cxl_system/remote/run_rtile_compile.sh`
- Modify: `scripts/cxl_vcs_system/profiles/rtile_pipe.json`

**Interfaces:**
- Consumes: generated `vcs_files.tcl`, unmodified `vcs_setup.sh`, QSYS simulation directory, and local Quartus 25.1 installation.
- Produces: a manifest-complete remote mirror whose relative paths satisfy the generated script.

- [ ] **Step 1: Add failing dependency-closure tests**

Use a synthetic QSYS tree to require parsing of `common_design_files`, `design_files`, DPI libraries, `$QUARTUS_SIM_LIB_DIR`, and `$DEVICES_SIM_LIB_DIR`. Reject missing files before SCP. Require hashes for all staged files and verify that the hardcoded `/home/steve/...` default is overridden, not edited.

- [ ] **Step 2: Run the tests and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_quartus_collateral -v
```

Expected: missing dependency resolver failure.

- [ ] **Step 3: Implement dependency closure and remote layout**

Stage:

```text
inputs/qsys_sim/          intel_rtile_cxl_top_cxltyp2_ed/sim tree
inputs/quartus/eda/sim_lib/  only referenced Quartus files and DPI libraries
inputs/devices/sim_lib/   only referenced device files
inputs/tb/                repository-owned wrapper/test sources
```

Invoke the generated script with explicit assignments:

```bash
bash inputs/qsys_sim/synopsys/vcs/vcs_setup.sh \
  TOP_LEVEL_NAME=intel_rtile_cxl_top_cxltyp2_ed \
  QSYS_SIMDIR="$run_root/inputs/qsys_sim" \
  QUARTUS_INSTALL_DIR="$run_root/inputs/quartus" \
  SKIP_SIM=1 \
  USER_DEFINED_ELAB_OPTIONS="-full64"
```

The staged `inputs/quartus/../devices/sim_lib` path must resolve correctly. Record compile and elaboration separately even though the generated script invokes both through `vcs`.

- [ ] **Step 4: Run unit tests and the R-Tile compile/elaboration gate**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_quartus_collateral -v
python3 -m scripts.cxl_vcs_system.controller run \
  --profile rtile_pipe --seed 1 --phase compile \
  --source-root /home/5iri/ia780i_type2_vortex \
  --output-dir sim_results/vcs/rtile_compile_seed1
```

Expected: all local tests pass; remote VCS produces `simv` with no unresolved module, DPI, encrypted-model, or license error. This is an elaboration prerequisite, not a Gate-2 protocol pass.

- [ ] **Step 5: Commit the collateral staging support**

```bash
git add scripts/cxl_vcs_system/quartus_collateral.py scripts/tests/test_cxl_vcs_quartus_collateral.py sim/vcs_cxl_system/remote/run_rtile_compile.sh scripts/cxl_vcs_system/profiles/rtile_pipe.json
git commit -m "build: stage exact R-Tile VCS simulation closure"
```

---

### Task 6: Generate and verify the 16-lane PIPE 5.1 adapter

**Files:**
- Create: `sim/vcs_cxl_system/pipe/rtile_pipe_ports.json`
- Create: `scripts/cxl_vcs_system/gen_pipe_adapter.py`
- Create: `scripts/tests/test_cxl_vcs_pipe_adapter.py`
- Generate: `sim/vcs_cxl_system/pipe/ia780i_rtile_pipe_adapter.sv`
- Create: `sim/vcs_cxl_system/pipe/ia780i_pipe_adapter_contract_tb.sv`
- Create: `sim/vcs_cxl_system/remote/probe_vip_pipe_api.sh`
- Create: `sim/vcs_cxl_system/pipe/vip_pipe_api_W-2024.09.json`

**Interfaces:**
- Consumes: Intel's 16 repeated PIPE port groups and the installed VIP's W-2024.09 PIPE interface declaration.
- Produces: a version-locked, direction-checked adapter and an API fingerprint; no guessed or implicit lane wiring.

- [ ] **Step 1: Add failing generator tests**

Require exactly lanes 0-15, 40-bit Tx/Rx data, reset per lane, message bus, clock/rate/width/power controls, and bit-slip signals. Mutation tests must reject one missing lane, reversed Tx/Rx direction, wrong width, duplicate signal, and an unrecognized VIP API fingerprint.

- [ ] **Step 2: Run the tests and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_pipe_adapter -v
```

Expected: missing map/generator failure.

- [ ] **Step 3: Probe the installed VIP API without copying proprietary source**

Run the remote probe against the installed VIP, extract only interface/module names, port names, directions, widths, version, and SHA-256 of the declaring file, and save those facts to `vip_pipe_api_W-2024.09.json`. The JSON must not contain source bodies or comments. Fail if the installed declaration hash differs on later runs.

- [ ] **Step 4: Generate the adapter and validate both sides**

Generate explicit named connections for every lane. The generator must compare the checked-in Intel map against the current port declaration in `intel_rtile_cxl_top_cxltyp2_ed.v`; it must compare the VIP side against the API fingerprint. Emit `default_nettype none` and restore `default_nettype wire` at EOF.

- [ ] **Step 5: Compile the adapter with stub endpoints locally**

```bash
python3 -m scripts.cxl_vcs_system.gen_pipe_adapter --check
python3 -m unittest scripts.tests.test_cxl_vcs_pipe_adapter -v
iverilog -g2012 -s ia780i_pipe_adapter_contract_tb \
  -o /tmp/ia780i_pipe_adapter_contract \
  sim/vcs_cxl_system/pipe/ia780i_rtile_pipe_adapter.sv \
  sim/vcs_cxl_system/pipe/ia780i_pipe_adapter_contract_tb.sv
vvp /tmp/ia780i_pipe_adapter_contract
```

Expected: generator is reproducible; contract test prints `IA780I_PIPE_ADAPTER_PASS`.

- [ ] **Step 6: Commit the version-locked adapter**

```bash
git add sim/vcs_cxl_system/pipe scripts/cxl_vcs_system/gen_pipe_adapter.py scripts/tests/test_cxl_vcs_pipe_adapter.py sim/vcs_cxl_system/remote/probe_vip_pipe_api.sh
git commit -m "feat: add checked 16-lane CXL PIPE adapter"
```

---

### Task 7: Prove link training, enumeration, DVSEC, and HDM behavior

**Files:**
- Create: `sim/vcs_cxl_system/tb/ia780i_rtile_pipe_tb.sv`
- Create: `sim/vcs_cxl_system/tests/ia780i_rtile_system_test_pkg.sv`
- Create: `sim/vcs_cxl_system/tests/ts.ia780i_rtile_hdm.sv`
- Create: `sim/vcs_cxl_system/models/ia780i_axi_hdm_model.sv`
- Create: `sim/vcs_cxl_system/models/ia780i_axi_hdm_model_tb.sv`
- Create: `sim/vcs_cxl_system/remote/run_rtile_pipe.sh`
- Create: `scripts/tests/test_cxl_vcs_rtile_contract.py`

**Interfaces:**
- Consumes: host VIP over PIPE, Intel endpoint, two 512-bit AXI HDM ports, reset/reference clocks, and CXL.io configuration APIs.
- Produces: Gate-2 result with bounded link-up, DVSEC discovery, HDM commit/readback, correct data, and negative-range behavior.

- [ ] **Step 1: Add source-contract and behavioral-model tests**

Require a 100 MHz management clock, 100 MHz reference clock, reset asserted for at least 100 cycles, a finite link timeout, DVSEC ID/revision checks, HDM base/size/commit readback, two independent AXI backing stores, byte-enable-correct writes, ID-correct responses, and explicit out-of-range expectations. Add an Icarus unit test for the AXI model covering full write, partial write, readback, and SLVERR outside its configured range.

- [ ] **Step 2: Run tests and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_rtile_contract -v
iverilog -g2012 -s ia780i_axi_hdm_model_tb -o /tmp/ia780i_axi_hdm_model_tb \
  sim/vcs_cxl_system/models/ia780i_axi_hdm_model.sv \
  sim/vcs_cxl_system/models/ia780i_axi_hdm_model_tb.sv
```

Expected: missing-source failures.

- [ ] **Step 3: Implement the AXI backing model and testbench**

Use sparse 64-byte cache-line storage rather than allocating the advertised 32 GiB. Return DECERR/SLVERR for disabled or out-of-range access and never allocate an out-of-range line. Connect `ip2hdm_aximm0_*` and `ip2hdm_aximm1_*` independently so interleave routing is observable.

- [ ] **Step 4: Implement the bounded system sequence**

The sequence must:

1. release cold reset and require link active before `LINK_TIMEOUT_CYCLES`;
2. enumerate function 0 and find the CXL DVSEC by capability traversal;
3. check vendor/device/class/revision fields against the profile;
4. program base `0x00000c1000000000`, size `0x0000000800000000` (32 GiB), enable and commit, then read back;
5. issue full and partial-line write/read pairs at base, first interleave boundary, last valid line, and both sides of each slice boundary;
6. disable the decoder and require rejection;
7. test base-minus-64 and base-plus-size and require rejection without changing valid lines.

Emit one `IA780I_ASSERT name=PASS|FAIL` per requirement and transaction latency metrics from request issue to completion.

- [ ] **Step 5: Run and validate Gate 2**

```bash
python3 -m scripts.cxl_vcs_system.controller run \
  --profile rtile_pipe --seed 1 \
  --source-root /home/5iri/ia780i_type2_vortex \
  --output-dir sim_results/vcs/rtile_pipe_seed1
python3 -m scripts.cxl_vcs_system.result \
  sim_results/vcs/rtile_pipe_seed1/result.json \
  --gate 2 --profile rtile_pipe --seed 1
```

Expected: link and enumeration pass, all eight boundary transactions complete correctly, both HDM ports are exercised, both negative requests are rejected, and UVM error/fatal counts are zero.

- [ ] **Step 6: Commit Gate 2**

```bash
git add sim/vcs_cxl_system/tb sim/vcs_cxl_system/tests/ia780i_rtile_system_test_pkg.sv sim/vcs_cxl_system/tests/ts.ia780i_rtile_hdm.sv sim/vcs_cxl_system/models sim/vcs_cxl_system/remote/run_rtile_pipe.sh scripts/tests/test_cxl_vcs_rtile_contract.py
git commit -m "test: prove R-Tile CXL link and HDM behavior"
```

---

### Task 8: Add the repository host-CXL system profile

**Files:**
- Create: `sim/vcs_cxl_system/tb/ia780i_repo_system_tb.sv`
- Create: `sim/vcs_cxl_system/tests/ts.ia780i_host_cxl.sv`
- Create: `scripts/cxl_vcs_system/quartus_project.py`
- Create: `scripts/tests/test_cxl_vcs_host_profile.py`
- Create: `sim/vcs_cxl_system/remote/run_repo_profile.sh`
- Modify: `scripts/cxl_vcs_system/profiles/host_cxl.json`

**Interfaces:**
- Consumes: exact current source files selected by `hardware_test_design/cxltyp2_ed_host_cxl.qsf`, with `HDM_SIM_CFG_USE_BASIC_MEM` enabled for simulation.
- Produces: Gate-3 host-CXL proof for 32 GiB advertisement and correct two-slice routing through repository-owned logic.

- [ ] **Step 1: Test QSF source expansion and profile isolation**

Require recursive, cycle-safe resolution of active `SOURCE_TCL_SCRIPT_FILE`, `QIP_FILE`, `IP_FILE`, Verilog/SystemVerilog/VHDL assignments, search paths, and macros. Resolve relative paths against the declaring file. Reject missing inputs and record all currently dirty input hashes. Require the host profile to define `HDM_SIM_CFG_USE_BASIC_MEM` and to omit secure PF-split-only macros.

- [ ] **Step 2: Run the tests and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_host_profile -v
```

Expected: missing QSF resolver/profile wrapper failure.

- [ ] **Step 3: Implement the repository testbench profile**

Instantiate `rv64_cxl_fpga_top`, the checked PIPE adapter, clocks/resets, and simulation-safe tie-offs. Reuse the Gate-2 enumeration and HDM sequence. Additionally assert:

```text
advertised_capacity_bytes = 34359738368
hdm_slice0_completed > 0
hdm_slice1_completed > 0
hdm_slice0_errors = 0
hdm_slice1_errors = 0
```

Use sparse behavioral backing; do not instantiate DDR4 EMIF calibration models.

- [ ] **Step 4: Run and validate host-CXL Gate 3**

```bash
python3 -m scripts.cxl_vcs_system.controller run \
  --profile host_cxl --seed 1 \
  --source-root /home/5iri/ia780i_type2_vortex \
  --output-dir sim_results/vcs/host_cxl_seed1
python3 -m scripts.cxl_vcs_system.result \
  sim_results/vcs/host_cxl_seed1/result.json \
  --gate 3 --profile host_cxl --seed 1
```

Expected: explicit Gate-3 pass and manifest hashes tied to the exact active source tree. If the current dirty QSF/source closure is internally inconsistent, preserve the failed run and report the first missing or conflicting input; do not substitute HEAD files.

- [ ] **Step 5: Commit the host profile**

```bash
git add sim/vcs_cxl_system/tb/ia780i_repo_system_tb.sv sim/vcs_cxl_system/tests/ts.ia780i_host_cxl.sv sim/vcs_cxl_system/remote/run_repo_profile.sh scripts/cxl_vcs_system/quartus_project.py scripts/cxl_vcs_system/profiles/host_cxl.json scripts/tests/test_cxl_vcs_host_profile.py
git commit -m "test: add host-CXL repository system profile"
```

---

### Task 9: Add the secure PF-split admission and negative tests

**Files:**
- Create: `sim/vcs_cxl_system/tests/ts.ia780i_secure_pf_split.sv`
- Create: `scripts/tests/test_cxl_vcs_secure_profile.py`
- Modify: `scripts/cxl_vcs_system/profiles/secure_pf_split.json`
- Modify: `sim/vcs_cxl_system/tb/ia780i_repo_system_tb.sv`

**Interfaces:**
- Consumes: exact sources selected by `hardware_test_design/cxltyp2_ed_pf_split.qsf` and the repository's simulation-visible authorization controls.
- Produces: Gate-3 secure-profile evidence that denial is the default, authorization is scoped, replay/integrity failures are rejected, and reset revokes access.

- [ ] **Step 1: Add failing profile and sequence contract tests**

Require a separate top/profile compile, host CXL.mem masked in DVSEC/config space, no use of the host-CXL result as a prerequisite substitute, and named assertions for `deny_before_auth`, `authorize_once`, `reject_replay`, `reject_modified_tag`, `reject_wrong_session`, and `deny_after_reset`.

- [ ] **Step 2: Run tests and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_secure_profile -v
```

Expected: missing secure sequence/profile support failure.

- [ ] **Step 3: Implement simulation-only control hooks at the testbench boundary**

Use existing public RTL inputs/register paths. If authorization state is not reachable through CXL.io or an existing simulation port, add a wrapper-only `bind` monitor/driver under `ifdef CXL_VCS_SYSTEM_SIM`; do not change synthesizable security behavior. The sequence must prove denial before authorization, one permitted transaction after authorization, rejection of a repeated sequence number, one-bit tag corruption, wrong session ID, and denial again after warm reset.

- [ ] **Step 4: Run and validate secure PF-split Gate 3**

```bash
python3 -m scripts.cxl_vcs_system.controller run \
  --profile secure_pf_split --seed 1 \
  --source-root /home/5iri/ia780i_type2_vortex \
  --output-dir sim_results/vcs/secure_pf_split_seed1
python3 -m scripts.cxl_vcs_system.result \
  sim_results/vcs/secure_pf_split_seed1/result.json \
  --gate 3 --profile secure_pf_split --seed 1
```

Expected: every named admission assertion passes, host CXL.mem remains masked, zero scoreboard mismatches/timeouts, and zero UVM errors/fatals.

- [ ] **Step 5: Commit the secure profile**

```bash
git add sim/vcs_cxl_system/tests/ts.ia780i_secure_pf_split.sv sim/vcs_cxl_system/tb/ia780i_repo_system_tb.sv scripts/cxl_vcs_system/profiles/secure_pf_split.json scripts/tests/test_cxl_vcs_secure_profile.py
git commit -m "test: verify secure PF-split admission in VCS"
```

---

### Task 10: Run three-seed stress and publish the system-analysis report

**Files:**
- Create: `scripts/cxl_vcs_system/report.py`
- Create: `scripts/tests/test_cxl_vcs_report.py`
- Create: `docs/validation/cxl-vcs-system-analysis.md`
- Create: `sim_results/vcs/.gitignore`

**Interfaces:**
- Consumes: validated Gate-1 through Gate-3 results plus seeds 1, 7, and 23 for host-CXL and secure PF-split stress.
- Produces: aggregate Gate-4 results and a concise report with exact artifact paths, metrics, hashes, and proof boundaries.

- [ ] **Step 1: Add failing report tests**

Require all expected gate/profile/seed tuples exactly once, reject mixed source manifests within a profile, reject any failed result, compute latency min/median/p95/max without averaging percentiles, sum completed bytes/cycles consistently, and preserve remote artifact paths. Test that the report always contains an explicit out-of-scope section.

- [ ] **Step 2: Run tests and verify RED**

```bash
python3 -m unittest scripts.tests.test_cxl_vcs_report -v
```

Expected: missing report generator failure.

- [ ] **Step 3: Implement and run bounded stress**

For both repository profiles, run seeds 1, 7, and 23 with 256 mixed legal reads/writes, randomized legal response backpressure, and at most 16 outstanding requests. Run one simulation at a time on `ic2`:

```bash
for profile in host_cxl secure_pf_split; do
  for seed in 1 7 23; do
    python3 -m scripts.cxl_vcs_system.controller run \
      --profile "$profile" --seed "$seed" --gate 4 \
      --source-root /home/5iri/ia780i_type2_vortex \
      --output-dir "sim_results/vcs/${profile}_stress_seed${seed}" || exit 1
  done
done
```

Expected: six explicit Gate-4 passes, no timeout/mismatch/protocol/UVM failure, and peak RSS leaving at least 2 GiB available on `ic2`. If the margin is lower, record failure and do not add full EMIF or waveform reruns.

- [ ] **Step 4: Generate and verify the report**

```bash
python3 -m scripts.cxl_vcs_system.report \
  --results-root sim_results/vcs \
  --output docs/validation/cxl-vcs-system-analysis.md
python3 -m unittest discover -s scripts/tests -p 'test_cxl_vcs_*.py' -v
git diff --check
rg -n "TODO|TBD|placeholder|not implemented|pass\s*(#.*)?$" \
  scripts/cxl_vcs_system sim/vcs_cxl_system scripts/tests/test_cxl_vcs_*.py \
  docs/validation/cxl-vcs-system-analysis.md
```

Expected: report generation and complete test suite pass; `git diff --check` is clean; placeholder scan returns no implementation stubs. The report distinguishes compile/elaboration evidence, protocol evidence, repository-profile evidence, and excluded Linux/hardware claims.

- [ ] **Step 5: Keep bulky results out of Git and commit durable evidence**

Ignore remote copies, simulator binaries, coverage databases, and waveforms under `sim_results/vcs/`. Commit only the report, compact `result.json` files explicitly cited by the report, source manifests, and small text summaries.

```bash
git add scripts/cxl_vcs_system/report.py scripts/tests/test_cxl_vcs_report.py docs/validation/cxl-vcs-system-analysis.md sim_results/vcs/.gitignore
git commit -m "docs: report CXL VCS system analysis"
```

---

## Final Verification

- [ ] Run every local controller test:

```bash
python3 -m unittest discover -s scripts/tests -p 'test_cxl_vcs_*.py' -v
```

- [ ] Validate every retained result against its declared gate/profile/seed.

- [ ] Confirm no VCS process remains after each controller return:

```bash
ssh -o BatchMode=yes -o ConnectTimeout=15 \
  -o StrictHostKeyChecking=accept-new \
  -o UserKnownHostsFile=/tmp/codex_ic2_known_hosts \
  -J giga root@172.16.47.130 \
  "pgrep -af '[s]imv|[v]cs' || true"
```

- [ ] Confirm the working branch contains only intended commits and the original dirty checkout is unchanged apart from the already-approved design/plan documents.

- [ ] Run `git diff --check` and the placeholder scan from Task 10.

- [ ] Review the report against every acceptance criterion in the approved design. Mark unmet gates as failures with exact artifact paths; do not weaken the acceptance criteria.
