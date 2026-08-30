#!/usr/bin/env python3
"""Fast IA-780i CXL preflash checks before Quartus and board boot."""

from __future__ import annotations

import argparse
import re
import shutil
import sys
import xml.etree.ElementTree as ET
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
QSF = ROOT / "hardware_test_design/cxltyp2_ed.qsf"
TOP = ROOT / "hardware_test_design/cxltyp2_ed.sv"
WRAPPER = ROOT / "hardware_test_design/ed_top_wrapper_typ2.sv"
AFU_TOP = ROOT / "hardware_test_design/common/afu/afu_top.sv"
CAFU_CSR_WRAPPER = ROOT / "hardware_test_design/common/cafu_csr0/cafu_csr0_wrapper.sv"
CAFU_CSR_CFG = ROOT / "hardware_test_design/common/cafu_csr0/cafu_csr0_cfg.sv"
CAFU_CSR_CFG_PKG = ROOT / "hardware_test_design/common/cafu_csr0/cafu_csr0_cfg_pkg.sv"
SDC = ROOT / "hardware_test_design/constraints/cxltyp2_ed.sdc"
CDC_SDC = ROOT / "hardware_test_design/common/mc_top/cdc.sdc"
EMIF_COMPAT = ROOT / "hardware_test_design/common/mc_top/ia780i_emif_ddr4_compat.sv"
CXL_IP = ROOT / "intel_rtile_cxl_top_cxltyp2_ed.ip"
CXL_SIM = ROOT / "intel_rtile_cxl_top_cxltyp2_ed/sim"
CXL_AST_SYNTH = (
    ROOT
    / "intel_rtile_cxl_top_cxltyp2_ed/intel_rtile_cxl_ast_2331/synth/"
    / "intel_rtile_cxl_top_cxltyp2_ed_intel_rtile_cxl_ast_2331_bxegcli.sv"
)


def local_name(tag: str) -> str:
    return tag.rsplit("}", 1)[-1]


def child_text(elem: ET.Element, name: str) -> str | None:
    for child in elem:
        if local_name(child.tag) == name and child.text is not None:
            return child.text.strip()
    return None


def ip_parameters(ip_file: Path) -> dict[str, list[str]]:
    root = ET.parse(ip_file).getroot()
    params: dict[str, list[str]] = {}
    for elem in root.iter():
        if local_name(elem.tag) != "parameter":
            continue
        name = child_text(elem, "name")
        value = child_text(elem, "value")
        if name and value is not None:
            params.setdefault(name, []).append(value)
    return params


def first_param(params: dict[str, list[str]], name: str) -> str | None:
    values = params.get(name)
    return values[0] if values else None


def qsf_assignment(qsf_text: str, name: str) -> str | None:
    match = re.search(
        rf"^\s*set_global_assignment\s+-name\s+{re.escape(name)}\s+(.+?)\s*$",
        qsf_text,
        re.M,
    )
    if not match:
        return None
    return match.group(1).strip().strip('"')


def active_qsf_macro(qsf_text: str, macro: str) -> bool:
    return bool(
        re.search(
            rf"^\s*set_global_assignment\s+-name\s+VERILOG_MACRO\s+{re.escape(macro)}\s*$",
            qsf_text,
            re.M,
        )
    )


def require(condition: bool, message: str, failures: list[str]) -> None:
    if not condition:
        failures.append(message)


def contains(text: str, pattern: str) -> bool:
    return bool(re.search(pattern, text, re.M))


