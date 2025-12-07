#!/bin/bash
# VCS Simulation Script for Vortex + CXL Type-2
# Run this script on the VM: autumn@192.168.190.128
#
# Usage: ./run_vcs.sh [compile|run|all|clean]
#        ./run_vcs.sh all          - compile and run
#        ./run_vcs.sh compile      - compile only
#        ./run_vcs.sh run          - run only (requires prior compilation)
#        ./run_vcs.sh clean        - clean build artifacts

# ============================================================================
# Configuration
# ============================================================================

# Project paths (NFS mounted)
PROJECT_ROOT="/mnt/firesim_qts_24_1_cxl_release"
SIM_DIR="${PROJECT_ROOT}/relelase/qsys/rv64/sim/vcs"
RTL_DIR="${PROJECT_ROOT}/relelase/qsys/rv64"
VIP_DIR="${PROJECT_ROOT}/vip/vip"

# VCS installation (adjust for your environment)
export VCS_HOME="${VCS_HOME:-/opt/synopsys/vcs}"
export PATH="${VCS_HOME}/bin:$PATH"

# Synopsys VIP paths
SVT_HOME="${VIP_DIR}/svt"
CXL_VIP="${SVT_HOME}/cxl_subsystem_svt/X-2025.06"
PCIE_VIP="${SVT_HOME}/pcie_svt/X-2025.06"
COMMON_VIP="${SVT_HOME}/common/X-2025.06"

# UVM (typically comes with VCS)
export UVM_HOME="${VCS_HOME}/etc/uvm-1.2"

# Output directory
BUILD_DIR="${SIM_DIR}/build"
LOG_DIR="${SIM_DIR}/logs"

# Simulation parameters
TOP_MODULE="tb_vortex_cxl"
TIMEOUT_NS=1000000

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
    vcs -ID
}

# ============================================================================
# Compile Function
# ============================================================================

do_compile() {
    print_header "Compiling Vortex + CXL Design"

    # Create directories
    mkdir -p ${BUILD_DIR}
    mkdir -p ${LOG_DIR}
    cd ${BUILD_DIR}

    # VCS compile command
    echo "Starting VCS compilation..."

    vcs -full64 -sverilog \
        -timescale=1ps/1ps \
        +libext+.v+.sv+.vh \
        -lca \
        +v2k \
        -debug_access+all \
        +define+SIMULATION \
        +define+SYNTHESIS \
        +incdir+${RTL_DIR}/vortex \
        +incdir+${RTL_DIR} \
        -f ${SIM_DIR}/vortex_cxl.f \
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
    print_header "Running Simulation"

    cd ${BUILD_DIR}

    if [ ! -f simv ]; then
        echo "ERROR: simv not found. Please compile first."
        exit 1
    fi

    echo "Starting simulation..."

    ./simv \
        +vcs+finish+${TIMEOUT_NS} \
        +DUMP_VCD \
        -l ${LOG_DIR}/sim.log \
        2>&1 | tee ${LOG_DIR}/sim_stdout.log

    if [ $? -eq 0 ]; then
        echo ""
        print_header "Simulation COMPLETED"
        echo "Log: ${LOG_DIR}/sim.log"
        echo "Waveform: ${BUILD_DIR}/vortex_cxl.vcd"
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
    print_header "Cleaning Build Artifacts"

    rm -rf ${BUILD_DIR}
    rm -rf ${LOG_DIR}
    rm -f ${SIM_DIR}/*.vcd
    rm -f ${SIM_DIR}/*.fsdb
    rm -f ${SIM_DIR}/csrc
    rm -f ${SIM_DIR}/simv*
    rm -rf ${SIM_DIR}/DVEfiles
    rm -rf ${SIM_DIR}/verdiLog

    echo "Clean complete"
}

# ============================================================================
# Main
# ============================================================================

print_header "Vortex + CXL VCS Simulation"
echo "Project: ${PROJECT_ROOT}"
echo "Sim Dir: ${SIM_DIR}"
echo ""

# Check VCS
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
