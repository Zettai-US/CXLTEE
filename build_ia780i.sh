#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
project_dir="$repo_root/hardware_test_design"
qsf="$project_dir/cxltyp2_ed.qsf"
top="$project_dir/common/rv64/rv64_cxl_fpga_top.sv"
wrapper="$project_dir/ed_top_wrapper_typ2.sv"
sdc="$project_dir/constraints/cxltyp2_ed.sdc"
emif_compat="$project_dir/common/mc_top/ia780i_emif_ddr4_compat.sv"
mc_emif_avmm="$project_dir/common/mc_top/mc_emif_avmm.sv"
afu_top="$project_dir/common/afu/afu_top.sv"
cafu_csr_wrapper="$project_dir/common/cafu_csr0/cafu_csr0_wrapper.sv"
cafu_csr_cfg="$project_dir/common/cafu_csr0/cafu_csr0_cfg.sv"
cafu_csr_cfg_pkg="$project_dir/common/cafu_csr0/cafu_csr0_cfg_pkg.sv"
hdm_path_check="$repo_root/scripts/check_hdm_memory_path.py"
vfio_only_check="$repo_root/scripts/check_cxl_vfio_only_bootstrap.py"
emif_ddr4_xml="$project_dir/common/mc_top/emif_ddr4_gen/emif_ddr4/emif_ddr4.xml"
rtile_ast="$repo_root/intel_rtile_cxl_top_cxltyp2_ed/intel_rtile_cxl_ast_2331/synth/intel_rtile_cxl_top_cxltyp2_ed_intel_rtile_cxl_ast_2331_bxegcli.sv"

require_grep() {
    local pattern="$1"
    local file="$2"
    local message="$3"

    if ! grep -Eq "$pattern" "$file"; then
        echo "prebuild check failed: $message" >&2
        exit 1
    fi
}

reject_grep() {
    local pattern="$1"
    local file="$2"
    local message="$3"

    if grep -Eq "$pattern" "$file"; then
        echo "prebuild check failed: $message" >&2
        exit 1
    fi
}

