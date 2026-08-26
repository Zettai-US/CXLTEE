# Two-Channel Secure RAM Inference Gate

## Goal

Make the post-synthesis secure-RAM gate validate the active two-channel CXL
design without weakening its fail-closed checks. Both `u_hdm0_secure_writer`
and `u_hdm1_secure_writer` must infer the required buffers as physical M20K
RAMs with the expected logical sizes.

## Design

Replace suffix-only expectations with explicit full hierarchy expectations for
each writer. For both HDM0 and HDM1, the checker will require exactly one row
for:

- `u_translator|u_decrypt|u_ciphertext_chunk_ram`: 32,768 bits
- `u_translator|u_decrypt|u_release_gate|u_record_word_ram`: 32,768 bits
- `u_translator|u_encrypt|u_plaintext_chunk_ram`: 32,768 bits
- `u_translator|u_encrypt|u_ciphertext_chunk_ram`: 32,768 bits
- `u_output_line_ram`: 33,792 bits

Every row must report an M20K type. A missing channel, missing RAM, duplicate
full hierarchy, incorrect logical size, or non-M20K type remains a hard error.
The private runtime, Stage-1 TCM, and workspace RAM checks remain unchanged.

## Tests

The checker unit tests will construct a complete two-channel synthesis report
and prove that it passes. Negative cases will prove rejection of:

- a missing HDM1 RAM;
- a duplicate RAM within one channel;
- an incorrect release-RAM geometry; and
- a non-M20K release RAM.

The updated checker will then run against the fresh Quartus synthesis report at
`hardware_test_design/output_files/cxltyp2_ed.syn.rpt`. Passing that report is
the gate for restarting the detached SOF build.

## Scope

This change updates only `scripts/check_secure_ram_inference.py`, its unit test,
and build evidence. It does not change RTL, channel count, encryption behavior,
or Quartus project settings.
