// TileLink to CXL Bridge Package
// Defines types and constants for protocol conversion

package tilelink_cxl_pkg;

// ============================================================================
// TileLink Protocol Definitions
// ============================================================================

// TileLink Opcodes - Channel A (Master Request)
typedef enum logic [2:0] {
    TL_A_PUT_FULL_DATA    = 3'h0,  // Uncached write
    TL_A_PUT_PARTIAL_DATA = 3'h1,  // Uncached partial write
    TL_A_ARITHMETIC_DATA  = 3'h2,  // Atomic arithmetic
    TL_A_LOGICAL_DATA     = 3'h3,  // Atomic logical
    TL_A_GET              = 3'h4,  // Uncached read
    TL_A_INTENT           = 3'h5,  // Prefetch hint
    TL_A_ACQUIRE_BLOCK    = 3'h6,  // Coherent acquire
    TL_A_ACQUIRE_PERM     = 3'h7   // Coherent upgrade
} tl_a_opcode_e;

// TileLink Opcodes - Channel B (Slave Request/Probe)
typedef enum logic [2:0] {
    TL_B_PUT_FULL_DATA    = 3'h0,
    TL_B_PUT_PARTIAL_DATA = 3'h1,
    TL_B_ARITHMETIC_DATA  = 3'h2,
    TL_B_LOGICAL_DATA     = 3'h3,
    TL_B_GET              = 3'h4,
    TL_B_INTENT           = 3'h5,
    TL_B_PROBE_BLOCK      = 3'h6,  // Coherence probe
    TL_B_PROBE_PERM       = 3'h7   // Permission probe
} tl_b_opcode_e;

// TileLink Opcodes - Channel C (Master Response)
typedef enum logic [2:0] {
    TL_C_ACCESS_ACK       = 3'h0,  // Writeback without data
    TL_C_ACCESS_ACK_DATA  = 3'h1,  // Writeback with data
    TL_C_HINT_ACK         = 3'h2,  // Hint acknowledgment
    TL_C_INVALID_3        = 3'h3,
    TL_C_PROBE_ACK        = 3'h4,  // Probe ack without data
    TL_C_PROBE_ACK_DATA   = 3'h5,  // Probe ack with data
    TL_C_RELEASE          = 3'h6,  // Voluntary release
    TL_C_RELEASE_DATA     = 3'h7   // Voluntary release with data
} tl_c_opcode_e;

// TileLink Opcodes - Channel D (Slave Response)
typedef enum logic [2:0] {
    TL_D_ACCESS_ACK       = 3'h0,  // Put acknowledgment
    TL_D_ACCESS_ACK_DATA  = 3'h1,  // Get response
    TL_D_HINT_ACK         = 3'h2,  // Hint acknowledgment
    TL_D_INVALID_3        = 3'h3,
    TL_D_GRANT            = 3'h4,  // Acquire response (no data)
    TL_D_GRANT_DATA       = 3'h5,  // Acquire response (with data)
    TL_D_RELEASE_ACK      = 3'h6,  // Release acknowledgment
    TL_D_INVALID_7        = 3'h7
} tl_d_opcode_e;

// TileLink Permission Parameters (Grow - Channel A)
typedef enum logic [2:0] {
    TL_GROW_N_TO_B = 3'h0,  // None to Branch (shared read)
    TL_GROW_N_TO_T = 3'h1,  // None to Trunk (exclusive write)
    TL_GROW_B_TO_T = 3'h2   // Branch to Trunk (upgrade)
} tl_grow_param_e;

// TileLink Permission Parameters (Cap - Channel B, D)
typedef enum logic [2:0] {
    TL_CAP_TO_T = 3'h0,  // Cap to Trunk (grant exclusive)
    TL_CAP_TO_B = 3'h1,  // Cap to Branch (grant shared)
    TL_CAP_TO_N = 3'h2   // Cap to None (invalidate)
} tl_cap_param_e;

// TileLink Permission Parameters (Shrink/Report - Channel C)
typedef enum logic [2:0] {
    TL_REPORT_T_TO_T = 3'h0,  // Report: still have Trunk
    TL_REPORT_B_TO_B = 3'h1,  // Report: still have Branch
    TL_REPORT_N_TO_N = 3'h2,  // Report: have nothing
    TL_SHRINK_T_TO_B = 3'h3,  // Shrink: Trunk to Branch
    TL_SHRINK_T_TO_N = 3'h4,  // Shrink: Trunk to None
    TL_SHRINK_B_TO_N = 3'h5   // Shrink: Branch to None
} tl_shrink_param_e;

