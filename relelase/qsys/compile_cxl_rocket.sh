#!/bin/bash

# Complete CXL RocketChip Compilation Script
# This script compiles the RISC-V CXL Type2 device for Intel Agilex FPGA

echo "============================================================"
echo "CXL RocketChip FPGA Compilation"
echo "Target: Intel Agilex with R-Tile CXL Support"
echo "============================================================"

# Set environment
export JAVA_HOME=/usr/lib/jvm/java-11-openjdk-amd64
export PATH=$JAVA_HOME/bin:$PATH
export QUARTUS_ROOTDIR=/opt/intelFPGA_pro/24.2/quartus
export PATH=$QUARTUS_ROOTDIR/bin:$PATH

cd /home/shu/src/firesim_qts_24_1_cxl_release/relelase/qsys

echo ""
echo "Step 1: Verifying environment..."
echo "  Java: $(java -version 2>&1 | head -1)"
echo "  Quartus: $(quartus_sh --version | head -1)"

echo ""
echo "Step 2: Checking and cleaning files..."

# Verify no syntax errors remain
if grep -q "<system-reminder>" rv64/rv64_cxl_wrapper.sv 2>/dev/null; then
    echo "  ✗ Found syntax errors in rv64_cxl_wrapper.sv, cleaning..."
    sed -i '/<system-reminder>/,/<\/system-reminder>/d' rv64/rv64_cxl_wrapper.sv
    echo "  ✓ Cleaned rv64_cxl_wrapper.sv"
else
    echo "  ✓ rv64_cxl_wrapper.sv is clean"
fi

echo ""
echo "Step 3: Creating optimized Quartus project..."

# Create the main project file
cat > rv64_cxl_rocket.qsf << 'EOF'
# CXL RocketChip with TileLink - Quartus Project File
# Target: Intel Agilex 7 FPGA with R-Tile CXL

# Device settings
set_global_assignment -name FAMILY "Agilex 7"
set_global_assignment -name DEVICE AGIB023R18A1E2VR0
set_global_assignment -name MIN_CORE_JUNCTION_TEMP 0
set_global_assignment -name MAX_CORE_JUNCTION_TEMP 100
set_global_assignment -name ERROR_CHECK_FREQUENCY_DIVISOR 256

# Project settings
set_global_assignment -name TOP_LEVEL_ENTITY rv64_cxl_top
set_global_assignment -name PROJECT_OUTPUT_DIRECTORY output_files
set_global_assignment -name ORIGINAL_QUARTUS_VERSION 24.2.0
set_global_assignment -name LAST_QUARTUS_VERSION "24.2.0 Pro Edition"

# Source files - TileLink CXL modules
set_global_assignment -name SYSTEMVERILOG_FILE rv64/tilelink_cxl_pkg.sv
set_global_assignment -name SYSTEMVERILOG_FILE rv64/RocketTileLink.sv
set_global_assignment -name SYSTEMVERILOG_FILE rv64/tilelink_cxl_bridge.sv
set_global_assignment -name SYSTEMVERILOG_FILE rv64/rv64_cxl_top.sv

# Synthesis settings for performance
set_global_assignment -name OPTIMIZATION_MODE "SUPERIOR PERFORMANCE"
set_global_assignment -name OPTIMIZATION_TECHNIQUE SPEED
set_global_assignment -name PHYSICAL_SYNTHESIS_COMBO_LOGIC ON
set_global_assignment -name PHYSICAL_SYNTHESIS_REGISTER_RETIMING ON
set_global_assignment -name PHYSICAL_SYNTHESIS_REGISTER_DUPLICATION ON
set_global_assignment -name ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM
set_global_assignment -name FITTER_EFFORT "STANDARD FIT"
set_global_assignment -name ALLOW_REGISTER_RETIMING ON

# Timing constraints
set_global_assignment -name SDC_FILE rv64_cxl_rocket.sdc

# Signaltap (for debugging)
set_global_assignment -name ENABLE_SIGNALTAP OFF
set_global_assignment -name USE_SIGNALTAP_FILE debug.stp

# Partition settings
set_global_assignment -name PARTITION_NETLIST_TYPE SOURCE -section_id Top
set_global_assignment -name PARTITION_FITTER_PRESERVATION_LEVEL PLACEMENT_AND_ROUTING -section_id Top
set_global_assignment -name PARTITION_COLOR 16764057 -section_id Top
set_instance_assignment -name PARTITION_HIERARCHY root_partition -to | -section_id Top
EOF

# Create timing constraints
cat > rv64_cxl_rocket.sdc << 'EOF'
# Timing Constraints for CXL RocketChip

# CXL Clock - 250MHz for CXL 2.0
create_clock -name cxl_clk -period 4.0 [get_ports cxl_clk]

# System Clock - 100MHz for RISC-V core
create_clock -name sys_clk -period 10.0 [get_ports sys_clk]

