// Minimal CXL RocketChip for testing FPGA fit
// Reduced complexity version to verify basic functionality

`timescale 1ns/1ps

module rv64_cxl_minimal (
    // System clocks
    input  logic        sys_clk,
    input  logic        sys_rst_n,
    input  logic        cxl_clk,
    input  logic        cxl_rst_n,

    // Minimal AXI4 interface to CXL controller
    output logic        m_axi_awvalid,
    input  logic        m_axi_awready,
    output logic [11:0] m_axi_awid,
    output logic [51:0] m_axi_awaddr,
    output logic [7:0]  m_axi_awlen,
    output logic [2:0]  m_axi_awsize,

    output logic        m_axi_wvalid,
    input  logic        m_axi_wready,
    output logic [511:0] m_axi_wdata,
    output logic [63:0] m_axi_wstrb,
    output logic        m_axi_wlast,

    input  logic        m_axi_bvalid,
    output logic        m_axi_bready,
    input  logic [11:0] m_axi_bid,
    input  logic [1:0]  m_axi_bresp,

    output logic        m_axi_arvalid,
    input  logic        m_axi_arready,
    output logic [11:0] m_axi_arid,
    output logic [51:0] m_axi_araddr,
    output logic [7:0]  m_axi_arlen,
    output logic [2:0]  m_axi_arsize,

    input  logic        m_axi_rvalid,
    output logic        m_axi_rready,
    input  logic [11:0] m_axi_rid,
    input  logic [511:0] m_axi_rdata,
    input  logic [1:0]  m_axi_rresp,
    input  logic        m_axi_rlast,

    // Status
    output logic [31:0] heartbeat
);

    // Simple heartbeat counter
    always_ff @(posedge sys_clk) begin
        if (!sys_rst_n) begin
            heartbeat <= 32'h0;
        end else begin
            heartbeat <= heartbeat + 1;
        end
    end

    // Test pattern generator with state machine
    typedef enum logic [2:0] {
        IDLE        = 3'b000,
        SEND_READ   = 3'b001,
        WAIT_RDATA  = 3'b010,
        SEND_WRITE  = 3'b011,
        SEND_WDATA  = 3'b100,
        WAIT_BRESP  = 3'b101
    } state_t;

    state_t state, next_state;
    logic [11:0] transaction_id;
    logic [51:0] test_address;
    logic [511:0] test_data;
    logic [15:0] delay_counter;

    // State machine
    always_ff @(posedge cxl_clk) begin
        if (!cxl_rst_n) begin
            state <= IDLE;
            transaction_id <= 12'h000;
            test_address <= 52'h0000_8000_0000;
            test_data <= {8{64'hDEADBEEF_CAFEBABE}};
            delay_counter <= 16'h0;
        end else begin
            state <= next_state;

            // Delay counter for spacing transactions
            if (state == IDLE) begin
                delay_counter <= delay_counter + 1;
            end else begin
                delay_counter <= 16'h0;
            end

            // Update transaction parameters
            if (state == WAIT_RDATA && m_axi_rvalid && m_axi_rready) begin
                transaction_id <= transaction_id + 1;
                test_address <= test_address + 64;  // Next cache line
                test_data <= {test_data[510:0], test_data[511]};  // Rotate
            end
        end
    end

    // Next state logic
    always_comb begin
        next_state = state;

        case (state)
            IDLE: begin
                // Generate a transaction every 256 cycles
                if (delay_counter[7:0] == 8'hFF) begin
                    next_state = SEND_READ;
                end
            end

            SEND_READ: begin
                if (m_axi_arvalid && m_axi_arready) begin
                    next_state = WAIT_RDATA;
                end
            end

            WAIT_RDATA: begin
                if (m_axi_rvalid && m_axi_rready && m_axi_rlast) begin
                    next_state = SEND_WRITE;
                end
            end

            SEND_WRITE: begin
                if (m_axi_awvalid && m_axi_awready) begin
                    next_state = SEND_WDATA;
                end
            end

            SEND_WDATA: begin
                if (m_axi_wvalid && m_axi_wready && m_axi_wlast) begin
                    next_state = WAIT_BRESP;
                end
            end

            WAIT_BRESP: begin
                if (m_axi_bvalid && m_axi_bready) begin
                    next_state = IDLE;
                end
            end

            default: next_state = IDLE;
        endcase
    end

    // AXI Read Address Channel
    assign m_axi_arvalid = (state == SEND_READ);
    assign m_axi_arid = transaction_id;
    assign m_axi_araddr = test_address;
    assign m_axi_arlen = 8'h0;  // Single beat
    assign m_axi_arsize = 3'h6;  // 64 bytes

    // AXI Read Data Channel
    assign m_axi_rready = (state == WAIT_RDATA);

    // AXI Write Address Channel
    assign m_axi_awvalid = (state == SEND_WRITE);
    assign m_axi_awid = transaction_id;
    assign m_axi_awaddr = test_address;
    assign m_axi_awlen = 8'h0;  // Single beat
    assign m_axi_awsize = 3'h6;  // 64 bytes

    // AXI Write Data Channel
    assign m_axi_wvalid = (state == SEND_WDATA);
    assign m_axi_wdata = test_data;
    assign m_axi_wstrb = 64'hFFFF_FFFF_FFFF_FFFF;  // All bytes valid
    assign m_axi_wlast = 1'b1;  // Single beat

    // AXI Write Response Channel
    assign m_axi_bready = (state == WAIT_BRESP);

endmodule