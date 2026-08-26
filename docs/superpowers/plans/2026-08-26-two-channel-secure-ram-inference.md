# Two-Channel Secure RAM Inference Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the post-synthesis RAM checker require the complete secure-RAM set under both HDM0 and HDM1 writers without weakening its physical-M20K, geometry, or uniqueness checks.

**Architecture:** Keep the existing report parser and fail-closed validation loop. Replace ambiguous inner-RAM suffix keys with writer-qualified hierarchy substrings generated for both channels, and make the test report fixture mirror that exact topology.

**Tech Stack:** Python 3, `unittest`, Quartus synthesis RAM-summary text reports

---

### Task 1: Reproduce the two-channel checker defects

**Files:**
- Modify: `scripts/test_check_secure_ram_inference.py:15-119`

- [ ] **Step 1: Make the fixture describe both secure writers**

Replace the generic `EXPECTED_SECURE_RAMS` mapping with writer-qualified entries:

```python
SECURE_WRITERS = ("u_hdm0_secure_writer", "u_hdm1_secure_writer")
SECURE_RAM_BITS_PER_WRITER = {
    "u_translator|u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_translator|u_decrypt|u_release_gate|u_record_word_ram": (
        ALIGNED_V1_RELEASE_RAM_BITS
    ),
    "u_translator|u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_translator|u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_output_line_ram": 66 * 512,
}
EXPECTED_SECURE_RAMS = {
    f"{writer}|{hierarchy}": logical_bits
    for writer in SECURE_WRITERS
    for hierarchy, logical_bits in SECURE_RAM_BITS_PER_WRITER.items()
}
```

Update the positive test to assert that both writer-qualified release-RAM rows are reported:

```python
def test_accepts_two_channel_aligned_v1_release_ram_geometry(self) -> None:
    result = self.run_checker(dict(EXPECTED_SECURE_RAMS))
    self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
    for writer in SECURE_WRITERS:
        self.assertIn(
            f"{writer}|u_translator|u_decrypt|u_release_gate|"
            "u_record_word_ram logical_bits=32768",
            result.stdout,
        )
```

- [ ] **Step 2: Run the positive test and verify RED**

Run:

```bash
python3 -m unittest scripts.test_check_secure_ram_inference.SecureRamInferenceTest.test_accepts_two_channel_aligned_v1_release_ram_geometry -v
```

Expected: FAIL because the old generic suffix expectations collect one row from each writer and report `multiple RAM summary rows (2)`.

- [ ] **Step 3: Add the missing-channel regression test**

```python
def test_rejects_missing_hdm1_secure_ram(self) -> None:
    secure_rams = dict(EXPECTED_SECURE_RAMS)
    missing_hierarchy = (
        "u_hdm1_secure_writer|u_translator|u_encrypt|u_plaintext_chunk_ram"
    )
    del secure_rams[missing_hierarchy]
    result = self.run_checker(secure_rams)
    self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
    self.assertIn(
        f"missing secure RAM row for {missing_hierarchy}",
        result.stdout + result.stderr,
    )
```

- [ ] **Step 4: Run the missing-channel test and verify RED**

Run:

```bash
python3 -m unittest scripts.test_check_secure_ram_inference.SecureRamInferenceTest.test_rejects_missing_hdm1_secure_ram -v
```

Expected: FAIL because the old checker has no writer-qualified HDM1 expectation and accepts the one-channel subset.

### Task 2: Require exact secure RAMs under each channel

**Files:**
- Modify: `scripts/check_secure_ram_inference.py:16-23`
- Test: `scripts/test_check_secure_ram_inference.py`

- [ ] **Step 1: Generate writer-qualified checker expectations**

Replace `EXPECTED_SECURE_RAM_BITS` with the following constants and comprehension:

