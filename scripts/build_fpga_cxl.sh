#!/bin/bash
#===============================================================================
# build_fpga_cxl.sh - Compile and program CXL FPGA design
#===============================================================================

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"

# Quartus setup
export QUARTUS_ROOTDIR="${QUARTUS_ROOTDIR:-/opt/altera_pro/25.1/quartus}"
export PATH="$QUARTUS_ROOTDIR/bin:$PATH"

# Project paths
INTEL_ED="$REPO_ROOT/external/intel_rtile_cxl_top_0_ed/hardware_test_design"
PROJECT_NAME="cxltyp2_ed"

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

log_info() { echo -e "${BLUE}[INFO]${NC} $1"; }
log_success() { echo -e "${GREEN}[OK]${NC} $1"; }
log_warn() { echo -e "${YELLOW}[WARN]${NC} $1"; }
log_error() { echo -e "${RED}[ERROR]${NC} $1"; }

print_usage() {
    echo "Usage: $0 [COMMAND]"
    echo ""
    echo "Commands:"
    echo "  check       - Check Quartus installation and project"
    echo "  compile     - Full compilation (synthesis + fitting)"
    echo "  program     - Program FPGA via JTAG"
    echo "  test        - Test CXL device on host"
    echo "  all         - compile + program + test"
    echo "  clean       - Clean build artifacts"
    echo ""
}

check_quartus() {
    log_info "Checking Quartus installation..."

    if ! command -v quartus_sh &> /dev/null; then
        log_error "quartus_sh not found. Set QUARTUS_ROOTDIR."
        exit 1
    fi

    quartus_sh --version
    log_success "Quartus found"

    # Check project exists
    if [ ! -f "$INTEL_ED/$PROJECT_NAME.qpf" ]; then
        log_error "Project not found: $INTEL_ED/$PROJECT_NAME.qpf"
        exit 1
    fi
    log_success "Project found: $PROJECT_NAME"

    # Check device
    DEVICE=$(grep "DEVICE " "$INTEL_ED/$PROJECT_NAME.qsf" | head -1 | awk '{print $NF}')
    log_info "Target device: $DEVICE"
}

compile_design() {
    log_info "Starting compilation (this may take 2-4 hours)..."
    cd "$INTEL_ED"

    # Create output directory
    mkdir -p output_files

    # Analysis & Synthesis
    log_info "Step 1/4: Analysis & Synthesis..."
    if ! quartus_syn --read_settings_files=on --write_settings_files=off $PROJECT_NAME; then
        log_error "Synthesis failed"
        exit 1
    fi
    log_success "Synthesis complete"

    # Fitter
    log_info "Step 2/4: Fitter (this is the longest step)..."
    if ! quartus_fit --read_settings_files=on --write_settings_files=off $PROJECT_NAME; then
        log_error "Fitting failed"
        exit 1
    fi
    log_success "Fitting complete"

    # Assembler
    log_info "Step 3/4: Assembler..."
    if ! quartus_asm $PROJECT_NAME; then
        log_error "Assembly failed"
        exit 1
    fi
    log_success "Assembly complete"

    # Timing Analysis
    log_info "Step 4/4: Timing Analysis..."
    if ! quartus_sta $PROJECT_NAME; then
        log_warn "Timing analysis had warnings (check report)"
    fi
    log_success "Timing analysis complete"

    # Check for SOF file
    if [ -f "output_files/$PROJECT_NAME.sof" ]; then
        log_success "Programming file created: output_files/$PROJECT_NAME.sof"
        ls -lh "output_files/$PROJECT_NAME.sof"
    else
        log_error "SOF file not found!"
        exit 1
    fi
}

program_fpga() {
    log_info "Programming FPGA..."
    cd "$INTEL_ED"

    SOF_FILE="output_files/$PROJECT_NAME.sof"
    if [ ! -f "$SOF_FILE" ]; then
        log_error "SOF file not found: $SOF_FILE"
        log_info "Run '$0 compile' first"
        exit 1
    fi

    # Detect JTAG cables
    log_info "Detecting JTAG cables..."
    quartus_pgm -l

    echo ""
    read -p "Proceed with programming? [y/N] " confirm
    if [[ ! "$confirm" =~ ^[Yy]$ ]]; then
        log_info "Aborted"
        exit 0
    fi

    # Program
    log_info "Programming $SOF_FILE..."
    if quartus_pgm -m jtag -o "p;$SOF_FILE"; then
        log_success "Programming complete!"
        log_info "Wait 5-10 seconds for CXL link training..."
        sleep 5
    else
        log_error "Programming failed"
        exit 1
    fi
}

test_cxl() {
    log_info "Testing CXL device..."
    echo ""

    # Check PCIe
    log_info "PCIe devices:"
    lspci | grep -i "cxl\|memory\|unassigned" || log_warn "No CXL device in lspci"
    echo ""

    # Check CXL subsystem
    log_info "CXL subsystem:"
    if [ -d "/sys/bus/cxl" ]; then
        ls -la /sys/bus/cxl/devices/ 2>/dev/null || log_warn "No CXL devices"
    else
        log_warn "CXL bus not available (check kernel config)"
    fi
    echo ""

    # Check memory regions
    log_info "Memory regions:"
    cat /proc/iomem | grep -i "cxl\|pci\|ram" | head -20
    echo ""

    # dmesg for CXL
    log_info "Recent CXL kernel messages:"
    dmesg | grep -i cxl | tail -10 || log_info "No CXL messages in dmesg"
}

clean_build() {
    log_info "Cleaning build artifacts..."
    cd "$INTEL_ED"

    rm -rf db incremental_db output_files simulation
    rm -f *.qws *.rpt *.summary *.smsg *.pin *.jdi
    rm -f *.done *.qarlog

    log_success "Clean complete"
}

#===============================================================================
# Main
#===============================================================================

case "${1:-}" in
    check)
        check_quartus
        ;;
    compile)
        check_quartus
        compile_design
        ;;
    program)
        program_fpga
        ;;
    test)
        test_cxl
        ;;
    all)
        check_quartus
        compile_design
        program_fpga
        test_cxl
        ;;
    clean)
        clean_build
        ;;
    *)
        print_usage
        exit 1
        ;;
esac