// ============================================================================
// CXL.cache Protocol Definitions
// ============================================================================

// CXL.cache D2H (Device to Host) Request Opcodes - Read
typedef enum logic [2:0] {
    CXL_RD_CURR     = 3'h0,  // Read current (exclusive)
    CXL_RD_OWN      = 3'h1,  // Read for ownership (exclusive)
    CXL_RD_SHARED   = 3'h2,  // Read shared
    CXL_RD_ANY      = 3'h3,  // Read any permission
    CXL_RD_OWN_NO_DATA = 3'h4  // Upgrade to ownership (no data)
} cxl_d2h_read_opcode_e;

// CXL.cache D2H Request Opcodes - Write
typedef enum logic [3:0] {
    CXL_WR_INV      = 4'h0,  // Write and invalidate (push to memory)
    CXL_WR_PART_M   = 4'h1,  // Write partial (modified state)
    CXL_WR_BACK     = 4'h2,  // Writeback (eviction)
    CXL_CLEAN_EVICT = 4'h3,  // Clean eviction
    CXL_DIRTY_EVICT = 4'h4,  // Dirty eviction
    CXL_EVICT_CLEAN = 4'h5   // Evict clean line
} cxl_d2h_write_opcode_e;

// CXL.cache H2D (Host to Device) Snoop Opcodes
typedef enum logic [3:0] {
    CXL_SNP_DATA    = 4'h0,  // Snoop for data
    CXL_SNP_INV     = 4'h1,  // Snoop and invalidate
    CXL_SNP_CUR     = 4'h2,  // Snoop current state
    CXL_SNP_UNIQ    = 4'h3   // Snoop for unique ownership
} cxl_h2d_snoop_opcode_e;

// ============================================================================
// AXI4 User Field Structures (CXL Extensions)
// ============================================================================

// AXI4 Write Address Channel User Field
typedef struct packed {
    logic                target_hdm;          // 1=Device memory, 0=Host memory
    logic                do_not_send_d2hreq;  // Bypass D2H request
    logic [2:0]          opcode;              // CXL.cache write opcode
} axi4_awuser_t;

// AXI4 Read Address Channel User Field
typedef struct packed {
    logic                target_hdm;          // 1=Device memory, 0=Host memory
    logic                do_not_send_d2hreq;  // Bypass D2H request
    logic [2:0]          opcode;              // CXL.cache read opcode
} axi4_aruser_t;

// AXI4 Write Data Channel User Field
typedef struct packed {
    logic poison;  // Data poison indicator
} axi4_wuser_t;

// AXI4 Read Data Channel User Field
typedef struct packed {
    logic poison;  // Data poison indicator
} axi4_ruser_t;

// ============================================================================
// Transaction State
// ============================================================================

typedef enum logic [2:0] {
    STATE_IDLE          = 3'h0,
    STATE_WAIT_AR       = 3'h1,
    STATE_WAIT_R        = 3'h2,
    STATE_WAIT_AW       = 3'h3,
    STATE_WAIT_W        = 3'h4,
    STATE_WAIT_B        = 3'h5,
    STATE_SEND_GRANT    = 3'h6,
    STATE_WAIT_GRANT_ACK= 3'h7
} txn_state_e;

// Transaction Tracker Entry
typedef struct packed {
    logic        valid;
    logic [7:0]  tl_source;       // TileLink source ID
    logic [11:0] axi_id;          // AXI transaction ID
    logic [51:0] address;         // Physical address
    logic [2:0]  size;            // Transfer size (2^size bytes)
    logic [2:0]  tl_opcode;       // Original TileLink opcode
    logic [2:0]  tl_param;        // TileLink parameter (permissions)
    txn_state_e  state;           // Current transaction state
    logic        is_read;         // Read vs Write transaction
    logic [511:0] data;           // Data buffer
    logic        corrupt;         // Data corruption indicator
    logic        denied;          // Transaction denied
    logic [15:0] timeout_counter; // Timeout counter (65535 cycles max)
} transaction_entry_t;

// ============================================================================
// Configuration Parameters
// ============================================================================

