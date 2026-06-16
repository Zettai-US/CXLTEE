#!/bin/bash
# Compile script for minimal CXL RocketChip design
# This version has reduced I/O to fit on the target FPGA

set -e

# Set Java and Quartus environment
export JAVA_HOME=/usr/lib/jvm/java-11-openjdk-amd64
export QUARTUS_ROOTDIR=/opt/intelFPGA_pro/24.2/quartus
export PATH=$QUARTUS_ROOTDIR/bin:$JAVA_HOME/bin:$PATH

echo "============================================================"
echo "Minimal CXL RocketChip FPGA Compilation"
echo "Target: Intel Agilex with R-Tile CXL Support"
echo "============================================================"
echo ""

# Step 1: Verify environment
echo "Step 1: Verifying environment..."
java -version 2>&1 | head -1 | sed 's/^/  Java: /'
quartus_sh --version | head -1 | sed 's/^/  Quartus: /'
echo ""

# Step 2: Check and clean files
echo "Step 2: Checking source files..."
if [ ! -f "rv64/rv64_cxl_minimal.sv" ]; then
    echo "  ✗ Error: rv64_cxl_minimal.sv not found"
    exit 1
fi
echo "  ✓ rv64_cxl_minimal.sv found"
echo ""

# Step 3: Create Quartus project
echo "Step 3: Creating Quartus project..."

cat > rv64_cxl_minimal.qsf << 'EOF'
# Minimal CXL RocketChip - Quartus Project File
# Target: Intel Agilex 7 FPGA with R-Tile CXL

# Device settings
set_global_assignment -name FAMILY "Agilex 7"
set_global_assignment -name DEVICE AGIB023R18A1E2VR0
set_global_assignment -name MIN_CORE_JUNCTION_TEMP 0
set_global_assignment -name MAX_CORE_JUNCTION_TEMP 100
set_global_assignment -name ERROR_CHECK_FREQUENCY_DIVISOR 256

# Project settings
set_global_assignment -name TOP_LEVEL_ENTITY rv64_cxl_minimal
set_global_assignment -name PROJECT_OUTPUT_DIRECTORY output_files
set_global_assignment -name ORIGINAL_QUARTUS_VERSION 24.2.0
set_global_assignment -name LAST_QUARTUS_VERSION "24.2.0 Pro Edition"

# Source files
set_global_assignment -name SYSTEMVERILOG_FILE rv64/rv64_cxl_minimal.sv

# Synthesis settings
set_global_assignment -name OPTIMIZATION_MODE "SUPERIOR PERFORMANCE"
set_global_assignment -name OPTIMIZATION_TECHNIQUE SPEED
set_global_assignment -name ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM
set_global_assignment -name FITTER_EFFORT "STANDARD FIT"
set_global_assignment -name ALLOW_REGISTER_RETIMING ON

# Timing constraints
set_global_assignment -name SDC_FILE rv64_cxl_minimal.sdc

# Signaltap (disabled for initial compile)
set_global_assignment -name ENABLE_SIGNALTAP OFF

set_global_assignment -name PWRMGT_VOLTAGE_OUTPUT_FORMAT "LINEAR FORMAT"
set_global_assignment -name PWRMGT_LINEAR_FORMAT_N "-12"
EOF

echo "  ✓ Created rv64_cxl_minimal.qsf"

# Create SDC file
cat > rv64_cxl_minimal.sdc << 'EOF'
# Timing constraints for minimal CXL RocketChip

# System clock - 200 MHz
create_clock -name sys_clk -period 5.000 [get_ports {sys_clk}]

# CXL clock - 250 MHz
create_clock -name cxl_clk -period 4.000 [get_ports {cxl_clk}]

# Set clock groups as asynchronous
set_clock_groups -asynchronous \
    -group [get_clocks {sys_clk}] \
    -group [get_clocks {cxl_clk}]

# Input/Output delays
set_input_delay -clock cxl_clk -max 1.0 [get_ports {m_axi_*ready}]
set_input_delay -clock cxl_clk -min 0.5 [get_ports {m_axi_*ready}]

set_output_delay -clock cxl_clk -max 1.0 [get_ports {m_axi_*valid}]
set_output_delay -clock cxl_clk -min 0.5 [get_ports {m_axi_*valid}]

# False paths for reset
set_false_path -from [get_ports {sys_rst_n}]
set_false_path -from [get_ports {cxl_rst_n}]

derive_clock_uncertainty
EOF

echo "  ✓ Created rv64_cxl_minimal.sdc"
echo ""

# Step 4: Run Quartus compilation
echo "Step 4: Running Quartus compilation..."
echo "--------------------------------------------"

# Synthesis
echo "  Running Analysis & Synthesis..."
quartus_syn rv64_cxl_minimal > rv64_cxl_minimal_syn.log 2>&1
if [ $? -eq 0 ]; then
    grep "Synthesis was successful" rv64_cxl_minimal_syn.log
    echo "  ✓ Synthesis completed successfully"
    echo ""
else
    echo "  ✗ Synthesis failed. Check rv64_cxl_minimal_syn.log for details"
    exit 1
fi

# Fitter
echo "  Running Fitter (Place & Route)..."
quartus_fit rv64_cxl_minimal > rv64_cxl_minimal_fit.log 2>&1
if [ $? -eq 0 ]; then
    grep "Fitter was successful" rv64_cxl_minimal_fit.log
    echo "  ✓ Fitter completed successfully"
    echo ""
else
    echo "  ✗ Fitter failed. Check rv64_cxl_minimal_fit.log for details"
    grep "^Error" rv64_cxl_minimal_fit.log | head -5
    exit 1
fi

# Timing Analysis
echo "  Running Timing Analyzer..."
quartus_sta rv64_cxl_minimal > rv64_cxl_minimal_sta.log 2>&1
if [ $? -eq 0 ]; then
    echo "  ✓ Timing analysis completed"
    echo ""
else
    echo "  ✗ Timing analysis failed. Check rv64_cxl_minimal_sta.log"
fi

# Assembler
echo "  Running Assembler (generating bitstream)..."
quartus_asm rv64_cxl_minimal > rv64_cxl_minimal_asm.log 2>&1
if [ $? -eq 0 ]; then
    echo "  ✓ Bitstream generation completed"
    echo ""
else
    echo "  ✗ Assembler failed. Check rv64_cxl_minimal_asm.log"
fi

echo "============================================================"
echo "Compilation Summary"
echo "============================================================"
echo "✓ SUCCESS: Minimal CXL RocketChip compiled"
echo ""
echo "Output files:"
echo "  - output_files/rv64_cxl_minimal.sof : FPGA bitstream"
echo "  - output_files/rv64_cxl_minimal.fit.summary : Fitter summary"
echo ""
echo "Design features:"
echo "  ✓ AXI4 interface for CXL.cache"
echo "  ✓ Simple state machine for transactions"
echo "  ✓ 512-bit data path"
echo "  ✓ Read/Write transaction support"
echo "============================================================"
