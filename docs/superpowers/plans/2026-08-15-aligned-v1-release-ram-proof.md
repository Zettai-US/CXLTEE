# Aligned-v1 Release-RAM Proof Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the synthesis and fitted-structure gates prove the integrated aligned-v1 release RAM as exactly 512 x 64 physical bits while preserving the generic 72-bit RTL module and its standalone partial-keep tests.

**Architecture:** The protocol and RTL remain unchanged. Independent checker tests first pin the integrated 32,768-bit geometry and reject the obsolete 36,864-bit expectation; then the synthesis and fit checkers adopt that contract. A fresh single-process synthesis must prove all five secure memories and area collapse before fitter seed 1 may start.

**Tech Stack:** Python 3 `unittest`, SystemVerilog regressions, Quartus Prime Pro 25.1 synthesis reports, Git.

---

## File map

- `scripts/test_check_cxltee_secure_datapath_structure.py` — synthetic synthesis/fit report contract for all five secure RAMs.
- `scripts/test_check_secure_ram_inference.py` — new focused unit test for the synthesis-only inference checker.
- `scripts/check_cxltee_secure_datapath_structure.py` — combined synthesis, fit, physical-M20K, hierarchy, and timing structural gate.
- `scripts/check_secure_ram_inference.py` — fast synthesis-only RAM inference gate used before fit.
- `docs/superpowers/specs/2026-08-15-secure-datapath-physical-timing-closure-design.md` — parent design note identifying the generic-versus-integrated distinction.
- `docs/superpowers/plans/2026-08-15-secure-datapath-physical-timing-closure.md` — parent Task 1/Task 10 expected-bit contract.
- `hardware_test_design/output_files/cxltyp2_ed.syn.rpt` — regenerated synthesis evidence; not committed.

## Task 1: Pin the corrected geometry with failing tests

**Files:**

- Modify: `scripts/test_check_cxltee_secure_datapath_structure.py:17-23`
- Create: `scripts/test_check_secure_ram_inference.py`

- [ ] **Step 1: Change the synthetic integrated release-RAM expectation**

In `scripts/test_check_cxltee_secure_datapath_structure.py`, change only the
release-RAM entry and add a named constant so the protocol-specific value is
obvious:

```python
ALIGNED_V1_RELEASE_RAM_BITS = 512 * 64

EXPECTED_SECURE_RAMS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": ALIGNED_V1_RELEASE_RAM_BITS,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}
```

- [ ] **Step 2: Add explicit rejection of the obsolete integrated geometry**

Add this test method to `SecureDatapathStructureTest`:

```python
def test_rejects_generic_72_bit_geometry_for_aligned_v1_release_ram(self) -> None:
    hierarchy = "u_decrypt|u_release_gate|u_record_word_ram"
    for report_kind in ("synthesis", "fitter"):
        with self.subTest(report=report_kind):
            rams = dict(EXPECTED_SECURE_RAMS)
            rams[hierarchy] = 512 * 72
            self.write_reports(**{f"{report_kind}_rams": rams})
            self.assert_rejected(
                f"{report_kind} secure RAM {hierarchy} has 36864 bits; "
                "expected 32768"
            )
```

- [ ] **Step 3: Create the synthesis-only checker test**

Create `scripts/test_check_secure_ram_inference.py` with this complete content:

```python
#!/usr/bin/env python3
"""Tests for the synthesis-only secure RAM inference gate."""

from __future__ import annotations

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SCRIPT_DIR = Path(__file__).resolve().parent
CHECKER = SCRIPT_DIR / "check_secure_ram_inference.py"
RELEASE_HIERARCHY = "u_decrypt|u_release_gate|u_record_word_ram"
EXPECTED_SECURE_RAMS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    RELEASE_HIERARCHY: 512 * 64,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}


def synthesis_report(release_bits: int) -> str:
    rams = dict(EXPECTED_SECURE_RAMS)
    rams[RELEASE_HIERARCHY] = release_bits
    resource_rows = (
        "; |u_runtime_ram| ; 0 ; 0 ; 2097152 ;\n"
        "; |u_stage1_tcm| ; 0 ; 0 ; 1048576 ;\n"
        "; |u_workspace_ram| ; 0 ; 0 ; 524288 ;\n"
    )
    ram_rows = []
    for hierarchy, bits in rams.items():
        depth = 512
        width = bits // depth
        ram_rows.append(
            f"; top|{hierarchy}|ALTERA_SYNCRAM ; M20K block ; "
            f"Simple Dual Port ; {depth} ; {width} ; {depth} ; {width} ; "
            f"{bits} ;"
        )
    return (
        resource_rows
        + "; Name ; Type ; Mode ; Port A Depth ; Port A Width ; "
        "Port B Depth ; Port B Width ; Logical Size ;\n"
        + "\n".join(ram_rows)
        + "\n"
    )


class SecureRamInferenceTest(unittest.TestCase):
    def run_checker(self, release_bits: int) -> subprocess.CompletedProcess[str]:
        with tempfile.TemporaryDirectory() as tempdir:
            report = Path(tempdir) / "cxltyp2_ed.syn.rpt"
            report.write_text(synthesis_report(release_bits), encoding="utf-8")
            return subprocess.run(
                [sys.executable, str(CHECKER), str(report)],
                text=True,
                capture_output=True,
                check=False,
            )

    def test_accepts_aligned_v1_64_bit_release_ram(self) -> None:
        result = self.run_checker(512 * 64)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn(
            f"{RELEASE_HIERARCHY} logical_bits=32768", result.stdout
        )

    def test_rejects_generic_72_bit_integrated_release_ram(self) -> None:
        result = self.run_checker(512 * 72)
        self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("logical bits 36864, expected 32768", result.stdout)


if __name__ == "__main__":
    unittest.main()
```

