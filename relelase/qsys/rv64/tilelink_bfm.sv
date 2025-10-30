// TileLink Bus Functional Model (BFM)
// Generates TileLink transactions for testing the TileLink-CXL bridge
// Supports Acquire, Get, Put operations with configurable timing

`timescale 1ns / 1ps

import tilelink_cxl_pkg::*;

module tilelink_bfm #(
    parameter ADDR_WIDTH = 52,
    parameter DATA_WIDTH = 512,
    parameter SOURCE_WIDTH = 8
)(
    input  logic clk,
    input  logic rstn,

    // TileLink A Channel (Master Request)
    output logic                      tl_a_valid,
    input  logic                      tl_a_ready,
    output logic [2:0]                tl_a_opcode,
    output logic [2:0]                tl_a_param,
    output logic [2:0]                tl_a_size,
    output logic [SOURCE_WIDTH-1:0]   tl_a_source,
    output logic [ADDR_WIDTH-1:0]     tl_a_address,
    output logic [DATA_WIDTH/8-1:0]   tl_a_mask,
    output logic [DATA_WIDTH-1:0]     tl_a_data,
    output logic                      tl_a_corrupt,

    // TileLink B Channel (Slave Request/Probe) - Sink
    input  logic                      tl_b_valid,
    output logic                      tl_b_ready,
    input  logic [2:0]                tl_b_opcode,
    input  logic [2:0]                tl_b_param,
    input  logic [2:0]                tl_b_size,
    input  logic [SOURCE_WIDTH-1:0]   tl_b_source,
    input  logic [ADDR_WIDTH-1:0]     tl_b_address,
    input  logic [DATA_WIDTH/8-1:0]   tl_b_mask,
    input  logic [DATA_WIDTH-1:0]     tl_b_data,

    // TileLink C Channel (Master Response)
    output logic                      tl_c_valid,
    input  logic                      tl_c_ready,
    output logic [2:0]                tl_c_opcode,
    output logic [2:0]                tl_c_param,
    output logic [2:0]                tl_c_size,
    output logic [SOURCE_WIDTH-1:0]   tl_c_source,
    output logic [ADDR_WIDTH-1:0]     tl_c_address,
    output logic [DATA_WIDTH-1:0]     tl_c_data,
    output logic                      tl_c_corrupt,

    // TileLink D Channel (Slave Response) - Sink
    input  logic                      tl_d_valid,
    output logic                      tl_d_ready,
    input  logic [2:0]                tl_d_opcode,
    input  logic [2:0]                tl_d_param,
    input  logic [2:0]                tl_d_size,
    input  logic [SOURCE_WIDTH-1:0]   tl_d_source,
    input  logic [11:0]               tl_d_sink,
    input  logic [DATA_WIDTH-1:0]     tl_d_data,
    input  logic                      tl_d_denied,
    input  logic                      tl_d_corrupt,

    // TileLink E Channel (Grant Acknowledgment)
    output logic                      tl_e_valid,
    input  logic                      tl_e_ready,
    output logic [11:0]               tl_e_sink
);

// ============================================================================
// Internal State
// ============================================================================

// Transaction queue for Channel A
typedef struct packed {
    logic [2:0]              opcode;
    logic [2:0]              param;
    logic [2:0]              size;
    logic [SOURCE_WIDTH-1:0] source;
    logic [ADDR_WIDTH-1:0]   address;
    logic [DATA_WIDTH-1:0]   data;
} tl_a_transaction_t;

tl_a_transaction_t a_fifo[$];

// Pending Grant acknowledgments
logic [11:0] pending_grant_acks[$];

// Source ID allocator
logic [SOURCE_WIDTH-1:0] next_source_id = 0;

// Statistics
int unsigned acquire_count = 0;
int unsigned get_count = 0;
int unsigned put_count = 0;
int unsigned grant_count = 0;
int unsigned probe_count = 0;

// ============================================================================
// API Tasks for Test Stimulus
// ============================================================================

// Send Acquire request (coherent read with permission request)
task automatic send_acquire(
    input logic [ADDR_WIDTH-1:0] address,
    input logic [2:0]            grow_param,  // N_TO_B, N_TO_T, B_TO_T
    input logic                  block_acquire // True for ACQUIRE_BLOCK, false for ACQUIRE_PERM
);
    automatic tl_a_transaction_t txn;

    txn.opcode = block_acquire ? TL_A_ACQUIRE_BLOCK : TL_A_ACQUIRE_PERM;
    txn.param = grow_param;
    txn.size = 3'h6;  // 64 bytes (cache line)
    txn.source = next_source_id++;
    txn.address = address;
    txn.data = '0;

    a_fifo.push_back(txn);

    $display("[%0t] BFM: Enqueued Acquire addr=0x%h param=0x%0h source=%0d",
             $time, address, grow_param, txn.source);
    acquire_count++;
endtask

// Send Get request (uncached read)
task automatic send_get(
    input logic [ADDR_WIDTH-1:0] address,
    input logic [2:0]            size  // Transfer size (0=1B, 1=2B, ... 6=64B)
);
    automatic tl_a_transaction_t txn;

    txn.opcode = TL_A_GET;
    txn.param = 3'h0;
    txn.size = size;
    txn.source = next_source_id++;
    txn.address = address;
    txn.data = '0;

    a_fifo.push_back(txn);

    $display("[%0t] BFM: Enqueued Get addr=0x%h size=%0d source=%0d",
             $time, address, (1 << size), txn.source);
    get_count++;
endtask

// Send Put request (uncached write)
task automatic send_put(
    input logic [ADDR_WIDTH-1:0] address,
    input logic [2:0]            size,
    input logic [DATA_WIDTH-1:0] data,
    input logic                  partial  // True for partial, false for full
);
    automatic tl_a_transaction_t txn;

    txn.opcode = partial ? TL_A_PUT_PARTIAL_DATA : TL_A_PUT_FULL_DATA;
    txn.param = 3'h0;
    txn.size = size;
    txn.source = next_source_id++;
    txn.address = address;
    txn.data = data;

    a_fifo.push_back(txn);

    $display("[%0t] BFM: Enqueued Put addr=0x%h size=%0d data=0x%h source=%0d",
             $time, address, (1 << size), data[63:0], txn.source);
    put_count++;
endtask

// Send Release (voluntary cache line writeback)
task automatic send_release(
    input logic [ADDR_WIDTH-1:0] address,
    input logic [2:0]            shrink_param,  // T_TO_N, T_TO_B, B_TO_N
    input logic [DATA_WIDTH-1:0] data,
    input logic                  has_data
);
    automatic tl_a_transaction_t txn;

    // Release uses Channel C, but we queue it on A channel for simplicity
    // Real implementation would have separate C channel logic
    txn.opcode = has_data ? TL_C_RELEASE_DATA : TL_C_RELEASE;
    txn.param = shrink_param;
    txn.size = 3'h6;  // 64 bytes
    txn.source = next_source_id++;
    txn.address = address;
    txn.data = data;

    a_fifo.push_back(txn);

    $display("[%0t] BFM: Enqueued Release addr=0x%h param=0x%0h has_data=%0d",
             $time, address, shrink_param, has_data);
endtask

// ============================================================================
// Channel A Driver (Send Requests)
// ============================================================================

always_ff @(posedge clk) begin
    if (!rstn) begin
        tl_a_valid <= 1'b0;
        tl_a_opcode <= '0;
        tl_a_param <= '0;
        tl_a_size <= '0;
        tl_a_source <= '0;
        tl_a_address <= '0;
        tl_a_mask <= '0;
        tl_a_data <= '0;
        tl_a_corrupt <= 1'b0;
    end else begin
        if (tl_a_valid && tl_a_ready) begin
            // Transaction accepted, clear valid
            tl_a_valid <= 1'b0;
        end

        // Drive next transaction from queue
        if (!tl_a_valid && a_fifo.size() > 0) begin
            automatic tl_a_transaction_t txn = a_fifo.pop_front();

            tl_a_valid <= 1'b1;
            tl_a_opcode <= txn.opcode;
            tl_a_param <= txn.param;
            tl_a_size <= txn.size;
            tl_a_source <= txn.source;
            tl_a_address <= txn.address;
            tl_a_mask <= '1;  // Full mask (all bytes valid)
            tl_a_data <= txn.data;
            tl_a_corrupt <= 1'b0;

            $display("[%0t] BFM: Sending A-channel opcode=0x%0h addr=0x%h source=%0d",
                     $time, txn.opcode, txn.address, txn.source);
        end
    end
end

// ============================================================================
// Channel D Monitor (Receive Responses)
// ============================================================================

always_ff @(posedge clk) begin
    if (!rstn) begin
        tl_d_ready <= 1'b0;
    end else begin
        // Always ready to accept responses
        tl_d_ready <= 1'b1;

        if (tl_d_valid && tl_d_ready) begin
            $display("[%0t] BFM: Received D-channel opcode=0x%0h source=%0d sink=%0d data=0x%h denied=%0d",
                     $time, tl_d_opcode, tl_d_source, tl_d_sink,
                     tl_d_data[63:0], tl_d_denied);

            // Track grants for acknowledgment
            if (tl_d_opcode == TL_D_GRANT || tl_d_opcode == TL_D_GRANT_DATA) begin
                pending_grant_acks.push_back(tl_d_sink);
                grant_count++;
            end

            // Verify response matches request
            if (tl_d_denied) begin
                $error("Transaction denied for source=%0d", tl_d_source);
            end

            if (tl_d_corrupt) begin
                $error("Data corruption detected for source=%0d", tl_d_source);
            end
        end
    end
end

// ============================================================================
// Channel E Driver (Send Grant Acknowledgments)
// ============================================================================

always_ff @(posedge clk) begin
    if (!rstn) begin
        tl_e_valid <= 1'b0;
        tl_e_sink <= '0;
    end else begin
        if (tl_e_valid && tl_e_ready) begin
            $display("[%0t] BFM: Sent E-channel grant ack sink=%0d", $time, tl_e_sink);
            tl_e_valid <= 1'b0;
        end

        // Send next grant acknowledgment
        if (!tl_e_valid && pending_grant_acks.size() > 0) begin
            tl_e_valid <= 1'b1;
            tl_e_sink <= pending_grant_acks.pop_front();
        end
    end
end

// ============================================================================
// Channel B Monitor (Receive Probes)
// ============================================================================

always_ff @(posedge clk) begin
    if (!rstn) begin
        tl_b_ready <= 1'b0;
    end else begin
        // Always ready to accept probes
        tl_b_ready <= 1'b1;

        if (tl_b_valid && tl_b_ready) begin
            $display("[%0t] BFM: Received B-channel probe opcode=0x%0h addr=0x%h param=0x%0h",
                     $time, tl_b_opcode, tl_b_address, tl_b_param);

            probe_count++;

            // TODO: Respond with ProbeAck on Channel C
            // This would require implementing a cache model in the BFM
        end
    end
end

// ============================================================================
// Channel C Driver (Send ProbeAck/Release) - Placeholder
// ============================================================================

always_ff @(posedge clk) begin
    if (!rstn) begin
        tl_c_valid <= 1'b0;
        tl_c_opcode <= '0;
        tl_c_param <= '0;
        tl_c_size <= '0;
        tl_c_source <= '0;
        tl_c_address <= '0;
        tl_c_data <= '0;
        tl_c_corrupt <= 1'b0;
    end else begin
        // Placeholder: Automatic ProbeAck generation would go here
        tl_c_valid <= 1'b0;
    end
end

// ============================================================================
// Statistics Reporting
// ============================================================================

task automatic print_stats();
    $display("\n=== TileLink BFM Statistics ===");
    $display("  Acquires sent: %0d", acquire_count);
    $display("  Gets sent:     %0d", get_count);
    $display("  Puts sent:     %0d", put_count);
    $display("  Grants rcvd:   %0d", grant_count);
    $display("  Probes rcvd:   %0d", probe_count);
    $display("  Pending queue: %0d", a_fifo.size());
    $display("===============================\n");
endtask

// ============================================================================
// Idle Detection
// ============================================================================

function automatic logic is_idle();
    return (a_fifo.size() == 0) &&
           (pending_grant_acks.size() == 0) &&
           !tl_a_valid && !tl_c_valid && !tl_e_valid;
endfunction

endmodule : tilelink_bfm
