#!/bin/bash
# add_cxl_pmp_integration.sh
# Adds PMP integration RTL files to the CXL design Quartus project
# This script updates the QSF file to include the PMP firewall modules

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"

# Paths
PMP_RTL_DIR="$REPO_ROOT/rtl/pmp"
CXL_DESIGN_DIR="$REPO_ROOT/external/intel_rtile_cxl_top_0_ed/hardware_test_design"
QSF_FILE="$CXL_DESIGN_DIR/cxltyp2_ed.qsf"

echo "=============================================="
echo "CXL PMP Integration Setup"
echo "=============================================="
echo ""

# Check if RTL files exist
PMP_FILES=(
    "pmp_checker_pkg.sv"
    "pmp_checker.sv"
    "pmp_csr_export.sv"
    "axi_pmp_firewall.sv"
    "cxl_pmp_top.sv"
    "cxl_pmp_integration.sv"
)

echo "Checking PMP RTL files..."
for file in "${PMP_FILES[@]}"; do
    if [ ! -f "$PMP_RTL_DIR/$file" ]; then
        echo "ERROR: Missing RTL file: $PMP_RTL_DIR/$file"
        exit 1
    fi
    echo "  Found: $file"
done
echo ""

# Check if QSF file exists
if [ ! -f "$QSF_FILE" ]; then
    echo "ERROR: QSF file not found at $QSF_FILE"
    echo "Make sure the Intel CXL IP is installed correctly"
    exit 1
fi

# Check if already added
if grep -q "pmp_checker_pkg.sv" "$QSF_FILE" 2>/dev/null; then
    echo "INFO: PMP RTL files already added to QSF"
    exit 0
fi

# Backup QSF file
echo "Creating backup of QSF file..."
cp "$QSF_FILE" "$QSF_FILE.bak.$(date +%Y%m%d_%H%M%S)"

# Add PMP RTL files to QSF
echo "Adding PMP RTL files to Quartus project..."
cat >> "$QSF_FILE" << EOF

# ============================================================================
# PMP (Physical Memory Protection) Firewall RTL Files
# Added by add_cxl_pmp_integration.sh for CXL TEE support
# ============================================================================
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_RTL_DIR/pmp_checker_pkg.sv
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_RTL_DIR/pmp_checker.sv
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_RTL_DIR/pmp_csr_export.sv
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_RTL_DIR/axi_pmp_firewall.sv
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_RTL_DIR/cxl_pmp_top.sv
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_RTL_DIR/cxl_pmp_integration.sv

EOF

echo ""
echo "=============================================="
echo "PMP Integration Setup Complete!"
echo "=============================================="
echo ""
echo "Added the following RTL files to $QSF_FILE:"
for file in "${PMP_FILES[@]}"; do
    echo "  - $file"
done
echo ""
echo "Next steps:"
echo ""
echo "1. Modify cxltyp2_ed.sv to instantiate the PMP integration module"
echo "   (See $REPO_ROOT/rtl/pmp/README_INTEGRATION.md for details)"
echo ""
echo "2. Connect RocketChip (rv64) AXI-Lite interface to cfg_axil_* ports"
echo ""
echo "3. Run Quartus synthesis:"
echo "   cd $CXL_DESIGN_DIR"
echo "   quartus_sh --flow compile cxltyp2_ed"
echo ""
echo "Backup saved to: $QSF_FILE.bak.*"
echo ""
