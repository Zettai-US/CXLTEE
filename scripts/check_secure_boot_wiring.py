#!/usr/bin/env python3
"""Check the bounded Stage 0 and secure-boot control integration contract."""

from pathlib import Path
import re


REQUIREMENTS = {
    "hardware_test_design/common/rv64/rv64_cxl_top.sv": [
        '$readmemh("rv64/stage0.hex", boot_rom)',
        "output logic        bulk_data_enable",
        "output logic        control_plane_enable",
        "output logic        security_zeroize",
        "cxltee_trust_control u_cxltee_trust_control",
        "rv64_stage1_tcm u_stage1_tcm",
        "rv64_secure_local_ram",
        "mmio_reg_addr <= rocket_mmio_aw_addr[11:0]",
        "mmio_reg_addr <= rocket_mmio_ar_addr[11:0]",
        ".mmio_axi4_0_aw_bits_addr",
        ".active_tx_key",
        ".active_rx_key",
        ".active_producer_key",
        "assign k1_aes_key     = trust_producer_key",
        "assign k2_aes_key     = trust_tx_key",
    ],
    "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv": [
        ".bulk_data_enable        (secure_bulk_data_enable)",
        ".control_plane_enable    (secure_control_plane_enable)",
        ".security_zeroize        (secure_zeroize)",
        ".attest_host_address",
        "cafu_bar_attest_hit",
        "avmm_cdc_bridge #(",
        "cxltee_axi_admission_gate u_hdm0_admission",
        "cxltee_axi_admission_gate u_hdm1_admission",
        "cxltee_hdm_record_axi_writer #(",
        "cxltee_iopmp_policy_cdc #(",
        "u_hdm0_write_iopmp",
        "u_hdm0_read_iopmp",
        "u_hdm1_write_iopmp",
        "u_hdm1_read_iopmp",
        ".write_decision_valid     (iopmp_write_decision_valid_cxl)",
        ".write_decision_grant     (iopmp_write_grant_cxl)",
        ".read_decision_valid      (iopmp_read_decision_valid_cxl)",
        ".read_decision_grant      (iopmp_read_grant_cxl)",
        "assign iopmp_write_req_valid_cxl = hdm0_awvalid && hdm0_awready;",
        "assign iopmp_read_req_valid_cxl  = hdm0_arvalid && hdm0_arready;",
        "sdm_mailbox_hw u_sdm_mbox",
    ],
    "hardware_test_design/common/cafu_csr0/cafu_csr0_wrapper.sv": [
        "POR_DVSEC_FBRANGE1SZLOW.mem_active            = mc_mem_active & dvsec_fbctrl_status.mem_enable",
    ],
    "hardware_test_design/common/cafu_csr0/cafu_csr0_cfg.sv": [
        "RTLGEN_CAFU_CSR0_CFG_EN_FF(gated_clk, rst_n, 1'h0, up_DVSEC_FBCTRL_STATUS_mem_enable",
    ],
    "hardware_test_design/common/cafu_csr0/cafu_csr0_cfg_pkg.sv": [
        "DVSEC_FBCTRL_STATUS_MEM_ENABLE_RESET = 1'b0",
        "DVSEC_FBCTRL_STATUS_RESET = 32'h2",
        "DVSEC_FBRANGE1SZLOW_MEM_ACTIVE_RESET = 1'b0",
        "DVSEC_FBRANGE1SZLOW_RESET = 32'h2049",
    ],
    "hardware_test_design/cxltyp2_ed.qsf": [
        "secure_boot_policy.sv",
        "secure_boot_mmio.sv",
        "secure_boot_control.sv",
        "cxltee_sdm_root_gate.sv",
        "cxltee_stage1_mmio.sv",
        "cxltee_attestation_mailbox.sv",
        "cxltee_iopmp.sv",
        "cxltee_axi_admission_gate.sv",
        "cxltee_hdm_record_axi_writer.sv",
        "cxltee_iopmp_policy_cdc.sv",
        "cxltee_key_vault.sv",
        "cxltee_ingress_key_vault.sv",
        "cxltee_cc_fabric_kdf.sv",
        "cxltee_trust_control.sv",
        "rv64_stage1_tcm.sv",
        "rv64_secure_local_ram.sv",
        "set_global_assignment -name QSYS_FILE common/rv64/sdm_mailbox_hw.qsys",
        "set_global_assignment -name IP_FILE common/rv64/ip/sdm_mailbox_hw/sdm_mailbox_hw_clock_bridge_0.ip",
        "set_global_assignment -name IP_FILE common/rv64/ip/sdm_mailbox_hw/sdm_mailbox_hw_reset_bridge_0.ip",
        "set_global_assignment -name IP_FILE common/rv64/ip/sdm_mailbox_hw/sdm_mailbox_hw_mailbox.ip",
        "set_global_assignment -name IP_FILE common/rv64/ip/sdm_mailbox_hw/sdm_mailbox_hw_private_workspace.ip",
    ],
    "hardware_test_design/common/rv64/gen_sdm_mailbox.tcl": [
        "add_instance mailbox altera_s10_mailbox_client",
        "HAS_OFFLOAD 1",
        "CRYPTO_MEMORY_TIMEOUT_VALUE 100000",
        "add_instance private_workspace intel_onchip_memory",
        "memorySize 65536",
        "dualPort 0",
        "allowInSystemMemoryContentEditor 0",
        "add_connection mailbox.axi_target private_workspace.axi_s1",
    ],
    "hardware_test_design/common/rv64/sdm_mailbox_hw/synth/sdm_mailbox_hw.v": [
        "module sdm_mailbox_hw (",
        "sdm_mailbox_hw_mailbox mailbox (",
        "sdm_mailbox_hw_private_workspace private_workspace (",
        "mailbox_axi_target_awaddr",
        "mm_interconnect_0_private_workspace_axi_s1_awaddr",
    ],
    "firmware/runtime/main.c": [
        '#include "cc_responder.h"',
        '#include "device_identity.h"',
        '#include "producer_key.h"',
        "cxltee_device_identity_load(&device_identity)",
        "sb_cc_platform_open_device_signer(",
        "cc_responder_init(&td_responder",
        "sb_attestation_receive(",
        "responder_status = cc_responder_handle(",
        "sb_attestation_send(",
        "cxltee_install_producer_key(",
        "SB_CC_SLOT_PRODUCER_ACTIVE",
    ],
    "scripts/build_cxltee_sof.sh": [
        "flock -n",
        "scripts/check_secure_boot_wiring.py",
        "scripts/check_stage1_tcm.py",
        "scripts/check_secure_local_memory.py",
        "scripts/run_cxltee_security_rtl_tests.py",
        "scripts/check_two_slice_32g_contract.py",
        "scripts/check_secure_session_control.py",
        "quartus_ipgenerate",
        "quartus_syn",
        "quartus_fit",
        "quartus_sta",
        "quartus_asm",
        "--write_settings_files=off",
        "make -C \"${repo_root}/firmware\" all",
    ],
    "firmware/stage1/start.S": [
        "stage1_trap:",
        "li      t0, 0x47fff0084",
        "li      t1, 0x7f",
        "sw      t1, 0(t0)",
        "fence   iorw, iorw",
    ],
}


