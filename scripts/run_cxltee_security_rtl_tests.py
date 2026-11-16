#!/usr/bin/env python3
"""Run the security-boundary RTL unit suite in isolated Verilator builds."""

from __future__ import annotations

import argparse
import importlib.util
import os
import pathlib
import re
import shutil
import subprocess
import tempfile


ROOT = pathlib.Path(__file__).resolve().parents[1]
RV64 = ROOT / "hardware_test_design" / "common" / "rv64"
VERILATOR = shutil.which("verilator") or \
    "/home/victoryang00/tools/verilator/bin/verilator"

# Keep the synchronous storage owner before every decrypt consumer. This is
# shared by the focused test and the two dependent integration groups.
DECRYPT_STORAGE_SOURCES = ["cxltee_secure_sync_ram.sv"]

TESTS = {
    "tb_cxltee_pf1_response_router": ["cxltee_pf1_response_router.sv"],
    "tb_cxltee_training_ready_bridge": [
        "cxltee_training_ready_bridge.sv",
    ],
    "tb_cxltee_axi_admission_gate": ["cxltee_axi_admission_gate.sv"],
    "tb_hdm_axi_error_responder": ["hdm_axi_error_responder.sv"],
    "tb_cxltee_secure_sync_ram": ["cxltee_secure_sync_ram.sv"],
    "tb_ghash_gf128_mul_pipe": ["ghash_gf128_mul_pipe.sv"],
    "tb_ghash4_lookahead": [
        "ghash_gf128_mul_pipe.sv", "ghash4_lookahead.sv",
    ],
    "tb_aes_gcm_256_nist": [
        "ghash_gf128_mul_pipe.sv", "ghash4_lookahead.sv",
        "aes_gcm_256.sv",
    ],
    "tb_hdm_record_encrypt": [
        "reset_sync.sv", "cxltee_secure_sync_ram.sv",
        "ghash_gf128_mul_pipe.sv",
        "ghash4_lookahead.sv", "aes_gcm_256.sv",
        "hdm_record_encrypt.sv",
    ],
    "tb_secure_boot_policy": ["secure_boot_policy.sv"],
    "tb_secure_boot_control": [
        "secure_boot_policy.sv", "secure_boot_mmio.sv",
        "secure_boot_control.sv",
    ],
    "tb_cxltee_managed_root_gate": ["cxltee_sdm_root_gate.sv"],
    "tb_cxltee_sdm_root_gate": ["cxltee_sdm_root_gate.sv"],
    "tb_cxltee_stage1_evidence": ["cxltee_stage1_evidence.sv"],
    "tb_cxltee_stage1_mmio": ["cxltee_stage1_mmio.sv"],
    "tb_cxltee_key_vault": ["cxltee_key_vault.sv"],
    "tb_cxltee_ingress_key_vault": ["cxltee_ingress_key_vault.sv"],
    "tb_cxltee_cc_fabric_kdf": [
        "cxltee_sha256_compress.sv", "cxltee_hmac_sha256_label.sv",
        "cxltee_cc_fabric_kdf.sv",
    ],
    "tb_key_install_mailbox": ["key_install_mailbox.sv"],
    "tb_cxltee_iopmp": ["cxltee_iopmp.sv"],
    "tb_cxltee_iopmp_ce": ["cxltee_iopmp.sv"],
    "tb_cxltee_attestation_mailbox": ["cxltee_attestation_mailbox.sv"],
    "tb_cxltee_attestation_fw_mmio": ["cxltee_attestation_fw_mmio.sv"],
    "tb_rv64_stage1_tcm": ["rv64_m20k_ram.sv", "rv64_stage1_tcm.sv"],
    "tb_rv64_secure_local_ram": [
        "rv64_m20k_ram.sv", "rv64_secure_local_ram.sv",
    ],
    "tb_cxltee_security_boundary": [
        "secure_boot_policy.sv", "secure_boot_mmio.sv",
        "secure_boot_control.sv", "cxltee_iopmp.sv",
        "cxltee_key_vault.sv", "cxltee_ingress_key_vault.sv",
        "cxltee_sha256_compress.sv", "cxltee_hmac_sha256_label.sv",
        "cxltee_cc_fabric_kdf.sv", "cxltee_security_boundary.sv",
    ],
    "tb_cxltee_native_activation": [
        "secure_boot_policy.sv", "secure_boot_mmio.sv",
        "secure_boot_control.sv", "cxltee_iopmp.sv",
        "cxltee_key_vault.sv", "cxltee_ingress_key_vault.sv",
        "cxltee_sha256_compress.sv", "cxltee_hmac_sha256_label.sv",
        "cxltee_cc_fabric_kdf.sv", "cxltee_security_boundary.sv",
        "reset_sync.sv", "secure_session_cdc.sv", "cxltee_teardown_status_cdc.sv",
        "cxltee_pf1_secure_teardown_boundary.sv", "tb/tb_cxltee_security_boundary.sv",
    ],
    "tb_cxltee_trust_control": [
        "secure_boot_policy.sv", "secure_boot_mmio.sv",
        "secure_boot_control.sv", "cxltee_sdm_root_gate.sv",
        "cxltee_stage1_mmio.sv", "cxltee_stage1_evidence.sv",
        "cxltee_attestation_fw_mmio.sv",
        "cxltee_attestation_mailbox.sv", "cxltee_iopmp.sv",
        "cxltee_key_vault.sv", "cxltee_ingress_key_vault.sv",
        "cxltee_sha256_compress.sv", "cxltee_hmac_sha256_label.sv",
        "cxltee_cc_fabric_kdf.sv", "cxltee_security_boundary.sv",
        "cxltee_trust_control.sv",
    ],
    "tb_hdm_authenticated_record": [
        "reset_sync.sv", "cxltee_secure_sync_ram.sv",
        "hdm_authenticated_record.sv",
    ],
    "tb_hdm_authenticated_decrypt": [
        "reset_sync.sv", "ghash_gf128_mul_pipe.sv",
        "ghash4_lookahead.sv",
        "aes_gcm_256.sv", *DECRYPT_STORAGE_SOURCES,
        "hdm_secure_record_parser.sv",
        "hdm_authenticated_record.sv", "hdm_authenticated_decrypt.sv",
    ],
    "tb_hdm_secure_record_translator": [
        "reset_sync.sv", "ghash_gf128_mul_pipe.sv",
        "ghash4_lookahead.sv",
        "aes_gcm_256.sv", *DECRYPT_STORAGE_SOURCES,
        "hdm_secure_record_parser.sv",
        "hdm_authenticated_record.sv", "hdm_authenticated_decrypt.sv",
        "hdm_record_encrypt.sv", "hdm_secure_record_translator.sv",
    ],
    "tb_cxltee_hdm_record_axi_writer_cacheline": [
        "reset_sync.sv", "ghash_gf128_mul_pipe.sv",
        "ghash4_lookahead.sv",
        "aes_gcm_256.sv", *DECRYPT_STORAGE_SOURCES,
        "hdm_secure_record_parser.sv",
        "hdm_authenticated_record.sv", "hdm_authenticated_decrypt.sv",
        "hdm_record_encrypt.sv", "hdm_secure_record_translator.sv",
        "cxltee_hdm_record_axi_writer.sv",
    ],
    "tb_cxltee_pf1_secure_teardown_boundary": [
        "cxltee_pf1_secure_teardown_boundary.sv",
    ],
    "tb_cxl_gpu_pull_window": ["cxl_gpu_pull_window.sv"],
    "tb_avmm_cdc_bridge": ["avmm_cdc_bridge.sv"],
    "tb_secure_session_cdc": ["secure_session_cdc.sv"],
    "tb_cxltee_teardown_status_cdc": [
        "cxltee_teardown_status_cdc.sv",
    ],
    "tb_cxltee_rocket_security_island": [
        "cxltee_rocket_security_island.sv",
    ],
    "tb_cxltee_pf1_secure_teardown_integration": [
        "reset_sync.sv", "rv64_m20k_ram.sv", "rv64_stage1_tcm.sv",
        "rv64_secure_local_ram.sv", "cxltee_rocket_security_island.sv",
        "avmm_cdc_bridge.sv", "secure_session_cdc.sv",
        "cxltee_teardown_status_cdc.sv",
        "key_install_mailbox.sv", "cxl_gpu_pull_window.sv",
        "cxltee_attestation_fw_mmio.sv", "cxltee_attestation_mailbox.sv",
        "cxltee_stage1_mmio.sv", "cxltee_stage1_evidence.sv",
        "secure_boot_policy.sv", "secure_boot_mmio.sv",
        "secure_boot_control.sv", "cxltee_sdm_root_gate.sv",
        "cxltee_iopmp.sv", "cxltee_key_vault.sv",
        "cxltee_ingress_key_vault.sv", "cxltee_sha256_compress.sv",
        "cxltee_hmac_sha256_label.sv", "cxltee_cc_fabric_kdf.sv",
        "cxltee_security_boundary.sv", "cxltee_trust_control.sv",
        "cxltee_pf1_secure_teardown_boundary.sv",
    ],
}


