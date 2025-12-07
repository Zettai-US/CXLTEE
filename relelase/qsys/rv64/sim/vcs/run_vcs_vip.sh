#!/bin/bash
# VCS Simulation Script with Synopsys CXL VIP
# Run this script on the VM: autumn@192.168.190.128
#
# This script uses the Synopsys CXL VIP for protocol verification
#
# Usage: ./run_vcs_vip.sh [compile|run|all|clean]

# ============================================================================
# Configuration
# ============================================================================

# Project paths (NFS mounted)
PROJECT_ROOT="/mnt/firesim_qts_24_1_cxl_release"
SIM_DIR="${PROJECT_ROOT}/relelase/qsys/rv64/sim/vcs"
RTL_DIR="${PROJECT_ROOT}/relelase/qsys/rv64"
VIP_DIR="${PROJECT_ROOT}/vip/vip"

# VCS installation
export VCS_HOME="${VCS_HOME:-/opt/synopsys/vcs}"
export PATH="${VCS_HOME}/bin:$PATH"
export VERDI_HOME="${VERDI_HOME:-/opt/synopsys/verdi}"

# Synopsys VIP paths
SVT_HOME="${VIP_DIR}/svt"
CXL_VIP="${SVT_HOME}/cxl_subsystem_svt/X-2025.06"
PCIE_VIP="${SVT_HOME}/pcie_svt/X-2025.06"
CXS_VIP="${SVT_HOME}/cxs_svt/X-2025.06"
COMMON_VIP="${SVT_HOME}/common/X-2025.06"

# Set designware variable for VIP
export DESIGNWARE_HOME="${VIP_DIR}"

# UVM
export UVM_HOME="${VCS_HOME}/etc/uvm-1.2"

# Output directory
BUILD_DIR="${SIM_DIR}/build_vip"
LOG_DIR="${SIM_DIR}/logs_vip"

# Simulation parameters
TOP_MODULE="tb_vortex_cxl"
TIMEOUT_NS=10000000

# ============================================================================
# Helper Functions
# ============================================================================

print_header() {
    echo "============================================"
    echo "$1"
    echo "============================================"
}

check_vcs() {
    if ! command -v vcs &> /dev/null; then
        echo "ERROR: VCS not found in PATH"
        echo "Please set VCS_HOME and ensure VCS is installed"
        exit 1
    fi
    echo "VCS found: $(which vcs)"
}

# ============================================================================
# Compile Function with VIP
# ============================================================================

do_compile() {
    print_header "Compiling Vortex + CXL with VIP"

    # Create directories
    mkdir -p ${BUILD_DIR}
    mkdir -p ${LOG_DIR}
    cd ${BUILD_DIR}

    echo "VIP Directory: ${VIP_DIR}"
    echo "CXL VIP: ${CXL_VIP}"

    # VCS compile command with VIP
    vcs -full64 -sverilog \
        -timescale=1ps/1ps \
        +libext+.v+.sv+.vh \
        -lca \
        +v2k \
        -debug_access+all \
        -kdb \
        \
        +define+SIMULATION \
        +define+SYNTHESIS \
        +define+UVM_NO_DEPRECATED \
        +define+UVM_OBJECT_MUST_HAVE_CONSTRUCTOR \
        +define+UVM_PACKER_MAX_BYTES=1500000 \
        +define+UVM_DISABLE_AUTO_ITEM_RECORDING \
        \
        +incdir+${RTL_DIR}/vortex \
        +incdir+${RTL_DIR} \
        +incdir+${UVM_HOME}/src \
        +incdir+${COMMON_VIP}/src/sverilog/vcs \
        +incdir+${CXL_VIP}/src/sverilog/vcs \
        +incdir+${PCIE_VIP}/src/sverilog/vcs \
        \
        -y ${COMMON_VIP}/src/sverilog/vcs \
        -y ${CXL_VIP}/src/sverilog/vcs \
        -y ${PCIE_VIP}/src/sverilog/vcs \
        \
        ${UVM_HOME}/src/uvm.sv \
        ${COMMON_VIP}/src/sverilog/vcs/svt.sv \
        \
        -f ${SIM_DIR}/vortex_cxl.f \
        \
        -top ${TOP_MODULE} \
        -o simv \
        -l ${LOG_DIR}/compile.log \
        2>&1 | tee ${LOG_DIR}/compile_stdout.log

    if [ $? -eq 0 ]; then
        echo ""
        print_header "Compilation SUCCESSFUL"
        echo "Executable: ${BUILD_DIR}/simv"
    else
        echo ""
        print_header "Compilation FAILED"
        echo "Check log: ${LOG_DIR}/compile.log"
        exit 1
    fi
}

# ============================================================================
# Run Function
# ============================================================================

do_run() {
    print_header "Running VIP Simulation"

    cd ${BUILD_DIR}

    if [ ! -f simv ]; then
        echo "ERROR: simv not found. Please compile first."
        exit 1
    fi

    echo "Starting simulation..."

    ./simv \
        +UVM_TESTNAME=base_test \
        +UVM_VERBOSITY=UVM_MEDIUM \
        +vcs+finish+${TIMEOUT_NS} \
        +DUMP_FSDB \
        -l ${LOG_DIR}/sim.log \
        2>&1 | tee ${LOG_DIR}/sim_stdout.log

    if [ $? -eq 0 ]; then
        echo ""
        print_header "Simulation COMPLETED"
        echo "Log: ${LOG_DIR}/sim.log"
    else
        echo ""
        print_header "Simulation FAILED"
        exit 1
    fi
}

# ============================================================================
# Clean Function
# ============================================================================

do_clean() {
    print_header "Cleaning VIP Build Artifacts"

    rm -rf ${BUILD_DIR}
    rm -rf ${LOG_DIR}
    rm -f ${SIM_DIR}/*.fsdb
    rm -rf ${SIM_DIR}/novas*

    echo "Clean complete"
}

# ============================================================================
# Main
# ============================================================================

print_header "Vortex + CXL VCS Simulation with VIP"
echo "Project: ${PROJECT_ROOT}"
echo "VIP Dir: ${VIP_DIR}"
echo ""

check_vcs

case "${1:-all}" in
    compile)
        do_compile
        ;;
    run)
        do_run
        ;;
    all)
        do_compile
        do_run
        ;;
    clean)
        do_clean
        ;;
    *)
        echo "Usage: $0 [compile|run|all|clean]"
        exit 1
        ;;
esac

echo ""
echo "Done."
