#!/usr/bin/env bash
# =============================================================================
# link_rtl.sh
# Link generated RTL and integrate Zero-Copy PMP into Intel CXL design
# =============================================================================
#
# This script performs:
#   1. Links Chipyard-generated RTL to the QSYS project
#   2. Integrates Zero-Copy PMP into ed_top_wrapper_typ2.sv
#   3. Updates Quartus QSF with PMP RTL files
#
# Usage: ./scripts/link_rtl.sh [options]
#
# Options:
#   --no-pmp        Skip PMP integration
#   --force         Overwrite existing modifications
#   --verify        Only verify, don't modify
#   --help          Show this help
#
# =============================================================================

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"

# Paths
RTL_OUTPUT="${REPO_ROOT}/output/rtl"
PMP_RTL="${REPO_ROOT}/rtl/pmp"
CXL_DESIGN="${REPO_ROOT}/external/intel_rtile_cxl_top_0_ed/hardware_test_design"
QSYS_DIR="${REPO_ROOT}/qsys"
ED_TOP_WRAPPER="${CXL_DESIGN}/ed_top_wrapper_typ2.sv"
QSF_FILE="${CXL_DESIGN}/cxltyp2_ed.qsf"

# Options
SKIP_PMP=0
FORCE=0
VERIFY_ONLY=0

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

# =============================================================================
# Helper Functions
# =============================================================================

log_info() { echo -e "${GREEN}[INFO]${NC} $1"; }
log_warn() { echo -e "${YELLOW}[WARN]${NC} $1"; }
log_error() { echo -e "${RED}[ERROR]${NC} $1"; }
log_step() { echo -e "\n${BLUE}=== $1 ===${NC}\n"; }

show_help() {
    head -25 "$0" | grep "^#" | sed 's/^# //' | sed 's/^#//'
    exit 0
}

backup_file() {
    local file="$1"
    if [ -f "$file" ] && [ ! -f "${file}.orig" ]; then
        cp "$file" "${file}.orig"
        log_info "Backed up: $(basename "$file") -> $(basename "$file").orig"
    fi
}

# =============================================================================
# Parse Arguments
# =============================================================================

while [[ $# -gt 0 ]]; do
    case "$1" in
        --no-pmp)
            SKIP_PMP=1
            shift
            ;;
        --force)
            FORCE=1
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
# Main Script
# =============================================================================

echo ""
echo -e "${BLUE}╔════════════════════════════════════════════════════════════════╗${NC}"
echo -e "${BLUE}║  Link RTL - Zero-Copy TEE Integration                         ║${NC}"
echo -e "${BLUE}╚════════════════════════════════════════════════════════════════╝${NC}"
echo ""

# =============================================================================
# Step 1: Verify Prerequisites
# =============================================================================

log_step "Step 1: Verifying Prerequisites"

# Check RTL output exists
if [ ! -d "${RTL_OUTPUT}/gen-collateral" ]; then
    log_error "RTL output not found at ${RTL_OUTPUT}/gen-collateral"
    log_error "Run ./scripts/build_chipyard_rtl.sh first"
    exit 1
fi
log_info "Found Chipyard RTL: ${RTL_OUTPUT}/gen-collateral"

# Check PMP RTL exists
if [ $SKIP_PMP -eq 0 ]; then
    PMP_FILES=(
        "zerocopy_pmp_pkg.sv"
        "zerocopy_pmp_checker.sv"
        "zerocopy_pmp_csr.sv"
        "zerocopy_pmp_top.sv"
        "zerocopy_pmp_wrapper.sv"
    )

    for file in "${PMP_FILES[@]}"; do
        if [ ! -f "${PMP_RTL}/${file}" ]; then
            log_error "PMP RTL file missing: ${PMP_RTL}/${file}"
            exit 1
        fi
    done
    log_info "Found Zero-Copy PMP RTL: ${PMP_RTL}"
fi

# Check Intel CXL design exists
if [ ! -f "${ED_TOP_WRAPPER}" ]; then
    log_error "Intel CXL design not found: ${ED_TOP_WRAPPER}"
    exit 1