// Address width parameters
parameter int ADDR_WIDTH = 52;  // CXL supports up to 52-bit addressing
parameter int DATA_WIDTH = 512; // 64 bytes (CXL cache line)
parameter int DATA_BYTES = DATA_WIDTH / 8;

// ID width parameters
parameter int TL_SOURCE_WIDTH = 8;   // TileLink source ID bits
parameter int AXI_ID_WIDTH    = 12;  // AXI4 ID bits (4096 IDs)
parameter int TL_SINK_WIDTH   = 12;  // TileLink sink ID bits

// Transaction tracking
parameter int NUM_TRACKERS = 16;  // Number of outstanding transactions

// Cache line parameters
parameter int CACHELINE_SIZE = 64;   // Bytes per cache line
parameter int CACHELINE_BITS = 512;  // Bits per cache line

// ============================================================================
// Helper Functions
// ============================================================================

// Convert TileLink size to byte count
function automatic int tl_size_to_bytes(logic [2:0] size);
    return (1 << size);
endfunction

// Convert TileLink size to AXI size
function automatic logic [2:0] tl_size_to_axi_size(logic [2:0] tl_size);
    // AXI size encoding: 0=1B, 1=2B, 2=4B, 3=8B, 4=16B, 5=32B, 6=64B
    return tl_size;
endfunction

// Check if address is cache-line aligned
function automatic logic is_cacheline_aligned(logic [ADDR_WIDTH-1:0] addr);
    return (addr[5:0] == 6'h0);  // Bottom 6 bits must be zero for 64B alignment
endfunction

// Extract cache line address
function automatic logic [ADDR_WIDTH-1:0] get_cacheline_addr(logic [ADDR_WIDTH-1:0] addr);
    return {addr[ADDR_WIDTH-1:6], 6'h0};  // Clear bottom 6 bits
endfunction

// Convert TileLink Acquire to CXL.cache opcode
function automatic logic [2:0] acquire_to_cxl_read_opcode(
    logic [2:0] tl_param  // Grow parameter
);
    case (tl_param)
        TL_GROW_N_TO_B: return CXL_RD_SHARED;      // Request shared
        TL_GROW_N_TO_T: return CXL_RD_OWN;         // Request exclusive
        TL_GROW_B_TO_T: return CXL_RD_OWN_NO_DATA; // Upgrade (no data needed)
        default:        return CXL_RD_SHARED;
    endcase
endfunction

// Convert TileLink Release to CXL.cache opcode
function automatic logic [3:0] release_to_cxl_write_opcode(
    logic [2:0] tl_param,  // Shrink parameter
    logic       has_data   // Release has data
);
    case (tl_param)
        TL_SHRINK_T_TO_N: return has_data ? CXL_DIRTY_EVICT : CXL_CLEAN_EVICT;
        TL_SHRINK_T_TO_B: return CXL_WR_PART_M;  // Writeback but keep shared copy
        TL_SHRINK_B_TO_N: return CXL_CLEAN_EVICT;
        default:          return CXL_DIRTY_EVICT;
    endcase
endfunction

// Convert CXL snoop to TileLink Probe parameter
function automatic logic [2:0] snoop_to_tl_probe_param(
    logic [3:0] snoop_opcode
);
    case (snoop_opcode)
        CXL_SNP_INV:  return TL_CAP_TO_N;  // Invalidate
        CXL_SNP_DATA: return TL_CAP_TO_B;  // Downgrade to shared
        CXL_SNP_CUR:  return TL_CAP_TO_B;  // Read current state
        CXL_SNP_UNIQ: return TL_CAP_TO_N;  // Give up ownership
        default:      return TL_CAP_TO_N;
    endcase
endfunction

// Determine TileLink Grant parameter based on requested permissions
function automatic logic [2:0] grant_param_from_acquire(
    logic [2:0] acquire_param,
    logic       grant_exclusive  // CXL granted exclusive vs shared
);
    case (acquire_param)
        TL_GROW_N_TO_B: return TL_CAP_TO_B;  // Requested shared, grant shared
        TL_GROW_N_TO_T: return grant_exclusive ? TL_CAP_TO_T : TL_CAP_TO_B;
        TL_GROW_B_TO_T: return grant_exclusive ? TL_CAP_TO_T : TL_CAP_TO_B;
        default:        return TL_CAP_TO_B;
    endcase
endfunction

endpackage : tilelink_cxl_pkg
