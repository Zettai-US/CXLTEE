#!/bin/bash
# run_vortex_vip.sh
# Compile and run Vortex + CXL with Synopsys VIP
#
# This script integrates the Synopsys CXL VIP with the Vortex GPU design.
# The VIP acts as a CXL Root Complex, our design is the Endpoint.
#
# Usage: ./run_vortex_vip.sh [test_name] [options]
#
# Examples:
#   ./run_vortex_vip.sh                    # Run default test
#   ./run_vortex_vip.sh compile            # Compile only
#   ./run_vortex_vip.sh run                # Run only (after compile)

set -e

# Source environment
SCRIPT_DIR=$(dirname $0)
source ${SCRIPT_DIR}/setup_vip_env.sh

# Parse arguments
ACTION="${1:-all}"

# Create build directory
BUILD_DIR="${SIM_DIR}/vip_build"
mkdir -p ${BUILD_DIR}
cd ${BUILD_DIR}

echo "============================================"
echo "Vortex + CXL with Synopsys VIP"
echo "============================================"
echo "Build directory: ${BUILD_DIR}"
echo ""

# VIP include directories
VIP_INCDIR="\
+incdir+${DESIGNWARE_HOME}/vip/svt/common/latest/sverilog/src \
+incdir+${CXL_SUBSYSTEM_VIP}/sverilog/src \
+incdir+${PCIE_SVT_VIP}/sverilog/src \
+incdir+${CXS_SVT_VIP}/sverilog/src"

# UVM options
UVM_OPTS="-ntb_opts uvm-1.2 +UVM_NO_RELNOTES"

if [ "$ACTION" == "compile" ] || [ "$ACTION" == "all" ]; then
    echo "============================================"
    echo "Compiling..."
    echo "============================================"

    # Note: Full VIP integration requires VIP source files
    # This is a simplified compilation that includes VIP defines

    vcs -full64 -sverilog \
        -timescale=1ps/1ps \
        +libext+.v+.sv+.vh \
        -lca \
        +v2k \
        +define+SIMULATION \
        +define+NDEBUG \
        +define+SVT_CXL_SUBSYSTEM_PCIE_IF_TOPOLOGY \
        +define+SVT_PCIE_TEST_SUITE_EP_IS_DUT \
        ${VIP_INCDIR} \
        +incdir+${RTL_DIR}/vortex \
        +incdir+${RTL_DIR} \
        -f ${SIM_DIR}/vortex_cxl.f \
        -top tb_vortex_cxl \
        -o simv \
        2>&1 | tee compile.log

    if [ $? -eq 0 ]; then
        echo ""
        echo "Compilation successful!"
    else
        echo ""
        echo "Compilation FAILED! Check compile.log"
        exit 1
    fi
fi

if [ "$ACTION" == "run" ] || [ "$ACTION" == "all" ]; then
    echo ""
    echo "============================================"
    echo "Running Simulation..."
    echo "============================================"

    if [ ! -x "simv" ]; then
        echo "ERROR: simv not found. Run compile first."
        exit 1
    fi

    ./simv +vcs+finish+1000000 2>&1 | tee sim.log

    echo ""
    echo "Simulation complete. Check sim.log"
fi

echo ""
echo "============================================"
echo "VIP Integration Notes:"
echo "============================================"
echo ""
echo "For full VIP integration, you need to:"
echo ""
echo "1. Set up VIP example:"
echo "   cd ${CXL_SUBSYSTEM_VIP}/examples/sverilog/tb_cxl_subsystem_uvm_basic_sys"
echo ""
echo "2. Copy and modify the Makefile to include your DUT:"
echo "   - Add Vortex RTL files to compile list"
echo "   - Modify topology file to connect VIP to your DUT"
echo ""
echo "3. Run with VIP:"
echo "   gmake USE_SIMULATOR=vcsvlog <test_name> \\"
echo "       SVT_CXL_SUBSYSTEM_COMPILE_FILE=compile_snps_vip_pcie_serial.f"
echo ""
echo "4. Available tests:"
echo "   - cxl_io_random_mem_wr_rd    (CXL.io random traffic)"
echo "   - cxl_tl_type3_mem_wr_rd     (CXL Type-3 memory)"
echo "   - cxl_tl_type2_bi_snp_req    (CXL Type-2 snoop)"
echo "   - cxl_ide_sanity_test        (IDE security)"
echo ""
echo "5. VIP documentation:"
echo "   ${CXL_SUBSYSTEM_VIP}/doc/"
echo ""
echo "============================================"
