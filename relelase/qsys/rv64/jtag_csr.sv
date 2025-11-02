// JTAG CSR interface module
// Provides CSR access through JTAG for debug and configuration

module jtag_csr (
    input  logic        clock,
    input  logic        reset,

    // JTAG interface from VerilogJtagSerial
    input  logic        serial_tl_valid,
    output logic        serial_tl_ready,
    input  logic [31:0] serial_tl_bits,

    output logic        serial_tl_out_valid,
    input  logic        serial_tl_out_ready,
    output logic [31:0] serial_tl_out_bits,

    // CSR interface
    output logic        csr_req_valid,
    input  logic        csr_req_ready,
    output logic        csr_req_write,
    output logic [11:0] csr_req_addr,
    output logic [31:0] csr_req_wdata,

    input  logic        csr_rsp_valid,
    output logic        csr_rsp_ready,
    input  logic [31:0] csr_rsp_rdata,
    input  logic        csr_rsp_error
);

    // Command format in serial_tl_bits:
    // [31]    : Valid
    // [30]    : Write (1) / Read (0)
    // [29:18] : CSR Address
    // [17:0]  : Write data (lower 18 bits)

    typedef enum logic [1:0] {
        IDLE     = 2'b00,
        WAIT_RSP = 2'b01,
        SEND_RSP = 2'b10
    } state_t;

    state_t state, next_state;

    logic [31:0] response_data;
    logic        response_error;

    // State machine
    always_ff @(posedge clock) begin
        if (reset) begin
            state <= IDLE;
            response_data <= 32'h0;
            response_error <= 1'b0;
        end else begin
            state <= next_state;

            // Capture response
            if (state == WAIT_RSP && csr_rsp_valid) begin
                response_data <= csr_rsp_rdata;
                response_error <= csr_rsp_error;
            end
        end
    end

    // Next state logic
    always_comb begin
        next_state = state;

        case (state)
            IDLE: begin
                if (serial_tl_valid && serial_tl_ready) begin
                    next_state = WAIT_RSP;
                end
            end

            WAIT_RSP: begin
                if (csr_rsp_valid && csr_rsp_ready) begin
                    next_state = SEND_RSP;
                end
            end

            SEND_RSP: begin
                if (serial_tl_out_valid && serial_tl_out_ready) begin
                    next_state = IDLE;
                end
            end

            default: next_state = IDLE;
        endcase
    end

    // Serial TileLink interface
    assign serial_tl_ready = (state == IDLE) && csr_req_ready;

    // CSR request interface
    assign csr_req_valid = (state == IDLE) && serial_tl_valid && serial_tl_bits[31];
    assign csr_req_write = serial_tl_bits[30];
    assign csr_req_addr = serial_tl_bits[29:18];
    assign csr_req_wdata = {14'h0, serial_tl_bits[17:0]};  // Extend to 32 bits

    // CSR response interface
    assign csr_rsp_ready = (state == WAIT_RSP);

    // Serial TileLink output
    assign serial_tl_out_valid = (state == SEND_RSP);
    assign serial_tl_out_bits = response_error ? 32'hDEADBEEF : response_data;

endmodule