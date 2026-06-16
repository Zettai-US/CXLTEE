#!/bin/bash
# Ultra-minimal compilation - just a proof of concept

set -e

export JAVA_HOME=/usr/lib/jvm/java-11-openjdk-amd64
export QUARTUS_ROOTDIR=/opt/intelFPGA_pro/24.2/quartus
export PATH=$QUARTUS_ROOTDIR/bin:$JAVA_HOME/bin:$PATH

echo "============================================================"
echo "Ultra-Minimal CXL RocketChip - Proof of Concept"
echo "Target: Intel Agilex FPGA"
echo "============================================================"
echo ""

# Create QSF
cat > rv64_cxl_ultra.qsf << 'EOF'
set_global_assignment -name FAMILY "Agilex 7"
set_global_assignment -name DEVICE AGIB023R18A1E2VR0
set_global_assignment -name MIN_CORE_JUNCTION_TEMP 0
set_global_assignment -name MAX_CORE_JUNCTION_TEMP 100
set_global_assignment -name TOP_LEVEL_ENTITY rv64_cxl_ultra_minimal
set_global_assignment -name PROJECT_OUTPUT_DIRECTORY output_files
set_global_assignment -name SYSTEMVERILOG_FILE rv64/rv64_cxl_ultra_minimal.sv
set_global_assignment -name OPTIMIZATION_MODE "SUPERIOR PERFORMANCE"
set_global_assignment -name SDC_FILE rv64_cxl_ultra.sdc
EOF

# Create SDC
cat > rv64_cxl_ultra.sdc << 'EOF'
create_clock -name sys_clk -period 5.000 [get_ports {sys_clk}]
set_false_path -from [get_ports {sys_rst_n}]
derive_clock_uncertainty
EOF

echo "Running Quartus compilation..."
quartus_syn rv64_cxl_ultra && \
quartus_fit rv64_cxl_ultra && \
quartus_sta rv64_cxl_ultra && \
quartus_asm rv64_cxl_ultra

echo ""
echo "============================================================"
echo "✓ SUCCESS: Ultra-minimal design compiled"
echo "  Output: output_files/rv64_cxl_ultra.sof"
echo "============================================================"
