#!/bin/bash
# Run VIP example test using dw_vip_setup

# Set environment
export DESIGNWARE_HOME=/mnt/firesim_qts_24_1_cxl_release/vip
export VCS_HOME=/home/edatools/synopsys/vcs/W-2024.09-SP1/
export LM_LICENSE_FILE=27000@eda:27000@localhost.localdomain
export SNPSLMD_LICENSE_FILE=27000@localhost.localdomain
export SNPS_SIM_LICENSE_FILE=27000@localhost.localdomain
export PATH=$VCS_HOME/bin:$PATH

# Create a working directory for the test
TEST_WORK_DIR=/mnt/firesim_qts_24_1_cxl_release/relelase/qsys/rv64/sim/vcs/vip_test_work
mkdir -p $TEST_WORK_DIR
cd $TEST_WORK_DIR

echo "========================================"
echo "Setting up VIP example using dw_vip_setup"
echo "========================================"

# Run dw_vip_setup to install the example
$DESIGNWARE_HOME/bin/dw_vip_setup -path ./ -e cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys -svtb

# Check if setup was successful
if [ -f "examples/sverilog/cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys/Makefile" ]; then
    echo "VIP example setup completed successfully"
    cd examples/sverilog/cxl_subsystem_svt/tb_cxl_subsystem_uvm_basic_sys

    echo "========================================"
    echo "Running VIP test: cxl_io_random_mem_wr_rd"
    echo "========================================"

    # Run a simple test with TL Only topology (minimal dependencies)
    gmake USE_SIMULATOR=vcsvlog cxl_tl_type3_mem_wr_rd SVT_CXL_SUBSYSTEM_COMPILE_FILE=compile_snps_vip_cxl_cache_mem_tl.f
else
    echo "ERROR: dw_vip_setup failed to create Makefile"
    echo "Listing $TEST_WORK_DIR contents:"
    find . -name "Makefile" 2>/dev/null
    exit 1
fi
