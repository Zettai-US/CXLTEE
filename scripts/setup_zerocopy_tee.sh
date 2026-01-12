#!/usr/bin/env bash
# =============================================================================
# setup_zerocopy_tee.sh
# Complete setup for Zero-Copy TEE CXL research
# =============================================================================
#
# Research: "Hardware-Enforced Zero-Copy I/O for RISC-V TEEs over CXL"
#
# This script performs complete environment setup:
#   1. Fetch and patch external dependencies
#   2. Enable TEE configuration (U/S modes, 16 PMPs)
#   3. Verify Zero-Copy PMP RTL files
#   4. Optionally build Chipyard RTL
#   5. Add PMP integration to Quartus project
#
# Usage:
#   ./scripts/setup_zerocopy_tee.sh [options]
#
# Options:
#   --all           Full setup including RTL build
#   --no-build      Skip Chipyard RTL build
#   --config NAME   Use specific config (default: IA780iTEERocketConfig)
#   --skip-fetch    Skip fetch_and_patch step
#   --verify        Only verify setup, don't modify
#   --help          Show this help
#
# =============================================================================

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
NC='\033[0m'

# Defaults
DO_BUILD=0
SKIP_FETCH=0
VERIFY_ONLY=0
CONFIG_NAME="IA780iTEERocketConfig"

# =============================================================================
# Helper Functions
# =============================================================================

log_step() {
    echo ""
    echo -e "${BLUE}════════════════════════════════════════════════════════════${NC}"
    echo -e "${BLUE}  $1${NC}"
    echo -e "${BLUE}════════════════════════════════════════════════════════════${NC}"
    echo ""
}

log_info() {
    echo -e "${GREEN}[INFO]${NC} $1"
}

log_warn() {
    echo -e "${YELLOW}[WARN]${NC} $1"
}

log_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

log_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

show_help() {
    head -30 "$0" | grep "^#" | sed 's/^# //' | sed 's/^#//'
    exit 0
}

check_prereqs() {
    log_step "Checking Prerequisites"

    local missing=0

    # Check git
    if command -v git &> /dev/null; then
        log_info "git: $(git --version)"
    else
        log_error "git not found"
        missing=1
    fi

    # Check Java
    if command -v java &> /dev/null; then
        local java_ver=$(java -version 2>&1 | head -1)
        log_info "java: $java_ver"
    else
        log_warn "java not found (needed for Chipyard build)"
    fi

    # Check required directories
    if [ ! -d "$REPO_ROOT/relelase/patches" ]; then
        log_error "Patch directory not found: $REPO_ROOT/relelase/patches"
        missing=1
    fi

    if [ ! -d "$REPO_ROOT/rtl/pmp" ]; then
        log_error "PMP RTL directory not found: $REPO_ROOT/rtl/pmp"
        missing=1
    fi

    if [ $missing -eq 1 ]; then
        log_error "Prerequisites check failed"
        exit 1
    fi

    log_success "Prerequisites check passed"
}

# =============================================================================
# Parse Arguments
# =============================================================================

while [[ $# -gt 0 ]]; do
    case "$1" in
        --all)
            DO_BUILD=1
            shift
            ;;
        --no-build)
            DO_BUILD=0
            shift
            ;;
        --config)
            CONFIG_NAME="$2"
            shift 2
            ;;
        --skip-fetch)
            SKIP_FETCH=1
            shift
            ;;
        --verify)
            VERIFY_ONLY=1
            shift
            ;;
        --help|-h)
            show_help
            ;;
        *)
            log_error "Unknown option: $1"
            show_help
            ;;
    esac
done

# =============================================================================
# Main Setup
# =============================================================================

echo ""
echo -e "${CYAN}╔══════════════════════════════════════════════════════════════════╗${NC}"
echo -e "${CYAN}║                                                                  ║${NC}"
echo -e "${CYAN}║   Hardware-Enforced Zero-Copy I/O for RISC-V TEEs over CXL      ║${NC}"
echo -e "${CYAN}║                                                                  ║${NC}"
echo -e "${CYAN}║   Complete Environment Setup                                    ║${NC}"
echo -e "${CYAN}║                                                                  ║${NC}"
echo -e "${CYAN}╚══════════════════════════════════════════════════════════════════╝${NC}"
echo ""

check_prereqs

# =============================================================================
# Step 1: Fetch and Patch Sources
# =============================================================================

if [ $SKIP_FETCH -eq 0 ]; then
    log_step "Step 1: Fetching and Patching Sources"

    if [ $VERIFY_ONLY -eq 1 ]; then
        "$SCRIPT_DIR/fetch_and_patch_sources.sh" --verify
    else
        "$SCRIPT_DIR/fetch_and_patch_sources.sh"
    fi
else
    log_info "Skipping fetch (--skip-fetch)"
fi

# =============================================================================
# Step 2: Enable TEE Configuration
# =============================================================================

log_step "Step 2: Enabling TEE Configuration"

if [ -f "$SCRIPT_DIR/enable_tee_config.sh" ]; then
    if [ $VERIFY_ONLY -eq 0 ]; then
        "$SCRIPT_DIR/enable_tee_config.sh"
    else
        log_info "Would run: enable_tee_config.sh (verify mode)"
    fi
else
    log_warn "enable_tee_config.sh not found"
fi

# =============================================================================
# Step 3: Verify Zero-Copy PMP RTL
# =============================================================================

log_step "Step 3: Verifying Zero-Copy PMP RTL"

