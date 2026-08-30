// One-cache-line AXI4 adapter for the generated Rocket DigitalTop port.
//
// The source side is a one-beat, 512-bit AXI4 interface.  The private target
// side is an eight-beat, 64-bit AXI4 interface.  Only one transaction of each
// direction may be active at a time.  Source IDs are retained in full; the
// low four bits are used on the private target because that target has a
// four-bit ID port.
`timescale 1ns/1ps

module axi4_512_to_64_cacheline_adapter (
    input  logic        clk,
    input  logic        rst_n,

    // 512-bit source side (generated Rocket DigitalTop)
    input  logic        s_axi_awvalid,
    output logic        s_axi_awready,
    input  logic [11:0] s_axi_awid,
    input  logic [34:0] s_axi_awaddr,
    input  logic [7:0]  s_axi_awlen,
    input  logic [2:0]  s_axi_awsize,
    input  logic [1:0]  s_axi_awburst,
    input  logic        s_axi_awlock,
    input  logic [3:0]  s_axi_awcache,
    input  logic [2:0]  s_axi_awprot,
    input  logic [3:0]  s_axi_awqos,

    input  logic        s_axi_wvalid,
    output logic        s_axi_wready,
    input  logic [511:0] s_axi_wdata,
    input  logic [63:0]  s_axi_wstrb,
    input  logic         s_axi_wlast,

    output logic        s_axi_bvalid,
    input  logic        s_axi_bready,
    output logic [11:0] s_axi_bid,
    output logic [1:0]  s_axi_bresp,

    input  logic        s_axi_arvalid,
    output logic        s_axi_arready,
    input  logic [11:0] s_axi_arid,
    input  logic [34:0] s_axi_araddr,
    input  logic [7:0]  s_axi_arlen,
    input  logic [2:0]  s_axi_arsize,
    input  logic [1:0]  s_axi_arburst,
    input  logic        s_axi_arlock,
    input  logic [3:0]  s_axi_arcache,
    input  logic [2:0]  s_axi_arprot,
    input  logic [3:0]  s_axi_arqos,

    output logic        s_axi_rvalid,
    input  logic        s_axi_rready,
    output logic [11:0] s_axi_rid,
    output logic [511:0] s_axi_rdata,
    output logic [1:0]  s_axi_rresp,
    output logic        s_axi_rlast,

    // 64-bit private target side
    output logic        m_axi_awvalid,
    input  logic        m_axi_awready,
    output logic [3:0]  m_axi_awid,
    output logic [34:0] m_axi_awaddr,
    output logic [7:0]  m_axi_awlen,
    output logic [2:0]  m_axi_awsize,
    output logic [1:0]  m_axi_awburst,
    output logic        m_axi_awlock,
    output logic [3:0]  m_axi_awcache,
    output logic [2:0]  m_axi_awprot,
    output logic [3:0]  m_axi_awqos,

    output logic        m_axi_wvalid,
    input  logic        m_axi_wready,
    output logic [63:0] m_axi_wdata,
    output logic [7:0]  m_axi_wstrb,
    output logic        m_axi_wlast,

    input  logic        m_axi_bvalid,
    output logic        m_axi_bready,
    input  logic [3:0]  m_axi_bid,
    input  logic [1:0]  m_axi_bresp,

    output logic        m_axi_arvalid,
    input  logic        m_axi_arready,
    output logic [3:0]  m_axi_arid,
    output logic [34:0] m_axi_araddr,
    output logic [7:0]  m_axi_arlen,
    output logic [2:0]  m_axi_arsize,
    output logic [1:0]  m_axi_arburst,
    output logic        m_axi_arlock,
    output logic [3:0]  m_axi_arcache,
    output logic [2:0]  m_axi_arprot,
    output logic [3:0]  m_axi_arqos,

    input  logic        m_axi_rvalid,
    output logic        m_axi_rready,
    input  logic [3:0]  m_axi_rid,
    input  logic [63:0] m_axi_rdata,
    input  logic [1:0]  m_axi_rresp,
    input  logic        m_axi_rlast
);
    localparam logic [1:0] AXI_OKAY   = 2'b00;
    localparam logic [1:0] AXI_DECERR = 2'b11;

    typedef enum logic [2:0] {
        WR_COLLECT,
        WR_SEND_AW,
        WR_SEND_W,
        WR_WAIT_B,
        WR_RESPONSE,
        WR_DRAIN
    } write_state_t;
    typedef enum logic [2:0] {
        RD_IDLE,
        RD_SEND_AR,
        RD_COLLECT,
        RD_RESPONSE,
        RD_ERROR
    } read_state_t;

    write_state_t write_state;
    read_state_t  read_state;

    logic        write_aw_seen;
    logic        write_w_seen;
    logic        write_aw_bad;
    logic        write_w_bad;
    logic        write_wlast;
    logic [11:0] write_id;
    logic [34:0] write_addr;
    logic        write_lock;
    logic [3:0]  write_cache;
    logic [2:0]  write_prot;
    logic [3:0]  write_qos;
    logic [511:0] write_data;
    logic [63:0]  write_strb;
    logic [2:0]   write_beat;
    logic [1:0]   write_resp;

    logic [11:0] read_id;
    logic [34:0] read_addr;
    logic        read_lock;
    logic [3:0]  read_cache;
    logic [2:0]  read_prot;
    logic [3:0]  read_qos;
    logic [2:0]  read_beat;
    logic [511:0] read_data;
    logic [1:0]   read_resp;

    wire write_aw_fire = s_axi_awvalid && s_axi_awready;
    wire write_w_fire  = s_axi_wvalid && s_axi_wready;
    wire write_b_fire  = m_axi_bvalid && m_axi_bready;
    wire read_ar_fire  = s_axi_arvalid && s_axi_arready;
    wire read_r_fire   = m_axi_rvalid && m_axi_rready;

    // A source transfer is accepted only when it describes one aligned line.
    // The top aligned address is excluded so the expanded target burst cannot
    // wrap the 35-bit address space.
    wire source_aw_bad = (s_axi_awlen != 8'd0) ||
                         (s_axi_awsize != 3'd6) ||
                         (s_axi_awburst == 2'b10) ||
                         (s_axi_awburst == 2'b11) ||
                         (s_axi_awaddr[5:0] != 6'd0) ||
                         (s_axi_awaddr[34:6] == {29{1'b1}});
    wire source_ar_bad = (s_axi_arlen != 8'd0) ||
                         (s_axi_arsize != 3'd6) ||
                         (s_axi_arburst == 2'b10) ||
                         (s_axi_arburst == 2'b11) ||
                         (s_axi_araddr[5:0] != 6'd0) ||
                         (s_axi_araddr[34:6] == {29{1'b1}});

    wire collected_aw = write_aw_seen || write_aw_fire;
    wire collected_w  = write_w_seen || write_w_fire;
    wire collected_aw_bad = write_aw_seen ? write_aw_bad : source_aw_bad;
    wire collected_w_bad  = write_w_seen ? write_w_bad : !s_axi_wlast;
    wire collected_wlast  = write_w_seen ? write_wlast : s_axi_wlast;

    assign s_axi_awready = rst_n && write_state == WR_COLLECT &&
                           !write_aw_seen;
    assign s_axi_wready  = rst_n &&
                           ((write_state == WR_COLLECT && !write_w_seen) ||
                            write_state == WR_DRAIN);

    assign m_axi_awvalid = write_state == WR_SEND_AW;
    assign m_axi_awid    = write_id[3:0];
    assign m_axi_awaddr  = write_addr;
    assign m_axi_awlen   = 8'd7;
    assign m_axi_awsize  = 3'd3;
    assign m_axi_awburst = 2'b01;
    assign m_axi_awlock  = write_lock;
    assign m_axi_awcache = write_cache;
    assign m_axi_awprot  = write_prot;
    assign m_axi_awqos   = write_qos;

    assign m_axi_wvalid = write_state == WR_SEND_W;
    assign m_axi_wdata  = write_data[write_beat * 64 +: 64];
    assign m_axi_wstrb  = write_strb[write_beat * 8 +: 8];
    assign m_axi_wlast  = write_beat == 3'd7;

    // Capture the target response before exposing it upstream.  This keeps
    // target B backpressure independent from source B backpressure.
    assign m_axi_bready = write_state == WR_WAIT_B;
    assign s_axi_bvalid = write_state == WR_RESPONSE;
    assign s_axi_bid    = write_id;
    assign s_axi_bresp  = write_resp;

    assign s_axi_arready = rst_n && read_state == RD_IDLE;
    assign m_axi_arvalid = read_state == RD_SEND_AR;
    assign m_axi_arid    = read_id[3:0];
    assign m_axi_araddr  = read_addr;
    assign m_axi_arlen   = 8'd7;
    assign m_axi_arsize  = 3'd3;
    assign m_axi_arburst = 2'b01;
    assign m_axi_arlock  = read_lock;
    assign m_axi_arcache = read_cache;
    assign m_axi_arprot  = read_prot;
    assign m_axi_arqos   = read_qos;

    assign m_axi_rready = read_state == RD_COLLECT;
    assign s_axi_rvalid = (read_state == RD_RESPONSE) ||
                          (read_state == RD_ERROR);
    assign s_axi_rid    = read_id;
    assign s_axi_rdata  = (read_state == RD_ERROR) ? '0 : read_data;
    assign s_axi_rresp  = (read_state == RD_ERROR) ? AXI_DECERR : read_resp;
    assign s_axi_rlast  = 1'b1;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            write_state   <= WR_COLLECT;
            write_aw_seen <= 1'b0;
            write_w_seen  <= 1'b0;
            write_aw_bad  <= 1'b0;
            write_w_bad   <= 1'b0;
            write_wlast   <= 1'b0;
            write_id      <= '0;
            write_addr    <= '0;
            write_lock    <= 1'b0;
            write_cache   <= '0;
            write_prot    <= '0;
            write_qos     <= '0;
            write_data    <= '0;
            write_strb    <= '0;
            write_beat    <= '0;
            write_resp    <= AXI_OKAY;
        end else begin
            case (write_state)
                WR_COLLECT: begin
                    if (write_aw_fire) begin
                        write_aw_seen <= 1'b1;
                        write_aw_bad  <= source_aw_bad;
                        write_id      <= s_axi_awid;
                        write_addr    <= s_axi_awaddr;
                        write_lock    <= s_axi_awlock;
                        write_cache   <= s_axi_awcache;
                        write_prot    <= s_axi_awprot;
                        write_qos     <= s_axi_awqos;
                    end

                    if (write_w_fire && !write_w_seen) begin
                        write_w_seen <= 1'b1;
                        write_w_bad  <= !s_axi_wlast;
                        write_wlast  <= s_axi_wlast;
                        write_data   <= s_axi_wdata;
                        write_strb   <= s_axi_wstrb;
                    end

                    if (collected_aw && collected_w) begin
                        if (collected_aw_bad || collected_w_bad) begin
                            write_resp <= AXI_DECERR;
                            write_state <= collected_wlast ?
                                           WR_RESPONSE : WR_DRAIN;
                        end else begin
                            write_beat  <= 3'd0;
                            write_state <= WR_SEND_AW;
                        end
                    end
                end

                WR_SEND_AW: begin
                    if (m_axi_awvalid && m_axi_awready)
                        write_state <= WR_SEND_W;
                end

                WR_SEND_W: begin
                    if (m_axi_wvalid && m_axi_wready) begin
                        if (write_beat == 3'd7) begin
                            write_state <= WR_WAIT_B;
                        end else begin
                            write_beat <= write_beat + 1'b1;
                        end
                    end
                end

                WR_WAIT_B: begin
                    if (write_b_fire) begin
                        // The target ID is only four bits.  Association is
                        // unambiguous because this adapter has one write in
                        // flight, so the full source ID remains authoritative.
                        write_resp  <= (m_axi_bid != write_id[3:0]) ?
                                       AXI_DECERR : m_axi_bresp;
                        write_state <= WR_RESPONSE;
                    end
                end

                WR_RESPONSE: begin
                    if (s_axi_bvalid && s_axi_bready) begin
                        write_state   <= WR_COLLECT;
                        write_aw_seen <= 1'b0;
                        write_w_seen  <= 1'b0;
                        write_aw_bad  <= 1'b0;
                        write_w_bad   <= 1'b0;
                        write_wlast   <= 1'b0;
                    end
                end

                WR_DRAIN: begin
                    if (write_w_fire && s_axi_wlast)
                        write_state <= WR_RESPONSE;
                end

                default: write_state <= WR_COLLECT;
            endcase
        end
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            read_state <= RD_IDLE;
            read_id    <= '0;
            read_addr  <= '0;
            read_lock  <= 1'b0;
            read_cache <= '0;
            read_prot  <= '0;
            read_qos   <= '0;
            read_beat  <= '0;
            read_data  <= '0;
            read_resp  <= AXI_OKAY;
        end else begin
            case (read_state)
                RD_IDLE: begin
                    if (read_ar_fire) begin
                        read_id    <= s_axi_arid;
                        read_addr  <= s_axi_araddr;
                        read_lock  <= s_axi_arlock;
                        read_cache <= s_axi_arcache;
                        read_prot  <= s_axi_arprot;
                        read_qos   <= s_axi_arqos;
                        read_data  <= '0;
                        read_resp  <= AXI_OKAY;
                        if (source_ar_bad) begin
                            read_state <= RD_ERROR;
                        end else begin
                            read_beat  <= 3'd0;
                            read_state <= RD_SEND_AR;
                        end
                    end
                end

                RD_SEND_AR: begin
                    if (m_axi_arvalid && m_axi_arready)
                        read_state <= RD_COLLECT;
                end

                RD_COLLECT: begin
                    if (read_r_fire) begin
                        read_data[read_beat * 64 +: 64] <= m_axi_rdata;
                        if ((m_axi_rid != read_id[3:0]) ||
                            (m_axi_rlast != (read_beat == 3'd7))) begin
                            read_resp  <= AXI_DECERR;
                            if (read_beat == 3'd7)
                                read_state <= RD_RESPONSE;
                            else
                                read_beat <= read_beat + 1'b1;
                        end else if (m_axi_rresp != AXI_OKAY) begin
                            if (read_resp == AXI_OKAY)
                                read_resp <= m_axi_rresp;
                            if (read_beat == 3'd7)
                                read_state <= RD_RESPONSE;
                            else
                                read_beat <= read_beat + 1'b1;
                        end else if (read_beat == 3'd7) begin
                            read_state <= RD_RESPONSE;
                        end else begin
                            read_beat <= read_beat + 1'b1;
                        end
                    end
                end

                RD_RESPONSE,
                RD_ERROR: begin
                    if (s_axi_rvalid && s_axi_rready)
                        read_state <= RD_IDLE;
                end

                default: read_state <= RD_IDLE;
            endcase
        end
    end
endmodule