require_grep 'TOP_LEVEL_ENTITY rv64_cxl_fpga_top' "$qsf" "active top must be rv64_cxl_fpga_top Rocket TEE image"
reject_grep 'TOP_LEVEL_ENTITY cxltyp2_ed' "$qsf" "reference shell must not be the boot-image top"
require_grep 'DEVICE AGIB023R18A1E2VR0' "$qsf" "active device must be IA-780i AGIB023R18A1E2VR0"
require_grep 'source \./constraints/ia780i_pinout\.tcl' "$qsf" "IA-780i pinout must be sourced"
require_grep 'VID_OPERATION_MODE "PMBUS SLAVE"' "$qsf" "IA-780i build must use PMBus slave mode"
require_grep 'PWRMGT_DEVICE_ADDRESS_IN_PMBUS_SLAVE_MODE 01' "$qsf" "IA-780i PMBus slave address must be 01"
require_grep 'VERILOG_MACRO IA780I' "$qsf" "IA780I macro must be enabled"
reject_grep 'VERILOG_MACRO[[:space:]]+"?ENABLE_1_SLICE"?[[:space:]]*$' "$qsf" "Rocket TEE image must retain both physical DDR channels"
reject_grep '^[[:space:]]*set_global_assignment -name VERILOG_MACRO DRAM_DISABLE[[:space:]]*$' "$qsf" "Rocket TEE image must keep wrapper DDR enabled"
reject_grep 'VERILOG_MACRO[[:space:]]+RTILE_PIPE_MODE' "$qsf" "hardware build must not enable the generated PIPE XMR simulation path"
require_grep 'emif_ddr4_gen/emif_ddr4/emif_ddr4\.qip' "$qsf" "64-bit IA-780i emif_ddr4 QIP must be active"
require_grep 'emif_ip/emif_cal_two_ch\.ip' "$qsf" "two-channel EMIF calibration IP must be active"
reject_grep '^[[:space:]]*set_global_assignment -name QIP_FILE[[:space:]]+\./common/mc_top/emif_cal_gen/emif_cal/emif_cal\.qip[[:space:]]*$' "$qsf" "wrong-topology one-channel emif_cal QIP must stay disabled"
reject_grep '^[[:space:]]*set_global_assignment -name IP_FILE \./common/mc_top/emif_ip/emif\.ip[[:space:]]*$' "$qsf" "stale 72-bit EMIF IP must stay disabled"
require_grep 'SYSTEMVERILOG_FILE \./cxltyp2_ed\.sv' "$qsf" "QSF must include the cxltyp2_ed top source"
require_grep 'SYSTEMVERILOG_FILE \./ed_top_wrapper_typ2\.sv' "$qsf" "QSF must include the Intel example-design wrapper"
require_grep 'SYSTEMVERILOG_FILE \./common/mc_top/ia780i_emif_ddr4_compat\.sv' "$qsf" "QSF must include IA-780i EMIF compatibility wrappers"
require_grep 'set_location_assignment PIN_K18 -to bmc_if_present_n' "$qsf" "IA-780i BMC interface-present strap must be pinned"
require_grep 'Hardware PIPE tie-off for non-RTILE_PIPE_MODE builds\.' "$rtile_ast" "generated R-Tile synth wrapper must tie off simulation-only PIPE outputs"
require_grep 'assign phy_sys_ial_0__pipe_Reset_l = 1'\''b0;' "$rtile_ast" "generated R-Tile synth wrapper must tie off PIPE reset outputs"
require_grep '`define RTILE_PIPE_TIEOFF_LANE\(lane\)' "$rtile_ast" "generated R-Tile synth wrapper must tie off PIPE lane outputs"
require_grep 'assign o_phy_``lane``_pipe_TxData = 40'\''h0;' "$rtile_ast" "generated R-Tile synth wrapper must tie off PIPE data outputs"
require_grep '`RTILE_PIPE_TIEOFF_LANE\(15\)' "$rtile_ast" "generated R-Tile synth wrapper must tie off all 16 PIPE lanes"
require_grep 'AUTO_DEVICE_SPEEDGRADE" value="2"' "$emif_ddr4_xml" "64-bit IA-780i emif_ddr4 must be generated for E2V speed grade"
require_grep 'PHY_TARGET_SPEEDGRADE" value="E2V"' "$emif_ddr4_xml" "64-bit IA-780i emif_ddr4 PHY target speed grade must be E2V"

emif_ddr4_params=("$project_dir"/common/mc_top/emif_ddr4_gen/emif_ddr4/altera_emif_arch_fm_191/synth/emif_ddr4_altera_emif_arch_fm_191_*_ip_parameters.tcl)
if [[ ! -e "${emif_ddr4_params[0]}" ]]; then
    echo "prebuild check failed: missing generated emif_ddr4 IP parameter TCL" >&2
    exit 1
fi
for params in "${emif_ddr4_params[@]}"; do
    require_grep 'set var\(PHY_TARGET_SPEEDGRADE\)[[:space:]]+E2V' "$params" "generated emif_ddr4 IP parameter TCL must target E2V"
    reject_grep 'set var\(PHY_TARGET_SPEEDGRADE\)[[:space:]]+E1V' "$params" "generated emif_ddr4 IP parameter TCL must not target E1V"
done

