#!/usr/bin/env bash
#===============================================================================
# setup_cxl_tee.sh - Complete CXL TEE Environment Setup
#===============================================================================
#
# This script sets up the entire CXL TEE development environment:
#   1. Fetches and patches Chipyard and OpenOCD
#   2. Adds TEE configurations (User/Supervisor modes, PMPs)
#   3. Adds CXL Type-3 PMP security controller config
#   4. Optionally builds the RTL
#   5. Links generated RTL to QSYS
#
# Usage:
#   ./scripts/setup_cxl_tee.sh              # Interactive mode
#   ./scripts/setup_cxl_tee.sh --all        # Full setup + build default config
#   ./scripts/setup_cxl_tee.sh --config X   # Full setup + build config X
#   ./scripts/setup_cxl_tee.sh --no-build   # Setup only, no RTL build
#
# Available configurations after setup:
#   - IA780iRocketConfig        : Standard Rocket (no TEE)
#   - IA780iTEERocketConfig     : TEE-enabled Rocket (U/S modes, 16 PMPs)
#   - CXLType3PMPConfig         : Tiny RV32I for Type-3 PMP security
#
#===============================================================================

set -euo pipefail

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Script locations
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"

# Default values
BUILD_RTL=true
CONFIG_NAME=""
INTERACTIVE=true

#===============================================================================
# Helper Functions
#===============================================================================

log_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

log_success() {
    echo -e "${GREEN}[OK]${NC} $1"
}

log_warn() {
    echo -e "${YELLOW}[WARN]${NC} $1"
}

log_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

log_step() {
    echo ""
    echo -e "${GREEN}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${NC}"
    echo -e "${GREEN}  $1${NC}"
    echo -e "${GREEN}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${NC}"
    echo ""
}

check_prerequisites() {
    log_step "Checking Prerequisites"

    local missing=()

    # Check for required tools
    command -v git >/dev/null 2>&1 || missing+=("git")
    command -v java >/dev/null 2>&1 || missing+=("java (JDK 11+)")

    if [ ${#missing[@]} -ne 0 ]; then
        log_error "Missing required tools: ${missing[*]}"
        echo ""
        echo "Please install the missing tools and try again."
        echo ""
        echo "On Ubuntu/Debian:"
        echo "  sudo apt-get install git default-jdk"
        echo ""
        exit 1
    fi

    # Check Java version
    java_version=$(java -version 2>&1 | head -1 | cut -d'"' -f2 | cut -d'.' -f1)
    if [ "$java_version" -lt 11 ] 2>/dev/null; then
        log_warn "Java version may be too old. JDK 11+ recommended."
    fi

    log_success "All prerequisites met"
}

run_script() {
    local script_path="$1"
    local script_name="$(basename "$script_path")"

    if [ ! -f "$script_path" ]; then
        log_error "Script not found: $script_path"
        return 1
    fi

    if [ ! -x "$script_path" ]; then
        chmod +x "$script_path"
    fi

    log_info "Running $script_name..."
    if ! "$script_path"; then
        log_error "$script_name failed"
        return 1
    fi

    log_success "$script_name completed"
    return 0
}

show_menu() {
    echo ""
    echo "Available configurations:"
    echo ""
    echo "  1) IA780iRocketConfig        - Standard Rocket core (no TEE)"
    echo "  2) IA780iTEERocketConfig     - TEE-enabled Rocket (U/S modes, 16 PMPs)"
    echo "  3) IA780iTEEMinimalConfig    - Smaller TEE config (faster simulation)"
    echo "  4) CXLType3PMPConfig         - Tiny RV32I for CXL Type-3 PMP security"
    echo "  5) Skip RTL build            - Only setup configs, build later"
    echo ""
    read -p "Select configuration [1-5]: " choice

    case $choice in
        1) CONFIG_NAME="IA780iRocketConfig" ;;
        2) CONFIG_NAME="IA780iTEERocketConfig" ;;
        3) CONFIG_NAME="IA780iTEEMinimalConfig" ;;
        4) CONFIG_NAME="CXLType3PMPConfig" ;;
        5) BUILD_RTL=false ;;
        *)
            log_warn "Invalid choice, defaulting to CXLType3PMPConfig"
            CONFIG_NAME="CXLType3PMPConfig"
            ;;
    esac
}

print_summary() {
    log_step "Setup Complete!"

    echo "Environment is ready for CXL TEE development."
    echo ""
    echo "Available configurations:"
    echo "  ┌─────────────────────────────┬────────────┬──────┬─────────────────────┐"
    echo "  │ Config                      │ Core       │ PMPs │ Use Case            │"
    echo "  ├─────────────────────────────┼────────────┼──────┼─────────────────────┤"
    echo "  │ IA780iRocketConfig          │ RV64GC     │ 8    │ Standard (no TEE)   │"
    echo "  │ IA780iTEERocketConfig       │ RV64GC     │ 16   │ TEE with OS support │"
    echo "  │ IA780iTEEMinimalConfig      │ RV64GC     │ 16   │ TEE (faster sim)    │"
    echo "  │ CXLType3PMPConfig           │ RV32IM     │ 16   │ Type-3 PMP security │"
    echo "  └─────────────────────────────┴────────────┴──────┴─────────────────────┘"
    echo ""

    if [ "$BUILD_RTL" = true ] && [ -n "$CONFIG_NAME" ]; then
        echo "RTL was built with: $CONFIG_NAME"
        echo ""
    fi

    echo "Next steps:"
    echo ""
    echo "  1. Build RTL (if not already done):"
    echo "     ./scripts/build_chipyard_rtl.sh CXLType3PMPConfig"
    echo ""
    echo "  2. Link RTL to QSYS:"
    echo "     ./scripts/link_rtl.sh"
    echo ""
    echo "  3. Open Quartus and integrate with F-Tile CXL IP"
    echo ""
    echo "  4. Write Security Monitor firmware for PMP configuration"
    echo ""
}