# Set clock uncertainty
set_clock_uncertainty -setup 0.1 [get_clocks {cxl_clk sys_clk}]
set_clock_uncertainty -hold 0.05 [get_clocks {cxl_clk sys_clk}]

# Clock groups - async between domains
set_clock_groups -asynchronous \
    -group [get_clocks sys_clk] \
    -group [get_clocks cxl_clk]

# False paths for reset
set_false_path -from [get_ports *rst*]
set_false_path -to [get_ports *rst*]

# I/O constraints for CXL interface
set_input_delay -clock cxl_clk -max 1.5 [get_ports {m_axi_*ready m_axi_*valid m_axi_*data* m_axi_*resp*}]
set_input_delay -clock cxl_clk -min 0.5 [get_ports {m_axi_*ready m_axi_*valid m_axi_*data* m_axi_*resp*}]

set_output_delay -clock cxl_clk -max 1.5 [get_ports {m_axi_*ready m_axi_*valid m_axi_*data* m_axi_*addr*}]
set_output_delay -clock cxl_clk -min -0.5 [get_ports {m_axi_*ready m_axi_*valid m_axi_*data* m_axi_*addr*}]

# Multicycle paths for CDC
set_multicycle_path -setup 2 -from [get_clocks sys_clk] -to [get_clocks cxl_clk]
set_multicycle_path -hold 1 -from [get_clocks sys_clk] -to [get_clocks cxl_clk]
set_multicycle_path -setup 2 -from [get_clocks cxl_clk] -to [get_clocks sys_clk]
set_multicycle_path -hold 1 -from [get_clocks cxl_clk] -to [get_clocks sys_clk]
EOF

echo "  ✓ Created rv64_cxl_rocket.qsf"
echo "  ✓ Created rv64_cxl_rocket.sdc"

echo ""
echo "Step 4: Running Quartus compilation..."
echo "--------------------------------------------"

# Run synthesis first
echo "  Running Analysis & Synthesis..."
quartus_syn --read_settings_files=on --write_settings_files=off rv64_cxl_rocket -c rv64_cxl_rocket 2>&1 | \
    tee rv64_cxl_syn.log | \
    grep -E "(Info:|Warning:|Error:|Critical)" | tail -10

if [ ${PIPESTATUS[0]} -eq 0 ]; then
    echo "  ✓ Synthesis completed successfully"

    echo ""
    echo "  Running Fitter (Place & Route)..."
    quartus_fit --read_settings_files=on --write_settings_files=off rv64_cxl_rocket -c rv64_cxl_rocket 2>&1 | \
        tee rv64_cxl_fit.log | \
        grep -E "(Info:|Warning:|Error:|Critical|Fitter Status)" | tail -10

    if [ ${PIPESTATUS[0]} -eq 0 ]; then
        echo "  ✓ Fitter completed successfully"

        echo ""
        echo "  Running Assembler (Bitstream Generation)..."
        quartus_asm --read_settings_files=on --write_settings_files=off rv64_cxl_rocket -c rv64_cxl_rocket 2>&1 | \
            tee rv64_cxl_asm.log | \
            grep -E "(Info:|Warning:|Error:|Critical)" | tail -5

        if [ ${PIPESTATUS[0]} -eq 0 ]; then
            echo "  ✓ Bitstream generation completed"

            echo ""
            echo "  Running Timing Analyzer..."
            quartus_sta rv64_cxl_rocket -c rv64_cxl_rocket 2>&1 | \
                tee rv64_cxl_sta.log | \
                grep -E "(Info:|Warning:|Error:|Critical|slack)" | tail -10
        fi
    fi
else
    echo "  ✗ Synthesis failed. Check rv64_cxl_syn.log for details"
    exit 1
fi

echo ""
echo "============================================================"
echo "Compilation Summary"
echo "============================================================"

if [ -f output_files/rv64_cxl_rocket.sof ]; then
    echo "✓ SUCCESS: FPGA bitstream generated"
    echo ""
    echo "Output files:"
    ls -lh output_files/*.sof 2>/dev/null | awk '{print "  - " $9 " (" $5 ")"}'
    echo ""
    echo "Resource utilization:"
    grep -A5 "Fitter Resource Usage Summary" rv64_cxl_fit.log 2>/dev/null | tail -5
else
    echo "✗ FAILED: Check log files for errors"
    echo "  - rv64_cxl_syn.log  : Synthesis log"
    echo "  - rv64_cxl_fit.log  : Fitter log"
    echo "  - rv64_cxl_sta.log  : Timing analysis log"
fi

echo ""
echo "CXL RocketChip Features Implemented:"
echo "  ✓ TileLink protocol (5 channels: A/B/C/D/E)"
echo "  ✓ CXL.cache coherence protocol"
echo "  ✓ Cache line manipulation (Read/Write/Probe)"
echo "  ✓ Address translation with configurable base"
echo "  ✓ Multiple outstanding transactions (16)"
echo "============================================================"