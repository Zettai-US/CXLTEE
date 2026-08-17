# Secure-RAM Checker Hierarchy Scope Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Remove the unrelated attestation-mailbox decoder false positive without weakening detection of secure-writer RAM fallbacks, then repeat the complete seed-1 Quartus signoff build.

**Architecture:** Scope forbidden fitted-node matching to individual report lines under `u_hdm0_secure_writer`. Preserve the independent exact-size physical-RAM checks, prove acceptance and rejection with synthetic reports, validate the completed fit report, and relaunch the normal detached build.

**Tech Stack:** Python 3 `unittest`, Quartus Prime Pro 25.1 reports, Bash detached-build wrapper.

---

### Task 1: Add regression fixtures

**Files:**
- Modify: `scripts/test_check_cxltee_secure_datapath_structure.py`
- Create: `scripts/test_check_cxltee_fitted_security_hierarchy.py`

- [x] **Step 1: Add an unrelated-decoder fixture to the structural checker**

Extend the synthetic fitter report builder with an optional literal report
line and add a test containing:

```text
; top|u_rocket_tee|u_cxltee_trust_control|u_attest_mailbox|EnabledDecoder_2~SynDup_29 ;
```

The expected result is checker success because the line is outside
`u_hdm0_secure_writer`.

- [x] **Step 2: Add focused legacy-checker tests**

Run `check_cxltee_fitted_security_hierarchy.py` against temporary synthesis and
fit reports.  Include the five required physical RAM rows, security hierarchy
tokens, resource rows for both AES instances, and writer-state tokens.  Assert
that the unrelated mailbox decoder passes and
`top|u_hdm0_secure_writer|Decoder_2~0` fails.

- [x] **Step 3: Verify RED**

```bash
python3 -m unittest \
  scripts.test_check_cxltee_secure_datapath_structure \
  scripts.test_check_cxltee_fitted_security_hierarchy -v
```

Expected: the new unrelated-decoder acceptance tests fail with the current
global `Decoder_2~` search.

### Task 2: Scope both checkers to the protected hierarchy

**Files:**
- Modify: `scripts/check_cxltee_secure_datapath_structure.py`
- Modify: `scripts/check_cxltee_fitted_security_hierarchy.py`

- [x] **Step 1: Implement line-scoped matching**

For every forbidden pattern, inspect only fitter-report lines containing
`u_hdm0_secure_writer`.  Keep the existing labels and error messages so the
gate remains diagnosable and existing tests remain stable.

- [x] **Step 2: Verify GREEN**

```bash
python3 -m unittest \
  scripts.test_check_cxltee_secure_datapath_structure \
  scripts.test_check_cxltee_fitted_security_hierarchy -v
```

Expected: all acceptance and genuine-fallback rejection cases pass.

- [x] **Step 3: Run the complete checker regression suite**

```bash
python3 -m unittest scripts.test_check_cxltee_ghash_timing -v
python3 scripts/check_cxltee_fitted_security_hierarchy.py
git diff --check
```

Expected: all unit tests pass and the completed seed-1 fit report passes the
post-fit hierarchy gate.

### Task 3: Repeat complete seed-1 signoff

**Files:**
- Generate: `hardware_test_design/quartus_cxltee_20260816_fanout_seed1_retry.log`
- Generate: `hardware_test_design/quartus_cxltee_20260816_fanout_seed1_retry.status`
- Generate: `hardware_test_design/output_files/cxltyp2_ed.sof`

- [x] **Step 1: Launch detached**

```bash
CXLTEE_FITTER_SEED=1 \
CXLTEE_BUILD_LOG="$PWD/hardware_test_design/quartus_cxltee_20260816_fanout_seed1_retry.log" \
setsid nohup bash scripts/run_detached_cxltee_build.sh \
  "$PWD" \
  "$PWD/hardware_test_design/quartus_cxltee_20260816_fanout_seed1_retry.log" \
  "$PWD/hardware_test_design/quartus_cxltee_20260816_fanout_seed1_retry.status" \
  </dev/null >/dev/null 2>&1 &
```

- [x] **Step 2: Verify launch survival**

Confirm the wrapper has a distinct session ID, parent PID 1, status
`state=running`, and fresh log growth.  Completion requires fit, STA, all
security/timing gates, assembler, and a newly timestamped SOF; no earlier SOF
is accepted as evidence.

### Task 4: Normalize exact fitter duplicate names

**Files:**
- Modify: `scripts/test_check_cxltee_ghash_timing.py`
- Modify: `scripts/check_cxltee_ghash_timing.py`

- [x] **Step 1: Add positive and negative duplicate-name regressions**

For each of the three approved `crypto_ready` roles, prove that appending the
exact terminal `~DUPLICATE` suffix is accepted.  Prove that `~SynDup`,
`~DUPLICATE_EXTRA`, and `~DUPLICATE|unreviewed` remain rejected.

- [x] **Step 2: Verify RED**

```bash
python3 -m unittest \
  scripts.test_check_cxltee_ghash_timing.TimingGateTest.test_accepts_exact_crypto_source_fitter_duplicates \
  -v
```

Expected: FAIL with `source is not approved for crypto_ready`.

- [x] **Step 3: Implement exact optional suffixes**

Add `(?:~DUPLICATE)?$` only to the three `crypto_ready` source-role patterns.
Do not change the role count, target set, source-equation audit, or any timing
margin.

- [x] **Step 4: Verify the complete gate and real reports**

```bash
python3 -m unittest scripts.test_check_cxltee_ghash_timing -v
python3 scripts/check_cxltee_ghash_timing.py \
  --build-log hardware_test_design/quartus_cxltee_20260816_fanout_seed1_retry.log
```

Expected: all tests pass.  The real report proceeds beyond virtual-output
source validation to the next independent signoff decision.

### Task 5: Materialize lifecycle fanout registers

**Files:**
- Modify: `scripts/run_cxltee_security_rtl_tests.py`
- Modify: `hardware_test_design/common/rv64/aes_gcm_256.sv`
- Modify: `hardware_test_design/common/rv64/ghash4_lookahead.sv`
- Modify: `hardware_test_design/common/rv64/ghash_gf128_mul_pipe.sv`

- [x] **Step 1: Make the structural audit reject wire aliases**

Require actual `logic` declarations, named registered fanout blocks, and
`DONT_RETIME ON` for the AES branch bank, GHASH lane bank, and multiplier
stage-local bank.  Explicitly reject `wire ... zeroize_* = zeroize` aliases.

- [x] **Step 2: Verify RED**

Run `audit_zeroize_fanout_structure()` directly.  Expected: failure reporting
that the AES local zeroize branches are not physical registers.

- [x] **Step 3: Implement local registered fanout**

Capture raw AES zeroize into five independent preserved registers using
asynchronous assertion and synchronous release.  Capture
each GHASH lane zeroize into a non-retimable lane register, then capture it
again into one multiplier control register and six stage-local registers.
Reset each cancellation register to asserted.  Keep raw zeroize gating public
interfaces in the same cycle and hold multiplier `ready` low until local scrub
release, preventing a request from being acknowledged and discarded.

- [x] **Step 4: Verify RTL behavior and cryptographic correctness**

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
python3 -m unittest scripts.test_check_cxltee_ghash_timing -v
git diff --check
```

Expected: all 22 RTL groups and all timing-checker tests pass.  A fresh fit/STA
is still required to prove physical timing closure.
