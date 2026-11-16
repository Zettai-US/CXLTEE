#!/usr/bin/env python3
"""Fail closed if the secure-session MMIO-to-HDM CDC wiring is incomplete."""

from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
RV64 = (ROOT / "hardware_test_design/common/rv64/rv64_cxl_top.sv").read_text()
TOP = (ROOT / "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv").read_text()
BOUNDARY = (
    ROOT
    / "hardware_test_design/common/rv64/"
    "cxltee_pf1_secure_teardown_boundary.sv"
).read_text()
QSF = (ROOT / "hardware_test_design/cxltyp2_ed_pf_split.qsf").read_text()

required = {
    "rv64 session id output": "output logic [63:0]  secure_session_id",
    "rv64 session epoch output": "output logic [31:0]  secure_session_epoch",
    "rv64 session commit output": "output logic         secure_session_commit",
    "rv64 session revoke output": "output logic         secure_session_revoke",
    "rv64 transport ready input": "input  logic         secure_session_transport_ready",
    "rv64 lease transport ready input": "input  logic         secure_session_lease_transport_ready",
    "rv64 crypto ready input": "input  logic         secure_session_crypto_ready",
    "rv64 committed context input": "input  logic         secure_session_context_live",
    "rv64 native key profile": ".NATIVE_KEY_PROFILE(NATIVE_MMIO_ENABLE)",
    "session MMIO command register": "5'd27:",
    "session MMIO status register": "5'd28:",
    "boundary session CDC": "secure_session_cdc u_task7_secure_session_cdc",
    "boundary CDC destination session id":
        ".session_id_dst(secure_session_id_cxl)",
    "live authenticated HDM writer": "cxltee_hdm_record_axi_writer #(",
    "live IOPMP policy CDC": "cxltee_iopmp_policy_cdc #(",
    "live write IOPMP": "u_hdm0_write_iopmp",
    "live read IOPMP": "u_hdm0_read_iopmp",
    "policy uses live crypto readiness":
        ".secure_session_crypto_ready(secure_session_crypto_ready_sys)",
    "runtime sees separate committed context":
        ".secure_session_context_live(secure_session_context_live_sys)",
    "runtime lease control uses source idle independently of writers":
        ".secure_session_lease_transport_ready(secure_session_source_idle_sys)",
    "session transport waits for source idle and writer idle":
        "assign secure_session_transport_ready = "
        "secure_session_source_idle_sys &&\n"
        "                                            !secure_writer_busy_sys;",
    "QSF secure session source": "./common/rv64/secure_session_cdc.sv",
    "QSF secure teardown boundary source":
        "./common/rv64/cxltee_pf1_secure_teardown_boundary.sv",
    "QSF secure HDM writer source":
        "./common/rv64/cxltee_hdm_record_axi_writer.sv",
}

failures = []
for name, needle in required.items():
    haystack = RV64 if name.startswith("rv64") or "MMIO" in name else TOP
    if name.startswith("boundary"):
        haystack = BOUNDARY
    if name.startswith("QSF"):
        haystack = QSF
    if needle not in haystack:
        failures.append(f"FAIL: missing {name}: {needle}")

if re.search(r"5'd28:\s+mmio_read_source_data\s*=\s*mmio_pack32\("
             r"\s*\{24'h0,\s*secure_session_lease_transport_ready,\s*secure_session_context_live,"
             r"\s*NATIVE_MMIO_ENABLE,\s*trust_producer_valid,"
             r"\s*trust_gpu_keys_ready,\s*secure_session_crypto_ready,"
             r"\s*trust_keys_ready,\s*secure_session_transport_ready\},"
             r"\s*mmio_reg_addr\[2\]\);", RV64, re.S) is None:
    failures.append("FAIL: session status does not report distinct key-domain readiness")

if not re.search(r"if\s*\(session_command_revoke\)\s*"
                 r"secure_session_revoke\s*<=\s*1'b1;", RV64):
    failures.append("FAIL: session revoke must not depend on transport readiness")

decoder = RV64.split("module cxltee_session_command_decode (", 1)
if len(decoder) != 2 or any(needle not in decoder[1] for needle in (
        "assign revoke = command_word[1];",
        "assign commit = !revoke && keys_ready && commit_ready && command_word[0];",
        "assign refresh = !revoke && !commit && keys_ready && lease_ready && command_word[2];")):
    failures.append("FAIL: command decoder must preserve revoke priority and separate lease readiness")
for needle in (".commit_ready(secure_session_transport_ready)",
               ".lease_ready(secure_session_lease_transport_ready)",
               ".keys_ready(trust_keys_ready)",
               ".commit(session_command_commit), .revoke(session_command_revoke)",
               ".refresh(session_command_refresh)"):
    if needle not in RV64:
        failures.append("FAIL: session command decoder wiring missing: " + needle)

if not re.search(r"secure_session_context_live_meta_sys\s*<=\s*secure_session_valid_cxl\s*&&"
                 r"\s*!secure_zeroize_cxl\s*&&\s*!cxl_local_close;", TOP) or not re.search(
                 r"secure_session_context_live_sys\s*<=\s*secure_session_context_live_meta_sys;", TOP):
    failures.append("FAIL: committed context receipt must cross from the live CXL session")

if "assign k1_aes_key     = trust_producer_key" not in RV64 or \
   "assign k2_aes_key     = trust_tx_key" not in RV64:
    failures.append("FAIL: HDM translator keys do not preserve producer and GPU-H2D domains")

if failures:
    print("\n".join(failures))
    sys.exit(1)

print("Secure session control wiring checks passed")
