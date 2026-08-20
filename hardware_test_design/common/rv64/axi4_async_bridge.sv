// axi4_async_bridge.sv - AXI4 clock domain crossing bridge
// Wraps 5 Intel DCFIFO (fifo2_top) instances, one per AXI channel.
// Slave side: sys_clk domain (from rv64_cxl_top)
// Master side: ip2hdm_clk domain (to protocol adapter / CXL IP)

module axi4_async_bridge #(
    parameter ADDR_WIDTH    = 52,
    parameter DATA_WIDTH    = 512,
    parameter ID_WIDTH      = 12,
    parameter USER_WIDTH    = 32,
    parameter FIFO_DEPTH_LOG2 = 4    // 2^4 = 16 entries
)(
    // =========================================================================
    // Slave side (sys_clk domain)
    // =========================================================================
    input  logic                    s_clk,
    input  logic                    s_rst_n,

    // AW channel (slave → master)
    input  logic                    s_axi_awvalid,
    output logic                    s_axi_awready,
    input  logic [ID_WIDTH-1:0]     s_axi_awid,
    input  logic [ADDR_WIDTH-1:0]   s_axi_awaddr,
    input  logic [7:0]              s_axi_awlen,
    input  logic [2:0]              s_axi_awsize,
    input  logic [1:0]              s_axi_awburst,
    input  logic [1:0]              s_axi_awlock,
    input  logic [3:0]              s_axi_awcache,
    input  logic [2:0]              s_axi_awprot,
    input  logic [3:0]              s_axi_awqos,
    input  logic [3:0]              s_axi_awregion,
    input  logic [USER_WIDTH-1:0]   s_axi_awuser,

    // W channel (slave → master)
    input  logic                    s_axi_wvalid,
    output logic                    s_axi_wready,
    input  logic [DATA_WIDTH-1:0]   s_axi_wdata,
    input  logic [DATA_WIDTH/8-1:0] s_axi_wstrb,
    input  logic                    s_axi_wlast,

    // B channel (master → slave)
    output logic                    s_axi_bvalid,
    input  logic                    s_axi_bready,
    output logic [ID_WIDTH-1:0]     s_axi_bid,
    output logic [1:0]              s_axi_bresp,

    // AR channel (slave → master)
    input  logic                    s_axi_arvalid,
    output logic                    s_axi_arready,
    input  logic [ID_WIDTH-1:0]     s_axi_arid,
    input  logic [ADDR_WIDTH-1:0]   s_axi_araddr,
    input  logic [7:0]              s_axi_arlen,
    input  logic [2:0]              s_axi_arsize,
    input  logic [1:0]              s_axi_arburst,
    input  logic [1:0]              s_axi_arlock,
    input  logic [3:0]              s_axi_arcache,
    input  logic [2:0]              s_axi_arprot,
    input  logic [3:0]              s_axi_arqos,
    input  logic [3:0]              s_axi_arregion,
    input  logic [USER_WIDTH-1:0]   s_axi_aruser,

    // R channel (master → slave)
    output logic                    s_axi_rvalid,
    input  logic                    s_axi_rready,
    output logic [ID_WIDTH-1:0]     s_axi_rid,
    output logic [DATA_WIDTH-1:0]   s_axi_rdata,
    output logic [1:0]              s_axi_rresp,
    output logic                    s_axi_rlast,

    // =========================================================================
    // Master side (ip2hdm_clk domain)
    // =========================================================================
    input  logic                    m_clk,
    input  logic                    m_rst_n,

    // AW channel
    output logic                    m_axi_awvalid,
    input  logic                    m_axi_awready,
    output logic [ID_WIDTH-1:0]     m_axi_awid,
    output logic [ADDR_WIDTH-1:0]   m_axi_awaddr,
    output logic [7:0]              m_axi_awlen,
    output logic [2:0]              m_axi_awsize,
    output logic [1:0]              m_axi_awburst,
    output logic [1:0]              m_axi_awlock,
    output logic [3:0]              m_axi_awcache,
    output logic [2:0]              m_axi_awprot,
    output logic [3:0]              m_axi_awqos,
    output logic [3:0]              m_axi_awregion,
    output logic [USER_WIDTH-1:0]   m_axi_awuser,

    // W channel
    output logic                    m_axi_wvalid,
    input  logic                    m_axi_wready,
    output logic [DATA_WIDTH-1:0]   m_axi_wdata,
    output logic [DATA_WIDTH/8-1:0] m_axi_wstrb,
    output logic                    m_axi_wlast,

    // B channel
    input  logic                    m_axi_bvalid,
    output logic                    m_axi_bready,
    input  logic [ID_WIDTH-1:0]     m_axi_bid,
    input  logic [1:0]              m_axi_bresp,

    // AR channel
    output logic                    m_axi_arvalid,
    input  logic                    m_axi_arready,
    output logic [ID_WIDTH-1:0]     m_axi_arid,
    output logic [ADDR_WIDTH-1:0]   m_axi_araddr,
    output logic [7:0]              m_axi_arlen,
    output logic [2:0]              m_axi_arsize,
    output logic [1:0]              m_axi_arburst,
    output logic [1:0]              m_axi_arlock,
    output logic [3:0]              m_axi_arcache,
    output logic [2:0]              m_axi_arprot,
    output logic [3:0]              m_axi_arqos,
    output logic [3:0]              m_axi_arregion,
    output logic [USER_WIDTH-1:0]   m_axi_aruser,

    // R channel
    input  logic                    m_axi_rvalid,
    output logic                    m_axi_rready,
    input  logic [ID_WIDTH-1:0]     m_axi_rid,
    input  logic [DATA_WIDTH-1:0]   m_axi_rdata,
    input  logic [1:0]              m_axi_rresp,
    input  logic                    m_axi_rlast
);

    // =========================================================================
    // Packed widths per channel
    // =========================================================================
    localparam AW_WIDTH = ID_WIDTH + ADDR_WIDTH + 8 + 3 + 2 + 2 + 4 + 3 + 4 + 4 + USER_WIDTH;
    localparam W_WIDTH  = DATA_WIDTH + DATA_WIDTH/8 + 1;  // data + strb + last
    localparam B_WIDTH  = ID_WIDTH + 2;                    // id + resp
    localparam AR_WIDTH = ID_WIDTH + ADDR_WIDTH + 8 + 3 + 2 + 2 + 4 + 3 + 4 + 4 + USER_WIDTH;
    localparam R_WIDTH  = ID_WIDTH + DATA_WIDTH + 2 + 1;   // id + data + resp + last

    // FIFO depth
    localparam DEPTH = 1 << FIFO_DEPTH_LOG2;

    // =========================================================================
    // AW Channel FIFO (sys_clk → ip2hdm_clk)
    // =========================================================================
    logic [AW_WIDTH-1:0] aw_wdata, aw_rdata;
    logic aw_full, aw_empty, aw_rvalid;

    assign aw_wdata = {s_axi_awid, s_axi_awaddr, s_axi_awlen, s_axi_awsize,
                       s_axi_awburst, s_axi_awlock, s_axi_awcache, s_axi_awprot,
                       s_axi_awqos, s_axi_awregion, s_axi_awuser};
    assign s_axi_awready = !aw_full;

    // Unpack on master side
    assign {m_axi_awid, m_axi_awaddr, m_axi_awlen, m_axi_awsize,
            m_axi_awburst, m_axi_awlock, m_axi_awcache, m_axi_awprot,
            m_axi_awqos, m_axi_awregion, m_axi_awuser} = aw_rdata;
    assign m_axi_awvalid = aw_rvalid;

    fifo2_top #(
        .SCFIFO_MODE              (0),                  // DCFIFO (async)
        .DATAWIDTH                (AW_WIDTH),
        .RAM_BLK_TYPE             ("M20K"),
        .USEDWIDTH                (FIFO_DEPTH_LOG2 + 1),
        .USE_ACLR_PORT            (1),
        .WRPTR_GRY_SYNC_CHAIN_LEN(3),
        .RDPTR_GRY_SYNC_CHAIN_LEN(3)
    ) u_aw_fifo (
        // Unused SCFIFO ports
        .clk    (1'b0),
        .aclr   (1'b0),
        .sclr   (1'b0),
        // Write side (sys_clk)
        .w_clk  (s_clk),
        .w_aclr (!s_rst_n),
        .w_sclr (1'b0),
        .w_req  (s_axi_awvalid && !aw_full),
        .w_data (aw_wdata),
        .w_full (aw_full),
        .w_usedw(),
        .w_ready(),
        // Read side (ip2hdm_clk)
        .r_clk  (m_clk),
        .r_aclr (!m_rst_n),
        .r_sclr (1'b0),
        .r_req  (aw_rvalid && m_axi_awready),
        .r_data (aw_rdata),
        .r_empty(aw_empty),
        .r_usedw(),
        .r_valid(aw_rvalid)
    );

    // =========================================================================
    // W Channel FIFO (sys_clk → ip2hdm_clk)
    // =========================================================================
    logic [W_WIDTH-1:0] w_wdata, w_rdata;
    logic w_full, w_empty, w_rvalid;

    assign w_wdata = {s_axi_wdata, s_axi_wstrb, s_axi_wlast};
    assign s_axi_wready = !w_full;

    assign {m_axi_wdata, m_axi_wstrb, m_axi_wlast} = w_rdata;
    assign m_axi_wvalid = w_rvalid;

    fifo2_top #(
        .SCFIFO_MODE              (0),
        .DATAWIDTH                (W_WIDTH),
        .RAM_BLK_TYPE             ("M20K"),
        .USEDWIDTH                (FIFO_DEPTH_LOG2 + 1),
        .USE_ACLR_PORT            (1),
        .WRPTR_GRY_SYNC_CHAIN_LEN(3),
        .RDPTR_GRY_SYNC_CHAIN_LEN(3)
    ) u_w_fifo (
        .clk    (1'b0),
        .aclr   (1'b0),
        .sclr   (1'b0),
        .w_clk  (s_clk),
        .w_aclr (!s_rst_n),
        .w_sclr (1'b0),
        .w_req  (s_axi_wvalid && !w_full),
        .w_data (w_wdata),
        .w_full (w_full),
        .w_usedw(),
        .w_ready(),
        .r_clk  (m_clk),
        .r_aclr (!m_rst_n),
        .r_sclr (1'b0),
        .r_req  (w_rvalid && m_axi_wready),
        .r_data (w_rdata),
        .r_empty(w_empty),
        .r_usedw(),
        .r_valid(w_rvalid)
    );

    // =========================================================================
    // B Channel FIFO (ip2hdm_clk → sys_clk)
    // =========================================================================
    logic [B_WIDTH-1:0] b_wdata, b_rdata;
    logic b_full, b_empty, b_rvalid;

    assign b_wdata = {m_axi_bid, m_axi_bresp};
    assign m_axi_bready = !b_full;

    assign {s_axi_bid, s_axi_bresp} = b_rdata;
    assign s_axi_bvalid = b_rvalid;

    fifo2_top #(
        .SCFIFO_MODE              (0),
        .DATAWIDTH                (B_WIDTH),
        .RAM_BLK_TYPE             ("MLAB"),     // Narrow — use MLAB
        .USEDWIDTH                (FIFO_DEPTH_LOG2 + 1),
        .USE_ACLR_PORT            (1),
        .WRPTR_GRY_SYNC_CHAIN_LEN(3),
        .RDPTR_GRY_SYNC_CHAIN_LEN(3)
    ) u_b_fifo (
        .clk    (1'b0),
        .aclr   (1'b0),
        .sclr   (1'b0),
        // Write side (ip2hdm_clk — from CXL IP)
        .w_clk  (m_clk),
        .w_aclr (!m_rst_n),
        .w_sclr (1'b0),
        .w_req  (m_axi_bvalid && !b_full),
        .w_data (b_wdata),
        .w_full (b_full),
        .w_usedw(),
        .w_ready(),
        // Read side (sys_clk — to rv64_cxl_top)
        .r_clk  (s_clk),
        .r_aclr (!s_rst_n),
        .r_sclr (1'b0),
        .r_req  (b_rvalid && s_axi_bready),
        .r_data (b_rdata),
        .r_empty(b_empty),
        .r_usedw(),
        .r_valid(b_rvalid)
    );

    // =========================================================================
    // AR Channel FIFO (sys_clk → ip2hdm_clk)
    // =========================================================================
    logic [AR_WIDTH-1:0] ar_wdata, ar_rdata;
    logic ar_full, ar_empty, ar_rvalid;

    assign ar_wdata = {s_axi_arid, s_axi_araddr, s_axi_arlen, s_axi_arsize,
                       s_axi_arburst, s_axi_arlock, s_axi_arcache, s_axi_arprot,
                       s_axi_arqos, s_axi_arregion, s_axi_aruser};
    assign s_axi_arready = !ar_full;

    assign {m_axi_arid, m_axi_araddr, m_axi_arlen, m_axi_arsize,
            m_axi_arburst, m_axi_arlock, m_axi_arcache, m_axi_arprot,
            m_axi_arqos, m_axi_arregion, m_axi_aruser} = ar_rdata;
    assign m_axi_arvalid = ar_rvalid;

    fifo2_top #(
        .SCFIFO_MODE              (0),
        .DATAWIDTH                (AR_WIDTH),
        .RAM_BLK_TYPE             ("M20K"),
        .USEDWIDTH                (FIFO_DEPTH_LOG2 + 1),
        .USE_ACLR_PORT            (1),
        .WRPTR_GRY_SYNC_CHAIN_LEN(3),
        .RDPTR_GRY_SYNC_CHAIN_LEN(3)
    ) u_ar_fifo (
        .clk    (1'b0),
        .aclr   (1'b0),
        .sclr   (1'b0),
        .w_clk  (s_clk),
        .w_aclr (!s_rst_n),
        .w_sclr (1'b0),
        .w_req  (s_axi_arvalid && !ar_full),
        .w_data (ar_wdata),
        .w_full (ar_full),
        .w_usedw(),
        .w_ready(),
        .r_clk  (m_clk),
        .r_aclr (!m_rst_n),
        .r_sclr (1'b0),
        .r_req  (ar_rvalid && m_axi_arready),
        .r_data (ar_rdata),
        .r_empty(ar_empty),
        .r_usedw(),
        .r_valid(ar_rvalid)
    );

    // =========================================================================
    // R Channel FIFO (ip2hdm_clk → sys_clk)
    // =========================================================================
    logic [R_WIDTH-1:0] r_wdata, r_rdata;
    logic r_full, r_empty, r_rvalid;

    assign r_wdata = {m_axi_rid, m_axi_rdata, m_axi_rresp, m_axi_rlast};
    assign m_axi_rready = !r_full;

    assign {s_axi_rid, s_axi_rdata, s_axi_rresp, s_axi_rlast} = r_rdata;
    assign s_axi_rvalid = r_rvalid;

    fifo2_top #(
        .SCFIFO_MODE              (0),
        .DATAWIDTH                (R_WIDTH),
        .RAM_BLK_TYPE             ("M20K"),
        .USEDWIDTH                (FIFO_DEPTH_LOG2 + 1),
        .USE_ACLR_PORT            (1),
        .WRPTR_GRY_SYNC_CHAIN_LEN(3),
        .RDPTR_GRY_SYNC_CHAIN_LEN(3)
    ) u_r_fifo (
        .clk    (1'b0),
        .aclr   (1'b0),
        .sclr   (1'b0),
        .w_clk  (m_clk),
        .w_aclr (!m_rst_n),
        .w_sclr (1'b0),
        .w_req  (m_axi_rvalid && !r_full),
        .w_data (r_wdata),
        .w_full (r_full),
        .w_usedw(),
        .w_ready(),
        .r_clk  (s_clk),
        .r_aclr (!s_rst_n),
        .r_sclr (1'b0),
        .r_req  (r_rvalid && s_axi_rready),
        .r_data (r_rdata),
        .r_empty(r_empty),
        .r_usedw(),
        .r_valid(r_rvalid)
    );

endmodule
