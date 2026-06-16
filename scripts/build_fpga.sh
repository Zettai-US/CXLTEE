#!/bin/bash
#===============================================================================
# build_fpga.sh - Unified FPGA build script for CXL designs
#===============================================================================
# This script consolidates:
#   - compile_cxl_rocket.sh
#   - compile_cxl_minimal.sh
#   - compile_full_cxl_rocket.sh
#   - compile_ultra_minimal.sh
#   - build_cxl_rocket.sh
#
# Usage:
#   ./build_fpga.sh [CONFIG] [ACTION]
#
# Configs:
#   cxl-rocket    - CXL with RocketChip (default)
#   cxl-minimal   - Minimal CXL design
#   cxl-full      - Full CXL with all features
#   intel-ed      - Intel example design (ed_top_wrapper)
#
# Actions:
#   check         - Check Quartus installation
#   compile       - Full compilation flow (default)
#   syn           - Synthesis only
#   program       - Program FPGA
#   clean         - Clean build artifacts
#===============================================================================

set -e

# Workaround for Quartus DDM daemon bug (assertion in ddm_assessor.cpp)
export QUARTUS_DNI_DAEMON=0
export DNI_DNI_MODE=disabled

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib/common_functions.sh"
source "${SCRIPT_DIR}/lib/quartus_functions.sh"

#-------------------------------------------------------------------------------
# Configuration Definitions
#-------------------------------------------------------------------------------
REPO_ROOT="$(get_repo_root)"

# Device settings (Agilex)
DEFAULT_DEVICE="AGIB023R18A1E2VR0"

# Project directories
QSYS_DIR="${REPO_ROOT}/relelase/qsys"
INTEL_ED_DIR="${REPO_ROOT}/external/intel_rtile_cxl_top_0_ed/hardware_test_design"

declare -A CONFIG_PROJECT=(
    ["cxl-rocket"]="rv64_cxl"
    ["cxl-minimal"]="rv64_cxl_minimal"
    ["cxl-full"]="rv64_cxl_full"
    ["intel-ed"]="cxltyp2_ed"
)

declare -A CONFIG_DIR=(
    ["cxl-rocket"]="${QSYS_DIR}"
    ["cxl-minimal"]="${QSYS_DIR}"
    ["cxl-full"]="${QSYS_DIR}"
    ["intel-ed"]="${INTEL_ED_DIR}"
)

declare -A CONFIG_TOP=(
    ["cxl-rocket"]="rv64_cxl_top"
    ["cxl-minimal"]="rv64_cxl_top"
    ["cxl-full"]="rv64_cxl_fpga_top"
    ["intel-ed"]="ed_top_wrapper_typ2"
)

#-------------------------------------------------------------------------------
# Usage
#-------------------------------------------------------------------------------
print_usage() {
    cat << EOF
Usage: $(basename "$0") [CONFIG] [ACTION]

Configurations:
  cxl-rocket    CXL with RocketChip RISC-V core (default)
  cxl-minimal   Minimal CXL design for testing
  cxl-full      Full CXL design with all features
  intel-ed      Intel reference example design

Actions:
  check         Check Quartus installation and project
  compile       Full compilation (synthesis + fit + asm + sta)
  syn           Synthesis only
  program       Program FPGA via JTAG
  clean         Clean build artifacts
  help          Show this help

Examples:
  $(basename "$0")                    # Build cxl-rocket (default)
  $(basename "$0") cxl-minimal        # Build minimal config
  $(basename "$0") intel-ed compile   # Build Intel ED
  $(basename "$0") cxl-rocket program # Program after build

Environment:
  QUARTUS_ROOTDIR   Path to Quartus installation
  SKIP_STA          Set to 1 to skip timing analysis
EOF
}

#-------------------------------------------------------------------------------
# Configuration Setup
#-------------------------------------------------------------------------------
setup_config() {
    local config="$1"

    if [[ -z "${CONFIG_PROJECT[$config]:-}" ]]; then
        log_error "Unknown configuration: $config"
        log_info "Available: ${!CONFIG_PROJECT[*]}"
        return 1
    fi

    PROJECT="${CONFIG_PROJECT[$config]}"
    PROJECT_DIR="${CONFIG_DIR[$config]}"
    TOP_MODULE="${CONFIG_TOP[$config]}"

    log_info "Configuration: $config"
    log_info "Project: $PROJECT"
    log_info "Directory: $PROJECT_DIR"
    log_info "Top module: $TOP_MODULE"
}

