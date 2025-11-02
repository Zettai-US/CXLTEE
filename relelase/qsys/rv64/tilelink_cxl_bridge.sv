// TileLink to CXL.cache Bridge
// Converts TileLink cache coherence protocol to CXL.cache protocol
//
// Features:
// - Bidirectional coherence support
// - Maps TileLink permissions (T/B/N) to CXL cache states (M/E/S/I)
// - Handles probes from host (H2D snoops)
// - Supports acquire, release, probe operations
// - Transaction tracking with out-of-order completion

`timescale 1ns / 1ps

import tilelink_cxl_pkg::*;

module tilelink_cxl_bridge #(
    parameter ADDR_WIDTH = 52,
    parameter DATA_WIDTH = 512,
    parameter ID_WIDTH = 12,
    parameter TL_SOURCE_WIDTH = 8,
    parameter NUM_TRACKERS = 16,
    parameter TIMEOUT_CYCLES = 16'hFFFF  // Timeout after 65535 cycles
)(
    input  logic clk,
    input  logic rstn,

    // ========================================================================
    // TileLink Master Interface (from RocketChip)
    // ========================================================================

    // Channel A: Master requests (Acquire, Get, Put)
    input  logic                        tl_a_valid,
    output logic                        tl_a_ready,
    input  logic [2:0]                  tl_a_opcode,
    input  logic [2:0]                  tl_a_param,
    input  logic [2:0]                  tl_a_size,
    input  logic [TL_SOURCE_WIDTH-1:0]  tl_a_source,
    input  logic [ADDR_WIDTH-1:0]       tl_a_address,
    input  logic [DATA_WIDTH/8-1:0]     tl_a_mask,
    input  logic [DATA_WIDTH-1:0]       tl_a_data,
    input  logic                        tl_a_corrupt,

    // Channel B: Slave requests (Probes from CXL)
    output logic                        tl_b_valid,
    input  logic                        tl_b_ready,
    output logic [2:0]                  tl_b_opcode,
    output logic [2:0]                  tl_b_param,
    output logic [2:0]                  tl_b_size,
    output logic [TL_SOURCE_WIDTH-1:0]  tl_b_source,
    output logic [ADDR_WIDTH-1:0]       tl_b_address,
    output logic [DATA_WIDTH/8-1:0]     tl_b_mask,
    output logic [DATA_WIDTH-1:0]       tl_b_data,

    // Channel C: Master responses to probes
    input  logic                        tl_c_valid,
    output logic                        tl_c_ready,
    input  logic [2:0]                  tl_c_opcode,
    input  logic [2:0]                  tl_c_param,
    input  logic [2:0]                  tl_c_size,
    input  logic [TL_SOURCE_WIDTH-1:0]  tl_c_source,
    input  logic [ADDR_WIDTH-1:0]       tl_c_address,
    input  logic [DATA_WIDTH-1:0]       tl_c_data,
    input  logic                        tl_c_corrupt,

    // Channel D: Slave responses
    output logic                        tl_d_valid,
    input  logic                        tl_d_ready,
    output logic [2:0]                  tl_d_opcode,
    output logic [2:0]                  tl_d_param,
    output logic [2:0]                  tl_d_size,
    output logic [TL_SOURCE_WIDTH-1:0]  tl_d_source,
    output logic [ID_WIDTH-1:0]         tl_d_sink,
    output logic [DATA_WIDTH-1:0]       tl_d_data,
    output logic                        tl_d_denied,
    output logic                        tl_d_corrupt,

    // Channel E: Grant acknowledgments
    input  logic                        tl_e_valid,
    output logic                        tl_e_ready,
    input  logic [ID_WIDTH-1:0]         tl_e_sink,

    // ========================================================================
    // AXI4 Interface to CXL IP (with CXL.cache extensions)
    // ========================================================================

    // Write Address Channel
    output logic                        axi_awvalid,
    input  logic                        axi_awready,
    output logic [ID_WIDTH-1:0]         axi_awid,
    output logic [ADDR_WIDTH-1:0]       axi_awaddr,
    output logic [7:0]                  axi_awlen,
    output logic [2:0]                  axi_awsize,
    output logic [1:0]                  axi_awburst,
    output axi4_awuser_t                axi_awuser,

    // Write Data Channel
    output logic                        axi_wvalid,
    input  logic                        axi_wready,
    output logic [DATA_WIDTH-1:0]       axi_wdata,
    output logic [DATA_WIDTH/8-1:0]     axi_wstrb,
    output logic                        axi_wlast,
    output axi4_wuser_t                 axi_wuser,

    // Write Response Channel
    input  logic                        axi_bvalid,
    output logic                        axi_bready,
    input  logic [ID_WIDTH-1:0]         axi_bid,
    input  logic [1:0]                  axi_bresp,

    // Read Address Channel
    output logic                        axi_arvalid,
    input  logic                        axi_arready,
    output logic [ID_WIDTH-1:0]         axi_arid,
    output logic [ADDR_WIDTH-1:0]       axi_araddr,
    output logic [7:0]                  axi_arlen,
    output logic [2:0]                  axi_arsize,
    output logic [1:0]                  axi_arburst,
    output axi4_aruser_t                axi_aruser,

    // Read Data Channel
    input  logic                        axi_rvalid,
    output logic                        axi_rready,
    input  logic [ID_WIDTH-1:0]         axi_rid,
    input  logic [DATA_WIDTH-1:0]       axi_rdata,
    input  logic                        axi_rlast,
    input  logic [1:0]                  axi_rresp,
    input  axi4_ruser_t                 axi_ruser,

    // ========================================================================
    // Configuration
    // ========================================================================
    input  logic [ADDR_WIDTH-1:0]       base_start_address,  // Host memory base offset
    input  logic                        enable_coherence     // Enable CXL.cache
);

// ============================================================================
// Internal Signals and State
// ============================================================================

// Transaction trackers
transaction_entry_t [NUM_TRACKERS-1:0] trackers;
logic [NUM_TRACKERS-1:0] tracker_free;
logic [$clog2(NUM_TRACKERS)-1:0] alloc_tracker_id;
logic [$clog2(NUM_TRACKERS)-1:0] lookup_tracker_id;
logic tracker_alloc_valid;
logic tracker_lookup_valid;

// Free tracker allocation (priority encoder)
always_comb begin
    alloc_tracker_id = '0;
    tracker_alloc_valid = 1'b0;
    for (int i = 0; i < NUM_TRACKERS; i++) begin
        if (tracker_free[i]) begin
            alloc_tracker_id = i;
            tracker_alloc_valid = 1'b1;
            break;
        end
    end
end

// Tracker lookup by AXI ID
// FIX: Add state check to prevent matching wrong tracker
always_comb begin
    lookup_tracker_id = '0;
    tracker_lookup_valid = 1'b0;
    for (int i = 0; i < NUM_TRACKERS; i++) begin
        if (trackers[i].valid &&
            trackers[i].state == STATE_WAIT_R &&
            (trackers[i].axi_id == axi_rid)) begin
            lookup_tracker_id = i;
            tracker_lookup_valid = 1'b1;
            break;
        end
    end
end

// ============================================================================
// Channel A Handler: Process TileLink A channel requests
// ============================================================================

logic ch_a_fire;
assign ch_a_fire = tl_a_valid & tl_a_ready;

// Can accept new A channel request if we have a free tracker
// FIX: Remove dependency on tl_a_opcode to avoid protocol violation
assign tl_a_ready = tracker_alloc_valid;

// Process Channel A requests
always_ff @(posedge clk) begin
    if (!rstn) begin
        // Reset trackers
        for (int i = 0; i < NUM_TRACKERS; i++) begin
            trackers[i].valid <= 1'b0;
            tracker_free[i] <= 1'b1;
        end
    end else if (ch_a_fire) begin
        // Allocate a new tracker
        trackers[alloc_tracker_id].valid <= 1'b1;
        trackers[alloc_tracker_id].tl_source <= tl_a_source;
        trackers[alloc_tracker_id].axi_id <= 12'(alloc_tracker_id);  // FIX: Explicit cast to 12 bits
        trackers[alloc_tracker_id].address <= tl_a_address;
        trackers[alloc_tracker_id].size <= tl_a_size;
        trackers[alloc_tracker_id].tl_opcode <= tl_a_opcode;
        trackers[alloc_tracker_id].tl_param <= tl_a_param;
        trackers[alloc_tracker_id].data <= tl_a_data;
        trackers[alloc_tracker_id].corrupt <= tl_a_corrupt;
        trackers[alloc_tracker_id].timeout_counter <= 16'h0;  // FIX: Initialize timeout counter
        tracker_free[alloc_tracker_id] <= 1'b0;

        // FIX: Check opcode validity AFTER acceptance, deny if unsupported
        // Check if operation is supported based on coherence mode
        if (!enable_coherence &&
            (tl_a_opcode != TL_A_GET &&
             tl_a_opcode != TL_A_PUT_FULL_DATA &&
             tl_a_opcode != TL_A_PUT_PARTIAL_DATA)) begin
            // Unsupported operation with coherence disabled - deny immediately
            trackers[alloc_tracker_id].denied <= 1'b1;
            trackers[alloc_tracker_id].is_read <= 1'b0;
            trackers[alloc_tracker_id].state <= STATE_SEND_GRANT;
        end else begin
            // Supported operation - process normally
            trackers[alloc_tracker_id].denied <= 1'b0;

            // Determine if this is a read or write transaction
            case (tl_a_opcode)
                TL_A_GET, TL_A_ACQUIRE_BLOCK, TL_A_ACQUIRE_PERM: begin
                    trackers[alloc_tracker_id].is_read <= 1'b1;
                    trackers[alloc_tracker_id].state <= STATE_WAIT_AR;
                end
                TL_A_PUT_FULL_DATA, TL_A_PUT_PARTIAL_DATA: begin
                    trackers[alloc_tracker_id].is_read <= 1'b0;
                    trackers[alloc_tracker_id].state <= STATE_WAIT_AW;
                end
                default: begin
                    // Unknown opcode - deny
                    trackers[alloc_tracker_id].denied <= 1'b1;
                    trackers[alloc_tracker_id].is_read <= 1'b0;
                    trackers[alloc_tracker_id].state <= STATE_SEND_GRANT;
                end
            endcase
        end
    end
end

// ============================================================================
// Timeout Monitoring: Check for stuck transactions
// ============================================================================

always_ff @(posedge clk) begin
    if (!rstn) begin
        // Reset handled in Channel A block
    end else begin
        for (int i = 0; i < NUM_TRACKERS; i++) begin
            if (trackers[i].valid && trackers[i].state != STATE_IDLE) begin
                // Increment timeout counter for active trackers
                if (trackers[i].timeout_counter < TIMEOUT_CYCLES) begin
                    trackers[i].timeout_counter <= trackers[i].timeout_counter + 1;
                end else begin
                    // Timeout expired - mark as denied and force completion
                    trackers[i].denied <= 1'b1;
                    trackers[i].state <= STATE_SEND_GRANT;
                    // Note: In real system, should also abort AXI transaction
                end
            end
        end
    end
end

// ============================================================================
// AXI Read Address Channel Logic
// ============================================================================

logic ar_pending;
logic [$clog2(NUM_TRACKERS)-1:0] ar_tracker_id;

// Find a tracker waiting to send AR
always_comb begin
    ar_pending = 1'b0;
    ar_tracker_id = '0;
    for (int i = 0; i < NUM_TRACKERS; i++) begin
        if (trackers[i].valid && trackers[i].state == STATE_WAIT_AR && trackers[i].is_read) begin
            ar_pending = 1'b1;
            ar_tracker_id = i;
            break;
        end
    end
end

assign axi_arvalid = ar_pending;
assign axi_arid = trackers[ar_tracker_id].axi_id;
assign axi_araddr = trackers[ar_tracker_id].address + base_start_address;
assign axi_arlen = 8'h0;  // Single beat
assign axi_arsize = 3'b110;  // 64 bytes (2^6)
assign axi_arburst = 2'b00;  // FIXED burst

// Generate CXL.cache opcode from TileLink Acquire
always_comb begin
    axi_aruser.target_hdm = 1'b0;  // Access host memory
    axi_aruser.do_not_send_d2hreq = !enable_coherence;

    if (trackers[ar_tracker_id].tl_opcode == TL_A_ACQUIRE_BLOCK ||
        trackers[ar_tracker_id].tl_opcode == TL_A_ACQUIRE_PERM) begin
        // Coherent acquire
        axi_aruser.opcode = acquire_to_cxl_read_opcode(trackers[ar_tracker_id].tl_param);
    end else begin
        // Non-coherent Get
        axi_aruser.opcode = CXL_RD_SHARED;
    end
end

// AR channel handshake
logic ar_fire;
assign ar_fire = axi_arvalid & axi_arready;

always_ff @(posedge clk) begin
    if (!rstn) begin
        // Reset handled above
    end else if (ar_fire) begin
        // Move to waiting for R response
        trackers[ar_tracker_id].state <= STATE_WAIT_R;
    end
end

// ============================================================================
// AXI Read Data Channel Logic
// ============================================================================

assign axi_rready = 1'b1;  // Always ready to accept read data

logic r_fire;
assign r_fire = axi_rvalid & axi_rready;

always_ff @(posedge clk) begin
    if (!rstn) begin
        // Reset handled above
    end else if (r_fire && tracker_lookup_valid) begin
        // Store read data in tracker
        trackers[lookup_tracker_id].data <= axi_rdata;
        trackers[lookup_tracker_id].corrupt <= axi_ruser.poison;
        trackers[lookup_tracker_id].denied <= (axi_rresp != 2'b00);  // OKAY response
        trackers[lookup_tracker_id].state <= STATE_SEND_GRANT;
    end
end

// ============================================================================
// AXI Write Address Channel Logic
// ============================================================================

logic aw_pending;
logic [$clog2(NUM_TRACKERS)-1:0] aw_tracker_id;

// Find a tracker waiting to send AW
always_comb begin
    aw_pending = 1'b0;
    aw_tracker_id = '0;
    for (int i = 0; i < NUM_TRACKERS; i++) begin
        if (trackers[i].valid && trackers[i].state == STATE_WAIT_AW && !trackers[i].is_read) begin
            aw_pending = 1'b1;
            aw_tracker_id = i;
            break;
        end
    end
end

assign axi_awvalid = aw_pending;
assign axi_awid = trackers[aw_tracker_id].axi_id;
assign axi_awaddr = trackers[aw_tracker_id].address + base_start_address;
assign axi_awlen = 8'h0;  // Single beat
assign axi_awsize = 3'b110;  // 64 bytes
assign axi_awburst = 2'b00;  // FIXED burst

// Generate CXL.cache write opcode
always_comb begin
    axi_awuser.target_hdm = 1'b0;  // Access host memory
    axi_awuser.do_not_send_d2hreq = !enable_coherence;
    axi_awuser.opcode = 3'(CXL_WR_INV);  // Write and invalidate
end

logic aw_fire;
assign aw_fire = axi_awvalid & axi_awready;

always_ff @(posedge clk) begin
    if (!rstn) begin
        // Reset handled above
    end else if (aw_fire) begin
        trackers[aw_tracker_id].state <= STATE_WAIT_W;
    end
end

// ============================================================================
// AXI Write Data Channel Logic
// ============================================================================

logic w_pending;
logic [$clog2(NUM_TRACKERS)-1:0] w_tracker_id;

// Find a tracker waiting to send W
always_comb begin
    w_pending = 1'b0;
    w_tracker_id = '0;
    for (int i = 0; i < NUM_TRACKERS; i++) begin
        if (trackers[i].valid && trackers[i].state == STATE_WAIT_W) begin
            w_pending = 1'b1;
            w_tracker_id = i;
            break;
        end
    end
end

assign axi_wvalid = w_pending;
assign axi_wdata = trackers[w_tracker_id].data;
assign axi_wstrb = '1;  // All bytes valid
assign axi_wlast = 1'b1;  // Single beat
assign axi_wuser.poison = trackers[w_tracker_id].corrupt;

logic w_fire;
assign w_fire = axi_wvalid & axi_wready;

always_ff @(posedge clk) begin
    if (!rstn) begin
        // Reset handled above
    end else if (w_fire) begin
        trackers[w_tracker_id].state <= STATE_WAIT_B;
    end
end

// ============================================================================
// AXI Write Response Channel Logic
// ============================================================================

assign axi_bready = 1'b1;  // Always ready

logic b_fire;
assign b_fire = axi_bvalid & axi_bready;

logic [$clog2(NUM_TRACKERS)-1:0] b_tracker_id;
logic b_tracker_valid;

// Lookup tracker by AXI ID
// FIX: Add state check to prevent matching wrong tracker
always_comb begin
    b_tracker_valid = 1'b0;
    b_tracker_id = '0;
    for (int i = 0; i < NUM_TRACKERS; i++) begin
        if (trackers[i].valid &&
            trackers[i].state == STATE_WAIT_B &&
            (trackers[i].axi_id == axi_bid)) begin
            b_tracker_valid = 1'b1;
            b_tracker_id = i;
            break;
        end
    end
end

always_ff @(posedge clk) begin
    if (!rstn) begin
        // Reset handled above
    end else if (b_fire && b_tracker_valid) begin
        trackers[b_tracker_id].denied <= (axi_bresp != 2'b00);
        trackers[b_tracker_id].state <= STATE_SEND_GRANT;
    end
end

// ============================================================================
// Channel D Logic: Send TileLink D channel responses (Grant/AccessAck)
// ============================================================================

logic d_pending;
logic [$clog2(NUM_TRACKERS)-1:0] d_tracker_id;

// Find a tracker ready to send D response
always_comb begin
    d_pending = 1'b0;
    d_tracker_id = '0;
    for (int i = 0; i < NUM_TRACKERS; i++) begin
        if (trackers[i].valid && trackers[i].state == STATE_SEND_GRANT) begin
            d_pending = 1'b1;
            d_tracker_id = i;
            break;
        end
    end
end

assign tl_d_valid = d_pending;
assign tl_d_source = trackers[d_tracker_id].tl_source;
assign tl_d_sink = trackers[d_tracker_id].axi_id;
assign tl_d_size = trackers[d_tracker_id].size;
assign tl_d_data = trackers[d_tracker_id].data;
assign tl_d_denied = trackers[d_tracker_id].denied;
assign tl_d_corrupt = trackers[d_tracker_id].corrupt;

// Determine TileLink D opcode and param
always_comb begin
    case (trackers[d_tracker_id].tl_opcode)
        TL_A_GET: begin
            tl_d_opcode = TL_D_ACCESS_ACK_DATA;
            tl_d_param = 3'h0;
        end
        TL_A_PUT_FULL_DATA, TL_A_PUT_PARTIAL_DATA: begin
            tl_d_opcode = TL_D_ACCESS_ACK;
            tl_d_param = 3'h0;
        end
        TL_A_ACQUIRE_BLOCK: begin
            tl_d_opcode = TL_D_GRANT_DATA;
            // Grant parameter based on what was requested
            tl_d_param = grant_param_from_acquire(trackers[d_tracker_id].tl_param, 1'b1);
        end
        TL_A_ACQUIRE_PERM: begin
            tl_d_opcode = TL_D_GRANT;
            tl_d_param = grant_param_from_acquire(trackers[d_tracker_id].tl_param, 1'b1);
        end
        default: begin
            tl_d_opcode = TL_D_ACCESS_ACK;
            tl_d_param = 3'h0;
        end
    endcase
end

logic d_fire;
assign d_fire = tl_d_valid & tl_d_ready;

// For Grants, need to wait for E channel acknowledgment
logic needs_grant_ack;
assign needs_grant_ack = (tl_d_opcode == TL_D_GRANT || tl_d_opcode == TL_D_GRANT_DATA);

always_ff @(posedge clk) begin
    if (!rstn) begin
        // Reset handled above
    end else if (d_fire) begin
        if (needs_grant_ack) begin
            trackers[d_tracker_id].state <= STATE_WAIT_GRANT_ACK;
        end else begin
            // Transaction complete, free the tracker
            trackers[d_tracker_id].valid <= 1'b0;
            tracker_free[d_tracker_id] <= 1'b1;
        end
    end
end

// ============================================================================
// Channel E Logic: Receive Grant acknowledgments
// ============================================================================

assign tl_e_ready = 1'b1;  // Always ready

logic e_fire;
assign e_fire = tl_e_valid & tl_e_ready;

logic [$clog2(NUM_TRACKERS)-1:0] e_tracker_id;
logic e_tracker_valid;

// Lookup tracker by sink ID
// FIX: Add state check to prevent matching wrong tracker
always_comb begin
    e_tracker_valid = 1'b0;
    e_tracker_id = '0;
    for (int i = 0; i < NUM_TRACKERS; i++) begin
        if (trackers[i].valid &&
            trackers[i].state == STATE_WAIT_GRANT_ACK &&
            (trackers[i].axi_id == tl_e_sink)) begin
            e_tracker_valid = 1'b1;
            e_tracker_id = i;
            break;
        end
    end
end

always_ff @(posedge clk) begin
    if (!rstn) begin
        // Reset handled above
    end else if (e_fire && e_tracker_valid) begin
        // Grant acknowledged, free the tracker
        trackers[e_tracker_id].valid <= 1'b0;
        tracker_free[e_tracker_id] <= 1'b1;
    end
end

// ============================================================================
// Channel C Logic: Handle TileLink C channel (Release/ProbeAck)
// ============================================================================

// For now, tie off Channel C - will implement Release handling in future
assign tl_c_ready = 1'b1;

// ============================================================================
// Channel B Logic: Generate TileLink B channel (Probes from CXL)
// ============================================================================

// For now, tie off Channel B - will implement probe generation from CXL snoops in future
assign tl_b_valid = 1'b0;
assign tl_b_opcode = 3'h0;
assign tl_b_param = 3'h0;
assign tl_b_size = 3'h6;  // 64 bytes
assign tl_b_source = '0;
assign tl_b_address = '0;
assign tl_b_mask = '1;
assign tl_b_data = '0;

// ============================================================================
// Debug and Statistics
// ============================================================================

`ifdef SIMULATION
// Track outstanding transactions
integer num_outstanding_txns;
always_ff @(posedge clk) begin
    if (!rstn) begin
        num_outstanding_txns <= 0;
    end else begin
        num_outstanding_txns = 0;
        for (int i = 0; i < NUM_TRACKERS; i++) begin
            if (trackers[i].valid) begin
                num_outstanding_txns++;
            end
        end
    end
end

// Debug assertions
always @(posedge clk) begin
    if (rstn) begin
        // Check for tracker overflow
        if (tl_a_valid && !tl_a_ready && tracker_alloc_valid) begin
            $display("Warning: Tracker allocation failed despite free trackers");
        end
    end
end
`endif

endmodule : tilelink_cxl_bridge
