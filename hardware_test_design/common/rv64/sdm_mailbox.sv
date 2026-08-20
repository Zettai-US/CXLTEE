// Fail-closed compatibility boundary for the Intel Agilex Mailbox Client.
//
// The production default advertises no command FIFO space and never returns a
// response. It is intentionally not an entropy source. A simulation-only model
// may implement the harmless, documented GET_IDCODE command so firmware and
// RTL can exercise the real FIFO register shape without inventing SDM services.
//
// Avalon-MM word addresses used by the vendor Mailbox Client core:
//   0  CMD_DATA       write a non-final command word
//   1  CMD_EOP        write the final command word
//   2  CMD_FIFO_INFO  read available command words
//   5  RSP_DATA       read and consume one response word
//   6  RSP_FIFO_INFO  read {fill_level[29:0], eop, sop}
//   7  IER            interrupt enable (not modeled)
//   8  ISR            interrupt status (not modeled)
//   9  EOP_TIMEOUT    not modeled
//   10 BACKPRESSURE_TIMEOUT not modeled
`timescale 1ns/1ps

module sdm_mailbox #(
    parameter bit ALLOW_SIMULATION_MODEL = 1'b0,
    parameter logic [31:0] SIM_IDCODE = 32'h0000_0000
) (
    input  logic        clk_clk,
    input  logic        reset_reset,

    input  logic [3:0]  avmm_address,
    input  logic        avmm_write,
    input  logic        avmm_read,
    input  logic [31:0] avmm_writedata,
    output logic [31:0] avmm_readdata,
    output logic        avmm_readdatavalid,
    output logic        avmm_waitrequest,
    output logic        irq_irq
);
    localparam logic [10:0] GET_IDCODE = 11'h010;

    assign avmm_waitrequest = 1'b0;
    assign irq_irq = 1'b0;

    generate
        if (ALLOW_SIMULATION_MODEL) begin : g_simulation_model
            logic [1:0] response_count;
            logic       response_is_payload;
            logic [31:0] response_header;

            always_ff @(posedge clk_clk) begin
                if (reset_reset) begin
                    response_count <= 2'd0;
                    response_is_payload <= 1'b0;
                    response_header <= '0;
                    avmm_readdata <= '0;
                    avmm_readdatavalid <= 1'b0;
                end else begin
                    avmm_readdatavalid <= 1'b0;

                    // A header-only request is committed through CMD_EOP.
                    // Reserved bits and command length must be zero.
                    if (avmm_write && avmm_address == 4'd1 &&
                        response_count == 0) begin
                        response_is_payload <= 1'b0;
                        if (avmm_writedata[31:28] == 0 &&
                            avmm_writedata[23:11] == 0 &&
                            avmm_writedata[10:0] == GET_IDCODE) begin
                            response_header <=
                                {4'h0, avmm_writedata[27:24], 1'b0,
                                 11'd1, 1'b0, 11'd0};
                            response_count <= 2'd2;
                        end else begin
                            // Deterministic nonzero response error, no payload.
                            response_header <=
                                {4'h0, avmm_writedata[27:24], 1'b0,
                                 11'd0, 1'b0, 11'd1};
                            response_count <= 2'd1;
                        end
                    end

                    if (avmm_read) begin
                        avmm_readdatavalid <= 1'b1;
                        case (avmm_address)
                            4'd2: avmm_readdata <=
                                (response_count == 0) ? 32'd1 : 32'd0;
                            4'd5: begin
                                if (response_count == 0) begin
                                    avmm_readdata <= '0;
                                end else if (!response_is_payload) begin
                                    avmm_readdata <= response_header;
                                    if (response_count == 2) begin
                                        response_count <= 2'd1;
                                        response_is_payload <= 1'b1;
                                    end else begin
                                        response_count <= 2'd0;
                                    end
                                end else begin
                                    avmm_readdata <= SIM_IDCODE;
                                    response_count <= 2'd0;
                                    response_is_payload <= 1'b0;
                                end
                            end
                            4'd6: begin
                                case (response_count)
                                    2'd2: avmm_readdata <= 32'h0000_0009;
                                    2'd1: avmm_readdata <=
                                        response_is_payload ?
                                        32'h0000_0006 : 32'h0000_0007;
                                    default: avmm_readdata <= '0;
                                endcase
                            end
                            default: avmm_readdata <= '0;
                        endcase
                    end
                end
            end
        end else begin : g_production_fail_closed
            always_ff @(posedge clk_clk) begin
                if (reset_reset) begin
                    avmm_readdata <= '0;
                    avmm_readdatavalid <= 1'b0;
                end else begin
                    avmm_readdatavalid <= avmm_read;
                    avmm_readdata <= '0;
                end
            end
        end
    endgenerate
endmodule
