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

- [ ] **Step 1: Add an unrelated-decoder fixture to the structural checker**

Extend the synthetic fitter report builder with an optional literal report
line and add a test containing:

```text
; top|u_rocket_tee|u_cxltee_trust_control|u_attest_mailbox|EnabledDecoder_2~SynDup_29 ;
```

The expected result is checker success because the line is outside
`u_hdm0_secure_writer`.

- [ ] **Step 2: Add focused legacy-checker tests**

Run `check_cxltee_fitted_security_hierarchy.py` against temporary synthesis and
fit reports.  Include the five required physical RAM rows, security hierarchy
tokens, resource rows for both AES instances, and writer-state tokens.  Assert
that the unrelated mailbox decoder passes and
`top|u_hdm0_secure_writer|Decoder_2~0` fails.

- [ ] **Step 3: Verify RED**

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

- [ ] **Step 1: Implement line-scoped matching**

For every forbidden pattern, inspect only fitter-report lines containing
`u_hdm0_secure_writer`.  Keep the existing labels and error messages so the
gate remains diagnosable and existing tests remain stable.

- [ ] **Step 2: Verify GREEN**

```bash
python3 -m unittest \
  scripts.test_check_cxltee_secure_datapath_structure \
  scripts.test_check_cxltee_fitted_security_hierarchy -v
```

Expected: all acceptance and genuine-fallback rejection cases pass.

- [ ] **Step 3: Run the complete checker regression suite**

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

- [ ] **Step 1: Launch detached**

```bash
CXLTEE_FITTER_SEED=1 \
CXLTEE_BUILD_LOG="$PWD/hardware_test_design/quartus_cxltee_20260816_fanout_seed1_retry.log" \
setsid nohup bash scripts/run_detached_cxltee_build.sh \
  "$PWD" \
  "$PWD/hardware_test_design/quartus_cxltee_20260816_fanout_seed1_retry.log" \
  "$PWD/hardware_test_design/quartus_cxltee_20260816_fanout_seed1_retry.status" \
  </dev/null >/dev/null 2>&1 &
```

- [ ] **Step 2: Verify launch survival**

Confirm the wrapper has a distinct session ID, parent PID 1, status
`state=running`, and fresh log growth.  Completion requires fit, STA, all
security/timing gates, assembler, and a newly timestamped SOF; no earlier SOF
is accepted as evidence.

