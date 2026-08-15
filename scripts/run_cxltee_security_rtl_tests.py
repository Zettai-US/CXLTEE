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
    required_top_fragments = [
        "logic        secure_writer_rst_n_sync;",
        "logic        hdm1_error_rst_n_sync;",
        "reset_sync u_rst_sync_secure_writer",
        "reset_sync u_rst_sync_hdm1_error",
        ".rst_n                  (secure_writer_rst_n_sync)",
        ".rst_n    (hdm1_error_rst_n_sync)",
    ]
    for fragment in required_top_fragments:
        if top.count(fragment) != 1:
            raise RuntimeError(f"rv64_cxl_fpga_top.sv: reset separation missing: {fragment}")
    responder_instance = top.split("u_hdm1_error_responder", 1)[1].split(");", 1)[0]
    writer_instance = top.split("u_hdm0_secure_writer", 1)[1].split(");", 1)[0]
    if "cxl_rst_n_sync" in responder_instance or "cxl_rst_n_sync" in writer_instance:
        raise RuntimeError("top: secure owners still share cxl_rst_n_sync")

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


def main() -> int:
    if len(TESTS) != 22:
        raise RuntimeError(f"expected 22 RTL groups, found {len(TESTS)}")
    audit_reset_structure()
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