def instance_port_block(text: str, module: str, instance: str) -> str | None:
    """Return one concrete instance's port list, including nested expressions."""
    match = re.search(
        rf"\b{re.escape(module)}\s+{re.escape(instance)}\s*\(", text
    )
    if match is None:
        return None
    start = match.end() - 1
    depth = 0
    for index in range(start, len(text)):
        if text[index] == "(":
            depth += 1
        elif text[index] == ")":
            depth -= 1
            if depth == 0:
                return text[start + 1:index]
    return None


def macro_branches(
    text: str, macro: str, anchor: int, require_else: bool = True
) -> tuple[str, str] | None:
    """Return the direct ifdef and else bodies that contain ``anchor``."""
    directives = list(re.finditer(
        r"(?m)^[ \t]*`(?P<kind>ifdef|ifndef|else|endif)\b"
        r"(?:[ \t]+(?P<macro>[A-Za-z_]\w*))?",
        text,
    ))
    for start_index in range(len(directives) - 1, -1, -1):
        start = directives[start_index]
        if (start.start() >= anchor or start.group("kind") != "ifdef" or
                start.group("macro") != macro):
            continue
        depth = 1
        else_directive = None
        for directive in directives[start_index + 1:]:
            kind = directive.group("kind")
            if kind in ("ifdef", "ifndef"):
                depth += 1
            elif kind == "endif":
                depth -= 1
                if depth == 0:
                    if anchor < directive.start() and (
                        else_directive is not None or not require_else
                    ):
                        true_end = (directive.start() if else_directive is None
                                    else else_directive.start())
                        false_branch = ("" if else_directive is None else
                                        text[else_directive.end():directive.start()])
                        return text[start.end():true_end], false_branch
                    break
            elif kind == "else" and depth == 1:
                else_directive = directive
    return None