- [ ] **Step 4: Run both focused suites and verify red state**

Run:

```bash
python3 -m unittest scripts.test_check_cxltee_secure_datapath_structure -v
python3 -m unittest scripts.test_check_secure_ram_inference -v
```

Expected: the aligned 32,768-bit acceptance tests fail because both production
checkers still expect 36,864 bits. The obsolete 72-bit rejection cases also
fail against the old contract.

- [ ] **Step 5: Commit the failing contracts**

```bash
git add scripts/test_check_cxltee_secure_datapath_structure.py \
  scripts/test_check_secure_ram_inference.py
git commit -m "test: pin aligned release RAM geometry"
```

## Task 2: Update both independent proof gates

**Files:**

- Modify: `scripts/check_cxltee_secure_datapath_structure.py:12-18`
- Modify: `scripts/check_secure_ram_inference.py:15-21`

- [ ] **Step 1: Update the combined synthesis/fit gate**

Replace its expected map with:

```python
ALIGNED_V1_RELEASE_RAM_BITS = 512 * 64

EXPECTED_SECURE_RAMS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": ALIGNED_V1_RELEASE_RAM_BITS,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}
```

- [ ] **Step 2: Update the synthesis-only gate**

Replace its secure expected map with:

```python
ALIGNED_V1_RELEASE_RAM_BITS = 512 * 64

EXPECTED_SECURE_RAM_BITS = {
    "u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_decrypt|u_release_gate|u_record_word_ram": ALIGNED_V1_RELEASE_RAM_BITS,
    "u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_hdm0_secure_writer|u_output_line_ram": 66 * 512,
}
```

- [ ] **Step 3: Run the focused suites and verify green state**

Run:

```bash
python3 -m unittest scripts.test_check_cxltee_secure_datapath_structure -v
python3 -m unittest scripts.test_check_secure_ram_inference -v
```

Expected: every test passes, including explicit rejection of a 36,864-bit
integrated release RAM in both checkers.

- [ ] **Step 4: Run static validation**

Run:

```bash
python3 -m py_compile \
  scripts/check_cxltee_secure_datapath_structure.py \
  scripts/check_secure_ram_inference.py \
  scripts/test_check_cxltee_secure_datapath_structure.py \
  scripts/test_check_secure_ram_inference.py
git diff --check
```

Expected: both commands exit zero.

- [ ] **Step 5: Commit the checker implementation**

```bash
git add scripts/check_cxltee_secure_datapath_structure.py \
  scripts/check_secure_ram_inference.py
git commit -m "build: prove aligned release RAM geometry"
```

## Task 3: Align parent design and execution plan

**Files:**

- Modify: `docs/superpowers/specs/2026-08-15-secure-datapath-physical-timing-closure-design.md:100-108`
- Modify: `docs/superpowers/plans/2026-08-15-secure-datapath-physical-timing-closure.md:7,107-114,697-735`

- [ ] **Step 1: Add the integrated-v1 qualification to the parent design**

Immediately after the paragraph describing the generic 72-bit release RAM,
add:

```markdown
For the integrated v1 path, every accepted record is 64-byte aligned and the
decrypt producer drives every keep mask to `8'hff`. Quartus may therefore
constant-fold the eight keep lanes in that hierarchy. Its physical proof is
512 x 64 = 32,768 information-bearing bits; the reusable module remains 72-bit
and retains standalone partial-keep tests. The detailed contract is in
`2026-08-15-aligned-v1-release-ram-proof-design.md`.
```

- [ ] **Step 2: Correct the parent plan's architecture and expected map**

Keep its generic-module descriptions at 72 bits, but state that the integrated
v1 synthesis proof is 64 bits. Change the Task 1 expected map entry to:

```python
"u_decrypt|u_release_gate|u_record_word_ram": 512 * 64,
```

In Task 10 Step 2, add this sentence after the exact-RAM expectation:

```markdown
For `u_record_word_ram`, exact means 32,768 integrated physical bits; the eight
generic keep lanes are constant `8'hff` in aligned v1 and are not part of the
physical proof.
```

- [ ] **Step 3: Verify documentation consistency**

Run:

```bash
rg -n "u_record_word_ram.*512 \* 72|integrated.*36,864|integrated.*36864" \
  docs/superpowers/specs/2026-08-15-secure-datapath-physical-timing-closure-design.md \
  docs/superpowers/plans/2026-08-15-secure-datapath-physical-timing-closure.md
