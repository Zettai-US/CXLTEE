#!/bin/bash
#===============================================================================
# run_simulation.sh - Unified VCS simulation script
#===============================================================================
# Unified VCS simulation script for CXL TileLink integration.
#
# Usage:
#   ./run_simulation.sh [TEST] [ACTION]
#
# Tests:
#   cxl           - CXL TileLink integration test
#   vip           - VIP-enhanced simulation
#   e2e           - End-to-end CXL test
#   unit          - Unit tests
#
# Actions:
#   compile       - Compile simulation
#   run           - Run simulation
#   all           - Compile and run (default)
#   clean         - Clean build artifacts
#   waves         - Run with waveform capture
#===============================================================================

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib/common_functions.sh"
source "${SCRIPT_DIR}/lib/vcs_functions.sh"

#-------------------------------------------------------------------------------
# Configuration
#-------------------------------------------------------------------------------
REPO_ROOT="$(get_repo_root)"
SIM_BASE="${REPO_ROOT}/relelase/qsys/rv64/sim/vcs"
RTL_DIR="${REPO_ROOT}/relelase/qsys/rv64"
BUILD_BASE="${SIM_BASE}/build"
LOG_DIR="${SIM_BASE}/logs"

# Test configurations
declare -A TEST_TOP=(
    ["cxl"]="tb_cxl_tilelink"
    ["vip"]="tb_cxl_vip"
    ["e2e"]="tb_e2e_test"
    ["unit"]="tb_unit_test"
    ["pmp"]="tb_zerocopy_pmp"
)

declare -A TEST_FILELIST=(
    ["cxl"]="cxl_tilelink.f"
    ["vip"]="cxl_vip.f"
    ["e2e"]="e2e_test.f"
    ["unit"]="unit_test.f"
    ["pmp"]="${REPO_ROOT}/rtl/pmp/pmp_sim.f"
)

declare -A TEST_TIMEOUT=(
    ["cxl"]=300
    ["vip"]=600
    ["e2e"]=1800
    ["unit"]=120
    ["pmp"]=120
)

#-------------------------------------------------------------------------------
# Usage
#-------------------------------------------------------------------------------
print_usage() {
    cat << EOF
Usage: $(basename "$0") [TEST] [ACTION] [OPTIONS]

Tests:
  cxl           CXL TileLink integration test (default)
  vip           VIP-enhanced verification
  e2e           End-to-end CXL test
  unit          Quick unit tests
  pmp           Zero-Copy PMP standalone test

Actions:
  compile       Compile simulation only
  run           Run simulation only
  all           Compile and run (default)
  clean         Clean build artifacts
  waves         Run with waveform capture

Options:
  --timeout N   Set simulation timeout (seconds)
  --gui         Open waveform viewer after simulation
  --verbose     Increase verbosity

Examples:
  $(basename "$0")                    # Run CXL TileLink test
  $(basename "$0") vip all            # Compile and run VIP test
  $(basename "$0") e2e waves          # Run e2e with waveforms
  $(basename "$0") clean              # Clean all builds

Environment:
  VCS_HOME      Path to VCS installation
  VIP_HOME      Path to VIP library (for vip/e2e tests)
EOF
}

#-------------------------------------------------------------------------------
# Setup
#-------------------------------------------------------------------------------
setup_test() {
    local test="$1"

    if [[ -z "${TEST_TOP[$test]:-}" ]]; then
        log_error "Unknown test: $test"
        log_info "Available: ${!TEST_TOP[*]}"
        return 1
    fi

    TOP_MODULE="${TEST_TOP[$test]}"
    FILELIST="${SIM_BASE}/${TEST_FILELIST[$test]}"
    TIMEOUT="${TEST_TIMEOUT[$test]}"
    BUILD_DIR="${BUILD_BASE}/${test}"
    SIMV="${BUILD_DIR}/simv"

    log_info "Test: $test"
    log_info "Top module: $TOP_MODULE"
    log_info "Timeout: ${TIMEOUT}s"

    ensure_dir "$BUILD_DIR"
    ensure_dir "$LOG_DIR"
}