def simulator_status() -> tuple[list[str], list[str]]:
    questa_tools = ["vsim", "qrun", "vlib", "vmap"]
    vcs_tools = ["vcs"]
    present = [tool for tool in questa_tools + vcs_tools if shutil.which(tool)]
    missing = [tool for tool in questa_tools + vcs_tools if not shutil.which(tool)]
    return present, missing


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--require-simulator",
        action="store_true",
        help="fail if neither Questa nor VCS tools are available for IP/PIPE smoke",
    )
    args = parser.parse_args()

    failures: list[str] = []
    required_paths = (
        QSF,
        TOP,
        WRAPPER,
        AFU_TOP,
        CAFU_CSR_WRAPPER,
        CAFU_CSR_CFG,
        CAFU_CSR_CFG_PKG,
        SDC,
        CDC_SDC,
        EMIF_COMPAT,
        CXL_IP,
        CXL_AST_SYNTH,
    )
    for path in required_paths:
        require(path.exists(), f"missing required file: {path.relative_to(ROOT)}", failures)
    if failures:
        for failure in failures:
            print(f"FAIL: {failure}")
        return 1

    qsf = QSF.read_text()
    top = TOP.read_text()
    wrapper = WRAPPER.read_text()
    afu_top = AFU_TOP.read_text()
    cafu_csr_wrapper = CAFU_CSR_WRAPPER.read_text()
    cafu_csr_cfg = CAFU_CSR_CFG.read_text()
    cafu_csr_cfg_pkg = CAFU_CSR_CFG_PKG.read_text()
    sdc = SDC.read_text()
    cdc_sdc = CDC_SDC.read_text()
    emif_compat = EMIF_COMPAT.read_text()
    rtile_ast_synth = CXL_AST_SYNTH.read_text()
    params = ip_parameters(CXL_IP)

    top_entity = qsf_assignment(qsf, "TOP_LEVEL_ENTITY")
    device = qsf_assignment(qsf, "DEVICE")
    lane_width = first_param(params, "CXL_LANE_WIDTH")
    num_slices = first_param(params, "NUM_OF_SLICES")
    diag_mask_dvsec_hdm = active_qsf_macro(qsf, "DIAG_MASK_DVSEC_HDM")
    secured_bootstrap = active_qsf_macro(qsf, "CXL_SECURED_BOOTSTRAP")
    vfio_only = active_qsf_macro(qsf, "CXL_SECURED_VFIO_ONLY")

    rocket_tee_top = "rv64_cxl_fpga_top"
    require(
        top_entity == rocket_tee_top,
        f"QSF top must be {rocket_tee_top} for the Rocket TEE image, got {top_entity}",
        failures,
    )
    require(device == "AGIB023R18A1E2VR0", f"QSF device must be IA-780i AGIB023R18A1E2VR0, got {device}", failures)
    require(active_qsf_macro(qsf, "IA780I"), "QSF must enable IA780I macro", failures)
    if secured_bootstrap:
        require(vfio_only, "secured bootstrap image must enable CXL_SECURED_VFIO_ONLY for TDX/VFIO handoff", failures)
    require(
        not active_qsf_macro(qsf, "DRAM_DISABLE"),
        "Rocket TEE image must leave DRAM_DISABLE undefined so wrapper-local mc_top owns DDR",
        failures,
    )
    require(not active_qsf_macro(qsf, "RTILE_PIPE_MODE"), "hardware build must not define RTILE_PIPE_MODE", failures)
    require(lane_width == "CXLx16", f"CXL_LANE_WIDTH must be CXLx16, got {lane_width}", failures)
    require(num_slices == "2", f"NUM_OF_SLICES must be 2, got {num_slices}", failures)

    for qsf_required in (
        r"SYSTEMVERILOG_FILE\s+\./cxltyp2_ed\.sv",
        r"SYSTEMVERILOG_FILE\s+\./ed_top_wrapper_typ2\.sv",
        r"SYSTEMVERILOG_FILE\s+\./common/rv64/rv64_cxl_fpga_top\.sv",
        r"SYSTEMVERILOG_FILE\s+\./common/mc_top/ia780i_emif_ddr4_compat\.sv",
        r"QIP_FILE\s+\./common/mc_top/emif_ddr4_gen/emif_ddr4/emif_ddr4\.qip",
        r"set_location_assignment PIN_K18 -to bmc_if_present_n",
        r'VID_OPERATION_MODE "PMBUS SLAVE"',
        r"PWRMGT_DEVICE_ADDRESS_IN_PMBUS_SLAVE_MODE 01",
        r"SDC_FILE\s+\./constraints/cxltyp2_ed\.sdc",
        r"SDC_FILE\s+\./common/mc_top/cdc\.sdc",
    ):
        require(contains(qsf, qsf_required), f"QSF missing required assignment: {qsf_required}", failures)
    require(
        contains(qsf, r"IP_FILE\s+\./common/mc_top/emif_ip/emif_cal_two_ch\.ip"),
        "Rocket TEE image must include the generated two-channel EMIF calibration IP",
        failures,
    )

    sdc_required = {
        r"GEN_CHAN_COUNT_EMIF_IA780I.*core_usr_clk": "SDC must constrain generated IA780I EMIF user clocks",
        r"GEN_CHAN_COUNT_EMIF_IA780I": "SDC must match the generated IA780I EMIF hierarchy",
        r"get_collection_size\s+\$emif_usr_clk_1": "SDC must tolerate one-slice builds with no channel-1 EMIF clock",
        r"set_clock_groups\s+-asynchronous.*\$emif_usr_clk_0": "SDC must put EMIF user clocks in async clock groups",
    }
    for pattern, message in sdc_required.items():
        require(contains(sdc, pattern), message, failures)

    require(
        "u_emif_0|emif_core_usr_clk" not in sdc and "u_emif_1|emif_core_usr_clk" not in sdc,
        "SDC must not use stale u_emif_*|emif_core_usr_clk clock aliases",
        failures,
    )

    cdc_sdc_required = {
        r"apply_sdc_dcfifo_aclr\s+reqfifo": "cdc.sdc must cut reqfifo async-clear timing paths",
        r"apply_sdc_dcfifo_aclr\s+rspfifo\*": "cdc.sdc must cut all generated rspfifo async-clear timing paths",
        r"rdaclr.*dffe.*clrn": "cdc.sdc must cover generated DCFIFO rdaclr clear pins",
    }
    for pattern, message in cdc_sdc_required.items():
        require(contains(cdc_sdc, pattern), message, failures)

    for sentinel in (
        "Hardware PIPE tie-off for non-RTILE_PIPE_MODE builds.",
        "assign phy_sys_ial_0__pipe_Reset_l = 1'b0;",
        "`define RTILE_PIPE_TIEOFF_LANE(lane)",
        "assign o_phy_``lane``_pipe_TxData = 40'h0;",
        "assign o_phy_``lane``_pipe_rxbitslip_va = 5'h0;",
        "`RTILE_PIPE_TIEOFF_LANE(15)",
    ):
        require(
            sentinel in rtile_ast_synth,
            "R-Tile generated synth wrapper must tie off simulation-only PIPE outputs when RTILE_PIPE_MODE is absent",
            failures,
        )

    top_required = {
        r"output logic\s+bmc_if_present_n": "top must expose BMC interface-present strap",
        r"assign\s+bmc_if_present_n\s*=\s*1'b1": "BMC interface-present strap must be driven high",
        r"wire\s+nInit_done": "R-Tile reset release must drive nInit_done directly",
        r"\.ninit_done\s*\(\s*nInit_done\s*\)": "R-Tile reset release must match the IA-780i reference",
        r"ed_top_wrapper_typ2\s+ed_top_wrapper_typ2_inst": "top must instantiate ed_top_wrapper_typ2",
        r"\.mc2ip_memsize\s*\(\s*mc2ip_memsize\s*\)": "CXL memsize must come from wrapper/mc_top",
        r"\.mc2ip_0_sr_status\s*\(\s*mc2ip_0_sr_status\s*\)": "slice 0 status must come from wrapper/mc_top",
        r"\.mc2ip_1_sr_status\s*\(\s*mc2ip_1_sr_status\s*\)": "slice 1 status must come from wrapper/mc_top",
    }
    for pattern, message in top_required.items():
        require(contains(top, pattern), message, failures)

    require(
        not contains(top, r"nInit_done_raw|init_delay_done|INIT_DELAY_BITS"),
        "R-Tile nInit_done must not be delayed in the boot image",
        failures,
    )
    require("NO_DDR_MC_READY_STATUS" not in top, "boot shell must not fake memory-controller ready status", failures)
    require("CXL_HDM_MEMSIZE_BYTES" not in top, "boot shell must not advertise fake no-DDR memory size", failures)
    require("u_hdm0_ingress" not in top, "boot shell must not route HDM into write-only stream ingress", failures)
    require("u_hdm_stream_cdc" not in top, "boot shell must not route HDM through stream CDC", failures)

    wrapper_required = {
        r"assign\s+hdm_size_256mb\s*=\s*36'h010": "HDM boot image must advertise 4 GiB",
        r"mc2ip_memsize\s*=\s*mc2ip_memsize\s*\+\s*mc_chan_memsize": "HDM boot image must advertise DDR-derived mc2ip_memsize",
        r"assign\s+csr2ip_avmm_readdatavalid\s*=\s*defcsr_readdatavalid": "ip2csr AVMM return path must come from ex_default_csr",
        r"\.csr_avmm_clk\s*\(\s*ip2csr_avmm_clk\s*\)": "ex_default_csr must run on ip2csr_avmm_clk",
        r"localparam\s+logic\s+\[21:0\]\s+CAFU_GPU_CSR_BASE\s*=\s*22'h1c0000": "CAFU GPU CSR window must match the reference base",
        r"wire\s+cafu_csr_is_gpu": "CAFU/GPU CSR decode must use the reference hit signal",
        r"gpu_avmm_address\s*\(\s*ip2cafu_avmm_address\s*-\s*CAFU_GPU_CSR_BASE\s*\)": "GPU CSR address must be base-subtracted",
        r"mc_top\s+mc_top": "wrapper must instantiate mc_top",
        r"\.mc_sr_status_ipclk\s*\(\s*mc_status\s*\)": "wrapper mc_status must come from mc_top",
        r"assign\s+afu_axi_aw\.awatop\s*=\s*'0": "wrapper AFU AXI AW atomic op must be tied off",
        r"assign\s+afu_rx_ready\s*=\s*1'b1": "wrapper AFU RX path must advertise ready",
    }
    for pattern, message in wrapper_required.items():
        require(contains(wrapper, pattern), message, failures)

    require(
        contains(
            cafu_csr_wrapper,
            r"POR_DVSEC_FBRANGE1SZLOW\.mem_active\s*=\s*mc_mem_active\s*&\s*dvsec_fbctrl_status\.mem_enable",
        ),
        "CXL DVSEC MEM_ACTIVE must drop when the host clears MEM_ENABLE",
        failures,
    )
    require(
        contains(
            cafu_csr_cfg,
            r"RTLGEN_CAFU_CSR0_CFG_EN_FF\(gated_clk,\s*rst_n,\s*1'h0,\s*up_DVSEC_FBCTRL_STATUS_mem_enable",
        ),
        "CXL DVSEC MEM_ENABLE must reset disabled for host-driver ownership",
        failures,
    )
    require(
        not contains(
            cafu_csr_cfg,
            r"RTLGEN_CAFU_CSR0_CFG_EN_FF\(gated_clk,\s*rst_n,\s*1'h1,\s*up_DVSEC_FBCTRL_STATUS_mem_enable",
        ),
        "CXL DVSEC MEM_ENABLE must not have a reset-enabled build branch",
        failures,
    )
    for pattern, message in {
        r"DVSEC_FBCTRL_STATUS_MEM_ENABLE_RESET\s*=\s*1'b0": "CSR package MEM_ENABLE reset must be disabled",
        r"DVSEC_FBCTRL_STATUS_RESET\s*=\s*32'h2": "CSR package control reset image must advertise IO only",
        r"DVSEC_FBRANGE1SZLOW_MEM_ACTIVE_RESET\s*=\s*1'b0": "CSR package MEM_ACTIVE reset must be inactive",
        r"DVSEC_FBRANGE1SZLOW_RESET\s*=\s*32'h2049": "CSR package range reset image must keep VALID without ACTIVE",
    }.items():
        require(contains(cafu_csr_cfg_pkg, pattern), message, failures)
    if diag_mask_dvsec_hdm:
        require(
            contains(wrapper, r"`ifdef\s+DIAG_MASK_DVSEC_HDM")
            and contains(wrapper, r"localparam\s+T1IP_ENABLE\s*=\s*1'b1"),
            "diagnostic build must mask the DVSEC HDM range with T1IP_ENABLE=1",
            failures,
        )
    else:
        require(
            contains(wrapper, r"localparam\s+T1IP_ENABLE\s*=\s*1'b0"),
            "HDM boot image must enable CXL memory DVSEC generation",
            failures,
        )
    require(
        not contains(wrapper, r"assign\s+csr2ip_avmm_readdatavalid\s*=\s*1'b0"),
        "ip2csr AVMM readdatavalid must not be tied off",
        failures,
    )
    require("Minimal idle stub" not in afu_top, "afu_top must not be the idle HDM stub", failures)
    if secured_bootstrap:
        afu_required = {
            r"`ifdef\s+CXL_SECURED_BOOTSTRAP": "afu_top must have a secured bootstrap branch",
            r"key_install_mailbox\s+u_key_install_mbox": "CXL.io BAR page 0 must instantiate key_install_mailbox",
            r"hdm_stream_ingress\s+u_hdm0_ingress": "HDM channel 0 must terminate at hdm_stream_ingress",
            r"fifo2_top\s+#\([\s\S]*?\)\s+u_hdm_stream_cdc": "HDM stream must cross to the BAR clock through fifo2_top",
            r"cxl_gpu_pull_window\s+#\([\s\S]*?RESET_PATTERN_MODE\s*\(\s*1'b0\s*\)[\s\S]*?\)\s+u_gpu_pull_window": "GPU pull window must start locked in secured mode",
            r"bootstrap_keys_armed_avmm": "HDM gate must use an explicit software arm latch",
            r"bootstrap_keys_sync\s*<=\s*\{\s*bootstrap_keys_sync\[0\]\s*,\s*bootstrap_keys_armed_avmm\s*\}": "HDM gate synchronizer must sample the explicit arm latch",
            r"\.keys_valid\s*\(\s*bootstrap_keys_valid_hdm\s*\)": "HDM ingress must be gated by synchronized key-install state",
        }
    else:
        afu_required = {
            r"assign\s+ip2hdm_aximm_awvalid\[0\]\s*=\s*ip2hdm_aximm0_awvalid": "HDM channel 0 AW must drive mc_top channel 0",
            r"assign\s+ip2hdm_aximm_wvalid\[0\]\s*=\s*ip2hdm_aximm0_wvalid": "HDM channel 0 W must drive mc_top channel 0",
            r"assign\s+ip2hdm_aximm_arvalid\[0\]\s*=\s*ip2hdm_aximm0_arvalid": "HDM channel 0 AR must drive mc_top channel 0",
            r"assign\s+hdm2ip_aximm0_awready\s*=\s*hdm2ip_aximm_awready\[0\]": "mc_top AW ready must return to HDM channel 0",
            r"assign\s+hdm2ip_aximm0_rvalid\s*=\s*hdm2ip_aximm_rvalid\[0\]": "mc_top read response must return to HDM channel 0",
        }
    for pattern, message in afu_required.items():
        require(contains(afu_top, pattern), message, failures)

    compat_required = {
        r"module\s+dram0_ddr2666_32gb": "missing channel 0 EMIF compatibility wrapper",
        r"module\s+dram1_ddr2666_32gb": "missing channel 1 EMIF compatibility wrapper",
        r"emif_ddr4\s+emif_ddr4_inst": "compatibility wrapper must instantiate generated emif_ddr4",
    }
    for pattern, message in compat_required.items():
        require(contains(emif_compat, pattern), message, failures)

    sim_collateral = {
        "questa_setup": CXL_SIM / "mentor/msim_setup.tcl",
        "vcs_setup": CXL_SIM / "synopsys/vcs/vcs_setup.sh",
        "ltssm_logger": ROOT / "intel_rtile_cxl_top_cxltyp2_ed/intel_rtile_cxl_top_1160/sim/cxl_io_ltssm_logger.sv",
        "rtile_settings": ROOT / "intel_rtile_cxl_top_cxltyp2_ed/intel_rtile_cxl_ast_2331/sim/rtile_cxl_settings.svh",
    }
    missing_collateral = [name for name, path in sim_collateral.items() if not path.exists()]
    require(not missing_collateral, f"missing generated IP sim collateral: {', '.join(missing_collateral)}", failures)

    present_tools, missing_tools = simulator_status()
    if args.require_simulator:
        require(
            ("vsim" in present_tools and "qrun" in present_tools) or "vcs" in present_tools,
            "no Questa or VCS simulator tools available for generated IP smoke",
            failures,
        )

    if failures:
        for failure in failures:
            print(f"FAIL: {failure}")
        return 1

    print("CXL bootable preflash gate passed")
    print(f"  top_entity: {top_entity}")
    print(f"  device: {device}")
    print(f"  cxl_lane_width: {lane_width}")
    print(f"  num_slices: {num_slices}")
    if secured_bootstrap:
        print("  hdm_path: ed_top_wrapper_typ2 -> key-gated hdm_stream_ingress -> CXL.io pull BAR")
    else:
        print("  hdm_path: ed_top_wrapper_typ2 -> mc_top -> IA780I emif_ddr4")
    if secured_bootstrap and vfio_only:
        print("  host_caps: CXL.io BAR only; CXL.mem/cache capability disabled for VFIO handoff")
    else:
        print("  host_caps: CXL memory capability exposed")
    print("  bmc_if_present_n: driven high")
    print("  nInit_done: direct from reset_release")
    if secured_bootstrap and vfio_only:
        print("  hdm_size: internal 4 GiB bootstrap aperture; host HDM capability disabled")
    elif secured_bootstrap and diag_mask_dvsec_hdm:
        print("  hdm_size: 4 GiB advertised for bootstrap; DVSEC HDM range masked for diagnostic boot")
    elif secured_bootstrap:
        print("  hdm_size: 4 GiB advertised for secured bootstrap")
    elif diag_mask_dvsec_hdm:
        print("  hdm_size: 4 GiB DDR-backed, DVSEC HDM range masked for diagnostic boot")
    else:
        print("  hdm_size: 4 GiB DDR-backed, CXL memory DVSEC enabled")
    print("  generated_ip_sim_collateral: present")
    if present_tools:
        print(f"  simulator_tools_present: {', '.join(present_tools)}")
    else:
        print("  simulator_tools_present: none")
    if missing_tools:
        print(f"  simulator_tools_missing: {', '.join(missing_tools)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
