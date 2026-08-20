#!/usr/bin/env python3
"""Fail closed if the secure-session MMIO-to-HDM CDC wiring is incomplete."""

from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
RV64 = (ROOT / "hardware_test_design/common/rv64/rv64_cxl_top.sv").read_text()
TOP = (ROOT / "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv").read_text()
QSF = (ROOT / "hardware_test_design/cxltyp2_ed.qsf").read_text()

required = {
    "rv64 session id output": "output logic [63:0]  secure_session_id",
    "rv64 session epoch output": "output logic [31:0]  secure_session_epoch",
    "rv64 session commit output": "output logic         secure_session_commit",
    "rv64 session revoke output": "output logic         secure_session_revoke",
    "rv64 transport ready input": "input  logic         secure_session_transport_ready",
    "rv64 crypto ready input": "input  logic         secure_session_crypto_ready",
    "session MMIO command register": "5'd27:",
    "session MMIO status register": "5'd28:",
    "top-level session CDC": "secure_session_cdc u_secure_session_cdc",
    "CDC destination session id": ".session_id_dst         (secure_session_id_cxl)",
    "live authenticated HDM writer": "cxltee_hdm_record_axi_writer #(",
    "live IOPMP policy CDC": "cxltee_iopmp_policy_cdc #(",
    "live write IOPMP": "u_hdm0_write_iopmp",
    "live read IOPMP": "u_hdm0_read_iopmp",
    "policy uses live crypto readiness":
        ".secure_session_crypto_ready(secure_session_crypto_ready_sys)",
    "session update waits for writer idle":
        "secure_session_cdc_ready &&\n                                            !secure_writer_busy_sys",
    "QSF secure session source": "./common/rv64/secure_session_cdc.sv",
    "QSF secure HDM writer source":
        "./common/rv64/cxltee_hdm_record_axi_writer.sv",
}

failures = []
for name, needle in required.items():
    haystack = RV64 if name.startswith("rv64") or "MMIO" in name else TOP
    if name.startswith("QSF"):
        haystack = QSF
    if needle not in haystack:
        failures.append(f"FAIL: missing {name}: {needle}")

if re.search(r"5'd28:\s+rocket_mmio_r_data\s*=\s*mmio_pack32\("
             r"\s*\{27'h0,\s*trust_producer_valid,"
             r"\s*trust_gpu_keys_ready,\s*secure_session_crypto_ready,"
             r"\s*trust_keys_ready,\s*secure_session_transport_ready\},"
             r"\s*mmio_reg_addr\[2\]\);", RV64, re.S) is None:
    failures.append("FAIL: session status does not report distinct key-domain readiness")

if "assign k1_aes_key     = trust_producer_key" not in RV64 or \
   "assign k2_aes_key     = trust_tx_key" not in RV64:
    failures.append("FAIL: HDM translator keys do not preserve producer and GPU-H2D domains")

if failures:
    print("\n".join(failures))
    sys.exit(1)

print("Secure session control wiring checks passed")