require_grep 'MCTOP_MC_HA_DDR4_DQ_WIDTH-1:0][[:space:]]+mem_dq' "$top" "top DDR DQ width must come from IA780I define"
require_grep 'DDR_CHANNELS-1:0\][[:space:]]+mem_refclk' "$top" "top DDR channel count must follow the active two-channel parameter"
require_grep 'output logic[[:space:]]+bmc_if_present_n' "$top" "top must expose BMC interface-present strap"
require_grep 'assign[[:space:]]+bmc_if_present_n[[:space:]]*=[[:space:]]*1'\''b1' "$top" "BMC interface-present strap must be driven high"
require_grep 'wire[[:space:]]+nInit_done' "$top" "R-Tile reset release must drive nInit_done directly"
require_grep '\.ninit_done[[:space:]]*\([[:space:]]*nInit_done[[:space:]]*\)' "$top" "R-Tile reset release must match the IA-780i reference"
reject_grep 'nInit_done_raw|init_delay_done|INIT_DELAY_BITS' "$top" "R-Tile nInit_done must not be delayed in the boot image"
require_grep 'ed_top_wrapper_typ2[[:space:]]+ed_top_wrapper_typ2_inst' "$top" "cxltyp2_ed must instantiate the Intel example-design wrapper"
require_grep '\.mc2ip_memsize[[:space:]]*\([[:space:]]*wrapper_mc2ip_memsize[[:space:]]*\)' "$top" "CXL memsize must come from wrapper-local mc_top"
require_grep '\.mc2ip_0_sr_status[[:space:]]*\([[:space:]]*wrapper_mc2ip_0_sr_status[[:space:]]*\)' "$top" "slice 0 status must come from wrapper-local mc_top"
require_grep '\.mc2ip_1_sr_status[[:space:]]*\([[:space:]]*wrapper_mc2ip_1_sr_status[[:space:]]*\)' "$top" "slice 1 status must come from wrapper-local mc_top"
require_grep "assign[[:space:]]+hdm_size_256mb[[:space:]]*=[[:space:]]*36'h010" "$wrapper" "IA-780i HDM image must advertise 4 GiB"
require_grep 'mc2ip_memsize[[:space:]]*=[[:space:]]*mc2ip_memsize[[:space:]]*\+[[:space:]]*mc_chan_memsize' "$wrapper" "IA-780i HDM image must advertise DDR-derived memory size"
require_grep 'POR_DVSEC_FBRANGE1SZLOW\.mem_active[[:space:]]*=[[:space:]]*mc_mem_active[[:space:]]*&[[:space:]]*dvsec_fbctrl_status\.mem_enable' "$cafu_csr_wrapper" "CXL DVSEC MEM_ACTIVE must drop when the host clears MEM_ENABLE"
require_grep "RTLGEN_CAFU_CSR0_CFG_EN_FF\(gated_clk,[[:space:]]*rst_n,[[:space:]]*1'h0,[[:space:]]*up_DVSEC_FBCTRL_STATUS_mem_enable" "$cafu_csr_cfg" "CXL DVSEC MEM_ENABLE must reset disabled for host-driver ownership"
reject_grep "RTLGEN_CAFU_CSR0_CFG_EN_FF\(gated_clk,[[:space:]]*rst_n,[[:space:]]*1'h1,[[:space:]]*up_DVSEC_FBCTRL_STATUS_mem_enable" "$cafu_csr_cfg" "CXL DVSEC MEM_ENABLE must not have a reset-enabled build branch"
require_grep "DVSEC_FBCTRL_STATUS_MEM_ENABLE_RESET[[:space:]]*=[[:space:]]*1'b0" "$cafu_csr_cfg_pkg" "CSR package MEM_ENABLE reset must be disabled"
require_grep "DVSEC_FBCTRL_STATUS_RESET[[:space:]]*=[[:space:]]*32'h2" "$cafu_csr_cfg_pkg" "CSR package control reset image must advertise IO only"
require_grep "DVSEC_FBRANGE1SZLOW_MEM_ACTIVE_RESET[[:space:]]*=[[:space:]]*1'b0" "$cafu_csr_cfg_pkg" "CSR package MEM_ACTIVE reset must be inactive"
require_grep "DVSEC_FBRANGE1SZLOW_RESET[[:space:]]*=[[:space:]]*32'h2049" "$cafu_csr_cfg_pkg" "CSR package range reset image must keep VALID without ACTIVE"
if grep -Eq '^[[:space:]]*set_global_assignment -name VERILOG_MACRO DIAG_MASK_DVSEC_HDM[[:space:]]*$' "$qsf"; then
    require_grep '`ifdef[[:space:]]+DIAG_MASK_DVSEC_HDM' "$wrapper" "diagnostic DVSEC mask must be explicit in wrapper"
    require_grep 'localparam[[:space:]]+T1IP_ENABLE[[:space:]]*=[[:space:]]*1'\''b1' "$wrapper" "diagnostic DVSEC mask must set T1IP_ENABLE=1"
