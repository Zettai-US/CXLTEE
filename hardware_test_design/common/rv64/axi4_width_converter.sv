// axi4_width_converter.sv - AXI4 Data Width Converter
// Converts narrow AXI4 (64-bit) to wide AXI4 (512-bit) for CXL integration
//
// This module handles:
//   - Data width up-conversion (64-bit -> 512-bit writes)
//   - Data width down-conversion (512-bit -> 64-bit reads)
//   - Address/ID width extension
//   - Burst length adjustment

module axi4_width_converter #(
    parameter S_DATA_WIDTH = 64,
    parameter M_DATA_WIDTH = 512,
    parameter S_ADDR_WIDTH = 35,
    parameter M_ADDR_WIDTH = 52,
    parameter S_ID_WIDTH   = 4,
    parameter M_ID_WIDTH   = 12,
    parameter S_STRB_WIDTH = S_DATA_WIDTH / 8,
    parameter M_STRB_WIDTH = M_DATA_WIDTH / 8,
    parameter RATIO        = M_DATA_WIDTH / S_DATA_WIDTH  // 8 for 64->512
) (
    input  logic clk,
    input  logic rst_n,

    // Slave interface (narrow, from Rocket)
    input  logic                      s_axi_awvalid,
    output logic                      s_axi_awready,
    input  logic [S_ID_WIDTH-1:0]     s_axi_awid,
    input  logic [S_ADDR_WIDTH-1:0]   s_axi_awaddr,
    input  logic [7:0]                s_axi_awlen,
    input  logic [2:0]                s_axi_awsize,
    input  logic [1:0]                s_axi_awburst,
    input  logic                      s_axi_awlock,
    input  logic [3:0]                s_axi_awcache,
    input  logic [2:0]                s_axi_awprot,
    input  logic [3:0]                s_axi_awqos,

    input  logic                      s_axi_wvalid,
    output logic                      s_axi_wready,
    input  logic [S_DATA_WIDTH-1:0]   s_axi_wdata,
    input  logic [S_STRB_WIDTH-1:0]   s_axi_wstrb,
    input  logic                      s_axi_wlast,

    output logic                      s_axi_bvalid,
    input  logic                      s_axi_bready,
    output logic [S_ID_WIDTH-1:0]     s_axi_bid,
    output logic [1:0]                s_axi_bresp,

    input  logic                      s_axi_arvalid,
    output logic                      s_axi_arready,
    input  logic [S_ID_WIDTH-1:0]     s_axi_arid,
    input  logic [S_ADDR_WIDTH-1:0]   s_axi_araddr,
    input  logic [7:0]                s_axi_arlen,
    input  logic [2:0]                s_axi_arsize,
    input  logic [1:0]                s_axi_arburst,
    input  logic                      s_axi_arlock,
    input  logic [3:0]                s_axi_arcache,
    input  logic [2:0]                s_axi_arprot,
    input  logic [3:0]                s_axi_arqos,

    output logic                      s_axi_rvalid,
    input  logic                      s_axi_rready,
    output logic [S_ID_WIDTH-1:0]     s_axi_rid,
    output logic [S_DATA_WIDTH-1:0]   s_axi_rdata,
    output logic [1:0]                s_axi_rresp,
    output logic                      s_axi_rlast,

    // Master interface (wide, to CXL)
    output logic                      m_axi_awvalid,
    input  logic                      m_axi_awready,
    output logic [M_ID_WIDTH-1:0]     m_axi_awid,
    output logic [M_ADDR_WIDTH-1:0]   m_axi_awaddr,
    output logic [7:0]                m_axi_awlen,
    output logic [2:0]                m_axi_awsize,
    output logic [1:0]                m_axi_awburst,
    output logic [1:0]                m_axi_awlock,
    output logic [3:0]                m_axi_awcache,
    output logic [2:0]                m_axi_awprot,
    output logic [3:0]                m_axi_awqos,
    output logic [3:0]                m_axi_awregion,

    output logic                      m_axi_wvalid,
    input  logic                      m_axi_wready,
    output logic [M_DATA_WIDTH-1:0]   m_axi_wdata,
    output logic [M_STRB_WIDTH-1:0]   m_axi_wstrb,
    output logic                      m_axi_wlast,

    input  logic                      m_axi_bvalid,
    output logic                      m_axi_bready,
    input  logic [M_ID_WIDTH-1:0]     m_axi_bid,
    input  logic [1:0]                m_axi_bresp,

    output logic                      m_axi_arvalid,
    input  logic                      m_axi_arready,
    output logic [M_ID_WIDTH-1:0]     m_axi_arid,
    output logic [M_ADDR_WIDTH-1:0]   m_axi_araddr,
    output logic [7:0]                m_axi_arlen,
    output logic [2:0]                m_axi_arsize,
    output logic [1:0]                m_axi_arburst,
    output logic [1:0]                m_axi_arlock,
    output logic [3:0]                m_axi_arcache,
    output logic [2:0]                m_axi_arprot,
    output logic [3:0]                m_axi_arqos,
    output logic [3:0]                m_axi_arregion,

    input  logic                      m_axi_rvalid,
    output logic                      m_axi_rready,
    input  logic [M_ID_WIDTH-1:0]     m_axi_rid,
    input  logic [M_DATA_WIDTH-1:0]   m_axi_rdata,
    input  logic [1:0]                m_axi_rresp,
    input  logic                      m_axi_rlast
);

    // =========================================================================
    // Write Path: Accumulate narrow beats into wide beat
    // =========================================================================
    localparam RATIO_BITS = $clog2(RATIO);  // 3 for ratio=8

    // Write accumulation state
    typedef enum logic [1:0] {
        W_IDLE,
        W_ACCUMULATE,
        W_FORWARD
    } w_state_t;

    w_state_t w_state, w_state_next;
    logic [RATIO_BITS-1:0] w_beat_cnt;
    logic [M_DATA_WIDTH-1:0] w_data_acc;
    logic [M_STRB_WIDTH-1:0] w_strb_acc;
    logic w_last_pending;

    // Write address buffering
    logic aw_pending;
    logic [S_ID_WIDTH-1:0] aw_id_buf;
    logic [S_ADDR_WIDTH-1:0] aw_addr_buf;
    logic [7:0] aw_len_buf;
    logic [2:0] aw_size_buf;
    logic [1:0] aw_burst_buf;
    logic aw_lock_buf;
    logic [3:0] aw_cache_buf;
    logic [2:0] aw_prot_buf;
    logic [3:0] aw_qos_buf;

    // Write state machine
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            w_state <= W_IDLE;
            w_beat_cnt <= '0;
            w_data_acc <= '0;
            w_strb_acc <= '0;
            w_last_pending <= 1'b0;
            aw_pending <= 1'b0;
        end else begin
            case (w_state)
                W_IDLE: begin
                    if (s_axi_awvalid && s_axi_awready) begin
                        aw_id_buf <= s_axi_awid;
                        aw_addr_buf <= s_axi_awaddr;
                        aw_len_buf <= s_axi_awlen;
                        aw_size_buf <= s_axi_awsize;
                        aw_burst_buf <= s_axi_awburst;
                        aw_lock_buf <= s_axi_awlock;
                        aw_cache_buf <= s_axi_awcache;
                        aw_prot_buf <= s_axi_awprot;
                        aw_qos_buf <= s_axi_awqos;
                        aw_pending <= 1'b1;
                        w_state <= W_ACCUMULATE;
                        w_beat_cnt <= '0;
                        w_data_acc <= '0;
                        w_strb_acc <= '0;
                    end
                end

                W_ACCUMULATE: begin
                    if (s_axi_wvalid && s_axi_wready) begin
                        // Accumulate data into wide word
                        w_data_acc[w_beat_cnt * S_DATA_WIDTH +: S_DATA_WIDTH] <= s_axi_wdata;
                        w_strb_acc[w_beat_cnt * S_STRB_WIDTH +: S_STRB_WIDTH] <= s_axi_wstrb;

                        if (s_axi_wlast || w_beat_cnt == RATIO - 1) begin
                            // Wide word complete or last beat
                            w_last_pending <= s_axi_wlast;
                            w_state <= W_FORWARD;
                        end else begin
                            w_beat_cnt <= w_beat_cnt + 1'b1;
                        end
                    end
                end

                W_FORWARD: begin
                    if (m_axi_wvalid && m_axi_wready) begin
                        if (w_last_pending) begin
                            // Transaction complete
                            w_state <= W_IDLE;
                            aw_pending <= 1'b0;
                        end else begin
                            // Continue accumulating
                            w_state <= W_ACCUMULATE;
                            w_beat_cnt <= '0;
                            w_data_acc <= '0;
                            w_strb_acc <= '0;
                        end
                    end
                end
            endcase
        end
    end

    // Write channel outputs
    assign s_axi_awready = (w_state == W_IDLE);
    assign s_axi_wready = (w_state == W_ACCUMULATE);

    assign m_axi_awvalid = aw_pending && (w_state == W_FORWARD);
    assign m_axi_awid = {{(M_ID_WIDTH-S_ID_WIDTH){1'b0}}, aw_id_buf};
    assign m_axi_awaddr = {{(M_ADDR_WIDTH-S_ADDR_WIDTH){1'b0}}, aw_addr_buf};
    assign m_axi_awlen = aw_len_buf >> RATIO_BITS;  // Adjusted for wider data
    assign m_axi_awsize = 3'b110;  // 64 bytes (512 bits)
    assign m_axi_awburst = aw_burst_buf;
    assign m_axi_awlock = {1'b0, aw_lock_buf};
    assign m_axi_awcache = aw_cache_buf;
    assign m_axi_awprot = aw_prot_buf;
    assign m_axi_awqos = aw_qos_buf;
    assign m_axi_awregion = 4'b0000;

    assign m_axi_wvalid = (w_state == W_FORWARD);
    assign m_axi_wdata = w_data_acc;
    assign m_axi_wstrb = w_strb_acc;
    assign m_axi_wlast = w_last_pending;

    // Write response passthrough
    assign s_axi_bvalid = m_axi_bvalid;
    assign m_axi_bready = s_axi_bready;
    assign s_axi_bid = m_axi_bid[S_ID_WIDTH-1:0];
    assign s_axi_bresp = m_axi_bresp;

    // =========================================================================
    // Read Path: Split wide beat into narrow beats
    // =========================================================================
    typedef enum logic [1:0] {
        R_IDLE,
        R_WAIT_RESP,
        R_DISTRIBUTE
    } r_state_t;

    r_state_t r_state;
    logic [RATIO_BITS-1:0] r_beat_cnt;
    logic [M_DATA_WIDTH-1:0] r_data_buf;
    logic [M_ID_WIDTH-1:0] r_id_buf;
    logic [1:0] r_resp_buf;
    logic r_last_buf;
    logic [7:0] r_beats_remaining;

    // Read address buffering
    logic ar_pending;
    logic [S_ID_WIDTH-1:0] ar_id_buf;
    logic [S_ADDR_WIDTH-1:0] ar_addr_buf;
    logic [7:0] ar_len_buf;

    // Read state machine
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            r_state <= R_IDLE;
            r_beat_cnt <= '0;
            r_data_buf <= '0;
            r_id_buf <= '0;
            r_resp_buf <= 2'b00;
            r_last_buf <= 1'b0;
            r_beats_remaining <= 8'd0;
            ar_pending <= 1'b0;
        end else begin
            case (r_state)
                R_IDLE: begin
                    if (s_axi_arvalid && s_axi_arready) begin
                        ar_id_buf <= s_axi_arid;
                        ar_addr_buf <= s_axi_araddr;
                        ar_len_buf <= s_axi_arlen;
                        ar_pending <= 1'b1;
                        r_beats_remaining <= s_axi_arlen + 1'b1;
                        r_state <= R_WAIT_RESP;
                    end
                end

                R_WAIT_RESP: begin
                    if (m_axi_rvalid && m_axi_rready) begin
                        r_data_buf <= m_axi_rdata;
                        r_id_buf <= m_axi_rid;
                        r_resp_buf <= m_axi_rresp;
                        r_last_buf <= m_axi_rlast;
                        r_beat_cnt <= '0;
                        r_state <= R_DISTRIBUTE;
                        ar_pending <= 1'b0;
                    end
                end

                R_DISTRIBUTE: begin
                    if (s_axi_rvalid && s_axi_rready) begin
                        r_beats_remaining <= r_beats_remaining - 1'b1;

                        if (r_beats_remaining == 8'd1) begin
                            // Last narrow beat
                            r_state <= R_IDLE;
                        end else if (r_beat_cnt == RATIO - 1) begin
                            // Need more wide data
                            r_state <= R_WAIT_RESP;
                            ar_pending <= 1'b1;
                        end else begin
                            r_beat_cnt <= r_beat_cnt + 1'b1;
                        end
                    end
                end
            endcase
        end
    end

    // Read channel outputs
    assign s_axi_arready = (r_state == R_IDLE);
    assign m_axi_rready = (r_state == R_WAIT_RESP);

    assign m_axi_arvalid = ar_pending && (r_state == R_WAIT_RESP);
    assign m_axi_arid = {{(M_ID_WIDTH-S_ID_WIDTH){1'b0}}, ar_id_buf};
    assign m_axi_araddr = {{(M_ADDR_WIDTH-S_ADDR_WIDTH){1'b0}}, ar_addr_buf};
    assign m_axi_arlen = ar_len_buf >> RATIO_BITS;  // Adjusted for wider data
    assign m_axi_arsize = 3'b110;  // 64 bytes (512 bits)
    assign m_axi_arburst = 2'b01;  // INCR
    assign m_axi_arlock = 2'b00;
    assign m_axi_arcache = 4'b0011;
    assign m_axi_arprot = 3'b000;
    assign m_axi_arqos = 4'b0000;
    assign m_axi_arregion = 4'b0000;

    assign s_axi_rvalid = (r_state == R_DISTRIBUTE);
    assign s_axi_rid = r_id_buf[S_ID_WIDTH-1:0];
    assign s_axi_rdata = r_data_buf[r_beat_cnt * S_DATA_WIDTH +: S_DATA_WIDTH];
    assign s_axi_rresp = r_resp_buf;
    assign s_axi_rlast = (r_beats_remaining == 8'd1);

endmodule
