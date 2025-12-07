#!/bin/bash
set -e

FIRESIM_ROOT="/home/shu/src/firesim_qts_24_1_cxl_release"
QSYS_DIR="$FIRESIM_ROOT/relelase/qsys"
QSF_FILE="$QSYS_DIR/rv64_cxl_full.qsf"
QSF_BACKUP="$QSYS_DIR/rv64_cxl_full.qsf.backup_$(date +%Y%m%d_%H%M%S)"

echo "========================================="
echo "Update Quartus Project for Vortex GPU"
echo "========================================="
echo ""

# Backup original QSF
echo "Backing up original QSF file..."
cp "$QSF_FILE" "$QSF_BACKUP"
echo "Backup created: $QSF_BACKUP"

# Add Vortex files to QSF
echo "Adding Vortex RTL files to Quartus project..."
cat >> "$QSF_FILE" << 'EOF'

# ========================================
# Vortex GPU Integration
# Auto-added by update_quartus_for_vortex.sh
# ========================================

# Vortex configuration
set_global_assignment -name VERILOG_MACRO "SYNTHESIS=1"
set_global_assignment -name VERILOG_MACRO "VX_FPGA_TARGET=1"
set_global_assignment -name VERILOG_MACRO "INTEL_FPGA=1"

# Search paths
set_global_assignment -name SEARCH_PATH vortex_config/
set_global_assignment -name SEARCH_PATH vortex_rtl/
set_global_assignment -name SEARCH_PATH vortex_rtl/core/
set_global_assignment -name SEARCH_PATH vortex_rtl/cache/
set_global_assignment -name SEARCH_PATH vortex_rtl/mem/
set_global_assignment -name SEARCH_PATH vortex_rtl/interfaces/

# Include Vortex file list
set_global_assignment -name SOURCE_TCL_SCRIPT_FILE vortex_files.tcl

# Vortex wrapper and integration files
set_global_assignment -name SYSTEMVERILOG_FILE rv64/cxl_memuring_vortex_pkg.sv
set_global_assignment -name SYSTEMVERILOG_FILE rv64/vortex_gpu_wrapper.sv
set_global_assignment -name SYSTEMVERILOG_FILE rv64/vortex_kernel_launcher.sv

# Timing constraints for Vortex
set_global_assignment -name SDC_FILE vortex_timing.sdc

EOF

echo "Vortex files added to QSF."

# Create vortex_files.tcl
echo "Creating Vortex file list (TCL format)..."
cat > "$QSYS_DIR/vortex_files.tcl" << 'EOF'
# Vortex GPU RTL Files
# Auto-generated TCL script

# Configuration
set_global_assignment -name SYSTEMVERILOG_FILE vortex_config/VX_config_firesim.vh

# Package and defines
set_global_assignment -name SYSTEMVERILOG_FILE vortex_rtl/VX_define.vh
set_global_assignment -name SYSTEMVERILOG_FILE vortex_rtl/VX_gpu_pkg.sv

# Check if files exist before adding
if {[file exists vortex_rtl/VX_gpu_top.sv]} {
    set_global_assignment -name SYSTEMVERILOG_FILE vortex_rtl/VX_gpu_top.sv
}

# Core modules (add dynamically)
foreach file [glob -nocomplain vortex_rtl/core/*.sv] {
    set_global_assignment -name SYSTEMVERILOG_FILE $file
}

# Cache modules
foreach file [glob -nocomplain vortex_rtl/cache/*.sv] {
    set_global_assignment -name SYSTEMVERILOG_FILE $file
}

# Memory subsystem
foreach file [glob -nocomplain vortex_rtl/mem/*.sv] {
    set_global_assignment -name SYSTEMVERILOG_FILE $file
}

# Interfaces
foreach file [glob -nocomplain vortex_rtl/interfaces/*.sv] {
    set_global_assignment -name SYSTEMVERILOG_FILE $file
}

puts "Vortex RTL files added to project"
EOF

echo "TCL file list created: vortex_files.tcl"

# Create timing constraints
echo "Creating Vortex timing constraints..."
cat > "$QSYS_DIR/vortex_timing.sdc" << 'EOF'
# Vortex GPU Timing Constraints
# Target: 400 MHz for Vortex GPU core

# Create Vortex clock (if separate from main clock)
# create_clock -name vortex_clk -period 2.5 [get_ports vortex_clk]

# Set false paths between different clock domains
# set_false_path -from [get_clocks cxl_clk] -to [get_clocks vortex_clk]
# set_false_path -from [get_clocks vortex_clk] -to [get_clocks cxl_clk]

# Vortex internal timing
set_max_delay -from [get_registers {*vortex_gpu_wrapper*}] -to [get_registers {*vortex_gpu_wrapper*}] 2.5

# AXI interface timing (relax slightly for crossing)
set_max_delay -from [get_registers {*vortex_gpu_wrapper*m_axi*}] -to [get_ports {*axi*}] 3.0
set_max_delay -from [get_ports {*axi*}] -to [get_registers {*vortex_gpu_wrapper*m_axi*}] 3.0

# CSR interface timing
set_max_delay -from [get_registers {*csr*}] -to [get_registers {*vortex_gpu_wrapper*}] 3.0
set_max_delay -from [get_registers {*vortex_gpu_wrapper*}] -to [get_registers {*csr*}] 3.0

# Multicycle paths for Vortex internal operations
set_multicycle_path -from [get_registers {*vortex_gpu_inst*core*}] -to [get_registers {*vortex_gpu_inst*cache*}] -setup 2
set_multicycle_path -from [get_registers {*vortex_gpu_inst*core*}] -to [get_registers {*vortex_gpu_inst*cache*}] -hold 1

# Set input/output delays for Vortex interfaces
set_input_delay -clock [get_clocks clk] -max 1.0 [get_ports {vortex_*}]
set_input_delay -clock [get_clocks clk] -min 0.5 [get_ports {vortex_*}]
set_output_delay -clock [get_clocks clk] -max 1.0 [get_ports {vortex_*}]
set_output_delay -clock [get_clocks clk] -min 0.5 [get_ports {vortex_*}]

EOF

echo "Timing constraints created: vortex_timing.sdc"

echo ""
echo "========================================="
echo "Quartus Project Updated Successfully!"
echo "========================================="
echo ""
echo "Changes made:"
echo "  1. Backup created: $(basename $QSF_BACKUP)"
echo "  2. Vortex files added to QSF"
echo "  3. TCL script created: vortex_files.tcl"
echo "  4. Timing constraints created: vortex_timing.sdc"
echo ""
echo "Next steps:"
echo "  1. Review changes in QSF file"
echo "  2. Open project in Quartus: quartus rv64_cxl_full.qpf"
echo "  3. Or compile from command line:"
echo "     quartus_sh --flow compile rv64_cxl_full.qpf"
echo ""