PMP_DIR="$REPO_ROOT/rtl/pmp"
ZEROCOPY_FILES=(
    "zerocopy_pmp_pkg.sv"
    "zerocopy_pmp_checker.sv"
    "zerocopy_pmp_csr.sv"
    "zerocopy_pmp_top.sv"
)

LEGACY_FILES=(
    "pmp_checker_pkg.sv"
    "pmp_checker.sv"
    "pmp_csr_export.sv"
    "axi_pmp_firewall.sv"
    "cxl_pmp_top.sv"
)

log_info "Zero-Copy PMP files:"
for file in "${ZEROCOPY_FILES[@]}"; do
    if [ -f "$PMP_DIR/$file" ]; then
        log_info "  ${GREEN}✓${NC} $file"
    else
        log_warn "  ${RED}✗${NC} $file (MISSING)"
    fi
done

log_info ""
log_info "Legacy PMP files (for reference):"
for file in "${LEGACY_FILES[@]}"; do
    if [ -f "$PMP_DIR/$file" ]; then
        log_info "  ${GREEN}✓${NC} $file"
    else
        log_info "  ${YELLOW}○${NC} $file (optional)"
    fi
done

# =============================================================================
# Step 4: Add PMP Integration to Quartus
# =============================================================================

log_step "Step 4: Adding PMP Integration to Quartus Project"

CXL_QSF="$REPO_ROOT/external/intel_rtile_cxl_top_0_ed/hardware_test_design/cxltyp2_ed.qsf"

if [ -f "$CXL_QSF" ]; then
    # Check if Zero-Copy PMP already added
    if grep -q "zerocopy_pmp_top.sv" "$CXL_QSF" 2>/dev/null; then
        log_info "Zero-Copy PMP already integrated in Quartus project"
    elif [ $VERIFY_ONLY -eq 0 ]; then
        log_info "Adding Zero-Copy PMP RTL to Quartus project..."

        cat >> "$CXL_QSF" << EOF

# ============================================================================
# Zero-Copy PMP - Hardware-Enforced Zero-Copy I/O for RISC-V TEEs over CXL
# Added by setup_zerocopy_tee.sh
# ============================================================================
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_DIR/zerocopy_pmp_pkg.sv
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_DIR/zerocopy_pmp_checker.sv
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_DIR/zerocopy_pmp_csr.sv
set_global_assignment -name SYSTEMVERILOG_FILE $PMP_DIR/zerocopy_pmp_top.sv

EOF
        log_success "Zero-Copy PMP RTL added to Quartus project"
    else
        log_info "Would add Zero-Copy PMP to Quartus (verify mode)"
    fi
else
    log_warn "Quartus QSF file not found: $CXL_QSF"
fi

# =============================================================================
# Step 5: Build Chipyard RTL (Optional)
# =============================================================================

if [ $DO_BUILD -eq 1 ]; then
    log_step "Step 5: Building Chipyard RTL"

    if [ $VERIFY_ONLY -eq 0 ]; then
        log_info "Building configuration: $CONFIG_NAME"
        log_warn "This will take 2-4 hours for first build..."

        "$SCRIPT_DIR/build_chipyard_rtl.sh" "$CONFIG_NAME"

        if [ $? -eq 0 ]; then
            log_success "Chipyard RTL build complete"

            # Link RTL
            log_info "Linking generated RTL..."
            "$SCRIPT_DIR/link_rtl.sh"
        else
            log_error "Chipyard RTL build failed"
        fi
    else
        log_info "Would build: $CONFIG_NAME (verify mode)"
    fi
else
    log_info "Skipping RTL build (use --all to include)"
fi

# =============================================================================
# Summary
# =============================================================================

log_step "Setup Complete"

echo -e "
${GREEN}Zero-Copy TEE Environment Ready${NC}

${CYAN}Components:${NC}
  - Chipyard:        $REPO_ROOT/external/chipyard
  - Intel CXL IP:    $REPO_ROOT/external/intel_rtile_cxl_top_0_ed
  - Zero-Copy PMP:   $REPO_ROOT/rtl/pmp/zerocopy_*.sv

${CYAN}Key RTL Files:${NC}
  - zerocopy_pmp_pkg.sv     Package with SourceID types
  - zerocopy_pmp_checker.sv Protocol-aware PMP checker
  - zerocopy_pmp_csr.sv     Dynamic CSR interface
  - zerocopy_pmp_top.sv     Top-level integration

${CYAN}Available Configurations:${NC}
  - IA780iTEERocketConfig   TEE-enabled Rocket (U/S modes, 16 PMPs)
  - IA780iTEEDualCoreConfig Dual-core TEE
  - IA780iTEEMinimalConfig  Minimal TEE for simulation

${CYAN}Next Steps:${NC}
  1. Build RTL (if not done):
     ${YELLOW}./scripts/build_chipyard_rtl.sh IA780iTEERocketConfig${NC}

  2. Link generated RTL:
     ${YELLOW}./scripts/link_rtl.sh${NC}

  3. Integrate Zero-Copy PMP in ed_top_wrapper_typ2.sv:
     - Instantiate zerocopy_pmp_top between CXL IP and DDR controller
     - Connect cfg_axil_* to RocketChip AXI-Lite master

  4. Build FPGA bitstream:
     ${YELLOW}./scripts/build_fpga_cxl.sh compile${NC}

${CYAN}Research Reference:${NC}
  \"Hardware-Enforced Zero-Copy I/O for RISC-V TEEs over CXL\"

  Key Innovation: Protocol-Aware PMP that checks both address AND
  CXL SourceID, enabling dynamic M-mode grants for zero-copy I/O
  without bounce buffers.

"
