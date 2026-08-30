#!/usr/bin/env python3
"""Run the security-boundary RTL unit suite in isolated Verilator builds."""

from __future__ import annotations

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
    "tb_cxltee_sdm_root_gate": ["cxltee_sdm_root_gate.sv"],
    "tb_cxltee_stage1_evidence": ["cxltee_stage1_evidence.sv"],
    "tb_cxltee_stage1_mmio": ["cxltee_stage1_mmio.sv"],
    "tb_cxltee_iopmp": ["cxltee_iopmp.sv"],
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


def audit_top_reset_structure(top: str) -> None:
    """Pin reset owners to their exact clock, source, output, and consumer."""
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
        # Declaration, synchronizer output, and both secure HDM writers are
        # the only legal consumers.  The CXL configuration/link plane never
        # uses this reset or the key-admission state.
        if len(re.findall(rf"\b{re.escape(output)}\b", top)) != 4:
            raise RuntimeError(f"top: {output} must have exactly two consumers")

    for instance in ("u_hdm0_secure_writer", "u_hdm1_secure_writer"):
        writer = _instance_body(top, instance)
        if _simple_pin_map(instance, writer).get("rst_n") != \
                "secure_writer_rst_n_sync":
            raise RuntimeError(
                f"top: {instance} reset consumer is not isolated"
            )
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
            "                                 !secure_zeroize_cxl),\n"
            "        .k1_key",
            ") u_hdm1_secure_writer (\n"
            "        .clk                    (ip2hdm_clk),\n"
            "        .rst_n                  (sys_rst_n_sync),\n"
            "        .keys_valid             (secure_session_valid_cxl &&\n"
            "                                 !secure_zeroize_cxl),\n"
            "        .k1_key",
        ),
        "HDM0 writer reset": (
            ") u_hdm0_secure_writer (\n"
            "        .clk                    (ip2hdm_clk),\n"
            "        .rst_n                  (secure_writer_rst_n_sync),\n"
            "        .keys_valid             (secure_session_valid_cxl &&\n"
            "                                 !secure_zeroize_cxl),\n"
            "        .k1_key",
            ") u_hdm0_secure_writer (\n"
            "        .clk                    (ip2hdm_clk),\n"
            "        .rst_n                  (sys_rst_n_sync),\n"
            "        .keys_valid             (secure_session_valid_cxl &&\n"
            "                                 !secure_zeroize_cxl),\n"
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


def main() -> int:
    if len(TESTS) != 24:
        raise RuntimeError(f"expected 24 RTL groups, found {len(TESTS)}")
    audit_reset_structure()
    audit_aes_key_schedule_structure()
    audit_zeroize_fanout_structure()
    audit_lifecycle_key_valid_structure()
    if not pathlib.Path(VERILATOR).is_file():
        print(f"ERROR: Verilator not found: {VERILATOR}")
        return 2
    environment = os.environ.copy()
    environment["CCACHE_DISABLE"] = "1"
    with tempfile.TemporaryDirectory(prefix="cxltee-rtl-") as temporary:
        for top, modules in TESTS.items():
            build = pathlib.Path(temporary) / top
            command = [
                VERILATOR, "--binary", "--timing", "-Wall", "-Wno-fatal",
                "--top-module", top, "--Mdir", str(build),
                *(str(RV64 / module) for module in modules),
                str(RV64 / "tb" / f"{top}.sv"),
            ]
            print(f"RTL_TEST={top} BUILD")
            subprocess.run(command, check=True, cwd=ROOT, env=environment)
            print(f"RTL_TEST={top} RUN")
            subprocess.run([str(build / f"V{top}")], check=True,
                           cwd=ROOT, env=environment)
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
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
