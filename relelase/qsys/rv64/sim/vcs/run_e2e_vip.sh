#!/bin/bash
# run_e2e_vip.sh
# End-to-End CXL VIP Simulation with Vortex GPU
#
# This script runs a complete CXL protocol verification:
# - Data Plane: CXL.mem / CXL.cache transactions
# - Control Plane: CXL.io (PCIe) configuration and MMIO
# - Waveform dumping for debug
#
# Usage: ./run_e2e_vip.sh [test_name] [options]
# Examples:
#   ./run_e2e_vip.sh                           # Run default test with waves
#   ./run_e2e_vip.sh cxl_tl_type3_mem_wr_rd    # Specific test
#   ./run_e2e_vip.sh clean                     # Clean build artifacts
#   ./run_e2e_vip.sh compile                   # Compile only
#   ./run_e2e_vip.sh list                      # List available tests

set -e

# ============================================================================
# Configuration - Update these for your environment
# ============================================================================

export VCS_HOME="${VCS_HOME:-/home/edatools/synopsys/vcs/W-2024.09-SP1}"
export VERDI_HOME="${VERDI_HOME:-/home/edatools/synopsys/verdi/W-2024.09-SP1}"
export DESIGNWARE_HOME="/home/edatools/VIP/vip_cxl_subsystem_svt_W-2024.09/"

# License settings
export LM_LICENSE_FILE="/home/edatools/setups/license/Synopsys.dat"
export SNPSLMD_LICENSE_FILE="/home/edatools/setups/license/Synopsys.dat"
export SNPS_SIM_LICENSE_FILE="/home/edatools/setups/license/Synopsys.dat"

# Unset VC_HOME to prevent Makefile override
unset VC_HOME

export PATH="${VCS_HOME}/bin:${VERDI_HOME}/bin:$PATH"

# Project paths
PROJECT_ROOT="/mnt/firesim_qts_24_1_cxl_release"
SIM_DIR="${PROJECT_ROOT}/relelase/qsys/rv64/sim/vcs"
RTL_DIR="${PROJECT_ROOT}/relelase/qsys/rv64"

# VIP paths
SVT_VERSION="X-2025.06"
CXL_VIP="${DESIGNWARE_HOME}/vip/svt/cxl_subsystem_svt/${SVT_VERSION}"
PCIE_VIP="${DESIGNWARE_HOME}/vip/svt/pcie_svt/${SVT_VERSION}"
COMMON_VIP="${DESIGNWARE_HOME}/vip/svt/common/${SVT_VERSION}"

# Work directory
WORK_DIR="${SIM_DIR}/e2e_vip_work"
LOG_DIR="${SIM_DIR}/e2e_logs"

# Default test
DEFAULT_TEST="cxl_tl_type3_mem_wr_rd"

# ============================================================================
# Available Tests
# ============================================================================

list_tests() {
    echo "============================================"
    echo "Available CXL VIP Tests"
    echo "============================================"
    echo ""
    echo "CXL.io Tests (Control Plane):"
    echo "  cxl_io_random_mem_wr_rd    - Random memory write/read via CXL.io"
    echo "  cxl_io_warm_reset          - Warm reset test"
    echo "  cxl_crt_doe_capabilities   - DOE capabilities test"
    echo ""
    echo "CXL.mem Tests (Data Plane - Type-3):"
    echo "  cxl_tl_type3_mem_wr_rd     - Type-3 memory write/read"
    echo "  cxl_tl_random_mem_wr_rd    - Random TL memory access"
    echo "  cxl_tl_backdoor_mem_wr_rd  - Backdoor memory access"
    echo "  cxl_tl_qos_telemetry_test  - QoS telemetry test"
    echo ""
    echo "CXL.cache Tests (Data Plane - Type-1/2):"
    echo "  cxl_tl_type1_cache_wr_rd   - Type-1 cache write/read"
    echo "  cxl_tl_type2_bi_snp_req    - Type-2 BI snoop request"
    echo ""
    echo "Advanced Tests:"
    echo "  cxl_mem_crc_err_injection  - CRC error injection"
    echo "  cxl_arb_mux_io_cm_l1_entry_exit - L1 power state test"
    echo "  cxl_ide_sanity_test        - IDE security test"
    echo "  cxl_hot_plug               - Hot plug test"
    echo "  cxl_io_tl_type3_gpf        - GPF test"
    echo ""
    echo "Topology Options:"
    echo "  --serial    : Full Stack Serial (default)"
    echo "  --pipe      : Full Stack PIPE"
    echo "  --tl-only   : TL Only (faster simulation)"
    echo "  --tl-dl     : TL+DL"
    echo ""
}

# ============================================================================
# Setup VIP Example
# ============================================================================

setup_vip() {
    echo "============================================"
    echo "Setting up VIP Example Environment"
    echo "============================================"

    mkdir -p ${WORK_DIR}
    mkdir -p ${LOG_DIR}
    cd ${WORK_DIR}

    # Install VIP example if not already done
    if [ ! -d "design_dir/examples/sverilog/cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys" ]; then
        echo "Installing VIP example..."
        mkdir -p design_dir

        ${DESIGNWARE_HOME}/bin/dw_vip_setup \
            -path ./design_dir \
            -e cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys \
            -svtb

        echo "VIP example installed."
    else
        echo "VIP example already installed."
    fi

    # Navigate to example directory
    EXAMPLE_DIR="${WORK_DIR}/design_dir/examples/sverilog/cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys"
    cd ${EXAMPLE_DIR}

    echo "Working directory: ${EXAMPLE_DIR}"
}

# ============================================================================
# Compile
# ============================================================================