fi
log_info "Found Intel CXL design: ${CXL_DESIGN}"

# =============================================================================
# Step 2: Link Chipyard RTL to QSYS
# =============================================================================

log_step "Step 2: Linking Chipyard RTL"

mkdir -p "${QSYS_DIR}/rv64"

# Create symlink to generated RTL
if [ -L "${QSYS_DIR}/rv64/gen-collateral" ]; then
    rm "${QSYS_DIR}/rv64/gen-collateral"
fi

if [ $VERIFY_ONLY -eq 0 ]; then
    ln -sf "${RTL_OUTPUT}/gen-collateral" "${QSYS_DIR}/rv64/gen-collateral"
    log_info "Linked: ${QSYS_DIR}/rv64/gen-collateral -> ${RTL_OUTPUT}/gen-collateral"

    # Copy filelists
    cp -f "${RTL_OUTPUT}"/*.f "${QSYS_DIR}/rv64/" 2>/dev/null || true
    log_info "Copied filelists to ${QSYS_DIR}/rv64/"

    # Create top-level symlink
    ln -sf gen-collateral/DigitalTop.sv "${QSYS_DIR}/rv64/rv64.sv"
    log_info "Created: ${QSYS_DIR}/rv64/rv64.sv -> DigitalTop.sv"
else
    log_info "Would link: ${QSYS_DIR}/rv64/gen-collateral -> ${RTL_OUTPUT}/gen-collateral"
fi

# =============================================================================
# Step 3: Update Quartus QSF File
# =============================================================================

log_step "Step 3: Updating Quartus Project File"

if [ $SKIP_PMP -eq 0 ]; then
    # Check if PMP already added
    if grep -q "zerocopy_pmp_pkg.sv" "${QSF_FILE}" 2>/dev/null; then
        log_info "Zero-Copy PMP already in QSF file"
    elif [ $VERIFY_ONLY -eq 0 ]; then
        backup_file "${QSF_FILE}"

        cat >> "${QSF_FILE}" << 'QSFEOF'

# =============================================================================
# Zero-Copy PMP - Hardware-Enforced Zero-Copy I/O for RISC-V TEEs over CXL
# Added by link_rtl.sh
# =============================================================================
set_global_assignment -name SYSTEMVERILOG_FILE ../../../rtl/pmp/zerocopy_pmp_pkg.sv
set_global_assignment -name SYSTEMVERILOG_FILE ../../../rtl/pmp/zerocopy_pmp_checker.sv
set_global_assignment -name SYSTEMVERILOG_FILE ../../../rtl/pmp/zerocopy_pmp_csr.sv
set_global_assignment -name SYSTEMVERILOG_FILE ../../../rtl/pmp/zerocopy_pmp_top.sv
set_global_assignment -name SYSTEMVERILOG_FILE ../../../rtl/pmp/zerocopy_pmp_wrapper.sv

QSFEOF
        log_info "Added Zero-Copy PMP RTL to ${QSF_FILE}"
    else
        log_info "Would add Zero-Copy PMP RTL to QSF file"
    fi
fi

# =============================================================================
# Step 4: Integrate PMP into ed_top_wrapper_typ2.sv
# =============================================================================

if [ $SKIP_PMP -eq 0 ]; then
    log_step "Step 4: Integrating PMP into ed_top_wrapper_typ2.sv"

    # Check if already integrated
    if grep -q "zerocopy_pmp_wrapper" "${ED_TOP_WRAPPER}" 2>/dev/null; then
        if [ $FORCE -eq 1 ]; then
            log_warn "PMP already integrated, --force specified, restoring original..."
            if [ -f "${ED_TOP_WRAPPER}.orig" ]; then
                cp "${ED_TOP_WRAPPER}.orig" "${ED_TOP_WRAPPER}"
            else
                log_error "Original file not found, cannot restore"
                exit 1
            fi
        else
            log_info "Zero-Copy PMP already integrated in ed_top_wrapper_typ2.sv"
            log_info "Use --force to re-apply integration"
        fi
    fi

    if ! grep -q "zerocopy_pmp_wrapper" "${ED_TOP_WRAPPER}" 2>/dev/null; then
        if [ $VERIFY_ONLY -eq 0 ]; then
            backup_file "${ED_TOP_WRAPPER}"

            # Add the import statement after existing imports
            if ! grep -q "import zerocopy_pmp_pkg" "${ED_TOP_WRAPPER}"; then
                sed -i '/^import ed_mc_axi_if_pkg::\*;/a import zerocopy_pmp_pkg::*;' "${ED_TOP_WRAPPER}"
                log_info "Added zerocopy_pmp_pkg import"
            fi

            # Create the PMP instantiation code
            PMP_CODE='// =============================================================================
// Zero-Copy PMP Integration
// Hardware-Enforced Zero-Copy I/O for RISC-V TEEs over CXL
// Replaces bypass path with Protocol-Aware PMP firewall
// =============================================================================

// Internal signals for PMP
logic pmp_violation_irq_int;
logic pmp_enabled_int;

// CXL SourceID - extract from packet headers in production
// For initial testing, use host CPU default
logic [15:0] cxl_sourceid_extracted;
assign cxl_sourceid_extracted = 16'\''h0001;

// Instantiate Zero-Copy PMP Wrapper
zerocopy_pmp_wrapper #(
    .NUM_CHANNELS    (ed_cxlip_top_pkg::MC_CHANNEL),
    .AXIL_ADDR_WIDTH (12),
    .AXIL_DATA_WIDTH (32)
) u_zerocopy_pmp (
    .clk             (ip2hdm_clk),
    .rst_n           (ip2hdm_reset_n_f),

    // AXI4 from CXL IP
    .s_mc_axi4       (cxlip2iafu_to_mc_axi4),
    .m_mc_axi4       (iafu2mc_to_mc_axi4),

    // AXI4 responses
    .m_mc_axi4_resp  (mc2iafu_from_mc_axi4),
    .s_mc_axi4_resp  (iafu2cxlip_from_mc_axi4),

    // Configuration interface - tie off for initial testing
    // Connect to RISC-V AXI-Lite master for M-mode PMP configuration
    .cfg_axil_awaddr (12'\''h0),
    .cfg_axil_awvalid(1'\''b0),
    .cfg_axil_awready(),
    .cfg_axil_wdata  (32'\''h0),
    .cfg_axil_wstrb  (4'\''h0),
    .cfg_axil_wvalid (1'\''b0),
    .cfg_axil_wready (),
    .cfg_axil_bresp  (),
    .cfg_axil_bvalid (),
    .cfg_axil_bready (1'\''b1),
    .cfg_axil_araddr (12'\''h0),
    .cfg_axil_arvalid(1'\''b0),
    .cfg_axil_arready(),
    .cfg_axil_rdata  (),
    .cfg_axil_rresp  (),
    .cfg_axil_rvalid (),
    .cfg_axil_rready (1'\''b1),

    // CXL SourceID
    .cxl_sourceid    (cxl_sourceid_extracted),

    // Status outputs
    .violation_irq   (pmp_violation_irq_int),
    .pmp_enabled     (pmp_enabled_int)
);

// End Zero-Copy PMP Integration'

            # Check if the bypass pattern exists
            if grep -q "assign iafu2mc_to_mc_axi4.*=.*cxlip2iafu_to_mc_axi4" "${ED_TOP_WRAPPER}"; then
                # Get line numbers
                LINE1=$(grep -n "assign iafu2mc_to_mc_axi4.*=.*cxlip2iafu_to_mc_axi4" "${ED_TOP_WRAPPER}" | head -1 | cut -d: -f1)
                LINE2=$(grep -n "assign iafu2cxlip_from_mc_axi4.*=.*mc2iafu_from_mc_axi4" "${ED_TOP_WRAPPER}" | head -1 | cut -d: -f1)

                if [ -n "$LINE1" ] && [ -n "$LINE2" ]; then
                    # Comment out the bypass lines and insert PMP code
                    sed -i "${LINE1}s|^|// REPLACED BY ZEROCOPY_PMP: |" "${ED_TOP_WRAPPER}"
                    # LINE2 shifts by 0 since we're just prefixing
                    sed -i "${LINE2}s|^|// REPLACED BY ZEROCOPY_PMP: |" "${ED_TOP_WRAPPER}"

                    # Insert PMP code after LINE2
                    # Use awk for multi-line insertion
                    awk -v line="$LINE2" -v code="$PMP_CODE" '
                        NR==line {print; print ""; print code; next}
                        {print}
                    ' "${ED_TOP_WRAPPER}" > "${ED_TOP_WRAPPER}.tmp"
                    mv "${ED_TOP_WRAPPER}.tmp" "${ED_TOP_WRAPPER}"

                    log_info "Integrated Zero-Copy PMP into ed_top_wrapper_typ2.sv"
                    log_info "Original bypass lines commented out (search for REPLACED BY ZEROCOPY_PMP)"
                else
                    log_warn "Could not find both bypass lines"
                    log_warn "Manual integration may be required"
                fi
            else
                log_warn "Could not find bypass pattern in ed_top_wrapper_typ2.sv"
                log_warn "The file may already be modified or have a different structure"
                log_info "See ${PMP_RTL}/INTEGRATION.md for manual instructions"
            fi
        else
            log_info "Would integrate Zero-Copy PMP into ed_top_wrapper_typ2.sv"
        fi
    fi
else
    log_info "Skipping PMP integration (--no-pmp)"
fi

# =============================================================================
# Step 5: Verify Integration
# =============================================================================

log_step "Step 5: Verification"

echo ""
echo "Chipyard RTL:"
if [ -d "${QSYS_DIR}/rv64/gen-collateral" ]; then
    FILE_COUNT=$(ls -1 "${QSYS_DIR}/rv64/gen-collateral"/*.sv 2>/dev/null | wc -l)
    echo -e "  ${GREEN}✓${NC} Linked: ${QSYS_DIR}/rv64/ ($FILE_COUNT .sv files)"
else
    echo -e "  ${RED}✗${NC} Not linked"
fi

echo ""
echo "Zero-Copy PMP RTL:"
if [ $SKIP_PMP -eq 0 ]; then
    for file in "${PMP_FILES[@]}"; do
        if [ -f "${PMP_RTL}/${file}" ]; then
            echo -e "  ${GREEN}✓${NC} ${file}"
        else
            echo -e "  ${RED}✗${NC} ${file} (missing)"
        fi
    done
else
    echo -e "  ${YELLOW}○${NC} Skipped"
fi

echo ""
echo "Quartus Project:"
if grep -q "zerocopy_pmp_pkg.sv" "${QSF_FILE}" 2>/dev/null; then
    echo -e "  ${GREEN}✓${NC} PMP RTL added to QSF"
else
    echo -e "  ${YELLOW}○${NC} PMP RTL not in QSF"
fi

echo ""
echo "ed_top_wrapper_typ2.sv:"
if grep -q "zerocopy_pmp_wrapper" "${ED_TOP_WRAPPER}" 2>/dev/null; then
    echo -e "  ${GREEN}✓${NC} PMP integrated"
else
    echo -e "  ${YELLOW}○${NC} PMP not integrated (using bypass)"
fi

# =============================================================================
# Summary
# =============================================================================

echo ""
echo -e "${BLUE}════════════════════════════════════════════════════════════════${NC}"
echo -e "${GREEN}  Link RTL Complete${NC}"
echo -e "${BLUE}════════════════════════════════════════════════════════════════${NC}"
echo ""
echo "  Chipyard RTL:    ${QSYS_DIR}/rv64/"
echo "  Zero-Copy PMP:   ${PMP_RTL}/"
echo "  Quartus Project: ${QSF_FILE}"
echo ""
echo "  Next steps:"
echo "    1. Review integration: less ${ED_TOP_WRAPPER}"
echo "    2. Build FPGA:         ./scripts/build_fpga_cxl.sh compile"
echo ""
if [ $SKIP_PMP -eq 0 ]; then
echo "  To connect PMP to RISC-V M-mode:"
echo "    - Wire cfg_axil_* to RocketChip AXI-Lite master"
echo "    - See ${PMP_RTL}/INTEGRATION.md for details"
echo ""
fi