git diff --check
```

Expected: the search returns no matches and `git diff --check` exits zero.

- [ ] **Step 4: Commit the parent-document alignment**

```bash
git add \
  docs/superpowers/specs/2026-08-15-secure-datapath-physical-timing-closure-design.md \
  docs/superpowers/plans/2026-08-15-secure-datapath-physical-timing-closure.md
git commit -m "docs: align physical RAM proof contract"
```

## Task 4: Regress RTL and produce fresh synthesis evidence

**Files:** Verification only; no runtime RTL edits are expected.

- [ ] **Step 1: Prove the generic module still supports partial keep masks**

Run:

```bash
python3 scripts/run_cxltee_security_rtl_tests.py
```

Expected: all 22 RTL groups pass, including the standalone
`tb_hdm_authenticated_record` partial-final-word cases and trust-control lint.

- [ ] **Step 2: Run every Task 10 software preflight**

Run:

```bash
make -C firmware all
make -C firmware stage1-host-test runtime-host-test runtime-layout-test \
  stage1-runtime-image-test
python3 firmware/tools/check_runtime_elf.py firmware/runtime.elf
python3 scripts/check_secure_boot_wiring.py
python3 scripts/check_stage1_tcm.py
python3 scripts/check_secure_local_memory.py
python3 scripts/run_cxltee_security_rtl_tests.py
python3 scripts/check_secure_session_control.py
python3 scripts/check_cxltee_rocket_mmio.py
python3 scripts/update_cxltee_rocket_qsf.py --check
python3 scripts/check_one_slice_pin_contract.py
```

Expected: every firmware, secure-boot, memory, RTL, MMIO, QSF, and pin-contract
gate exits zero.

- [ ] **Step 3: Confirm no Quartus compile process is active**

Run:

```bash
pgrep -af '[q]uartus_sh|[q]uartus_(syn|fit|sta|asm)'
```

Expected: no process is reported. If a process is present, identify its owner
and artifact before proceeding; do not launch a concurrent synthesis.

- [ ] **Step 4: Refresh generated IP without changing the QSF contract**

Record the QSF hash, run IP generation, and compare the hash:

```bash
sha256sum hardware_test_design/cxltyp2_ed.qsf
cd hardware_test_design
/opt/altera_pro/25.1/quartus/bin/quartus_ipgenerate \
  cxltyp2_ed -c cxltyp2_ed --run_default_mode_op
cd ..
sha256sum hardware_test_design/cxltyp2_ed.qsf
```

Expected: IP generation exits zero and both QSF hashes are identical.

- [ ] **Step 5: Run one clean synthesis process**

Run:

```bash
cd hardware_test_design
/opt/altera_pro/25.1/quartus/bin/quartus_syn \
  --read_settings_files=on --write_settings_files=off \
  cxltyp2_ed -c cxltyp2_ed
cd ..
```

Expected: Quartus exits zero and refreshes
`hardware_test_design/output_files/cxltyp2_ed.syn.rpt`.

- [ ] **Step 6: Gate all five secure memories**

Run:

```bash
python3 scripts/check_secure_ram_inference.py \
  hardware_test_design/output_files/cxltyp2_ed.syn.rpt
```

Expected: `secure-ram-inference: PASS`; the release row reports
`logical_bits=32768`; the other four rows report their exact specified values.

- [ ] **Step 7: Verify the synthesis area collapse**

Run:

```bash
rg -n '^;[[:space:]]+\|u_hdm0_secure_writer\|[[:space:]]+;' \
  hardware_test_design/output_files/cxltyp2_ed.syn.rpt
```

Record the secure-writer hierarchy's combinational and register counts in the
Task 10 execution notes. Both must remain materially below the pre-refactor
baseline of 325,597 combinational functions and 200,915 registers, and every
secure storage owner must report nonzero block bits. If either condition fails,
stop before fit and classify the synthesis structure.

- [ ] **Step 8: Verify the scoped commits and worktree boundary**

Do not commit generated Quartus reports or output artifacts. Run:

```bash
git status --short
git log --oneline -4
```

Expected: the three scoped implementation commits are present and no scoped
source file remains modified. The pre-existing unrelated dirty tree remains
untouched.

## Task 5: Resume the parent timing-closure plan

**Files:** No source changes in this task.

- [ ] **Step 1: Mark the proof amendment complete in the execution record**

Record these evidence values:

```text
release RAM logical bits: 32768
secure RAM checks: 5/5 exact physical memories
RTL groups: 22/22 pass
fresh synthesis: pass
area-collapse gate: pass
```

- [ ] **Step 2: Continue at parent Task 11**

Only after every Task 4 gate passes, launch fitter seed 1 using the existing
detached build wrapper and the parent plan's timing/signoff gates. Do not treat
successful synthesis as timing closure or as a fresh SOF.
