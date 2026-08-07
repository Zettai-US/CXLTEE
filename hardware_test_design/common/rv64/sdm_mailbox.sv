// Fail-closed compatibility shim for the Intel Agilex 7 SDM Mailbox Client.
// Production builds use the default ALLOW_INSECURE_SIMULATION=0 and receive an
// explicit error for every entropy request. The LFSR model is available only
// when a testbench opts in; it must never be used as cryptographic entropy.
//
// AVMM register map (matches Intel SDM Mailbox Client):
//   0x0: CMD       - write command word
//   0x1: reserved
//   0x2: reserved
//   0x3: STATUS    - read: [0]=cmd_done, [1]=cmd_error
//   0x4: RDATA     - read: response/entropy data
//
// Firmware protocol (from rv64_cxl_top boot_stub):
//   1. Write CMD=0x10 (GET_RANDOM) to addr 0x0
//   2. Poll STATUS[0] until cmd_done=1
//   3. Read RDATA for 32 bits of entropy
//   4. Repeat for each 32-bit word of salt

`timescale 1ns/1ps

module sdm_mailbox #(
    parameter bit ALLOW_INSECURE_SIMULATION = 1'b0
) (
    input  logic        clk_clk,
    input  logic        reset_reset,

    // AVMM slave
    input  logic [3:0]  avmm_address,
    /* verilator lint_off UNUSEDSIGNAL */
    input  logic        avmm_write,
    input  logic        avmm_read,
    input  logic [31:0] avmm_writedata,
    /* verilator lint_on UNUSEDSIGNAL */
    output logic [31:0] avmm_readdata,
    output logic        avmm_readdatavalid,
    output logic        avmm_waitrequest,

    // Interrupt (active high, directly matches Intel SDM Mailbox Client)
    output logic        irq_irq
);

    assign avmm_waitrequest = 1'b0;
    assign irq_irq = 1'b0;

    generate
        if (ALLOW_INSECURE_SIMULATION) begin : g_simulation_only_lfsr
            logic [31:0] lfsr;
            logic [31:0] entropy_word;
            logic        cmd_pending;
            logic        cmd_error;
            logic [3:0]  cmd_delay;

            always_ff @(posedge clk_clk) begin
                if (reset_reset) begin
                    lfsr <= 32'hDEAD_BEEF;
                    entropy_word <= 32'h0;
                    cmd_pending <= 1'b0;
                    cmd_error <= 1'b0;
                    cmd_delay <= 4'd0;
                    avmm_readdata <= 32'h0;
                    avmm_readdatavalid <= 1'b0;
                end else begin
                    lfsr <= {lfsr[30:0], lfsr[31] ^ lfsr[21] ^
                            lfsr[1] ^ lfsr[0]};
                    avmm_readdatavalid <= 1'b0;
                    if (cmd_pending) begin
                        if (cmd_delay == 0) begin
                            entropy_word <= lfsr;
                            cmd_pending <= 1'b0;
                        end else begin
                            cmd_delay <= cmd_delay - 4'd1;
                        end
                    end
                    if (avmm_write && avmm_address == 4'd0) begin
                        cmd_error <= avmm_writedata != 32'h10;
                        cmd_pending <= avmm_writedata == 32'h10;
                        cmd_delay <= 4'd3;
                    end
                    if (avmm_read) begin
                        avmm_readdatavalid <= 1'b1;
                        case (avmm_address)
                            4'd3: avmm_readdata <= {30'h0, cmd_error,
                                                    !cmd_pending && !cmd_error};
                            4'd4: avmm_readdata <= entropy_word;
                            default: avmm_readdata <= 32'h0;
                        endcase
                    end
                end
            end
        end else begin : g_production_fail_closed
            always_ff @(posedge clk_clk) begin
                if (reset_reset) begin
                    avmm_readdata <= 32'h0;
                    avmm_readdatavalid <= 1'b0;
                end else begin
                    avmm_readdatavalid <= avmm_read;
                    if (avmm_read && avmm_address == 4'd3)
                        avmm_readdata <= 32'h0000_0002;
                    else
                        avmm_readdata <= 32'h0;
                end
            end
        end
    endgenerate

endmodule
