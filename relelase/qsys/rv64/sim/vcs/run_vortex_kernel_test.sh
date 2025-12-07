#!/bin/bash
#===============================================================================
# run_vortex_kernel_test.sh
# VCS simulation script for Vortex GPU + CXL Type-2 with UVM/VIP test
#
# Usage:
#   ./run_vortex_kernel_test.sh [TEST_NAME] [KERNEL_FILE]
#
# Examples:
#   ./run_vortex_kernel_test.sh vortex_basic_kernel_test
#   ./run_vortex_kernel_test.sh vortex_sgemm_test
#   ./run_vortex_kernel_test.sh vortex_regression_test
#   ./run_vortex_kernel_test.sh vortex_basic_kernel_test /path/to/custom/kernel.vxbin
#===============================================================================

set -e

# Script directory
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd "$SCRIPT_DIR/../../../.." && pwd)"

# Default test and kernel
TEST_NAME="${1:-vortex_basic_kernel_test}"
KERNEL_FILE="${2:-/root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin}"

# Synopsys environment
export VCS_HOME="${VCS_HOME:-/tools/synopsys/vcs/S-2021.09-SP2-5}"
export VERDI_HOME="${VERDI_HOME:-/tools/synopsys/verdi/S-2021.09-SP2-5}"
export DESIGNWARE_HOME="${DESIGNWARE_HOME:-/tools/synopsys/vip/W-2024.09}"

# CXL VIP path
CXL_VIP_HOME="${DESIGNWARE_HOME}/vip/svt/cxl_subsystem_svt/latest"

# IA-780i Golden Top (for pin assignments)
IA780I_TOP="${PROJECT_DIR}/ia780i_golden_top/ia780i_golden_top"

echo "=============================================="
echo "Vortex GPU + CXL Type-2 UVM/VIP Test"
echo "=============================================="
echo "Test:        ${TEST_NAME}"
echo "Kernel:      ${KERNEL_FILE}"
echo "VCS_HOME:    ${VCS_HOME}"
echo "VIP_HOME:    ${CXL_VIP_HOME}"
echo "=============================================="

# Check if VCS is available
if [ ! -d "$VCS_HOME" ]; then
    echo "WARNING: VCS_HOME not found at $VCS_HOME"
    echo "Running in standalone mode without VIP"
    STANDALONE_MODE=1
else
    STANDALONE_MODE=0
fi

# Check if kernel file exists
if [ ! -f "$KERNEL_FILE" ]; then
    echo "ERROR: Kernel file not found: $KERNEL_FILE"
    exit 1
fi

# Create work directory
WORK_DIR="${SCRIPT_DIR}/work_${TEST_NAME}_$(date +%Y%m%d_%H%M%S)"
mkdir -p "$WORK_DIR"
cd "$WORK_DIR"

echo "Work directory: $WORK_DIR"

# Create file list for UVM test
cat > vortex_uvm_test.f << 'EOF'
// UVM Test Files
+incdir+../uvm
../uvm/vortex_cxl_uvm_pkg.sv
../uvm/vortex_kernel_load_seq.sv
../uvm/vortex_cxl_env.sv
../uvm/vortex_cxl_tests.sv
EOF

if [ "$STANDALONE_MODE" -eq 0 ]; then
    # Full VIP mode
    echo "Compiling with Synopsys CXL VIP..."

    # Create compile command
    cat > compile.sh << EOFSH
#!/bin/bash
set -e

# Add VCS to path
export PATH=\${VCS_HOME}/bin:\${VERDI_HOME}/bin:\$PATH
export LD_LIBRARY_PATH=\${VCS_HOME}/linux64/lib:\${VERDI_HOME}/share/PLI/lib/linux64:\$LD_LIBRARY_PATH

# Compile with VCS
vcs -full64 -sverilog -timescale=1ps/1ps \\
    +define+SNPS_CXL_VIP \\
    +define+UVM_NO_DEPRECATED \\
    +define+UVM_OBJECT_MUST_HAVE_CONSTRUCTOR \\
    -ntb_opts uvm-1.2 \\
    +incdir+\${DESIGNWARE_HOME}/vip/svt/common/latest/sverilog/src \\
    +incdir+\${CXL_VIP_HOME}/sverilog/src \\
    +incdir+\${CXL_VIP_HOME}/sverilog/include \\
    -f \${CXL_VIP_HOME}/sverilog/src/svt_cxl_subsystem.f \\
    -f ../vortex_cxl_vip.f \\
    -f vortex_uvm_test.f \\
    ../tb_vortex_cxl_vip.sv \\
    -l compile.log \\
    -o simv \\
    -debug_access+all \\
    +vcs+lic+wait \\
    -assert enable_diag \\
    +error+100

echo "Compilation complete"
EOFSH
    chmod +x compile.sh

    # Create run command
    cat > run.sh << EOFSH
#!/bin/bash
set -e

export PATH=\${VCS_HOME}/bin:\${VERDI_HOME}/bin:\$PATH
export LD_LIBRARY_PATH=\${VCS_HOME}/linux64/lib:\${VERDI_HOME}/share/PLI/lib/linux64:\$LD_LIBRARY_PATH

