#!/bin/bash
# Complete Vortex GPU Integration Script
# This script runs all steps needed to integrate Vortex into FireSim

set -e  # Exit on error

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
FIRESIM_ROOT="$(dirname "$SCRIPT_DIR")"

echo "=============================================="
echo "  Vortex GPU Complete Integration"
echo "  FireSim CXL Type-2 Project"
echo "=============================================="
echo ""
echo "FireSim Root: $FIRESIM_ROOT"
echo "Script Directory: $SCRIPT_DIR"
echo ""

# Color codes for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Function to print status
print_status() {
    echo -e "${GREEN}[✓]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[!]${NC} $1"
}

print_error() {
    echo -e "${RED}[✗]${NC} $1"
}

# Function to check if command succeeded
check_status() {
    if [ $? -eq 0 ]; then
        print_status "$1"
    else
        print_error "$1 failed!"
        exit 1
    fi
}

# ============================================
# Step 1: Check Prerequisites
# ============================================

echo "Step 1: Checking prerequisites..."
echo ""

# Check for Quartus
if command -v quartus_sh &> /dev/null; then
    QUARTUS_VERSION=$(quartus_sh --version | head -1)
    print_status "Quartus found: $QUARTUS_VERSION"
else
    print_error "Quartus not found in PATH!"
    echo "Please install Intel Quartus Prime Pro 24.1"
    exit 1
fi

# Check for git
if command -v git &> /dev/null; then
    print_status "Git found"
else
    print_error "Git not found!"
    exit 1
fi

# Check for rsync
if command -v rsync &> /dev/null; then
    print_status "Rsync found"
else
    print_warning "Rsync not found, will use cp instead"
fi

echo ""

# ============================================
# Step 2: Integrate Vortex RTL
# ============================================

echo "Step 2: Integrating Vortex RTL files..."
echo ""

if [ ! -f "$SCRIPT_DIR/integrate_vortex.sh" ]; then
    print_error "integrate_vortex.sh not found!"
    exit 1
fi

bash "$SCRIPT_DIR/integrate_vortex.sh"
check_status "Vortex RTL integration"

echo ""

# ============================================
# Step 3: Verify RTL Files
# ============================================

echo "Step 3: Verifying RTL files..."
echo ""

VORTEX_RTL_DIR="$FIRESIM_ROOT/relelase/qsys/vortex_rtl"
ESSENTIAL_FILES=(
    "VX_gpu_top.sv"
    "VX_gpu_pkg.sv"
    "VX_define.vh"
)

MISSING_COUNT=0
for file in "${ESSENTIAL_FILES[@]}"; do
    if [ -f "$VORTEX_RTL_DIR/$file" ]; then
        print_status "Found: $file"
    else
        print_error "Missing: $file"
        MISSING_COUNT=$((MISSING_COUNT + 1))
    fi
done

if [ $MISSING_COUNT -gt 0 ]; then
    print_error "$MISSING_COUNT essential files missing!"
    exit 1
fi

print_status "All essential files verified"
echo ""

# ============================================
# Step 4: Update Quartus Project
# ============================================

echo "Step 4: Updating Quartus project..."
echo ""

if [ ! -f "$SCRIPT_DIR/update_quartus_for_vortex.sh" ]; then
    print_error "update_quartus_for_vortex.sh not found!"
    exit 1
fi

bash "$SCRIPT_DIR/update_quartus_for_vortex.sh"
check_status "Quartus project update"

echo ""

# ============================================
# Step 5: Verify Project Files
# ============================================

echo "Step 5: Verifying project files..."
echo ""

QSF_FILE="$FIRESIM_ROOT/relelase/qsys/rv64_cxl_full.qsf"
if grep -q "Vortex GPU Integration" "$QSF_FILE"; then
    print_status "QSF file contains Vortex integration"
else
    print_warning "QSF file may not be updated correctly"
fi

if [ -f "$FIRESIM_ROOT/relelase/qsys/vortex_files.tcl" ]; then
    print_status "vortex_files.tcl created"
else
    print_warning "vortex_files.tcl not found"
fi

if [ -f "$FIRESIM_ROOT/relelase/qsys/vortex_timing.sdc" ]; then
    print_status "vortex_timing.sdc created"
else
    print_warning "vortex_timing.sdc not found"
fi

echo ""

# ============================================
# Step 6: Run Analysis & Elaboration
# ============================================

echo "Step 6: Running Quartus Analysis & Elaboration..."
echo ""
echo "This will take 5-10 minutes..."
echo ""

cd "$FIRESIM_ROOT/relelase/qsys"

