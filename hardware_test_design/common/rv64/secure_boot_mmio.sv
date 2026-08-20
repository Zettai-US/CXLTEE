// Frozen Rocket-side MMIO contract for the secure-boot policy.

`timescale 1ns/1ps

module secure_boot_mmio (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        wr_en,
    input  logic [7:0]  addr,
    /* verilator lint_off UNUSEDSIGNAL */
    input  logic [31:0] wdata,
    /* verilator lint_on UNUSEDSIGNAL */
    output logic [31:0] rdata,
    output logic        cmd_valid,
    output logic [7:0]  cmd,
    input  logic [2:0]  policy_state,
    input  logic [7:0]  error_code,
    input  logic        root_of_trust_ready,
    input  logic        zeroize,
    input  logic        control_plane_enable,
    input  logic        bulk_data_enable,
    input  logic        runtime_exec_enable
);
    localparam logic [7:0] BOOT_STATE   = 8'h80;
    localparam logic [7:0] BOOT_COMMAND = 8'h84;
    localparam logic [7:0] BOOT_STATUS  = 8'h88;
    localparam logic [7:0] BOOT_ERROR   = 8'h8c;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            cmd_valid <= 1'b0;
            cmd <= 8'h00;
        end else begin
            cmd_valid <= 1'b0;
            if (wr_en && (addr == BOOT_COMMAND)) begin
                cmd <= wdata[7:0];
                cmd_valid <= 1'b1;
            end
        end
    end

    always_comb begin
        case (addr)
            BOOT_STATE:  rdata = {29'h0, policy_state};
            BOOT_STATUS: rdata = {27'h0, runtime_exec_enable,
                                  bulk_data_enable,
                                  control_plane_enable,
                                  root_of_trust_ready, zeroize};
            BOOT_ERROR:  rdata = {24'h0, error_code};
            default:     rdata = 32'h0;
        endcase
    end
endmodule
