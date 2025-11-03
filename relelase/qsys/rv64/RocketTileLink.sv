// RocketChip with TileLink interface for CXL Type2 device integration
// This module provides TileLink master interface that connects to the CXL bridge

`timescale 1ns/1ps

module RocketTileLink (
    input  logic        clk,
    input  logic        rst_n,

    // TileLink Master Interface (Channel A - Request)
    output logic        tl_a_valid,
    input  logic        tl_a_ready,
    output logic [2:0]  tl_a_opcode,   // Get, Put, Acquire, Release
    output logic [2:0]  tl_a_param,    // Cache permissions
    output logic [2:0]  tl_a_size,     // Fixed: 3 bits - 2^size bytes
    output logic [7:0]  tl_a_source,   // Transaction ID
    output logic [51:0] tl_a_address,  // Physical address
    output logic [63:0] tl_a_mask,     // Fixed: 64-bit byte mask for 512-bit data
    output logic [511:0] tl_a_data,    // Fixed: 512-bit write data
    output logic        tl_a_corrupt,  // Data corruption flag

    // TileLink Response (Channel D - Response)
    input  logic        tl_d_valid,
    output logic        tl_d_ready,
    input  logic [2:0]  tl_d_opcode,   // AccessAckData, AccessAck, Grant
    input  logic [2:0]  tl_d_param,    // Fixed: 3 bits - Cache permissions granted
    input  logic [2:0]  tl_d_size,     // Fixed: 3 bits - 2^size bytes
    input  logic [7:0]  tl_d_source,   // Transaction ID
    input  logic [11:0] tl_d_sink,     // Fixed: 12 bits - Sink ID for grants
    input  logic [511:0] tl_d_data,    // Fixed: 512-bit read data
    input  logic        tl_d_corrupt,  // Data corruption flag

    // TileLink Probe (Channel B - Probe from directory)
    input  logic        tl_b_valid,
    output logic        tl_b_ready,
    input  logic [2:0]  tl_b_opcode,   // Probe type
    input  logic [2:0]  tl_b_param,    // Fixed: 3 bits - Target permissions
    input  logic [2:0]  tl_b_size,     // Fixed: 3 bits - 2^size bytes
    input  logic [7:0]  tl_b_source,   // Probe ID
    input  logic [51:0] tl_b_address,  // Address to probe

    // TileLink ProbeAck (Channel C - Response to probe)
    output logic        tl_c_valid,
    input  logic        tl_c_ready,
    output logic [2:0]  tl_c_opcode,   // ProbeAck, ProbeAckData
    output logic [2:0]  tl_c_param,    // Resulting permissions
    output logic [2:0]  tl_c_size,     // Fixed: 3 bits - 2^size bytes
    output logic [7:0]  tl_c_source,   // Probe ID
    output logic [51:0] tl_c_address,  // Address
    output logic [511:0] tl_c_data,    // Fixed: 512-bit writeback data

    // TileLink Grant Ack (Channel E - Ack for grants)
    output logic        tl_e_valid,
    input  logic        tl_e_ready,
    output logic [11:0] tl_e_sink,     // Fixed: 12 bits - Sink ID from grant

    // Debug interface
    input  logic        debug_req,
    output logic        debug_ready,

    // Interrupt lines
    input  logic [7:0]  interrupts
);

    // TileLink opcodes (from tilelink_cxl_pkg)
    localparam logic [2:0] TL_A_GET = 3'd4;
    localparam logic [2:0] TL_A_PUT_FULL_DATA = 3'd0;
    localparam logic [2:0] TL_A_ACQUIRE_BLOCK = 3'd6;
    localparam logic [2:0] TL_A_RELEASE = 3'd5;

    localparam logic [2:0] TL_D_ACCESS_ACK_DATA = 3'd1;
    localparam logic [2:0] TL_D_ACCESS_ACK = 3'd0;
    localparam logic [2:0] TL_D_GRANT = 3'd4;
    localparam logic [2:0] TL_D_RELEASE_ACK = 3'd5;

    localparam logic [2:0] TL_C_PROBE_ACK_DATA = 3'd5;

    // Internal state machine for RocketChip core behavior
    typedef enum logic [3:0] {
        IDLE           = 4'b0000,
        SEND_GET       = 4'b0001,
        SEND_PUT       = 4'b0010,
        SEND_ACQUIRE   = 4'b0011,
        SEND_RELEASE   = 4'b0100,
        WAIT_RESP      = 4'b0101,
        HANDLE_PROBE   = 4'b0110,
        SEND_PROBE_ACK = 4'b0111,
        SEND_GRANT_ACK = 4'b1000
    } core_state_t;

    core_state_t state, next_state;

    // Transaction tracking
    logic [7:0]  current_source;
    logic [51:0] current_address;
    logic [511:0] current_data;  // Fixed: 512-bit data
    logic [2:0]  current_size;    // Fixed: 3-bit size
    logic [11:0] pending_grant_sink;  // Fixed: 12-bit sink
    logic        grant_pending;

    // Test pattern generation
    logic [31:0] cycle_counter;
    logic [7:0]  test_counter;
    logic [511:0] lfsr_data;  // Fixed: 512-bit data for test pattern

    // LFSR for pseudo-random data generation (512-bit)
    always_ff @(posedge clk) begin
        if (!rst_n) begin
            // Initialize with a pattern repeated across 512 bits
            lfsr_data <= {8{64'hDEADBEEF_CAFEBABE}};
        end else begin
            // Simple LFSR feedback for 512-bit data
            lfsr_data <= {lfsr_data[510:0], lfsr_data[511] ^ lfsr_data[510] ^ lfsr_data[508] ^ lfsr_data[507]};
        end
    end

    // Cycle and test counters
    always_ff @(posedge clk) begin
        if (!rst_n) begin
            cycle_counter <= 0;
            test_counter <= 0;
        end else begin
            cycle_counter <= cycle_counter + 1;

            // Increment test counter when completing a transaction
            if (state == WAIT_RESP && tl_d_valid && tl_d_ready) begin
                test_counter <= test_counter + 1;
            end
        end
    end

    // State machine
    always_ff @(posedge clk) begin
        if (!rst_n) begin
            state <= IDLE;
            current_source <= 8'h00;
            current_address <= 52'h0000_8000_0000;
            current_data <= 512'h0;
            current_size <= 3'd6; // 64 bytes (2^6)
            grant_pending <= 1'b0;
            pending_grant_sink <= 12'b0;
        end else begin
            state <= next_state;

            // Update transaction parameters
            case (state)
                IDLE: begin
                    if (next_state != IDLE) begin
                        current_source <= test_counter;
                        current_address <= 52'h0000_8000_0000 + (test_counter << 6); // 64-byte aligned
                        current_data <= lfsr_data;
                    end
                end

                WAIT_RESP: begin
                    // Handle grant responses that need acknowledgment
                    if (tl_d_valid && tl_d_ready && tl_d_opcode == TL_D_GRANT) begin
                        grant_pending <= 1'b1;
                        pending_grant_sink <= tl_d_sink;
                    end
                end

                SEND_GRANT_ACK: begin
                    if (tl_e_valid && tl_e_ready) begin
                        grant_pending <= 1'b0;
                    end
                end
            endcase
        end
    end

    // Next state logic
    always_comb begin
        next_state = state;

        case (state)
            IDLE: begin
                // Check for probe requests first (highest priority)
                if (tl_b_valid) begin
                    next_state = HANDLE_PROBE;
                // Generate transactions periodically
                end else if (cycle_counter[8:0] == 9'd0 && cycle_counter > 0) begin
                    // Cycle through different transaction types
                    case (test_counter[2:0])
                        3'd0: next_state = SEND_GET;       // Read
                        3'd1: next_state = SEND_PUT;       // Write
                        3'd2: next_state = SEND_ACQUIRE;   // Cache line acquire
                        3'd3: next_state = SEND_RELEASE;   // Cache line release
                        3'd4: next_state = SEND_GET;       // Read
                        3'd5: next_state = SEND_ACQUIRE;   // Cache line acquire
                        default: next_state = SEND_GET;
                    endcase
                end
            end

            SEND_GET: begin
                if (tl_a_valid && tl_a_ready) begin
                    next_state = WAIT_RESP;
                end
            end

            SEND_PUT: begin
                if (tl_a_valid && tl_a_ready) begin
                    next_state = WAIT_RESP;
                end
            end

            SEND_ACQUIRE: begin
                if (tl_a_valid && tl_a_ready) begin
                    next_state = WAIT_RESP;
                end
            end

            SEND_RELEASE: begin
                if (tl_a_valid && tl_a_ready) begin
                    next_state = WAIT_RESP;
                end
            end

            WAIT_RESP: begin
                if (tl_d_valid && tl_d_ready) begin
                    if (grant_pending) begin
                        next_state = SEND_GRANT_ACK;
                    end else begin
                        next_state = IDLE;
                    end
                end
            end

            HANDLE_PROBE: begin
                // Prepare probe response
                next_state = SEND_PROBE_ACK;
            end

            SEND_PROBE_ACK: begin
                if (tl_c_valid && tl_c_ready) begin
                    next_state = IDLE;
                end
            end

            SEND_GRANT_ACK: begin
                if (tl_e_valid && tl_e_ready) begin
                    next_state = IDLE;
                end
            end

            default: next_state = IDLE;
        endcase
    end

    // TileLink Channel A (Request) outputs
    always_comb begin
        tl_a_valid = 1'b0;
        tl_a_opcode = 3'b0;
        tl_a_param = 3'b0;
        tl_a_size = current_size;
        tl_a_source = current_source;
        tl_a_address = current_address;
        tl_a_mask = 8'hFF;
        tl_a_data = current_data;
        tl_a_corrupt = 1'b0;

        case (state)
            SEND_GET: begin
                tl_a_valid = 1'b1;
                tl_a_opcode = TL_A_GET;
            end

            SEND_PUT: begin
                tl_a_valid = 1'b1;
                tl_a_opcode = TL_A_PUT_FULL_DATA;
            end

            SEND_ACQUIRE: begin
                tl_a_valid = 1'b1;
                tl_a_opcode = TL_A_ACQUIRE_BLOCK;
                tl_a_param = 3'b000; // NtoB - acquire shared
            end

            SEND_RELEASE: begin
                tl_a_valid = 1'b1;
                tl_a_opcode = TL_A_RELEASE;
                tl_a_param = 3'b000; // TtoN - release to invalid
                tl_a_data = current_data; // Include writeback data
            end
        endcase
    end

    // TileLink Channel D (Response) ready
    assign tl_d_ready = (state == WAIT_RESP);

    // TileLink Channel B (Probe) ready
    assign tl_b_ready = (state == HANDLE_PROBE);

    // TileLink Channel C (ProbeAck) outputs
    always_comb begin
        tl_c_valid = 1'b0;
        tl_c_opcode = 3'b0;
        tl_c_param = 3'b0;
        tl_c_size = 4'd6; // 64 bytes
        tl_c_source = 8'b0;
        tl_c_address = 52'b0;
        tl_c_data = 64'b0;

        if (state == SEND_PROBE_ACK) begin
            tl_c_valid = 1'b1;
            tl_c_opcode = TL_C_PROBE_ACK_DATA; // ProbeAckData
            tl_c_param = 3'b000; // TtoN - released to invalid
            tl_c_source = tl_b_source;
            tl_c_address = tl_b_address;
            tl_c_data = lfsr_data; // Simulated dirty data
        end
    end

    // TileLink Channel E (GrantAck) outputs
    always_comb begin
        tl_e_valid = 1'b0;
        tl_e_sink = 3'b0;

        if (state == SEND_GRANT_ACK) begin
            tl_e_valid = 1'b1;
            tl_e_sink = pending_grant_sink;
        end
    end

    // Debug interface
    assign debug_ready = (state == IDLE);

endmodule