```python
SECURE_WRITERS = ("u_hdm0_secure_writer", "u_hdm1_secure_writer")
SECURE_RAM_BITS_PER_WRITER = {
    "u_translator|u_decrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_translator|u_decrypt|u_release_gate|u_record_word_ram": (
        ALIGNED_V1_RELEASE_RAM_BITS
    ),
    "u_translator|u_encrypt|u_plaintext_chunk_ram": 64 * 512,
    "u_translator|u_encrypt|u_ciphertext_chunk_ram": 64 * 512,
    "u_output_line_ram": 66 * 512,
}
EXPECTED_SECURE_RAM_BITS = {
    f"{writer}|{hierarchy}": logical_bits
    for writer in SECURE_WRITERS
    for hierarchy, logical_bits in SECURE_RAM_BITS_PER_WRITER.items()
}
```

No parser or validation-loop changes are needed: the existing substring match now maps each report row to one complete writer-qualified key, and the existing `len(entries) != 1`, M20K-type, and logical-size checks remain fail closed.

- [ ] **Step 2: Run the two RED tests and verify GREEN**

Run:

```bash
python3 -m unittest \
  scripts.test_check_secure_ram_inference.SecureRamInferenceTest.test_accepts_two_channel_aligned_v1_release_ram_geometry \
  scripts.test_check_secure_ram_inference.SecureRamInferenceTest.test_rejects_missing_hdm1_secure_ram -v
```

Expected: both tests PASS.

### Task 3: Make every negative case channel-specific

**Files:**
- Modify: `scripts/test_check_secure_ram_inference.py:83-119`

- [ ] **Step 1: Qualify the wrong-geometry test hierarchy**

Use one complete HDM1 hierarchy so the failure proves per-channel geometry validation:

```python
hierarchy = (
    "u_hdm1_secure_writer|u_translator|u_decrypt|u_release_gate|"
    "u_record_word_ram"
)
secure_rams[hierarchy] = 512 * 72
```

- [ ] **Step 2: Qualify the non-M20K test hierarchy**

Use the complete HDM1 release-RAM hierarchy for both `secure_ram_row` calls and retain this assertion:

```python
self.assertIn(
    f"{hierarchy} is not physical M20K",
    result.stdout + result.stderr,
)
```

- [ ] **Step 3: Qualify the duplicate-row test hierarchy**

Append a second row for exactly the HDM1 release-RAM hierarchy:

```python
report += secure_ram_row(hierarchy, ALIGNED_V1_RELEASE_RAM_BITS) + "\n"
self.assertIn(
    f"{hierarchy} has multiple RAM summary rows",
    result.stdout + result.stderr,
)
```

- [ ] **Step 4: Run the complete unit suite**

Run:

```bash
python3 -m unittest scripts.test_check_secure_ram_inference -v
```

Expected: 5 tests PASS, including missing HDM1, duplicate-within-HDM1, wrong geometry, and non-M20K rejection.

### Task 4: Validate the real synthesis report and commit

**Files:**
- Modify: `scripts/check_secure_ram_inference.py`
- Modify: `scripts/test_check_secure_ram_inference.py`

- [ ] **Step 1: Run static checks**

Run:

```bash
python3 -m py_compile scripts/check_secure_ram_inference.py scripts/test_check_secure_ram_inference.py
git diff --check -- scripts/check_secure_ram_inference.py scripts/test_check_secure_ram_inference.py
```

Expected: both commands exit 0 with no output.

- [ ] **Step 2: Run the checker on the fresh synthesis report**

Run:

```bash
python3 scripts/check_secure_ram_inference.py hardware_test_design/output_files/cxltyp2_ed.syn.rpt
```

Expected: ten writer-qualified secure RAM lines are printed, followed by `secure-ram-inference: PASS`.

- [ ] **Step 3: Review the scoped diff**

Run:

```bash
git diff -- scripts/check_secure_ram_inference.py scripts/test_check_secure_ram_inference.py
```

Expected: only the two-channel expectation tables and channel-specific tests differ; private-RAM validation is unchanged.

- [ ] **Step 4: Commit the checker fix**

Run:

```bash
git add scripts/check_secure_ram_inference.py scripts/test_check_secure_ram_inference.py
git commit -m "fix: validate secure RAMs on both HDM channels"
```

Expected: one commit containing only the checker and its unit test.