if quartus_sh --flow compile rv64_cxl_full --analysis_and_elaboration; then
    print_status "Analysis & Elaboration passed"

    # Check for errors in report
    if [ -f "output_files/rv64_cxl_full.map.rpt" ]; then
        ERROR_COUNT=$(grep -c "Error" output_files/rv64_cxl_full.map.rpt || true)
        WARNING_COUNT=$(grep -c "Warning" output_files/rv64_cxl_full.map.rpt || true)

        echo ""
        echo "Report Summary:"
        echo "  Errors: $ERROR_COUNT"
        echo "  Warnings: $WARNING_COUNT"

        if [ $ERROR_COUNT -gt 0 ]; then
            print_error "Compilation has errors!"
            echo "Check report: output_files/rv64_cxl_full.map.rpt"
            exit 1
        fi

        if [ $WARNING_COUNT -gt 50 ]; then
            print_warning "Many warnings detected ($WARNING_COUNT)"
            echo "Review warnings in: output_files/rv64_cxl_full.map.rpt"
        fi
    fi
else
    print_error "Analysis & Elaboration failed!"
    echo ""
    echo "Check the following:"
    echo "  1. Vortex RTL files are in correct locations"
    echo "  2. Search paths are set correctly in QSF"
    echo "  3. All required files are present"
    echo ""
    echo "Review log: output_files/rv64_cxl_full.map.rpt"
    exit 1
fi

echo ""

# ============================================
# Step 7: Generate Summary Report
# ============================================

echo "Step 7: Generating summary report..."
echo ""

REPORT_FILE="$FIRESIM_ROOT/vortex_integration_report.txt"

cat > "$REPORT_FILE" << EOF
========================================
Vortex GPU Integration Report
========================================
Date: $(date)
FireSim Root: $FIRESIM_ROOT

Status: Analysis & Elaboration PASSED

Files Integrated:
  - Vortex RTL: $(find $VORTEX_RTL_DIR -name "*.sv" -o -name "*.v" | wc -l) files
  - Configuration: vortex_config/VX_config_firesim.vh
  - Wrapper: rv64/vortex_gpu_wrapper.sv
  - Launcher: rv64/vortex_kernel_launcher.sv

Quartus Project:
  - Project: rv64_cxl_full.qpf
  - QSF updated with Vortex files
  - TCL script: vortex_files.tcl
  - Timing constraints: vortex_timing.sdc

Analysis Results:
  - Errors: $ERROR_COUNT
  - Warnings: $WARNING_COUNT

Next Steps:
  1. Review warnings (if any)
  2. Run full synthesis:
     cd $FIRESIM_ROOT/relelase/qsys
     quartus_sh --flow compile rv64_cxl_full.qpf

  3. Monitor compilation progress:
     tail -f output_files/rv64_cxl_full.flow.rpt

  4. Check resource utilization:
     cat output_files/rv64_cxl_full.fit.summary

  5. Verify timing:
     cat output_files/rv64_cxl_full.sta.summary

Estimated Full Compilation Time: 2-4 hours

========================================
EOF

print_status "Report generated: $REPORT_FILE"
echo ""
cat "$REPORT_FILE"

# ============================================
# Step 8: Summary
# ============================================

echo ""
echo "=============================================="
echo "  Integration Complete!"
echo "=============================================="
echo ""
echo "Summary:"
print_status "Vortex RTL integrated"
print_status "Quartus project updated"
print_status "Analysis & Elaboration passed"
echo ""
echo "Next Actions:"
echo ""
echo "  To run full synthesis (2-4 hours):"
echo "    cd $FIRESIM_ROOT/relelase/qsys"
echo "    quartus_sh --flow compile rv64_cxl_full.qpf"
echo ""
echo "  To continue in Quartus GUI:"
echo "    cd $FIRESIM_ROOT/relelase/qsys"
echo "    quartus rv64_cxl_full.qpf"
echo ""
echo "  For more information:"
echo "    cat $REPORT_FILE"
echo "    cat $FIRESIM_ROOT/VORTEX_QUICKSTART.md"
echo ""
echo "=============================================="

# ============================================
# Step 9: Optional - Start Full Compile
# ============================================

echo ""
read -p "Do you want to start full synthesis now? (y/N) " -n 1 -r
echo
if [[ $REPLY =~ ^[Yy]$ ]]; then
    echo ""
    print_status "Starting full synthesis..."
    echo "This will take 2-4 hours. You can monitor progress with:"
    echo "  tail -f $FIRESIM_ROOT/relelase/qsys/output_files/rv64_cxl_full.flow.rpt"
    echo ""

    cd "$FIRESIM_ROOT/relelase/qsys"
    quartus_sh --flow compile rv64_cxl_full.qpf &

    COMPILE_PID=$!
    echo "Compilation started in background (PID: $COMPILE_PID)"
    echo "To check status: ps -p $COMPILE_PID"
    echo "To stop: kill $COMPILE_PID"
else
    echo ""
    print_status "Synthesis not started"
    echo "Run manually when ready with:"
    echo "  cd $FIRESIM_ROOT/relelase/qsys"
    echo "  quartus_sh --flow compile rv64_cxl_full.qpf"
fi

echo ""
print_status "Script completed successfully!"
