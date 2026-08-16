#!/usr/bin/env python3
"""Fail if Quartus optimized the CXLTEE trust-to-data-plane path away."""

from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "hardware_test_design/output_files"


def main() -> int:
    fit = OUTPUT / "cxltyp2_ed.fit.rpt"
    syn = OUTPUT / "cxltyp2_ed.syn.rpt"
    missing_files = [path for path in (fit, syn) if not path.is_file()]
    if missing_files:
        names = ", ".join(str(path) for path in missing_files)
        raise SystemExit(f"FAIL: missing Quartus reports: {names}")

    fit_text = fit.read_text(errors="replace")
    syn_text = syn.read_text(errors="replace")

    required_fit_nodes = (
        "u_secure_session_cdc",
        "u_iopmp_policy_cdc",
        "u_hdm0_write_iopmp",
        "u_hdm0_read_iopmp",
        "u_hdm0_secure_writer",
    )
    missing_nodes = [node for node in required_fit_nodes if node not in fit_text]
    if missing_nodes:
        raise SystemExit(
            "FAIL: fitted hierarchy omitted security nodes: " + ", ".join(missing_nodes)
        )

    required_secure_rams = (
        "u_decrypt|u_ciphertext_chunk_ram",
        "u_decrypt|u_release_gate|u_record_word_ram",
        "u_encrypt|u_plaintext_chunk_ram",
        "u_encrypt|u_ciphertext_chunk_ram",
        "u_hdm0_secure_writer|u_output_line_ram",
    )
    missing_secure_rams = [
        ram
        for ram in required_secure_rams
        if not any(
            ram in line and re.search(r"(?:ALTERA_SYNCRAM|M20K)", line, re.I)
            for line in fit_text.splitlines()
        )
    ]
    if missing_secure_rams:
        raise SystemExit(
            "FAIL: fitted hierarchy omitted physical secure RAMs: "
            + ", ".join(missing_secure_rams)
        )

    forbidden_fallbacks = (
        r"output_words\[\d+\]",
        r"ciphertext_words\[\d+\]~RTM",
        r"record_data\[\d+\]",
        r"Decoder_2~",
    )
    protected_fit_text = "\n".join(
        line
        for line in fit_text.splitlines()
        if "u_hdm0_secure_writer" in line
    )
    for pattern in forbidden_fallbacks:
        if re.search(pattern, protected_fit_text, re.I):
            raise SystemExit(
                f"FAIL: fitted secure RAM fell back to register/decoder node {pattern}"
            )

    forbidden_constant_folding = (
        r"u_rocket_tee\|mmio_reg_addr\[0\.\.5\].*(?:Stuck at|Lost fanout)",
        r"u_secure_session_cdc\|(?:k1_key|k2_key)_hold.*(?:Stuck at|Lost fanout)",
        r"u_iopmp_policy_cdc\|(?:index|base|limit|source_mask)_hold.*(?:Stuck at|Lost fanout)",
        r"u_hdm0_secure_writer\|state\.WR_(?:INPUT_W|FEED_LINE|WAIT_RESULT|EMIT_AW|EMIT_W).*(?:Stuck at|Lost fanout)",
        r"u_hdm0_secure_writer\|u_translator\|u_(?:decrypt\|u_k1_decrypt|encrypt\|u_k2_encrypt)\|(?:aes_state|ghash_state|round_keys)\[[^;]+\].*(?:Stuck at|Lost fanout)",
    )
    failures = []
    for pattern in forbidden_constant_folding:
        match = re.search(pattern, syn_text)
        if match:
            failures.append(match.group(0).strip())
    if failures:
        raise SystemExit(
            "FAIL: trust-to-data-plane controls were constant-folded:\n  "
            + "\n  ".join(failures)
        )

    # Merely retaining the AES module names is insufficient: a completely
    # unreachable authenticated path previously left 2.8/4.3 ALMs of shell
    # logic under each aes_gcm_256 instance.  A functioning hand-written
    # AES-GCM datapath is comfortably larger than this conservative floor.
    for leaf in ("u_k1_decrypt", "u_k2_encrypt"):
        match = re.search(
            rf";\s*\|{leaf}\|\s*;\s*([0-9.,]+)", fit_text
        )
        if not match:
            raise SystemExit(
                f"FAIL: fitted hierarchy has no resource row for {leaf}"
            )
        fitted_alms = float(match.group(1).replace(",", ""))
        if fitted_alms < 100.0:
            raise SystemExit(
                f"FAIL: {leaf} retained only {fitted_alms:g} ALMs; "
                "authenticated crypto datapath was optimized away"
            )

    required_writer_states = (
        "state.WR_INPUT_W",
        "state.WR_FEED_LINE",
        "state.WR_WAIT_RESULT",
        "state.WR_EMIT_AW",
        "state.WR_EMIT_W",
    )
    missing_states = [state for state in required_writer_states
                      if state not in syn_text]
    if missing_states:
        raise SystemExit(
            "FAIL: synthesized secure-writer FSM omitted reachable states: "
            + ", ".join(missing_states)
        )

    print("cxltee-fitted-security-hierarchy: PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