else
    require_grep 'localparam[[:space:]]+T1IP_ENABLE[[:space:]]*=[[:space:]]*1'\''b0' "$wrapper" "IA-780i HDM image must enable CXL memory DVSEC generation"
fi
require_grep 'assign[[:space:]]+csr2ip_avmm_readdatavalid[[:space:]]*=[[:space:]]*defcsr_readdatavalid' "$wrapper" "ip2csr AVMM return path must come from ex_default_csr"
require_grep '\.csr_avmm_clk[[:space:]]*\([[:space:]]*ip2csr_avmm_clk[[:space:]]*\)' "$wrapper" "ex_default_csr must run on ip2csr_avmm_clk"
reject_grep 'assign[[:space:]]+csr2ip_avmm_readdatavalid[[:space:]]*=[[:space:]]*1'\''b0' "$wrapper" "ip2csr AVMM readdatavalid must not be tied off"
require_grep 'mc_status[[:space:]]*=' "$wrapper" "wrapper must drive mc_status from real DDR status"
require_grep 'ddr_mc_top_common_pkg::MCTOP_MC_CHANNEL-1:0\][[:space:]]+mem_refclk' "$wrapper" "wrapper DDR channel count must follow MCTOP_MC_CHANNEL"
require_grep 'module dram0_ddr2666_32gb' "$emif_compat" "IA-780i EMIF compatibility wrapper for channel 0 is required"
require_grep 'module dram1_ddr2666_32gb' "$emif_compat" "IA-780i EMIF compatibility wrapper for channel 1 is required"
require_grep 'emif_ddr4[[:space:]]+emif_ddr4_inst' "$emif_compat" "compatibility wrappers must instantiate generated emif_ddr4"
require_grep 'GEN_CHAN_COUNT_EMIF_IA780I' "$mc_emif_avmm" "IA-780i EMIF instantiation must iterate over MCTOP_MC_CHANNEL"
reject_grep 'dram1_ddr2666_32gb[[:space:]]+emif_inst_1' "$mc_emif_avmm" "one-slice IA-780i build must not elaborate fixed DDR channel 1"
require_grep 'emif_cal[[:space:]]+emif_cal_inst' "$mc_emif_avmm" "IA-780i one-slice calibration must instantiate generated emif_cal"
require_grep 'GEN_CHAN_COUNT_EMIF_IA780I' "$sdc" "SDC must match the IA-780i generated EMIF clock hierarchy"
require_grep 'get_collection_size \$emif_usr_clk_1\] > 0' "$sdc" "SDC must allow one-slice builds with no EMIF channel-1 clock"
reject_grep 'Unable to match IA780I EMIF DDR4 user clocks' "$sdc" "SDC must not require two IA-780i EMIF user clocks"
require_grep 'Channel-1 is still present at the CXL wrapper boundary even for one MC slice\.' "$afu_top" "IA-780i afu_top must keep the wrapper-facing channel-1 ports"
reject_grep 'Minimal idle stub' "$afu_top" "IA-780i afu_top must not be the idle HDM stub"
if grep -Eq '^[[:space:]]*set_global_assignment -name VERILOG_MACRO CXL_SECURED_BOOTSTRAP[[:space:]]*$' "$qsf"; then
    require_grep '`ifdef[[:space:]]+CXL_SECURED_BOOTSTRAP' "$afu_top" "secured build must have an afu_top bootstrap branch"
    require_grep 'key_install_mailbox[[:space:]]+u_key_install_mbox' "$afu_top" "secured build must expose key-install mailbox on CXL.io BAR"
    require_grep 'hdm_stream_ingress[[:space:]]+u_hdm0_ingress' "$afu_top" "secured build must route HDM0 into key-gated stream ingress"
    require_grep 'fifo2_top' "$afu_top" "secured build must cross HDM stream into BAR clock domain"
    require_grep 'RESET_PATTERN_MODE[[:space:]]*\([[:space:]]*1'\''b0[[:space:]]*\)' "$afu_top" "secured build must lock the pull window at reset"
    require_grep 'bootstrap_keys_armed_avmm' "$afu_top" "secured build must use an explicit software arm latch"
    require_grep 'bootstrap_keys_sync[[:space:]]*<=[[:space:]]*\{[[:space:]]*bootstrap_keys_sync\[0\][[:space:]]*,[[:space:]]*bootstrap_keys_armed_avmm[[:space:]]*\}' "$afu_top" "secured build must synchronize the explicit arm latch into HDM clock domain"
    python3 "$vfio_only_check"