do_compile() {
    local TOPOLOGY="${1:-serial}"

    echo "============================================"
    echo "Compiling with topology: ${TOPOLOGY}"
    echo "============================================"

    setup_vip

    # Select compile file based on topology
    case "${TOPOLOGY}" in
        serial)
            COMPILE_FILE="compile_snps_vip_pcie_serial.f"
            ;;
        pipe)
            COMPILE_FILE="compile_snps_vip_pcie_pipe.f"
            ;;
        tl-only)
            COMPILE_FILE="compile_snps_vip_cxl_cache_mem_tl.f"
            ;;
        tl-dl)
            COMPILE_FILE="compile_snps_vip_cxl_cache_mem.f"
            ;;
        *)
            COMPILE_FILE="compile_snps_vip_pcie_serial.f"
            ;;
    esac

    echo "Compile file: ${COMPILE_FILE}"
    echo ""

    # Run compilation via Makefile
    gmake USE_SIMULATOR=vcsvlog compile \
        SVT_CXL_SUBSYSTEM_COMPILE_FILE=${COMPILE_FILE} \
        2>&1 | tee ${LOG_DIR}/compile.log

    echo ""
    echo "Compilation complete. Log: ${LOG_DIR}/compile.log"
}

# ============================================================================
# Run Test
# ============================================================================

do_run() {
    local TEST_NAME="${1:-${DEFAULT_TEST}}"
    local TOPOLOGY="${2:-serial}"
    local DUMP_WAVES="${3:-1}"

    echo "============================================"
    echo "Running Test: ${TEST_NAME}"
    echo "Topology: ${TOPOLOGY}"
    echo "Waveform dump: ${DUMP_WAVES}"
    echo "============================================"

    setup_vip

    # Select compile file
    case "${TOPOLOGY}" in
        serial)
            COMPILE_FILE="compile_snps_vip_pcie_serial.f"
            ;;
        pipe)
            COMPILE_FILE="compile_snps_vip_pcie_pipe.f"
            ;;
        tl-only)
            COMPILE_FILE="compile_snps_vip_cxl_cache_mem_tl.f"
            ;;
        tl-dl)
            COMPILE_FILE="compile_snps_vip_cxl_cache_mem.f"
            ;;
        *)
            COMPILE_FILE="compile_snps_vip_pcie_serial.f"
            ;;
    esac

    # Build additional run options
    RUN_OPTS=""
    if [ "${DUMP_WAVES}" == "1" ]; then
        RUN_OPTS="+UVM_TR_RECORD +UVM_LOG_RECORD +fsdb+all=on"
    fi

    echo "Compile file: ${COMPILE_FILE}"
    echo ""

    # Run test via Makefile
    gmake USE_SIMULATOR=vcsvlog ${TEST_NAME} \
        SVT_CXL_SUBSYSTEM_COMPILE_FILE=${COMPILE_FILE} \
        SIM_RUN_OPTIONS="${RUN_OPTS}" \
        2>&1 | tee ${LOG_DIR}/${TEST_NAME}.log

    echo ""
    echo "============================================"
    echo "Test complete!"
    echo "Log: ${LOG_DIR}/${TEST_NAME}.log"

    # Check for waveform files
    if [ -f "novas.fsdb" ]; then
        mv novas.fsdb ${LOG_DIR}/${TEST_NAME}.fsdb
        echo "Waveform: ${LOG_DIR}/${TEST_NAME}.fsdb"
        echo ""
        echo "To view waveforms:"
        echo "  verdi -ssf ${LOG_DIR}/${TEST_NAME}.fsdb &"
    fi
    echo "============================================"
}

# ============================================================================
# Clean
# ============================================================================

do_clean() {
    echo "============================================"
    echo "Cleaning build artifacts"
    echo "============================================"

    rm -rf ${WORK_DIR}
    rm -rf ${LOG_DIR}
    rm -f ${SIM_DIR}/*.fsdb
    rm -f ${SIM_DIR}/*.vpd
    rm -rf ${SIM_DIR}/novas*

    echo "Clean complete."
}

# ============================================================================
# Main
# ============================================================================

echo ""
echo "============================================"
echo "CXL VIP End-to-End Simulation"
echo "============================================"
echo "DESIGNWARE_HOME: ${DESIGNWARE_HOME}"
echo "VCS_HOME: ${VCS_HOME}"
echo ""

# Parse arguments
TEST_NAME="${DEFAULT_TEST}"
TOPOLOGY="serial"
DUMP_WAVES="1"
ACTION="run"

while [[ $# -gt 0 ]]; do
    case "$1" in
        clean)
            ACTION="clean"
            shift
            ;;
        compile)
            ACTION="compile"
            shift
            ;;
        list)
            list_tests
            exit 0
            ;;
        --serial)
            TOPOLOGY="serial"
            shift
            ;;
        --pipe)
            TOPOLOGY="pipe"
            shift
            ;;
        --tl-only)
            TOPOLOGY="tl-only"
            shift
            ;;
        --tl-dl)
            TOPOLOGY="tl-dl"
            shift
            ;;
        --no-waves)
            DUMP_WAVES="0"
            shift
            ;;
        --help|-h)
            list_tests
            exit 0
            ;;
        *)
            TEST_NAME="$1"
            shift
            ;;
    esac
done

# Execute action
case "${ACTION}" in
    clean)
        do_clean
        ;;
    compile)
        do_compile ${TOPOLOGY}
        ;;
    run)
        do_run ${TEST_NAME} ${TOPOLOGY} ${DUMP_WAVES}
        ;;
esac

echo ""
echo "Done."
