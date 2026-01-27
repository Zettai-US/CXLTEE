#!/bin/bash
# run_vip_example.sh
# Run Synopsys CXL VIP example testbench
#
# Usage: ./run_vip_example.sh [test_name]
# Example: ./run_vip_example.sh cxl_tl_type3_mem_wr_rd
#          ./run_vip_example.sh setup    # Setup only, no run

set -e

# Source environment
source $(dirname $0)/setup_vip_env.sh

# Default test
TEST_NAME="${1:-cxl_io_random_mem_wr_rd}"

# Create work directory
WORK_DIR="${SIM_DIR}/vip_example_work"
mkdir -p ${WORK_DIR}
cd ${WORK_DIR}

echo "============================================"
echo "CXL VIP Example: ${TEST_NAME}"
echo "============================================"
echo "Working directory: ${WORK_DIR}"
echo ""

# Install example using dw_vip_setup if not already installed
if [ ! -f "Makefile" ]; then
    echo "Installing VIP example using dw_vip_setup..."
    echo ""

    # Create design_dir for installed example
    DESIGN_DIR="${WORK_DIR}/design_dir"
    mkdir -p ${DESIGN_DIR}

    # Run dw_vip_setup to properly install the example
    ${DESIGNWARE_HOME}/bin/dw_vip_setup \
        -path ${DESIGN_DIR} \
        -e cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys \
        -svtb

    # Move to the installed example directory
    EXAMPLE_DIR="${DESIGN_DIR}/examples/sverilog/cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys"
    if [ -d "${EXAMPLE_DIR}" ]; then
        cd ${EXAMPLE_DIR}
        echo ""
        echo "Example installed at: ${EXAMPLE_DIR}"
    else
        echo "ERROR: Example installation failed"
        exit 1
    fi
else
    echo "Example already installed, using existing setup"
    # Check if we need to cd to design_dir
    if [ -d "design_dir/examples/sverilog/cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys" ]; then
        cd design_dir/examples/sverilog/cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys
    fi
fi

# Setup only mode
if [ "${TEST_NAME}" == "setup" ]; then
    echo ""
    echo "Setup complete. Run a test with:"
    echo "  ./run_vip_example.sh cxl_io_random_mem_wr_rd"
    exit 0
fi

# Run the test using the Makefile
echo ""
echo "============================================"
echo "Running test: ${TEST_NAME}"
echo "============================================"
echo "Compile file: compile_snps_vip_pcie_serial.f (Full Stack Serial topology)"
echo ""

gmake USE_SIMULATOR=vcsvlog ${TEST_NAME} \
    SVT_CXL_SUBSYSTEM_COMPILE_FILE=compile_snps_vip_pcie_serial.f \
    2>&1 | tee ${TEST_NAME}.log

echo ""
echo "============================================"
echo "Test complete. Log: ${TEST_NAME}.log"
echo "============================================"