else
    require_grep 'ip2hdm_aximm_awvalid\[0\][[:space:]]*=[[:space:]]*ip2hdm_aximm0_awvalid' "$afu_top" "HDM channel 0 write requests must drive mc_top channel 0"
    require_grep 'ip2hdm_aximm_arvalid\[0\][[:space:]]*=[[:space:]]*ip2hdm_aximm0_arvalid' "$afu_top" "HDM channel 0 read requests must drive mc_top channel 0"
    require_grep 'hdm2ip_aximm0_rvalid[[:space:]]*=[[:space:]]*hdm2ip_aximm_rvalid\[0\]' "$afu_top" "mc_top channel 0 read responses must return to HDM channel 0"
fi
reject_grep 'u_hdm0_ingress|u_hdm_stream_cdc' "$top" "boot shell must not route advertised HDM into write-only stream ingress"
reject_grep 'NO_DDR_MC_READY_STATUS|CXL_HDM_MEMSIZE_BYTES' "$top" "boot shell must not fake memory-controller status or size"
require_grep "assign[[:space:]]+afu_axi_aw\\.awatop[[:space:]]*=[[:space:]]*'0" "$wrapper" "wrapper AFU AXI AW atomic op must be tied off"
require_grep "assign[[:space:]]+afu_rx_ready[[:space:]]*=[[:space:]]*1'b1" "$wrapper" "wrapper AFU RX path must advertise ready"
require_grep '\.tx_st_passthrough[[:space:]]*\([[:space:]]*afu_tx_st0_passthrough_o[[:space:]]*\)' "$wrapper" "AFU AXI-to-AVST bridge must drive passthrough flag"
require_grep 'mc_top[[:space:]]+mc_top' "$wrapper" "wrapper must instantiate mc_top for real DDR-backed HDM"

python3 "$hdm_path_check"

if [[ "${1:-}" == "--check" ]]; then
    echo "IA-780i prebuild checks passed"
    exit 0
fi

cd "$project_dir"
compile_log="${QUARTUS_LOG:-$project_dir/quartus_compile_ia780i_shell_$(date -u +%Y%m%d_%H%M%S).log}"

set +e
"${QUARTUS_SH:-/opt/altera_pro/25.1/quartus/bin/quartus_sh}" --flow compile cxltyp2_ed 2>&1 | tee "$compile_log"
quartus_status=${PIPESTATUS[0]}
set -e

if (( quartus_status != 0 )); then
    echo "quartus compile failed; log: $compile_log" >&2
    exit "$quartus_status"
fi

if grep -Eq 'Critical Warning \(332148\): Timing requirements not met|Timing requirements not met|Found [0-9]+ (setup|hold|recovery|removal) paths \([1-9][0-9]* violated\)' "$compile_log"; then
    echo "preflash check failed: Quartus reported timing violations; log: $compile_log" >&2
    exit 1
fi

echo "IA-780i compile passed timing gate; log: $compile_log"