#-------------------------------------------------------------------------------
# Actions
#-------------------------------------------------------------------------------
do_check() {
    print_banner "Checking Build Environment"

    # Check Quartus
    setup_quartus_env || return 1
    check_quartus || return 1

    # Check project
    check_project "$PROJECT" "$PROJECT_DIR" || return 1

    # Show device
    local device=$(get_project_device "${PROJECT_DIR}/${PROJECT}.qsf")
    log_info "Target device: $device"

    log_success "Environment check passed"
}

do_compile() {
    print_banner "Compiling: $PROJECT"

    setup_quartus_env || return 1

    cd "$PROJECT_DIR" || die "Cannot access project directory"

    ensure_dir "output_files"

    # Ensure CXL IP synthesis output exists
    local cxl_ip_dir="${REPO_ROOT}/external/intel_rtile_cxl_top_0_ed/intel_rtile_cxl_top_cxltyp2_ed"
    local cxl_ip_genqsys="${REPO_ROOT}/relelase/tcl/intel_rtile_cxl_top_cxltyp2_ed_genqsys.tcl"

    if [[ ! -d "${cxl_ip_dir}/synth" ]] || [[ ! -f "${cxl_ip_dir}/intel_rtile_cxl_top_cxltyp2_ed.qip" ]]; then
        log_warn "CXL IP synthesis output not found at ${cxl_ip_dir}"
        log_info "Generating CXL R-Tile IP from TCL parameterization..."
        mkdir -p "${cxl_ip_dir}"

        # Step 1: Generate .ip from TCL parameters
        qsys-script --script="${cxl_ip_genqsys}" --output-directory="${cxl_ip_dir}" \
            || die "Failed to generate CXL IP from TCL"

        # Step 2: Synthesize IP netlist
        quartus_ipgenerate "${PROJECT}" -c "${PROJECT}" \
            || die "Failed to synthesize CXL IP netlist"

        log_success "CXL IP generated"
    else
        log_success "CXL IP synthesis output present"
    fi

    local skip_sta="${SKIP_STA:-false}"
    run_quartus_flow "$PROJECT" "$skip_sta"
}

do_syn_only() {
    print_banner "Synthesis Only: $PROJECT"

    setup_quartus_env || return 1
    cd "$PROJECT_DIR" || die "Cannot access project directory"

    # Clean stale databases before synthesis (preserve qdb for IP reuse)
    rm -rf db incremental_db tmp-clearbox

    ensure_dir "output_files"
    run_quartus_step syn "$PROJECT"
}

do_program() {
    print_banner "Programming FPGA"

    setup_quartus_env || return 1
    cd "$PROJECT_DIR" || die "Cannot access project directory"

    local sof_file="output_files/${PROJECT}.sof"
    program_fpga "$sof_file"
}

do_clean() {
    print_banner "Cleaning: $PROJECT"

    clean_quartus "$PROJECT_DIR"
}

#-------------------------------------------------------------------------------
# Main
#-------------------------------------------------------------------------------
main() {
    # Parse arguments
    local config="cxl-rocket"
    local action="compile"

    # Handle help first
    if [[ "${1:-}" == "help" ]] || [[ "${1:-}" == "-h" ]] || [[ "${1:-}" == "--help" ]]; then
        print_usage
        exit 0
    fi

    # Determine config and action from arguments
    if [[ -n "${1:-}" ]]; then
        if [[ -n "${CONFIG_PROJECT[$1]:-}" ]]; then
            config="$1"
            action="${2:-compile}"
        else
            # First arg is action, use default config
            action="$1"
        fi
    fi

    # Setup configuration
    setup_config "$config" || exit 1

    # Execute action
    case "$action" in
        check)
            do_check
            ;;
        compile|build)
            do_check
            do_compile
            ;;
        syn|synthesis)
            do_syn_only
            ;;
        program)
            do_program
            ;;
        clean)
            do_clean
            ;;
        *)
            log_error "Unknown action: $action"
            print_usage
            exit 1
            ;;
    esac
}

main "$@"
