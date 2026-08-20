// hdm_stream_ingress.sv — write-only HDM AXI ingress for the no-DDR CXL
// stream path.
//
// v1 intentionally accepts one 512-bit AXI beat at a time and serializes it
// into eight 64-bit words for the CXL.io pull-window FIFO. It does not emulate
// random-access memory and rejects reads. The AXI write address/data channels
// are still independent: host enumeration must never be able to deadlock just
// because AW and W do not arrive in the same cycle.

`timescale 1ns/1ps

module hdm_stream_ingress #(
    parameter int ID_W = 8,
    parameter int ADDR_W = 52,
    parameter int DATA_W = 512,
    parameter int STRB_W = 64,
    parameter int LEN_W = 10
) (
    input  logic                 clk,
    input  logic                 rst_n,
    input  logic                 keys_valid,

    input  logic                 s_awvalid,
    output logic                 s_awready,
    input  logic [ID_W-1:0]      s_awid,
    input  logic [ADDR_W-1:0]    s_awaddr,
    input  logic [LEN_W-1:0]     s_awlen,
    input  logic [2:0]           s_awsize,
    input  logic [1:0]           s_awburst,

    input  logic                 s_wvalid,
    output logic                 s_wready,
    input  logic [DATA_W-1:0]    s_wdata,
    input  logic [STRB_W-1:0]    s_wstrb,
    input  logic                 s_wlast,

    output logic                 s_bvalid,
    input  logic                 s_bready,
    output logic [ID_W-1:0]      s_bid,
    output logic [1:0]           s_bresp,
    output logic                 s_buser,

    input  logic                 s_arvalid,
    output logic                 s_arready,
    input  logic [ID_W-1:0]      s_arid,
    input  logic [ADDR_W-1:0]    s_araddr,
    input  logic [LEN_W-1:0]     s_arlen,

    output logic                 s_rvalid,
    input  logic                 s_rready,
    output logic [ID_W-1:0]      s_rid,
    output logic [DATA_W-1:0]    s_rdata,
    output logic [1:0]           s_rresp,
    output logic                 s_rlast,
    output logic                 s_ruser,

    output logic                 stream_valid,
    input  logic                 stream_ready,
    output logic [63:0]          stream_data,

    output logic [7:0]           error_status
);
    localparam logic [1:0] AXI_OKAY   = 2'b00;
    localparam logic [1:0] AXI_SLVERR = 2'b10;
    localparam logic [1:0] AXI_DECERR = 2'b11;

    logic [DATA_W-1:0] held_data;
    logic [DATA_W-1:0] pending_wdata;
    logic [63:0]       stream_word;
    logic [2:0]        stream_idx;
    logic              holding;
    logic              aw_pending;
    logic [ID_W-1:0]   aw_id_q;
    logic [LEN_W-1:0]  aw_len_q;
    logic [2:0]        aw_size_q;
    logic [1:0]        aw_burst_q;
    logic              w_pending;
    logic              w_last_q;
    logic              drop_active;
    logic [ID_W-1:0]   drop_bid;

    wire write_idle = !holding && !s_bvalid;
    wire aw_fire = s_awvalid && s_awready;
    wire w_fire = s_wvalid && s_wready;
    wire have_aw = aw_pending || aw_fire;
    wire have_w = w_pending || (w_fire && !drop_active);
    wire [ID_W-1:0] write_id = aw_fire ? s_awid : aw_id_q;
    wire [LEN_W-1:0] write_len = aw_fire ? s_awlen : aw_len_q;
    wire [2:0] write_size = aw_fire ? s_awsize : aw_size_q;
    wire [1:0] write_burst = aw_fire ? s_awburst : aw_burst_q;
    wire [DATA_W-1:0] write_data = w_fire ? s_wdata : pending_wdata;
    wire write_last = w_fire ? s_wlast : w_last_q;
    wire protocol_ok = (write_len == '0) &&
                       (write_size == 3'b110) &&
                       (write_burst == 2'b01) &&
                       write_last;
    wire write_complete = write_idle && !drop_active && have_aw && have_w;
    wire stream_allowed = keys_valid && protocol_ok;
    wire read_accept = s_arvalid && s_arready;
    wire stream_fire = stream_valid && stream_ready;

    assign s_awready = write_idle && !drop_active && !aw_pending;
    assign s_wready  = write_idle && (drop_active || !w_pending);
    assign s_buser   = 1'b0;

    assign s_arready = !s_rvalid;
    assign s_rdata   = '0;
    assign s_rresp   = AXI_DECERR;
    assign s_rlast   = 1'b1;
    assign s_ruser   = 1'b0;

    assign stream_valid = holding;
    assign stream_data  = stream_word;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            held_data <= '0;
            pending_wdata <= '0;
            stream_word <= 64'h0;
            stream_idx <= '0;
            holding <= 1'b0;
            aw_pending <= 1'b0;
            aw_id_q <= '0;
            aw_len_q <= '0;
            aw_size_q <= '0;
            aw_burst_q <= '0;
            w_pending <= 1'b0;
            w_last_q <= 1'b0;
            drop_active <= 1'b0;
            drop_bid <= '0;
            s_bvalid <= 1'b0;
            s_bid <= '0;
            s_bresp <= AXI_OKAY;
            s_rvalid <= 1'b0;
            s_rid <= '0;
            error_status <= 8'h0;
        end else begin
            if (s_bvalid && s_bready) begin
                s_bvalid <= 1'b0;
            end

            if (!drop_active) begin
                if (aw_fire) begin
                    aw_pending <= 1'b1;
                    aw_id_q <= s_awid;
                    aw_len_q <= s_awlen;
                    aw_size_q <= s_awsize;
                    aw_burst_q <= s_awburst;
                end

                if (w_fire) begin
                    w_pending <= 1'b1;
                    pending_wdata <= s_wdata;
                    w_last_q <= s_wlast;
                end
            end

            if (drop_active && w_fire && s_wlast) begin
                drop_active <= 1'b0;
                s_bid <= drop_bid;
                s_bresp <= AXI_SLVERR;
                s_bvalid <= 1'b1;
            end

            if (write_complete) begin
                s_bid <= write_id;
                s_bvalid <= 1'b1;
                aw_pending <= 1'b0;
                w_pending <= 1'b0;

                if (stream_allowed) begin
                    s_bresp <= AXI_OKAY;
                    held_data <= write_data;
                    stream_word <= write_data[63:0];
                    stream_idx <= '0;
                    holding <= 1'b1;
                end else begin
                    if (!keys_valid) begin
                        error_status[0] <= 1'b1;
                    end
                    if (!protocol_ok) begin
                        error_status[2] <= 1'b1;
                    end

                    if (write_last) begin
                        s_bresp <= AXI_SLVERR;
                    end else begin
                        s_bvalid <= 1'b0;
                        drop_active <= 1'b1;
                        drop_bid <= write_id;
                    end
                end
            end

            if (read_accept) begin
                s_rid <= s_arid;
                s_rvalid <= 1'b1;
                error_status[1] <= 1'b1;
            end else if (s_rvalid && s_rready) begin
                s_rvalid <= 1'b0;
            end

            if (stream_fire) begin
                if (stream_idx == 3'd7) begin
                    stream_idx <= '0;
                    stream_word <= 64'h0;
                    holding <= 1'b0;
                end else begin
                    stream_idx <= stream_idx + 3'd1;
                    unique case (stream_idx)
                        3'd0: stream_word <= held_data[64 +: 64];
                        3'd1: stream_word <= held_data[128 +: 64];
                        3'd2: stream_word <= held_data[192 +: 64];
                        3'd3: stream_word <= held_data[256 +: 64];
                        3'd4: stream_word <= held_data[320 +: 64];
                        3'd5: stream_word <= held_data[384 +: 64];
                        default: stream_word <= held_data[448 +: 64];
                    endcase
                end
            end
        end
    end

    // Unused address/strobe signals are retained for interface compatibility.
    wire unused_inputs = ^{s_awaddr, s_wstrb, s_araddr, s_arlen};
endmodule
