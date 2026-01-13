#!/usr/bin/env bash
#===============================================================================
# setup_project.sh - Unified CXL TEE Project Setup
#===============================================================================
# This script consolidates:
#   - setup_cxl_tee.sh
#   - setup_zerocopy_tee.sh
#
# Usage:
#   ./scripts/setup_project.sh [FLAVOR] [OPTIONS]
#
# Flavors:
#   cxl-tee       CXL TEE with Type-3 PMP security (default)
#   zerocopy      Zero-Copy TEE for RISC-V over CXL
#   minimal       Minimal setup (no RTL build)
#
# Options:
#   --all         Full setup including RTL build
#   --no-build    Skip Chipyard RTL build
#   --config X    Use specific configuration
#   --skip-fetch  Skip fetch_and_patch step
#   --verify      Only verify setup, don't modify
#   --help        Show this help
#===============================================================================

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib/common_functions.sh"

REPO_ROOT="$(get_repo_root)"

#-------------------------------------------------------------------------------
# Flavor Configurations
#-------------------------------------------------------------------------------
declare -A FLAVOR_CONFIG=(
    ["cxl-tee"]="CXLType3PMPConfig"
    ["zerocopy"]="IA780iTEERocketConfig"
    ["minimal"]="IA780iTEEMinimalConfig"
)

declare -A FLAVOR_DESCRIPTION=(
    ["cxl-tee"]="CXL TEE with Type-3 PMP Security Controller"
    ["zerocopy"]="Hardware-Enforced Zero-Copy I/O for RISC-V TEEs over CXL"
    ["minimal"]="Minimal TEE setup for testing"
)

#-------------------------------------------------------------------------------
# Defaults
#-------------------------------------------------------------------------------
FLAVOR="cxl-tee"
DO_BUILD=false
SKIP_FETCH=false
VERIFY_ONLY=false
CONFIG_NAME=""

#-------------------------------------------------------------------------------
# Usage
#-------------------------------------------------------------------------------
print_usage() {
    cat << EOF
Usage: $(basename "$0") [FLAVOR] [OPTIONS]

Flavors:
  cxl-tee       CXL TEE with Type-3 PMP security (default)
  zerocopy      Zero-Copy TEE for RISC-V over CXL
  minimal       Minimal setup for testing

Options:
  --all         Full setup including RTL build
  --no-build    Skip Chipyard RTL build
  --config X    Use specific configuration
  --skip-fetch  Skip fetch_and_patch step
  --verify      Only verify setup, don't modify
  --help        Show this help

Configurations:
  IA780iRocketConfig        Standard Rocket (no TEE)
  IA780iTEERocketConfig     TEE-enabled Rocket (U/S modes, 16 PMPs)
  IA780iTEEMinimalConfig    Smaller TEE config (faster simulation)
  CXLType3PMPConfig         Tiny RV32I for Type-3 PMP security

Examples:
  $(basename "$0")                    # Interactive cxl-tee setup
  $(basename "$0") cxl-tee --all      # Full cxl-tee setup with build
  $(basename "$0") zerocopy --all     # Full zerocopy setup with build
  $(basename "$0") --verify           # Check current setup
EOF
}

#-------------------------------------------------------------------------------
# Parse Arguments
#-------------------------------------------------------------------------------
while [[ $# -gt 0 ]]; do
    case "$1" in
        cxl-tee|zerocopy|minimal)
            FLAVOR="$1"
            shift
            ;;
        --all)
            DO_BUILD=true
            shift
            ;;
        --no-build)
            DO_BUILD=false
            shift
            ;;
        --config)
            CONFIG_NAME="$2"
            shift 2
            ;;
        --skip-fetch)
            SKIP_FETCH=true
            shift
            ;;
        --verify)
            VERIFY_ONLY=true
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

# Set config from flavor if not explicitly specified
if [[ -z "$CONFIG_NAME" ]]; then
    CONFIG_NAME="${FLAVOR_CONFIG[$FLAVOR]}"
fi