print_usage() {
    echo "Usage: $0 [OPTIONS]"
    echo ""
    echo "Options:"
    echo "  --all              Full setup + build CXLType3PMPConfig"
    echo "  --config NAME      Full setup + build specified config"
    echo "  --no-build         Setup only, skip RTL build"
    echo "  --help, -h         Show this help message"
    echo ""
    echo "Available configs:"
    echo "  IA780iRocketConfig, IA780iTEERocketConfig,"
    echo "  IA780iTEEMinimalConfig, CXLType3PMPConfig"
    echo ""
}

#===============================================================================
# Parse Arguments
#===============================================================================

while [[ $# -gt 0 ]]; do
    case $1 in
        --all)
            INTERACTIVE=false
            CONFIG_NAME="CXLType3PMPConfig"
            shift
            ;;
        --config)
            INTERACTIVE=false
            CONFIG_NAME="$2"
            shift 2
            ;;
        --no-build)
            INTERACTIVE=false
            BUILD_RTL=false
            shift
            ;;
        --help|-h)
            print_usage
            exit 0
            ;;
        *)
            log_error "Unknown option: $1"
            print_usage
            exit 1
            ;;
    esac
done

#===============================================================================
# Main Setup
#===============================================================================

echo ""
echo "╔══════════════════════════════════════════════════════════════════════════╗"
echo "║                                                                          ║"
echo "║              CXL TEE Development Environment Setup                       ║"
echo "║                                                                          ║"
echo "║  This script will set up:                                                ║"
echo "║    • Chipyard RISC-V SoC generator                                       ║"
echo "║    • TEE configurations (User/Supervisor modes, PMPs)                    ║"
echo "║    • CXL Type-3 PMP security controller                                  ║"
echo "║                                                                          ║"
echo "╚══════════════════════════════════════════════════════════════════════════╝"
echo ""

# Check prerequisites
check_prerequisites

#-------------------------------------------------------------------------------
# Step 1: Fetch and Patch Sources
#-------------------------------------------------------------------------------
log_step "Step 1/5: Fetching and Patching Sources"

if [ -d "$REPO_ROOT/external/chipyard" ]; then
    log_info "Chipyard already exists, checking for updates..."
fi

run_script "$SCRIPT_DIR/fetch_and_patch_sources.sh"

#-------------------------------------------------------------------------------
# Step 2: Enable TEE Configuration
#-------------------------------------------------------------------------------
log_step "Step 2/5: Enabling TEE Configuration"

run_script "$SCRIPT_DIR/enable_tee_config.sh"

#-------------------------------------------------------------------------------
# Step 3: Add CXL Type-3 PMP Configuration
#-------------------------------------------------------------------------------
log_step "Step 3/5: Adding CXL Type-3 PMP Configuration"

run_script "$SCRIPT_DIR/add_cxl_type3_pmp_config.sh"

#-------------------------------------------------------------------------------
# Step 4: Select and Build RTL
#-------------------------------------------------------------------------------
log_step "Step 4/5: RTL Generation"

if [ "$INTERACTIVE" = true ]; then
    show_menu
fi

if [ "$BUILD_RTL" = true ] && [ -n "$CONFIG_NAME" ]; then
    log_info "Building RTL with configuration: $CONFIG_NAME"
    log_warn "This may take 10-30 minutes on first run..."
    echo ""

    if ! "$SCRIPT_DIR/build_chipyard_rtl.sh" "$CONFIG_NAME"; then
        log_error "RTL build failed"
        log_info "You can retry later with: ./scripts/build_chipyard_rtl.sh $CONFIG_NAME"
    else
        log_success "RTL build completed"

        #-----------------------------------------------------------------------
        # Step 5: Link RTL
        #-----------------------------------------------------------------------
        log_step "Step 5/5: Linking RTL to QSYS"

        if [ -f "$SCRIPT_DIR/link_rtl.sh" ]; then
            run_script "$SCRIPT_DIR/link_rtl.sh"
        else
            log_warn "link_rtl.sh not found, skipping"
        fi
    fi
else
    log_info "Skipping RTL build (--no-build or user choice)"
    log_info "Build later with: ./scripts/build_chipyard_rtl.sh <CONFIG_NAME>"
fi

#-------------------------------------------------------------------------------
# Summary
#-------------------------------------------------------------------------------
print_summary

exit 0