def port_is(block: str, port: str, expression: str) -> bool:
    return re.search(
        rf"\.{re.escape(port)}\s*\(\s*{re.escape(expression)}\s*\)", block
    ) is not None


def main() -> int:
    missing = []
    for filename, needles in REQUIREMENTS.items():
        path = Path(filename)
        if not path.is_file():
            missing.append(f"missing required file: {filename}")
            continue
        text = path.read_text(encoding="utf-8")
        for needle in needles:
            if needle not in text:
                missing.append(f"{filename}: missing {needle!r}")

    launcher = Path("scripts/build_cxltee_sof.sh")
    if launcher.is_file() and "quartus_sh --flow compile" in launcher.read_text(
        encoding="utf-8"
    ):
        missing.append(
            "scripts/build_cxltee_sof.sh: mutating quartus_sh flow wrapper is forbidden"
        )

    csr_cfg = Path(
        "hardware_test_design/common/cafu_csr0/cafu_csr0_cfg.sv"
    ).read_text(encoding="utf-8")
    if "1'h1, up_DVSEC_FBCTRL_STATUS_mem_enable" in csr_cfg:
        missing.append(
            "hardware_test_design/common/cafu_csr0/cafu_csr0_cfg.sv: "
            "MEM_ENABLE has a reset-enabled build branch"
        )

    fpga_top = Path(
        "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv"
    ).read_text(encoding="utf-8")
    for bypass in (
        "assign mc_ip2hdm_awvalid[0]  = hdm0_awvalid;",
        "assign mc_ip2hdm_arvalid[0]  = hdm0_arvalid;",
        "assign mc_ip2hdm_awvalid[1]  = hdm1_awvalid;",
        "assign mc_ip2hdm_arvalid[1]  = hdm1_arvalid;",
        ".write_permit            (hdm0_write_permit_cxl)",
        ".read_permit             (hdm0_read_permit_cxl)",
        "assign hdm0_awready",
        "assign hdm0_arready",
    ):
        if bypass in fpga_top:
            missing.append(
                "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv: "
                f"HDM0 bypasses admission gate via {bypass!r}"
            )

    if "sdm_mailbox u_sdm_mbox" in fpga_top:
        missing.append(
            "hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv: "
            "legacy SDM mailbox shim is instantiated instead of generated hardware IP"
        )

    mailbox_generator = Path(
        "hardware_test_design/common/rv64/gen_sdm_mailbox.tcl"
    ).read_text(encoding="utf-8")
    if "EXPORT_OF mailbox.axi_target" in mailbox_generator:
        missing.append(
            "hardware_test_design/common/rv64/gen_sdm_mailbox.tcl: "
            "private SDM crypto workspace is exported outside the mailbox subsystem"
        )

    runtime = Path("firmware/runtime/main.c").read_text(encoding="utf-8")
    runtime_order = (
        "cxltee_device_identity_load(&device_identity)",
        "sb_cc_platform_open_device_signer(",
        "cc_responder_init(&td_responder",
        "cc_session_open(&cc_session",
        "cc_session_cc_keys(&cc_session",
        "cxltee_install_producer_key(",
        "cxltee_runtime_activate_data_plane(",
    )
    runtime_positions = [runtime.find(item) for item in runtime_order]
    if any(position < 0 for position in runtime_positions) or runtime_positions != sorted(runtime_positions):
        missing.append(
            "firmware/runtime/main.c: identity, signer, responder, GPU trust, "
            "producer key, and data-plane activation are not fail-closed ordered"
        )

    qsf_lines = {
        line.strip()
        for line in Path("hardware_test_design/cxltyp2_ed.qsf").read_text(
            encoding="utf-8"
        ).splitlines()
        if line.strip() and not line.lstrip().startswith("#")
    }
    bridge_source = Path(
        "hardware_test_design/common/rv64/cxltee_training_ready_bridge.sv"
    )
    bridge_qsf_assignment = (
        "set_global_assignment -name SYSTEMVERILOG_FILE "
        "./common/rv64/cxltee_training_ready_bridge.sv"
    )
    if not bridge_source.is_file():
        missing.append(f"missing required file: {bridge_source}")
    elif "module cxltee_training_ready_bridge" not in bridge_source.read_text(
        encoding="utf-8"
    ):
        missing.append(f"{bridge_source}: missing production bridge module")
    if bridge_qsf_assignment not in qsf_lines:
        missing.append(
            "hardware_test_design/cxltyp2_ed.qsf: training-ready bridge is "
            "not an active source assignment"
        )

    wrapper_path = Path("hardware_test_design/ed_top_wrapper_typ2.sv")
    wrapper = wrapper_path.read_text(encoding="utf-8")
    for needle in (
        "cxltee_training_ready_bridge #(",
        ".use_external_status (use_external_mc_status)",
        ".local_status        (mc_status)",
        ".external_status     (external_mc_status)",
        ".selected_status     (mc_status_selected)",
        "mc_sr_status_eclk_Q <= mc_status_selected;",
        "assign ddr_mc_status.mc0_status = {11'b0,mc_sr_status_eclk_Q[0]};",
        "assign mc_mem_active = mc_sr_status_eclk_Q[0][4]",
        "assign mem_dev_status = {5'b00010, mc_mem_active, 2'b00};",
    ):
        if needle not in wrapper:
            missing.append(f"{wrapper_path}: missing bridge contract {needle!r}")
    wrapper_mc_status = wrapper.find("assign mc_status")
    wrapper_branches = macro_branches(
        wrapper, "DRAM_DISABLE", wrapper_mc_status, require_else=False
    )
    if wrapper_branches is None:
        missing.append(
            f"{wrapper_path}: missing DRAM_DISABLE mc_status forwarding branch"
        )
    else:
        external_branch, _ = wrapper_branches
        mc_status_assignments = re.findall(
            r"\bassign\s+mc_status\s*=\s*([^;]+);", external_branch
        )
        if (len(mc_status_assignments) != 1 or
                re.sub(r"\s+", "", mc_status_assignments[0]) !=
                "external_mc_status"):
            missing.append(
                f"{wrapper_path}: DRAM_DISABLE mc_status must directly forward "
                "external_mc_status without fabricated readiness"
            )

    fpga_top_path = Path("hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv")
    fpga_top = fpga_top_path.read_text(encoding="utf-8")
    mc_top_ports = instance_port_block(fpga_top, "mc_top", "u_mc_top")
    if mc_top_ports is not None and not re.search(
        r"`ifdef\s+LEGACY_DIRECT_MC_TOP[\s\S]*?mc_top\s+u_mc_top[\s\S]*?`endif",
        fpga_top,
    ):
        missing.append(
            f"{fpga_top_path}: direct u_mc_top must remain outside the active profile"
        )
    wrapper_ports = instance_port_block(
        fpga_top, "ed_top_wrapper_typ2", "ed_top_wrapper_typ2_inst"
    )
    if wrapper_ports is None or not port_is(
        wrapper_ports, "use_external_mc_status", "1'b0"
    ) or not port_is(wrapper_ports, "external_mc_status", "'0"):
        missing.append(
            f"{fpga_top_path}: wrapper must select its local mc_status explicitly"
        )

    example_top_path = Path("hardware_test_design/cxltyp2_ed.sv")
    example_top = example_top_path.read_text(encoding="utf-8")
    example_wrapper_ports = instance_port_block(
        example_top, "ed_top_wrapper_typ2", "ed_top_wrapper_typ2_inst"
    )
    if (example_wrapper_ports is None or
            not port_is(
                example_wrapper_ports, "use_external_mc_status", "1'b0"
            ) or
            not port_is(example_wrapper_ports, "external_mc_status", "'0")):
        missing.append(
            f"{example_top_path}: normal wrapper topology must select local "
            "mc_status explicitly"
        )

    for stale_assignment in (
        "set_global_assignment -name IP_FILE common/rv64/ip/sdm_mailbox_hw/sdm_mailbox_hw_clock_bridge.ip",
        "set_global_assignment -name IP_FILE common/rv64/ip/sdm_mailbox_hw/sdm_mailbox_hw_reset_bridge.ip",
        "set_global_assignment -name IP_FILE ../ip/sdm_mailbox_hw/sdm_mailbox_hw_clock_bridge.ip",
        "set_global_assignment -name IP_FILE ../ip/sdm_mailbox_hw/sdm_mailbox_hw_reset_bridge.ip",
        "set_global_assignment -name IP_FILE ../ip/sdm_mailbox_hw/sdm_mailbox_hw_mailbox_core.ip",
        "set_global_assignment -name IP_FILE ../ip/sdm_mailbox_hw/sdm_mailbox_hw_sdm_endpoint.ip",
        "set_global_assignment -name IP_FILE common/rv64/ip/sdm_mailbox_hw/sdm_mailbox_hw_mailbox_core.ip",
        "set_global_assignment -name IP_FILE common/rv64/ip/sdm_mailbox_hw/sdm_mailbox_hw_sdm_endpoint.ip",
        "set_global_assignment -name QSYS_FILE ../sdm_mailbox_hw.qsys",
    ):
        if stale_assignment in qsf_lines:
            missing.append(
                "hardware_test_design/cxltyp2_ed.qsf: stale SDM assignment "
                f"{stale_assignment!r}"
            )
    for assignment in (
        "set_global_assignment -name TOP_LEVEL_ENTITY rv64_cxl_fpga_top",
        "set_global_assignment -name PROJECT_OUTPUT_DIRECTORY output_files",
        "set_global_assignment -name ACTIVE_SERIAL_CLOCK AS_FREQ_115MHZ_IOSC",
        "set_instance_assignment -name VIRTUAL_PIN ON -to phy_sys_ial_* -entity rv64_cxl_fpga_top",
        "set_instance_assignment -name VIRTUAL_PIN ON -to o_phy_* -entity rv64_cxl_fpga_top",
        "set_instance_assignment -name VIRTUAL_PIN ON -to i_phy_* -entity rv64_cxl_fpga_top",
    ):
        if assignment not in qsf_lines:
            missing.append(f"hardware_test_design/cxltyp2_ed.qsf: inactive {assignment!r}")
    if "set_global_assignment -name VERILOG_MACRO ENABLE_1_SLICE" in qsf_lines:
        missing.append(
            "hardware_test_design/cxltyp2_ed.qsf: ENABLE_1_SLICE conflicts "
            "with the two-slice R-Tile and physical 32-GiB HDM"
        )

    firmware_hex = Path("firmware/stage0.hex")
    hardware_hex = Path("hardware_test_design/common/rv64/stage0.hex")
    if not firmware_hex.is_file():
        missing.append(f"missing generated firmware artifact: {firmware_hex}")
    if not hardware_hex.is_file():
        missing.append(f"missing hardware ROM artifact: {hardware_hex}")
    if firmware_hex.is_file() and hardware_hex.is_file():
        if firmware_hex.read_bytes() != hardware_hex.read_bytes():
            missing.append("firmware and hardware Stage 0 hex artifacts differ")

    if missing:
        print("\n".join(missing))
        return 1

    print("secure-boot-wiring: PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