#-------------------------------------------------------------------------------
# Actions
#-------------------------------------------------------------------------------
do_compile() {
    local test="$1"

    print_section "Compiling: $test"

    setup_vcs_env || return 1

    cd "$BUILD_DIR" || die "Cannot access build directory"

    # Build include paths
    local include_flags=(
        "+incdir+${RTL_DIR}"
        "+incdir+${SIM_BASE}"
    )

    # Add VIP paths for vip/e2e tests
    if [[ "$test" == "vip" ]] || [[ "$test" == "e2e" ]]; then
        if [[ -n "${VIP_HOME:-}" ]]; then
            include_flags+=(
                "+incdir+${VIP_HOME}/src"
                "+incdir+${VIP_HOME}/include"
                "-ntb_opts uvm-1.2"
            )
        else
            log_warn "VIP_HOME not set - VIP features may be limited"
        fi
    fi

    # Compile
    if [[ -f "$FILELIST" ]]; then
        vcs_compile "$TOP_MODULE" "simv" "$FILELIST" "${include_flags[@]}"
    else
        log_warn "File list not found: $FILELIST"
        log_info "Compiling with default sources..."
        vcs_compile "$TOP_MODULE" "simv" "" "${include_flags[@]}" \
            "${RTL_DIR}/*.sv" "${SIM_BASE}/tb_*.sv"
    fi
}

do_run() {
    local test="$1"
    local with_waves="${2:-false}"

    print_section "Running: $test"

    if [[ ! -x "$SIMV" ]]; then
        log_error "Simulation not compiled. Run: $(basename "$0") $test compile"
        return 1
    fi

    cd "$BUILD_DIR" || die "Cannot access build directory"

    local log_file="${LOG_DIR}/${test}_$(date +%Y%m%d_%H%M%S).log"

    if [[ "$with_waves" == "true" ]]; then
        local wave_file="${BUILD_DIR}/${test}_waves"
        vcs_run_with_waves "$SIMV" "$wave_file" "fsdb" 2>&1 | tee "$log_file"
    else
        vcs_run "$SIMV" "$TIMEOUT" 2>&1 | tee "$log_file"
    fi

    log_info "Log: $log_file"
}

do_clean() {
    local test="${1:-all}"

    print_section "Cleaning"

    if [[ "$test" == "all" ]]; then
        log_info "Cleaning all builds..."
        rm -rf "$BUILD_BASE"
        rm -rf "$LOG_DIR"/*.log
    else
        log_info "Cleaning: $test"
        rm -rf "${BUILD_BASE}/${test}"
    fi

    log_success "Clean complete"
}

#-------------------------------------------------------------------------------
# Main
#-------------------------------------------------------------------------------
main() {
    local test="cxl"
    local action="all"
    local with_waves=false

    # Parse arguments
    while [[ $# -gt 0 ]]; do
        case "$1" in
            -h|--help|help)
                print_usage
                exit 0
                ;;
            --timeout)
                TIMEOUT="$2"
                shift 2
                ;;
            --waves)
                with_waves=true
                shift
                ;;
            --verbose)
                export DEBUG=1
                shift
                ;;
            compile|run|all|clean|waves)
                action="$1"
                shift
                ;;
            cxl|vip|e2e|unit|pmp)
                test="$1"
                shift
                ;;
            *)
                log_error "Unknown argument: $1"
                print_usage
                exit 1
                ;;
        esac
    done

    # Handle waves action
    if [[ "$action" == "waves" ]]; then
        action="all"
        with_waves=true
    fi

    # Setup test configuration
    if [[ "$action" != "clean" ]] || [[ "$test" != "all" ]]; then
        setup_test "$test" || exit 1
    fi

    print_banner "VCS Simulation: $test"

    # Execute action
    case "$action" in
        compile)
            do_compile "$test"
            ;;
        run)
            do_run "$test" "$with_waves"
            ;;
        all)
            timer_start
            do_compile "$test" && do_run "$test" "$with_waves"
            log_info "Total time: $(timer_elapsed)"
            ;;
        clean)
            do_clean "$test"
            ;;
    esac
}

main "$@"
