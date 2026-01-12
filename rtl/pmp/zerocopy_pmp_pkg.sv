// =============================================================================
// zerocopy_pmp_pkg.sv
// Package for Zero-Copy PMP - Hardware-Enforced Zero-Copy I/O for RISC-V TEEs
// =============================================================================
//
// This package defines types for Protocol-Aware PMP with CXL SourceID checking.
// Key innovation: PMP entries check BOTH address AND request source (SourceID).
//
// =============================================================================

package zerocopy_pmp_pkg;

  // ---------------------------------------------------------------------------
  // PMP Configuration
  // ---------------------------------------------------------------------------

  // Number of PMP entries (matches RocketChip IA780iTEERocketConfig)
  parameter int unsigned NUM_PMP_ENTRIES = 16;

  // Address width (matches Intel CXL IP: 52-bit physical address)
  parameter int unsigned ADDR_WIDTH = 52;

  // AXI parameters (match ed_mc_axi_if_pkg)
  parameter int unsigned AXI_DATA_WIDTH = 512;
  parameter int unsigned AXI_ID_WIDTH   = 8;
  parameter int unsigned AXI_STRB_WIDTH = AXI_DATA_WIDTH / 8;

  // ---------------------------------------------------------------------------
  // CXL SourceID Types
  // ---------------------------------------------------------------------------

  // SourceID width - CXL.mem uses 16-bit SourceIDs
  parameter int unsigned SOURCEID_WIDTH = 16;

  // Known CXL device SourceIDs (configurable via CSR)
  typedef enum logic [SOURCEID_WIDTH-1:0] {
    SRCID_INVALID     = 16'h0000,  // Invalid/unknown source
    SRCID_HOST_CPU    = 16'h0001,  // Host CPU (x86)
    SRCID_H100_GPU    = 16'h0100,  // NVIDIA H100 GPU
    SRCID_RISCV_MMODE = 16'hF000,  // Local RISC-V M-mode
    SRCID_RISCV_SMODE = 16'hF001,  // Local RISC-V S-mode
    SRCID_RISCV_UMODE = 16'hF002,  // Local RISC-V U-mode
    SRCID_DMA_ENGINE  = 16'hE000   // DMA engine
  } cxl_sourceid_e;

  // ---------------------------------------------------------------------------
  // PMP Entry Configuration (RISC-V PMP + SourceID extension)
  // ---------------------------------------------------------------------------

  // PMP address matching modes (per RISC-V spec)
  typedef enum logic [1:0] {
    PMP_OFF   = 2'b00,  // Disabled
    PMP_TOR   = 2'b01,  // Top of Range
    PMP_NA4   = 2'b10,  // Naturally aligned 4-byte
    PMP_NAPOT = 2'b11   // Naturally aligned power-of-2
  } pmp_addr_mode_e;

  // PMP permissions (R/W/X per RISC-V spec)
  typedef struct packed {
    logic r;  // Read permission
    logic w;  // Write permission
    logic x;  // Execute permission
  } pmp_perm_t;

  // Extended PMP entry with SourceID permissions
  typedef struct packed {
    // Standard PMP fields
    logic [ADDR_WIDTH-1:0]   addr;       // PMP address
    pmp_addr_mode_e          addr_mode;  // Address matching mode
    pmp_perm_t               perm;       // R/W/X permissions
    logic                    locked;     // Lock bit (L)

    // Zero-Copy extension: SourceID permissions
    logic                    sourceid_en;     // Enable SourceID checking
    logic [SOURCEID_WIDTH-1:0] sourceid_mask; // Allowed SourceIDs (bitmask)
    logic                    temporal_grant;  // Temporary M-mode grant active
    logic [31:0]             grant_timeout;   // Cycles until grant expires
  } zerocopy_pmp_entry_t;

  // ---------------------------------------------------------------------------
  // Grant Request/Response Interface (for M-mode firmware)
  // ---------------------------------------------------------------------------

  // Grant request from M-mode firmware
  typedef struct packed {
    logic                      valid;
    logic [3:0]                entry_idx;      // Which PMP entry to modify
    logic [SOURCEID_WIDTH-1:0] grant_sourceid; // SourceID to grant access
    logic [ADDR_WIDTH-1:0]     grant_addr;     // Start address of grant
    logic [ADDR_WIDTH-1:0]     grant_size;     // Size of granted region
    logic [31:0]               grant_cycles;   // Duration (0 = permanent)
    pmp_perm_t                 grant_perm;     // Permissions to grant
  } grant_request_t;

  // Grant response to M-mode firmware
  typedef struct packed {
    logic                      valid;
    logic                      success;
    logic [3:0]                entry_idx;
    logic [7:0]                error_code;
  } grant_response_t;

  // Error codes
  typedef enum logic [7:0] {
    ERR_NONE            = 8'h00,
    ERR_INVALID_ENTRY   = 8'h01,
    ERR_ENTRY_LOCKED    = 8'h02,
    ERR_OVERLAP         = 8'h03,
    ERR_INVALID_SOURCEID= 8'h04,
    ERR_TIMEOUT         = 8'h05
  } grant_error_e;

  // ---------------------------------------------------------------------------
  // PMP Check Request/Response
  // ---------------------------------------------------------------------------

  // Access type for PMP check
  typedef enum logic [1:0] {
    ACCESS_READ  = 2'b00,
    ACCESS_WRITE = 2'b01,
    ACCESS_EXEC  = 2'b10
  } access_type_e;

  // PMP check request
  typedef struct packed {
    logic                      valid;
    logic [ADDR_WIDTH-1:0]     addr;
    logic [SOURCEID_WIDTH-1:0] sourceid;
    access_type_e              access_type;
    logic [9:0]                burst_len;   // AXI burst length
  } pmp_check_req_t;

  // PMP check response
  typedef struct packed {
    logic                      valid;
    logic                      allowed;
    logic [3:0]                matching_entry;
    logic                      is_temporal;  // Grant will expire
  } pmp_check_resp_t;

  // ---------------------------------------------------------------------------
  // Violation Record (for debugging/attestation)
  // ---------------------------------------------------------------------------

  typedef struct packed {
    logic                      valid;
    logic [ADDR_WIDTH-1:0]     addr;
    logic [SOURCEID_WIDTH-1:0] sourceid;
    access_type_e              access_type;
    logic [63:0]               timestamp;
  } violation_record_t;

endpackage : zerocopy_pmp_pkg
