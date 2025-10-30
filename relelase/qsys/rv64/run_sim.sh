#!/usr/bin/env bash
# Automated simulation runner for RV64 CXL Type2 Device
# Supports Verilator and Questa/ModelSim

set -e

# ============================================================================
# Configuration
# ============================================================================

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

SIMULATOR="${SIM:-verilator}"  # verilator or questa
TEST_NAME="${TEST:-bridge}"    # bridge or wrapper

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# ============================================================================
# Helper Functions
# ============================================================================

print_banner() {
    echo -e "${GREEN}========================================${NC}"
    echo -e "${GREEN}$1${NC}"
    echo -e "${GREEN}========================================${NC}"
}

print_error() {
    echo -e "${RED}ERROR: $1${NC}"
}

print_warning() {
    echo -e "${YELLOW}WARNING: $1${NC}"
}

print_success() {
    echo -e "${GREEN}✓ $1${NC}"
}

check_dependencies() {
    print_banner "Checking Dependencies"

    local missing_deps=0

    if [ "$SIMULATOR" = "verilator" ]; then
        if ! command -v verilator &> /dev/null; then
            print_error "Verilator not found in PATH"
            missing_deps=1
        else
            print_success "Verilator: $(verilator --version | head -1)"
        fi

        if ! command -v gtkwave &> /dev/null; then
            print_warning "GTKWave not found (optional, for viewing waveforms)"
        else
            print_success "GTKWave available"
        fi
    elif [ "$SIMULATOR" = "questa" ]; then
        if ! command -v vlog &> /dev/null; then
            print_error "Questa/ModelSim not found in PATH"
            missing_deps=1
        else
            print_success "Questa/ModelSim available"
        fi
    else
        print_error "Unknown simulator: $SIMULATOR"
        echo "Use: verilator or questa"
        exit 1
    fi

    if [ $missing_deps -ne 0 ]; then
        print_error "Missing required dependencies"
        exit 1
    fi

    echo ""
}

check_source_files() {
    print_banner "Checking Source Files"

    local required_files=(
        "tilelink_cxl_pkg.sv"
        "tilelink_cxl_bridge.sv"
        "tilelink_bfm.sv"
    )

    local missing_files=0

    for file in "${required_files[@]}"; do
        if [ -f "$file" ]; then
            print_success "$file"
        else
            print_error "$file missing"
            missing_files=1
        fi
    done

    if [ "$TEST_NAME" = "bridge" ]; then
        if [ -f "tb_rv64_cxl_bridge_with_bfm.sv" ]; then
            print_success "tb_rv64_cxl_bridge_with_bfm.sv"
        else
            print_error "tb_rv64_cxl_bridge_with_bfm.sv missing"
            missing_files=1
        fi
    elif [ "$TEST_NAME" = "wrapper" ]; then
        if [ -f "rv64_cxl_wrapper.sv" ] && [ -f "tb_rv64_cxl_wrapper.sv" ]; then
            print_success "rv64_cxl_wrapper.sv"
            print_success "tb_rv64_cxl_wrapper.sv"
        else
            print_error "Wrapper test files missing"
            missing_files=1
        fi
    fi

    if [ $missing_files -ne 0 ]; then
        print_error "Missing required source files"
        exit 1
    fi

    echo ""
}

run_simulation() {
    print_banner "Running Simulation: $TEST_NAME ($SIMULATOR)"

    if [ "$TEST_NAME" = "bridge" ]; then
        make -f Makefile.sim clean
        make -f Makefile.sim sim SIM="$SIMULATOR" TB_TOP=tb_rv64_cxl_bridge_with_bfm \
            SV_SOURCES="tilelink_cxl_pkg.sv tilelink_cxl_bridge.sv tilelink_bfm.sv tb_rv64_cxl_bridge_with_bfm.sv"
    elif [ "$TEST_NAME" = "wrapper" ]; then
        make -f Makefile.sim clean
        make -f Makefile.sim sim SIM="$SIMULATOR" TB_TOP=tb_rv64_cxl_wrapper \
            SV_SOURCES="tilelink_cxl_pkg.sv tilelink_cxl_bridge.sv rv64_cxl_wrapper.sv tb_rv64_cxl_wrapper.sv"
    else
        print_error "Unknown test: $TEST_NAME"
        exit 1
    fi

    echo ""
}

check_results() {
    print_banner "Checking Results"

    # Look for simulation transcript or log
    if [ -f "build/sim.log" ]; then
        if grep -q "PASS" build/sim.log; then
            print_success "Simulation PASSED"
            return 0
        elif grep -q "FAIL" build/sim.log; then
            print_error "Simulation FAILED"
            return 1
        fi
    fi

    # Check for VCD file (indicates simulation ran)
    if [ -f "results/*.vcd" ]; then
        print_success "Waveform generated"
    fi

    echo ""
    return 0
}

view_waves() {
    print_banner "View Waveforms"

    if [ "$SIMULATOR" = "verilator" ]; then
        local vcd_file
        if [ "$TEST_NAME" = "bridge" ]; then
            vcd_file="results/rv64_cxl_bridge.vcd"
        else
            vcd_file="results/rv64_cxl_wrapper.vcd"
        fi

        if [ -f "$vcd_file" ]; then
            echo "Opening GTKWave..."
            gtkwave "$vcd_file" &
        else
            print_warning "VCD file not found: $vcd_file"
        fi
    elif [ "$SIMULATOR" = "questa" ]; then
        local wlf_file="results/$(basename $TB_TOP).wlf"
        if [ -f "$wlf_file" ]; then
            echo "Opening Questa waveform viewer..."
            vsim -view "$wlf_file" &
        else
            print_warning "WLF file not found: $wlf_file"
        fi
    fi
}

# ============================================================================
# Main Script
# ============================================================================

main() {
    print_banner "RV64 CXL Type2 Device Simulation"

    echo "Configuration:"
    echo "  Simulator: $SIMULATOR"
    echo "  Test:      $TEST_NAME"
    echo ""

    check_dependencies
    check_source_files
    run_simulation

    local exit_code=$?

    if [ $exit_code -eq 0 ]; then
        print_success "Simulation completed successfully"

        # Offer to view waveforms
        if [ -z "$NO_WAVES" ]; then
            read -p "View waveforms? (y/n) " -n 1 -r
            echo
            if [[ $REPLY =~ ^[Yy]$ ]]; then
                view_waves
            fi
        fi
    else
        print_error "Simulation failed"
        exit 1
    fi
}

# ============================================================================
# Usage
# ============================================================================

if [ "$1" = "-h" ] || [ "$1" = "--help" ]; then
    echo "Usage: $0 [options]"
    echo ""
    echo "Environment variables:"
    echo "  SIM=verilator|questa  - Choose simulator (default: verilator)"
    echo "  TEST=bridge|wrapper   - Choose test (default: bridge)"
    echo "  NO_WAVES=1            - Don't prompt to view waveforms"
    echo ""
    echo "Examples:"
    echo "  $0                          # Run bridge test with Verilator"
    echo "  SIM=questa $0               # Run with Questa"
    echo "  TEST=wrapper $0             # Run wrapper test"
    echo "  SIM=questa TEST=wrapper $0  # Run wrapper test with Questa"
    exit 0
fi

# Run main script
main