#-------------------------------------------------------------------------------
# Setup Functions
#-------------------------------------------------------------------------------
check_prerequisites() {
    print_section "Checking Prerequisites"

    local missing=0

    # Check git
    if check_command "git"; then
        log_success "git: $(git --version)"
    else
        ((missing++))
    fi

    # Check Java
    if check_java; then
        : # already logged
    else
        log_warn "Java not found (needed for Chipyard build)"
    fi

    # Check required directories
    if ! check_dir_exists "$REPO_ROOT/relelase/patches" "Patch directory"; then
        ((missing++))
    fi

    if ! check_dir_exists "$REPO_ROOT/rtl/pmp" "PMP RTL directory"; then
        ((missing++))
    fi

    if [[ $missing -gt 0 ]]; then
        die "Prerequisites check failed ($missing issues)"
    fi

    log_success "Prerequisites check passed"
}

run_script_if_exists() {
    local script_path="$1"
    local script_name="$(basename "$script_path")"
    local args="${2:-}"

    if [[ ! -f "$script_path" ]]; then
        log_warn "Script not found: $script_name"
        return 1
    fi

    chmod +x "$script_path" 2>/dev/null || true

    log_info "Running $script_name..."
    if $script_path $args; then
        log_success "$script_name completed"
        return 0
    else
        log_error "$script_name failed"
        return 1
    fi
}

verify_pmp_rtl() {
    print_section "Verifying PMP RTL Files"

    local pmp_dir="$REPO_ROOT/rtl/pmp"
    local zerocopy_files=(
        "zerocopy_pmp_pkg.sv"
        "zerocopy_pmp_checker.sv"
        "zerocopy_pmp_csr.sv"
        "zerocopy_pmp_top.sv"
    )
    local legacy_files=(
        "pmp_checker_pkg.sv"
        "pmp_checker.sv"
        "axi_pmp_firewall.sv"
        "cxl_pmp_top.sv"
    )

    log_info "Zero-Copy PMP files:"
    local missing=0
    for file in "${zerocopy_files[@]}"; do
        if [[ -f "$pmp_dir/$file" ]]; then
            log_success "  $file"
        else
            log_warn "  $file (MISSING)"
            ((missing++))
        fi
    done

    log_info "Legacy PMP files (optional):"
    for file in "${legacy_files[@]}"; do
        if [[ -f "$pmp_dir/$file" ]]; then
            log_info "  $file"
        fi
    done

    return $missing
}

add_pmp_to_quartus() {
    print_section "Adding PMP Integration to Quartus"

    local qsf_file="$REPO_ROOT/external/intel_rtile_cxl_top_0_ed/hardware_test_design/cxltyp2_ed.qsf"
    local pmp_dir="$REPO_ROOT/rtl/pmp"

    if [[ ! -f "$qsf_file" ]]; then
        log_warn "Quartus QSF file not found: $qsf_file"
        return 1
    fi

    # Check if already added
    if grep -q "zerocopy_pmp_top.sv" "$qsf_file" 2>/dev/null; then
        log_info "Zero-Copy PMP already integrated in Quartus project"
        return 0
    fi

    if [[ "$VERIFY_ONLY" == "true" ]]; then
        log_info "Would add Zero-Copy PMP to Quartus (verify mode)"
        return 0
    fi

    backup_file "$qsf_file"

    cat >> "$qsf_file" << EOF

# ============================================================================
# Zero-Copy PMP - Added by setup_project.sh ($(date +%Y-%m-%d))
# ============================================================================
set_global_assignment -name SYSTEMVERILOG_FILE ${pmp_dir}/zerocopy_pmp_pkg.sv
set_global_assignment -name SYSTEMVERILOG_FILE ${pmp_dir}/zerocopy_pmp_checker.sv
set_global_assignment -name SYSTEMVERILOG_FILE ${pmp_dir}/zerocopy_pmp_csr.sv
set_global_assignment -name SYSTEMVERILOG_FILE ${pmp_dir}/zerocopy_pmp_top.sv
set_global_assignment -name SYSTEMVERILOG_FILE ${pmp_dir}/zerocopy_pmp_wrapper.sv

EOF
    log_success "Zero-Copy PMP RTL added to Quartus project"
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
        5) DO_BUILD=false ;;
        *)
            log_warn "Invalid choice, using default: $CONFIG_NAME"
            ;;
    esac
}

