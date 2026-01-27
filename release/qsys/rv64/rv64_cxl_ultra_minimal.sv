// Ultra-minimal CXL RocketChip for FPGA constraints
// Reduced to 64-bit data width to fit I/O constraints

`timescale 1ns/1ps

module rv64_cxl_ultra_minimal (
    // System clocks
    input  logic        sys_clk,
    input  logic        sys_rst_n,

    // Minimal status output (just a heartbeat)
    output logic [31:0] heartbeat,
    output logic        tx_activity,
    output logic        rx_activity
);

    // Heartbeat counter
    logic [31:0] heartbeat_counter;

    always_ff @(posedge sys_clk) begin
        if (!sys_rst_n) begin
            heartbeat_counter <= 32'h0;
        end else begin
            heartbeat_counter <= heartbeat_counter + 1;
        end
    end

    assign heartbeat = heartbeat_counter;

    // Simulated CXL transaction processing
    // Internal state machine for demonstration
    typedef enum logic [2:0] {
        IDLE        = 3'b000,
        TX_REQ      = 3'b001,
        WAIT_RESP   = 3'b010,
        RX_DATA     = 3'b011,
        PROCESS     = 3'b100
    } state_t;

    state_t state;
    logic [15:0] transaction_counter;
    logic [11:0] transaction_id;
    logic [51:0] address;
    logic [63:0] data;  // Reduced to 64-bit

    // Activity indicators
    assign tx_activity = (state == TX_REQ);
    assign rx_activity = (state == RX_DATA);

    // State machine
    always_ff @(posedge sys_clk) begin
        if (!sys_rst_n) begin
            state <= IDLE;
            transaction_counter <= 16'h0;
            transaction_id <= 12'h0;
            address <= 52'h0000_8000_0000;
            data <= 64'hDEADBEEF_CAFEBABE;
        end else begin
            case (state)
                IDLE: begin
                    // Generate transaction every 1024 cycles
                    if (heartbeat_counter[9:0] == 10'h3FF) begin
                        state <= TX_REQ;
                        transaction_id <= transaction_id + 1;
                    end
                end

                TX_REQ: begin
                    // Simulate transmit request
                    state <= WAIT_RESP;
                    address <= address + 64;  // Next cache line
                end

                WAIT_RESP: begin
                    // Simulate waiting for response
                    if (transaction_counter[3:0] == 4'hF) begin
                        state <= RX_DATA;
                    end
                end

                RX_DATA: begin
                    // Simulate receiving data
                    state <= PROCESS;
                    data <= {data[62:0], data[63]};  // Rotate
                end

                PROCESS: begin
                    // Process complete
                    transaction_counter <= transaction_counter + 1;
                    state <= IDLE;
                end

                default: state <= IDLE;
            endcase
        end
    end

endmodule