./simv \\
    +UVM_TESTNAME=${TEST_NAME} \\
    +KERNEL=${KERNEL_FILE} \\
    +TIMEOUT=100000000 \\
    +UVM_VERBOSITY=UVM_MEDIUM \\
    +fsdb+all=on \\
    +fsdb+struct=on \\
    -l sim.log \\
    \$@

echo "Simulation complete"
EOFSH
    chmod +x run.sh

else
    # Standalone mode (no VIP)
    echo "Running in standalone mode..."

    # Create simple standalone testbench
    cat > tb_standalone.sv << 'EOF'
// Standalone testbench for UVM test development

`timescale 1ps/1ps

module tb_standalone;
    import uvm_pkg::*;
    `include "uvm_macros.svh"

    import vortex_cxl_uvm_pkg::*;

    // Include test files
    `include "../uvm/vortex_kernel_load_seq.sv"
    `include "../uvm/vortex_cxl_env.sv"
    `include "../uvm/vortex_cxl_tests.sv"

    initial begin
        run_test();
    end
endmodule
EOF

    cat > compile_standalone.sh << EOFSH
#!/bin/bash
echo "Compiling standalone UVM test..."

# This requires a basic UVM library
# For testing, you can use Verilator or commercial simulator

# Example with VCS (if available without VIP):
# vcs -full64 -sverilog -timescale=1ps/1ps \\
#     -ntb_opts uvm-1.2 \\
#     ../uvm/vortex_cxl_uvm_pkg.sv \\
#     tb_standalone.sv \\
#     -l compile.log -o simv

echo "Standalone compilation requires UVM library"
echo "Please configure your simulator environment"
EOFSH
    chmod +x compile_standalone.sh
fi

# Create analysis script
cat > analyze_results.sh << 'EOF'
#!/bin/bash
# Analyze simulation results

LOG_FILE="${1:-sim.log}"

echo "=============================================="
echo "Simulation Results Analysis"
echo "=============================================="

if [ -f "$LOG_FILE" ]; then
    echo ""
    echo "=== Test Summary ==="
    grep -E "(PASSED|FAILED|ERROR|UVM_ERROR|UVM_FATAL)" "$LOG_FILE" | tail -20

    echo ""
    echo "=== Transaction Counts ==="
    grep -E "(M2S_Req|M2S_Rwd|S2M_NDR|S2M_DRS)" "$LOG_FILE" | tail -10

    echo ""
    echo "=== Kernel Statistics ==="
    grep -E "(Cycles|Instructions|IPC)" "$LOG_FILE" | tail -5

    echo ""
    echo "=== Errors ==="
    ERROR_COUNT=$(grep -c "UVM_ERROR\|UVM_FATAL" "$LOG_FILE" 2>/dev/null || echo "0")
    echo "Total errors: $ERROR_COUNT"
else
    echo "Log file not found: $LOG_FILE"
fi
EOF
chmod +x analyze_results.sh

# Create Makefile for convenience
cat > Makefile << EOF
# Makefile for Vortex CXL UVM Test

TEST ?= vortex_basic_kernel_test
KERNEL ?= /root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin

.PHONY: all compile run clean analyze

all: compile run analyze

compile:
	@echo "Compiling..."
	@./compile.sh

run:
	@echo "Running test: \$(TEST)"
	@./run.sh +UVM_TESTNAME=\$(TEST) +KERNEL=\$(KERNEL)

analyze:
	@./analyze_results.sh sim.log

clean:
	rm -rf simv simv.daidir csrc ucli.key *.log *.fsdb verdiLog

# Quick test targets
test-basic:
	\$(MAKE) TEST=vortex_basic_kernel_test KERNEL=/root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin run

test-sgemm:
	\$(MAKE) TEST=vortex_sgemm_test KERNEL=/root/CXLMemUring/vortex/tests/regression/sgemm/kernel.vxbin run

test-conv3:
	\$(MAKE) TEST=vortex_conv3_test KERNEL=/root/CXLMemUring/vortex/tests/regression/conv3/kernel.vxbin run

test-regression:
	\$(MAKE) TEST=vortex_regression_test run
EOF

echo ""
echo "=============================================="
echo "Setup Complete!"
echo "=============================================="
echo ""
echo "Work directory: $WORK_DIR"
echo ""
if [ "$STANDALONE_MODE" -eq 0 ]; then
    echo "To run the test:"
    echo "  cd $WORK_DIR"
    echo "  make compile"
    echo "  make run"
    echo ""
    echo "Or run specific tests:"
    echo "  make test-basic"
    echo "  make test-sgemm"
    echo "  make test-regression"
else
    echo "Standalone mode - VCS/VIP not found"
    echo "Please configure your simulator environment"
fi
echo ""
echo "Available test names:"
echo "  vortex_basic_kernel_test  - Basic kernel load and execute"
echo "  vortex_sgemm_test         - SGEMM matrix multiplication"
echo "  vortex_conv3_test         - 3x3 convolution"
echo "  vortex_mstress_test       - Memory stress test"
echo "  vortex_diverge_test       - Divergent execution"
echo "  vortex_regression_test    - Run all regression tests"
echo ""