def _instance_body(source: str, instance: str) -> str:
    marker = f"{instance} ("
    if source.count(marker) != 1:
        raise RuntimeError(f"top: expected exactly one {instance} instance")
    return source.split(marker, 1)[1].split(");", 1)[0]


def _simple_pin_map(instance: str, body: str) -> dict[str, str]:
    pins = re.findall(r"\.(\w+)\s*\(\s*(\w+)\s*\)", body)
    pin_map = dict(pins)
    if len(pin_map) != len(pins):
        raise RuntimeError(f"top: {instance} has duplicate simple pins")
    return pin_map


def select_native_board_profile(top: str, native: bool | str) -> str:
    """Resolve native ownership with the same nested selector audit as wiring."""
    spec = importlib.util.spec_from_file_location(
        "native_board_wiring", ROOT / "scripts/check_native_board_wiring.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module.select(top, native)


def audit_top_reset_structure(top: str) -> None:
    """Check each mutually exclusive native/legacy reset topology strictly."""
    for native in (False, True, "mmio"):
        _audit_top_reset_profile(select_native_board_profile(top, native), native)


def audit_top_bulk_gate_fanout(top: str) -> None:
    for native in (False, True, "mmio"):
        profile = select_native_board_profile(top, native)
        for index in range(4):
            token = f"pf0_bulk_open_cxl[{index}]"
            # Each IOPMP has one dedicated closure lane; native admission
            # uses its equivalent lane from the timing-closed boundary.
            expected = 1
            if profile.count(token) != expected:
                raise RuntimeError(f"Task7 PF0 bulk gate {index} unexpected active-profile fanout")
        if native and not re.search(
                r"assign native_board_admit = secure_bulk_enable_cxl &&\s*"
                r"secure_session_valid_cxl && !secure_zeroize_cxl &&\s*"
                r"native_admission_open_cxl && !iopmp_mirror_overflow_cxl;", profile):
            raise RuntimeError("native endpoint bulk admission is not closed by policy/lifecycle")


def _audit_top_reset_profile(top: str, native: bool) -> None:
    """Pin reset owners to exact clock, source, output and active consumers."""
    reset_owners = {
        "u_rst_sync_secure_writer": "secure_writer_rst_n_sync",
    }
    for instance, output in reset_owners.items():
        if top.count(f"reset_sync {instance} (") != 1:
            raise RuntimeError(f"top: expected exactly one {instance}")
        body = _instance_body(top, instance)
        pins = _simple_pin_map(instance, body)
        expected = {
            "clk": "ip2hdm_clk",
            "rst_n_async": "ip2hdm_reset_n",
            "rst_n_sync": output,
        }
        if pins != expected:
            raise RuntimeError(
                f"top: {instance} pins {pins} do not match {expected}"
            )
        # Default: declaration + sync output + two legacy writers. Native:
        # use the striped endpoint + MC arbiter and one shared ACK register (edge+if).
        # Link/config reset owners are never allowed to consume this reset.
        expected_uses = 6 if native else 4
        if len(re.findall(rf"\b{re.escape(output)}\b", top)) != expected_uses:
            raise RuntimeError(f"top: {output} unexpected active-profile fanout")

    writers = [("u_hdm0_native_endpoint", "hdm_rst_n"), ("u_native_two_channel_mc", "rst_n")] if native else [
        ("u_hdm0_secure_writer", "rst_n"), ("u_hdm1_secure_writer", "rst_n")]
    for instance, reset_pin in writers:
        writer = _instance_body(top, instance)
        if _simple_pin_map(instance, writer).get(reset_pin) != \
                "secure_writer_rst_n_sync":
            raise RuntimeError(
                f"top: {instance} reset consumer is not isolated"
            )
    if native and not re.search(
            r"always_ff @\(posedge ip2hdm_clk or negedge secure_writer_rst_n_sync\) begin\s*"
            r"if \(!secure_writer_rst_n_sync\)", top):
        raise RuntimeError("top: native teardown acknowledgment reset is not isolated")
    if "u_hdm1_error_responder" in top or "u_rst_sync_hdm1_error" in top:
        raise RuntimeError("top: HDM1 must use the key/policy admission path")
    if re.search(r"(?m)^\s*module\s+hdm_axi_error_responder\b", top):
        raise RuntimeError("top: embedded hdm_axi_error_responder is forbidden")


def mutation_test_reset_audit(top: str) -> None:
    """Prove each exact top-level reset invariant rejects a one-line edit."""
    mutations = {
        "writer clock": (
            "u_rst_sync_secure_writer (\n        .clk        (ip2hdm_clk)",
            "u_rst_sync_secure_writer (\n        .clk        (sys_clk)",
        ),
        "writer async source": (
            "u_rst_sync_secure_writer (\n        .clk        (ip2hdm_clk),\n"
            "        .rst_n_async(ip2hdm_reset_n)",
            "u_rst_sync_secure_writer (\n        .clk        (ip2hdm_clk),\n"
            "        .rst_n_async(sys_rst_n_sync)",
        ),
        "writer sync output": (
            ".rst_n_sync (secure_writer_rst_n_sync)",
            ".rst_n_sync (sys_rst_n_sync)",
        ),
        "HDM1 writer reset": (
            ") u_hdm1_secure_writer (\n"
            "        .clk                    (ip2hdm_clk),\n"
            "        .rst_n                  (secure_writer_rst_n_sync),\n"
            "        .keys_valid             (secure_session_valid_cxl &&\n"
            "                                 !secure_zeroize_cxl && !cxl_local_close),\n"
            "        .k1_key",
            ") u_hdm1_secure_writer (\n"
            "        .clk                    (ip2hdm_clk),\n"
            "        .rst_n                  (sys_rst_n_sync),\n"
            "        .keys_valid             (secure_session_valid_cxl &&\n"
            "                                 !secure_zeroize_cxl && !cxl_local_close),\n"
            "        .k1_key",
        ),
        "HDM0 writer reset": (
            ") u_hdm0_secure_writer (\n"
            "        .clk                    (ip2hdm_clk),\n"
            "        .rst_n                  (secure_writer_rst_n_sync),\n"
            "        .keys_valid             (secure_session_valid_cxl &&\n"
            "                                 !secure_zeroize_cxl && !cxl_local_close),\n"
            "        .k1_key",
            ") u_hdm0_secure_writer (\n"
            "        .clk                    (ip2hdm_clk),\n"
            "        .rst_n                  (sys_rst_n_sync),\n"
            "        .keys_valid             (secure_session_valid_cxl &&\n"
            "                                 !secure_zeroize_cxl && !cxl_local_close),\n"
            "        .k1_key",
        ),
    }
    for label, (old, new) in mutations.items():
        if top.count(old) != 1:
            raise RuntimeError(f"mutation fixture is not unique: {label}")
        mutant = top.replace(old, new, 1)
        try:
            audit_top_reset_structure(mutant)
        except RuntimeError:
            continue
        raise RuntimeError(f"reset audit missed mutation: {label}")

    for output in ("secure_writer_rst_n_sync",):
        mutant = top + f"\nwire extra_reset_consumer = {output};\n"
        try:
            audit_top_reset_structure(mutant)
        except RuntimeError:
            continue
        raise RuntimeError(f"reset audit missed extra consumer: {output}")

    mutant = top + "\nmodule hdm_axi_error_responder; endmodule\n"
    try:
        audit_top_reset_structure(mutant)
    except RuntimeError:
        return
    raise RuntimeError("reset audit missed embedded responder mutation")


def audit_reset_structure() -> None:
    """Reject reset-fanout mutations before invoking the simulators."""
    hierarchy = [
        "cxltee_hdm_record_axi_writer.sv",
        "hdm_secure_record_translator.sv",
        "hdm_authenticated_decrypt.sv",
        "hdm_record_encrypt.sv",
        "hdm_authenticated_record.sv",
    ]
    for module in hierarchy:
        source = (RV64 / module).read_text()
        if source.count("reset_sync u_rst_sync_local") != 1:
            raise RuntimeError(f"{module}: exactly one local reset_sync required")
        if source.count(".rst_n_async(rst_n)") != 1:
            raise RuntimeError(f"{module}: parent rst_n must feed only local synchronizer")
        if source.count(".rst_n_sync (rst_n_local)") != 1:
            raise RuntimeError(f"{module}: local reset output wiring missing")
        # One port declaration plus one synchronizer input are the only legal
        # parent-reset tokens. This deliberately catches a one-line mutation
        # back to parent-reset state, child, assertion, or interface gating.
        if len(re.findall(r"(?<!\.)\brst_n\b", source)) != 2:
            raise RuntimeError(f"{module}: parent rst_n escaped local capture")
        if "negedge rst_n_local" not in source:
            raise RuntimeError(f"{module}: internal state does not use local reset")

    top = (RV64 / "rv64_cxl_fpga_top.sv").read_text()
    audit_top_reset_structure(top)
    mutation_test_reset_audit(top)

    qsf = (ROOT / "hardware_test_design" / "cxltyp2_ed.qsf").read_text()
    required_sources = [
        "reset_sync.sv", "cxltee_secure_sync_ram.sv",
        "hdm_axi_error_responder.sv", "hdm_authenticated_record.sv",
        "hdm_authenticated_decrypt.sv", "hdm_record_encrypt.sv",
        "hdm_secure_record_translator.sv",
        "cxltee_hdm_record_axi_writer.sv", "rv64_cxl_fpga_top.sv",
    ]
    positions = {}
    for source_name in required_sources:
        assignment = f"./common/rv64/{source_name}"
        if qsf.count(assignment) != 1:
            raise RuntimeError(f"QSF: expected one source assignment for {source_name}")
        positions[source_name] = qsf.index(assignment)
    if positions["hdm_axi_error_responder.sv"] > positions["rv64_cxl_fpga_top.sv"]:
        raise RuntimeError("QSF: extracted responder must precede the top")


def audit_aes_key_schedule_structure() -> None:
    """Enforce the registered 400 MHz AES schedule/round boundaries."""
    source = (RV64 / "aes_gcm_256.sv").read_text()
    start = source.index("// Key Expansion Logic")
    end = source.index("// Main State Machine", start)
    key_schedule = source[start:end]
    if "always_ff @(posedge clk)" not in key_schedule:
        raise RuntimeError("AES key schedule must use synchronous reset/scrub")
    if "negedge rst_n" in key_schedule:
        raise RuntimeError("AES key schedule must not use asynchronous clear")
    required = (
        "logic         key_schedule_usable;",
        "assign key_schedule_usable = rst_n && !zeroize && key_expanded;",
    )
    for marker in required:
        if marker not in source:
            raise RuntimeError(f"AES key usability gate missing: {marker}")
    forbidden = (
        "round_keys[key_round-2]",
        "round_keys[key_round-1]",
        "round_keys[key_round] <=",
        "round_keys[key_round+1] <=",
    )
    for pattern in forbidden:
        if pattern in key_schedule:
            raise RuntimeError(
                f"AES key schedule retains dynamic wide-bank access: {pattern}"
            )
    pipeline_markers = (
        "KEY_EXPAND_EVEN",
        "KEY_EXPAND_ODD",
        "KEY_SCRUB",
        "key_prev_even",
        "key_prev_odd",
        "sub_shift_state",
        "AES_ROUND_SUBSHIFT",
        "AES_ROUND_MIXKEY",
    )
    for marker in pipeline_markers:
        if marker not in source:
            raise RuntimeError(f"AES 400 MHz pipeline marker missing: {marker}")
    main_state = source[source.index("// Main State Machine"):]
    if "always_ff @(posedge clk or negedge rst_n)" in main_state:
        raise RuntimeError("AES main state retains asynchronous-clear fanout")


def audit_zeroize_fanout_structure() -> None:
    """Keep lifecycle cancellation local to small physical register clusters."""
    aes = (RV64 / "aes_gcm_256.sv").read_text()
    ghash = (RV64 / "ghash4_lookahead.sv").read_text()
    multiplier = (RV64 / "ghash_gf128_mul_pipe.sv").read_text()

    required_aes = (
        "zeroize_control_q",
        "zeroize_secret_q",
        "zeroize_buffer_q",
        "zeroize_lane_q",
        "preserve, dont_merge",
        "MAX_FANOUT 64",
    )
    for marker in required_aes:
        if marker not in aes:
            raise RuntimeError(f"AES local zeroize fanout marker missing: {marker}")
    required_aes_registers = (
        "logic       zeroize_control_q;",
        "logic       zeroize_secret_q;",
        "logic       zeroize_buffer_q;",
        "logic [3:0] zeroize_lane_q;",
        "logic       zeroize_ghash_q;",
        "begin : register_zeroize_branches",
        "if (!rst_n || zeroize)",
        "ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW",
        "DONT_MERGE_REGISTER ON",
        "PRESERVE_REGISTER ON",
    )
    for marker in required_aes_registers:
        if marker not in aes:
            raise RuntimeError(
                f"AES local zeroize branch is not a physical register: {marker}"
            )
    if re.search(r"\bwire\b[^;]*zeroize_(?:control|secret|buffer|lane|ghash)_q", aes):
        raise RuntimeError("AES local zeroize branch remains a wire alias")

    required_ghash = (
        "lane_zeroize_q",
        ".zeroize (lane_zeroize_q[lane])",
        "preserve, dont_merge",
        "MAX_FANOUT 96",
    )
    for marker in required_ghash:
        if marker not in ghash:
            raise RuntimeError(
                f"GHASH lane-local zeroize marker missing: {marker}"
            )
    for marker in (
        "ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW",
        "DONT_MERGE_REGISTER ON",
        "PRESERVE_REGISTER ON",
    ):
        if marker not in ghash:
            raise RuntimeError(
                "GHASH lane-local zeroize register may be retimed: "
                f"missing {marker}"
            )

    required_multiplier = (
        "zeroize_control_q",
        "zeroize_stage_q",
        "preserve, dont_merge",
    )
    for marker in required_multiplier:
        if marker not in multiplier:
            raise RuntimeError(
                f"GHASH multiplier zeroize marker missing: {marker}"
            )
    required_multiplier_registers = (
        "logic       zeroize_control_q;",
        "logic [5:0] zeroize_stage_q;",
        "begin : register_zeroize_branches",
        "if (!rst_n || zeroize)",
        "ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW",
        "DONT_MERGE_REGISTER ON",
        "PRESERVE_REGISTER ON",
    )
    for marker in required_multiplier_registers:
        if marker not in multiplier:
            raise RuntimeError(
                "GHASH multiplier zeroize branch is not a physical register: "
                f"{marker}"
            )
    if re.search(r"\bwire\b[^;]*zeroize_(?:control|stage)_q", multiplier):
        raise RuntimeError("GHASH multiplier zeroize branch remains a wire alias")
    ready_contract = (
        "assign ready  = rst_n && !zeroize && !zeroize_control_q",
        "assign done   = rst_n && !zeroize && !zeroize_control_q",
        "assign result = (rst_n && !zeroize && !zeroize_control_q)",
    )
    for marker in ready_contract:
        if marker not in multiplier:
            raise RuntimeError(
                f"GHASH public scrub-busy contract missing: {marker}"
            )


def audit_lifecycle_key_valid_structure() -> None:
    """Require a local registered key-admission branch before AES/GHASH."""
    for module in ("hdm_authenticated_decrypt.sv", "hdm_record_encrypt.sv"):
        source = (RV64 / module).read_text()
        required = (
            "keys_valid_local_q",
            "begin : register_keys_valid_local",
            "keys_valid_local_q <= keys_valid;",
            "PRESERVE_REGISTER ON",
            "MAX_FANOUT 8",
        )
        for marker in required:
            if marker not in source:
                raise RuntimeError(
                    f"{module}: local key-valid register marker missing: {marker}"
                )
        reset_marker = (
            "if (!rst_n_local || zeroize)"
            if module == "hdm_authenticated_decrypt.sv"
            else "if (!rst_n_local || zeroize || zeroize_request)"
        )
        if reset_marker not in source:
            raise RuntimeError(
                f"{module}: local key-valid register is not cleared at zeroize capture"
            )
        if not re.search(
            r"assign aes_key_valid\s*=.*keys_valid_local_q;",
            source,
            re.DOTALL,
        ):
            raise RuntimeError(
                f"{module}: AES key admission is not driven by the local register"
            )
        if re.search(
            r"assign aes_key_valid\s*=.*\bkeys_valid\s*;",
            source,
            re.DOTALL,
        ):
            raise RuntimeError(
                f"{module}: raw keys_valid still drives AES key admission"
            )
        if module == "hdm_authenticated_decrypt.sv":
            transition = (
                "if (!zeroize_request && keys_valid_local_q)\n"
                "                        state <= ST_KEY_EXPAND;"
            )
        else:
            transition = (
                "if (keys_valid_local_q)\n"
                "                            state <= ST_KEY_EXPAND;"
            )
        if transition not in source:
            raise RuntimeError(
                f"{module}: ST_WAIT_KEY still advances on raw keys_valid"
            )


def audit_legacy_top_key_owners_removed() -> None:
    common_forbidden = (
        "mmio_key_reg", "mmio_salt_reg", "tee_root_key", "tee_salt",
        "tee_key_valid", "hkdf_sha256", "u_hkdf", "hkdf_okm",
        "key_state_t",
    )
    for top_name in ("rv64_cxl_top.sv", "rv64_cxl_fpga_top.sv"):
        source = (RV64 / top_name).read_text()
        forbidden = common_forbidden + (("key_sync", "u_key_sync")
                                         if top_name.endswith("fpga_top.sv")
                                         else ())
        retained = [name for name in forbidden if name in source]
        if retained:
            raise RuntimeError(
                f"{top_name}: legacy secret owner(s) remain: " +
                ", ".join(retained)
            )


def audit_teardown_bundle_source_text(source: str) -> None:
    errors = []
    trusted_lease_sources = (
        "lease_session_id_sys <= accepted_session_id_sys;",
        "lease_session_epoch_sys <= accepted_session_epoch_sys;",
    )
    for required in trusted_lease_sources:
        if required not in source:
            errors.append("lease identity is not retained state")
    for forbidden in (
        "lease_session_id_sys <= secure_session_id;",
        "lease_session_epoch_sys <= secure_session_epoch;",
    ):
        if forbidden in source:
            errors.append("mutable staging redirects lease")

    retained_proof = (
        "trusted_authorized_session_id_sys ==\n"
        "                        accepted_session_id_sys;",
        "lease_policy_run_sys <= trusted_policy_run_sys &&",
        "lease_root_evidence_live_sys <=\n"
        "                    trusted_root_evidence_live_sys;",
    )
    for required in retained_proof:
        if required not in source:
            errors.append("lease proof is not current trusted retained state")

    close_marker = "if (sys_local_close) begin"
    if source.count(close_marker) != 1:
        errors.append("sys close block is ambiguous")
    else:
        close_body = source.split(close_marker, 1)[1].split("end", 1)[0]
        if "candidate_hold_valid_sys <= 1'b0;" in close_body or \
                "lease_hold_valid_sys <= 1'b0;" in close_body:
            errors.append("sys close silently drops held bundle")

    if "assign sys_done =" not in source:
        errors.append("sys_done aggregate missing")
    else:
        aggregate = source.split("assign sys_done =", 1)[1].split(";", 1)[0]
        for required in (
            "runtime_reload_lock_rearmed_sys",
            "candidate_source_clean",
            "candidate_source_clean_epoch",
            "lease_source_clean",
            "lease_source_clean_epoch",
        ):
            if required not in aggregate:
                errors.append(f"sys_done omits {required}")
    if errors:
        raise RuntimeError(
            "cxltee_pf1_secure_teardown_boundary.sv: " + "; ".join(errors)
        )


def audit_teardown_bundle_sources() -> None:
    source = (RV64 / "cxltee_pf1_secure_teardown_boundary.sv").read_text()
    audit_teardown_bundle_source_text(source)

    mutations = {
        "mutable staging lease": (
            "lease_session_id_sys <= accepted_session_id_sys;",
            "lease_session_id_sys <= candidate_session_id_in_sys;",
        ),
        "sys close drops candidate": (
            "if (sys_local_close) begin\n"
            "                accepted_session_valid_sys <= 1'b0;",
            "if (sys_local_close) begin\n"
            "                candidate_hold_valid_sys <= 1'b0;\n"
            "                accepted_session_valid_sys <= 1'b0;",
        ),
        "missing runtime relock": (
            "        runtime_reload_lock_rearmed_sys;",
            "        1'b1;",
        ),
    }
    for name, (before, after) in mutations.items():
        if source.count(before) != 1:
            raise RuntimeError(f"teardown audit mutation is not unique: {name}")
        mutant = source.replace(before, after, 1)
        try:
            audit_teardown_bundle_source_text(mutant)
        except RuntimeError:
            continue
        raise RuntimeError(f"teardown audit accepted mutation: {name}")


def audit_task7_source_clean_lifecycle() -> None:
    source = (RV64 / "cxltee_pf1_secure_teardown_boundary.sv").read_text()
    required = (
        "module cxltee_pf1_teardown_integration",
        "candidate_source_clean",
        "candidate_source_clean_epoch",
        "lease_source_clean",
        "lease_source_clean_epoch",
        "candidate_k1_key_sys <= '0;",
        "candidate_k2_key_sys <= '0;",
        "secure_session_cdc_src_accepted",
        "sys_local_close && candidate_boundary_accepted_sys &&\n"
        "                !candidate_cdc_inflight_sys &&",
        "(candidate_cdc_inflight_sys ||\n"
        "                 (secure_session_cdc_src_accepted &&",
        "session_src_flush_done_sys &&\n"
        "                (session_src_flush_ack_epoch_sys == teardown_epoch_sys)",
    )
    missing = [item for item in required if item not in source]
    if missing:
        raise RuntimeError(
            "Task7 source-clean lifecycle missing: " + ", ".join(missing)
        )


def audit_task7_pf1_snapshot_validity() -> None:
    source = (RV64 / "cxltee_pf1_secure_teardown_boundary.sv").read_text()
    required = (
        "pf1_status_known",
        "pf1_status_age <= '0;",
        "assign pf1_status_known = pf1_reset_n && (&pf1_status_age) &&",
        "({teardown_active_pf1,teardown_epoch_pf1} == pf1_status_h1) &&",
        "(pf1_status_h1 == pf1_status_h2) && (pf1_status_h2 == pf1_status_h3)",
        "assign pf1_local_close = !pf1_status_known ||",
    )
    missing = [item for item in required if item not in source]
    if missing:
        raise RuntimeError(
            "Task7 PF1 reset validity fail-closed missing: " +
            ", ".join(missing)
        )


def audit_task7_runtime_relock_ordering() -> None:
    source = (RV64 / "cxltee_pf1_secure_teardown_boundary.sv").read_text()
    required = (
        "sys_completion_captured",
        "quarantine_entry_captured",
        "runtime_reload_authorized_sys",
        "runtime_reload_cycle_started",
        "restart_release_request_raw_sys &&",
        "runtime_reload_lock_rearmed_sys",
    )
    missing = [item for item in required if item not in source]
    if missing:
        raise RuntimeError(
            "Task7 runtime relock serialization missing: " +
            ", ".join(missing)
        )


def audit_task7_reusable_real_integration() -> None:
    production = (RV64 / "cxltee_pf1_secure_teardown_boundary.sv").read_text()
    top = (RV64 / "rv64_cxl_fpga_top.sv").read_text()
    bench = (RV64 / "tb" /
             "tb_cxltee_pf1_secure_teardown_integration.sv").read_text()
    if production.count("module cxltee_pf1_teardown_integration") != 1:
        raise RuntimeError("Task7 reusable production integration missing")
    for name, source in (("real top", top), ("integration bench", bench)):
        if source.count("cxltee_pf1_teardown_integration") != 1:
            raise RuntimeError(
                f"Task7 {name} does not instantiate reusable integration"
            )
    for stale in ("candidate_hold_valid_sys", "lease_hold_valid_sys"):
        if stale in top:
            raise RuntimeError(
                f"Task7 real top retains stale source owner: {stale}"
            )
    required_top = (
        ".secure_session_source_idle_sys(secure_session_source_idle_sys)",
        "assign secure_session_transport_ready = "
        "secure_session_source_idle_sys &&",
    )
    missing_top = [item for item in required_top if item not in top]
    if missing_top:
        raise RuntimeError(
            "Task7 real-top source-idle wiring missing: " +
            ", ".join(missing_top)
        )
    required_bench = (
        ".secure_session_source_idle_sys(secure_session_source_idle)",
        "test_teardown_after_boundary_accept_before_cdc_launch",
        "test_teardown_after_cdc_launch_before_ack",
        "sticky protocol fault allowed future source activity",
    )
    missing_bench = [item for item in required_bench if item not in bench]
    if missing_bench:
        raise RuntimeError(
            "Task7 directed integration coverage missing: " +
            ", ".join(missing_bench)
        )


def audit_task7_reject_dominance() -> None:
    source = (RV64 / "cxltee_pf1_secure_teardown_boundary.sv").read_text()
    required = (
        "candidate_protocol_fault",
        "candidate_decision_reject_dominates",
        "candidate_request_sys && !candidate_protocol_fault &&",
        "lease_request_sys && !candidate_protocol_fault &&",
        "teardown_active_sys ||\n                            candidate_protocol_fault ||",
        "!candidate_protocol_fault && !sys_local_close;",
    )
    missing = [item for item in required if item not in source]
    if missing:
        raise RuntimeError(
            "Task7 simultaneous decision reject dominance missing: " +
            ", ".join(missing)
        )


def audit_task7_authoritative_fault_and_bulk_gates() -> None:
    production = (RV64 / "cxltee_pf1_secure_teardown_boundary.sv").read_text()
    top = (RV64 / "rv64_cxl_fpga_top.sv").read_text()
    bench = (RV64 / "tb" /
             "tb_cxltee_pf1_secure_teardown_integration.sv").read_text()

    required_production = (
        "input  logic         source_protocol_fault,",
        "localparam logic [5:0] CAUSE_PROTOCOL = 6'b100000;",
        "logic protocol_fault_latched;",
        "if (source_protocol_fault)\n"
        "                protocol_fault_latched <= 1'b1;",
        "teardown_active = teardown_locked || protocol_fault;",
        "teardown_cause <= teardown_cause | CAUSE_PROTOCOL;",
        ".source_protocol_fault(source_protocol_fault_cxl)",
        "assign pf0_bulk_open_cxl[close_lane] =",
        "!(teardown_active_local_cxl[close_lane] || (teardown_epoch_cxl != cxl_ack_epoch) ||",
        "teardown_event_local_cxl[close_lane]);",
        "assign native_admission_open_cxl =",
        "!(teardown_active_local_cxl[4] || (teardown_epoch_cxl != cxl_ack_epoch) ||",
        "teardown_event_local_cxl[4]);",
        "logic session_reset_ack_cxl;",
        "session_reset_ack_cxl <= 1'b1;",
        "assign session_reset_transport_ready_pf1=pf1_reset_n&&(session_reset_ack_ready_held_pf1||session_reset_ack_low_qualified_pf1);",
        "session_reset_ack_age_pf1<=0;session_reset_accepted_pf1<=0;",
        "wire session_reset_ack_low_qualified_pf1=(&session_reset_ack_age_pf1)&&!session_reset_ack_sync_pf1&&!session_reset_ack_h1_pf1&&!session_reset_ack_h2_pf1&&!session_reset_ack_h3_pf1;",
        "session_reset_ack_ready_held_pf1<=session_reset_transport_ready_pf1&&!session_reset_ack_sync_pf1;",
        "session_reset_accepted_pf1<=session_reset_transport_ready_pf1&&session_reset_ack_sync_pf1&&session_reset_request_pf1;",
    )
    missing = [item for item in required_production
               if item not in production]
    if missing:
        raise RuntimeError(
            "Task7 authoritative protocol-fault path missing: " +
            ", ".join(missing)
        )
    for forbidden in (
        "session_reset_accept_toggle_cxl",
        "session_reset_accept_seen_pf1",
    ):
        if forbidden in production:
            raise RuntimeError(
                "Task7 SESSION_RESET acknowledgement still uses an "
                f"independently reset toggle half: {forbidden}"
            )

    if (".src_fault(pre_reset_fault_cxl || post_reset_fault_cxl ||\n"
            "                   protocol_fault_cxl)" not in top):
        raise RuntimeError(
            "Task7 PF1 status omits authoritative protocol fault"
        )
    for required in (
        ".session_reset_transport_ready_pf1(\n"
        "            session_reset_transport_ready_pf1)",
        ".reset_write(pf1_session_reset_write)",
        ".reset_ready(session_reset_transport_ready_pf1)",
        ".avmm_write          (pf1_backend_write[1])",
    ):
        if required not in top:
            raise RuntimeError(
                "Task7 reset-transport recovery gate is not wired to PF1"
            )
    router = (RV64 / "cxltee_pf1_response_router.sv").read_text()
    for required in (
        "(reset_write && !reset_ready)",
        "(!reset_write || reset_ready)",
        "issue = rst_n && !pending && !host_valid;",
        "pending_route <= route;",
        "backend_valid[pending_route]",
    ):
        if required not in router:
            raise RuntimeError("PF1 request ownership/reset gate missing: " + required)
    audit_top_bulk_gate_fanout(top)

    required_bench = (
        "session_reset_accept_count",
        "pulse_session_reset_expect_accept",
        "test_epoch_mismatch_only_closes_each_domain",
        "pf0_bulk_open_cxl != 4'b1111",
        "pf0_bulk_open_cxl != 4'b0000",
        "protocol_fault_cxl && teardown_cause[5] && cxl_close",
        "status_fault && status_cause[5]",
        "test_pf1_reset_does_not_forge_reset_ack",
        "PF1-only reset forged a SESSION_RESET acknowledgement",
        "SESSION_RESET was lost after PF1 ack-channel recovery",
    )
    missing = [item for item in required_bench if item not in bench]
    if missing:
        raise RuntimeError(
            "Task7 reset/mismatch/fault directed coverage missing: " +
            ", ".join(missing)
        )


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--test", action="append", default=[])
    parser.add_argument("--assertions", action="store_true",
                        help="enable executable RTL assertions in Verilator")
    parser.add_argument("--keep-going", action="store_true",
                        help="collect remaining group results after a failure; exit remains nonzero")
    parser.add_argument("--jobs", type=int, default=1,
                        help="bounded parallel C++ compile jobs per RTL group")
    args = parser.parse_args()
    if not 1 <= args.jobs <= 8:
        parser.error("--jobs must be between 1 and 8")
    unknown = sorted(set(args.test) - set(TESTS))
    if unknown:
        parser.error("unknown RTL test group(s): " + ", ".join(unknown))
    selected = args.test if args.test else list(TESTS)
    audit_reset_structure()
    audit_aes_key_schedule_structure()
    audit_zeroize_fanout_structure()
    audit_lifecycle_key_valid_structure()
    audit_legacy_top_key_owners_removed()
    audit_teardown_bundle_sources()
    audit_task7_source_clean_lifecycle()
    audit_task7_pf1_snapshot_validity()
    audit_task7_runtime_relock_ordering()
    audit_task7_reusable_real_integration()
    audit_task7_reject_dominance()
    audit_task7_authoritative_fault_and_bulk_gates()
    if not pathlib.Path(VERILATOR).is_file():
        print(f"ERROR: Verilator not found: {VERILATOR}")
        return 2
    environment = os.environ.copy()
    environment["CCACHE_DISABLE"] = "1"
    failures = []
    with tempfile.TemporaryDirectory(prefix="cxltee-rtl-") as temporary:
        for top in selected:
            modules = TESTS[top]
            build = pathlib.Path(temporary) / top
            command = [
                VERILATOR, "--binary", "--timing", "-Wall", "-Wno-fatal",
                *(["--assert"] if args.assertions else []),
                "-j", str(args.jobs),
                "--top-module", top, "--Mdir", str(build),
                *(str(RV64 / module) for module in modules),
                str(RV64 / "tb" / f"{top}.sv"),
            ]
            print(f"RTL_TEST={top} BUILD")
            try:
                subprocess.run(command, check=True, cwd=ROOT, env=environment)
                print(f"RTL_TEST={top} RUN")
                subprocess.run([str(build / f"V{top}")], check=True,
                               cwd=ROOT, env=environment)
            except subprocess.CalledProcessError as error:
                if not args.keep_going:
                    raise
                failures.append(top)
                print(f"RTL_TEST={top} FAIL exit={error.returncode}", flush=True)
                continue
            print(f"RTL_TEST={top} PASS")
        trust_sources = [
            "secure_boot_policy.sv", "secure_boot_mmio.sv",
            "secure_boot_control.sv", "cxltee_sdm_root_gate.sv",
            "cxltee_stage1_mmio.sv", "cxltee_stage1_evidence.sv",
            "cxltee_attestation_fw_mmio.sv",
            "cxltee_attestation_mailbox.sv", "cxltee_iopmp.sv",
            "cxltee_key_vault.sv", "cxltee_ingress_key_vault.sv",
            "cxltee_sha256_compress.sv",
            "cxltee_hmac_sha256_label.sv", "cxltee_cc_fabric_kdf.sv",
            "cxltee_security_boundary.sv", "cxltee_trust_control.sv",
        ]
        print("RTL_LINT=cxltee_trust_control BUILD")
        subprocess.run([
            VERILATOR, "--lint-only", "-Wall", "-Wno-fatal",
            "--top-module", "cxltee_trust_control",
            *(str(RV64 / module) for module in trust_sources),
        ], check=True, cwd=ROOT, env=environment)
        print("RTL_LINT=cxltee_trust_control PASS")
    if failures:
        print("RTL_FAILED_GROUPS=" + ",".join(failures), flush=True)
    return int(bool(failures))


if __name__ == "__main__":
    raise SystemExit(main())
