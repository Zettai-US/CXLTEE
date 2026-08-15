`timescale 1ns/1ps

module hdm_axi_error_responder #(
    parameter int ID_WIDTH = 8,
    parameter int LEN_WIDTH = 10,
    parameter int DATA_WIDTH = 512
)(
    input  logic                  clk,
    input  logic                  rst_n,

    input  logic                  awvalid,
    output logic                  awready,
    input  logic [ID_WIDTH-1:0]   awid,

    input  logic                  wvalid,
    output logic                  wready,
    input  logic                  wlast,

    output logic                  bvalid,
    input  logic                  bready,
    output logic [ID_WIDTH-1:0]   bid,
    output logic                  buser,
    output logic [1:0]            bresp,

    input  logic                  arvalid,
    output logic                  arready,
    input  logic [ID_WIDTH-1:0]   arid,
    input  logic [LEN_WIDTH-1:0]  arlen,

    output logic                  rvalid,
    input  logic                  rready,
    output logic                  rlast,
    output logic [ID_WIDTH-1:0]   rid,
    output logic [DATA_WIDTH-1:0] rdata,
    output logic                  ruser,
    output logic [1:0]            rresp
);
    localparam logic [1:0] AxiDecerr = 2'b11;
    localparam logic [LEN_WIDTH-1:0] OneBeatLeft = 1;

    logic aw_seen;
    logic w_done;
    logic [LEN_WIDTH-1:0] rbeats_left;

    assign awready = rst_n && !aw_seen && !bvalid;
    assign wready  = rst_n && !w_done  && !bvalid;
    assign arready = rst_n && !rvalid;

    assign buser = 1'b0;
    assign bresp = AxiDecerr;

    assign rdata = '0;
    assign ruser = 1'b0;
    assign rresp = AxiDecerr;

    wire aw_fire = awvalid && awready;
    wire w_fire  = wvalid  && wready;
    wire ar_fire = arvalid && arready;
    wire b_fire  = bvalid  && bready;
    wire r_fire  = rvalid  && rready;

    always_ff @(posedge clk) begin
        if (!rst_n) begin
            aw_seen <= 1'b0;
            w_done  <= 1'b0;
            bvalid  <= 1'b0;
            bid     <= '0;
        end else begin
            if (b_fire) begin
                aw_seen <= 1'b0;
                w_done  <= 1'b0;
                bvalid  <= 1'b0;
            end else begin
                if (aw_fire) begin
                    aw_seen <= 1'b1;
                    bid     <= awid;
                end

                if (w_fire && wlast) begin
                    w_done <= 1'b1;
                end

                if (!bvalid && (aw_seen || aw_fire) && (w_done || (w_fire && wlast))) begin
                    bvalid <= 1'b1;
                end
            end
        end
    end

    always_ff @(posedge clk) begin
        if (!rst_n) begin
            rvalid      <= 1'b0;
            rlast       <= 1'b0;
            rid         <= '0;
            rbeats_left <= '0;
        end else if (ar_fire) begin
            rvalid      <= 1'b1;
            rlast       <= (arlen == '0);
            rid         <= arid;
            rbeats_left <= arlen;
        end else if (r_fire) begin
            if (rbeats_left == '0) begin
                rvalid <= 1'b0;
                rlast  <= 1'b0;
            end else begin
                rbeats_left <= rbeats_left - 1'b1;
                rlast       <= (rbeats_left == OneBeatLeft);
            end
        end
    end
endmodule