print_summary() {
    print_banner "Setup Complete"

    echo -e "${GREEN}${FLAVOR_DESCRIPTION[$FLAVOR]}${NC}"
    echo ""
    echo "Components:"
    echo "  - Chipyard:        $REPO_ROOT/external/chipyard"
    echo "  - Intel CXL IP:    $REPO_ROOT/external/intel_rtile_cxl_top_0_ed"
    echo "  - PMP RTL:         $REPO_ROOT/rtl/pmp/"
    echo ""
    echo "Configuration: $CONFIG_NAME"
    echo ""
    echo "Next steps:"
    echo ""
    echo "  1. Build RTL (if not done):"
    echo "     ./scripts/build_chipyard_rtl.sh $CONFIG_NAME"
    echo ""
    echo "  2. Link generated RTL:"
    echo "     ./scripts/link_rtl.sh"
    echo ""
    echo "  3. Build FPGA bitstream:"
    echo "     ./scripts/build_fpga.sh intel-ed compile"
    echo ""
}

#-------------------------------------------------------------------------------
# Main Setup
#-------------------------------------------------------------------------------
main() {
    print_banner "${FLAVOR_DESCRIPTION[$FLAVOR]}"

    log_info "Flavor: $FLAVOR"
    log_info "Configuration: $CONFIG_NAME"
    log_info "Build RTL: $DO_BUILD"
    echo ""

    # Step 1: Check prerequisites
    check_prerequisites

    # Step 2: Fetch and patch sources
    if [[ "$SKIP_FETCH" != "true" ]]; then
        print_section "Step 1: Fetching and Patching Sources"

        local fetch_args=""
        [[ "$VERIFY_ONLY" == "true" ]] && fetch_args="--verify"

        run_script_if_exists "$SCRIPT_DIR/fetch_and_patch_sources.sh" "$fetch_args" || true
    else
        log_info "Skipping fetch (--skip-fetch)"
    fi

    # Step 3: Enable TEE configuration
    print_section "Step 2: Enabling TEE Configuration"
    if [[ "$VERIFY_ONLY" != "true" ]]; then
        run_script_if_exists "$SCRIPT_DIR/enable_tee_config.sh" || true
    else
        log_info "Would run: enable_tee_config.sh (verify mode)"
    fi

    # Step 4: Flavor-specific steps
    case "$FLAVOR" in
        cxl-tee)
            print_section "Step 3: Adding CXL Type-3 PMP Configuration"
            if [[ -f "$SCRIPT_DIR/add_cxl_type3_pmp_config.sh" ]]; then
                run_script_if_exists "$SCRIPT_DIR/add_cxl_type3_pmp_config.sh" || true
            fi
            ;;
        zerocopy)
            verify_pmp_rtl || true
            add_pmp_to_quartus || true
            ;;
    esac

    # Step 5: Interactive config selection (if not specified)
    if [[ "$DO_BUILD" != "true" ]] && [[ "$VERIFY_ONLY" != "true" ]] && [[ -t 0 ]]; then
        echo ""
        if confirm "Build RTL now?"; then
            DO_BUILD=true
            show_menu
        fi
    fi

    # Step 6: Build RTL
    if [[ "$DO_BUILD" == "true" ]]; then
        print_section "Step 4: Building Chipyard RTL"

        if [[ "$VERIFY_ONLY" != "true" ]]; then
            log_info "Building configuration: $CONFIG_NAME"
            log_warn "This may take 10-30 minutes on first run..."

            if run_script_if_exists "$SCRIPT_DIR/build_chipyard_rtl.sh" "$CONFIG_NAME"; then
                print_section "Step 5: Linking RTL"
                run_script_if_exists "$SCRIPT_DIR/link_rtl.sh" || true
            fi
        else
            log_info "Would build: $CONFIG_NAME (verify mode)"
        fi
    else
        log_info "Skipping RTL build (use --all to include)"
    fi

    # Summary
    print_summary
}

main
