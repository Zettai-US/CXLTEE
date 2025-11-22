// Full CXL RocketChip FPGA Top-Level Integration
// Connects RocketChip with TileLink to Intel CXL R-Tile IP
// This solves the I/O pin constraint by keeping 512-bit buses internal

module rv64_cxl_fpga_top (
    // ========================================================================
    // External clocks and resets (minimal external pins)
    // ========================================================================
    input  logic        refclk0,           // 100 MHz reference clock
    input  logic        refclk1,           // 100 MHz reference clock
    input  logic        refclk4,           // 156.25 MHz reference clock
    input  logic        pin_perst_n,       // PCIe PERST# - MUST be separate for HSSI
    input  logic        sys_resetn,        // System/core reset - separate from PERST#

    // ========================================================================
    // CXL Physical Interface (PCIe/CXL lanes - 16 differential pairs)
    // ========================================================================
    input  logic [15:0] cxl_rx_n,          // CXL RX negative
    input  logic [15:0] cxl_rx_p,         // CXL RX positive
    output logic [15:0] cxl_tx_n,         // CXL TX negative
    output logic [15:0] cxl_tx_p,         // CXL TX positive

    // ========================================================================
    // Configuration and Status (minimal external pins)
    // ========================================================================
    input  logic [63:0] mc2ip_memsize,    // Memory size configuration
    input  logic [1:0]  u2ip_0_qos_devload,  // QoS device load
    input  logic [1:0]  u2ip_1_qos_devload,
    input  logic [4:0]  mc2ip_0_sr_status,   // Memory controller status
    input  logic [4:0]  mc2ip_1_sr_status,

    // ========================================================================
    // Status outputs (minimal)
    // ========================================================================
    output logic        pll_lock_o,        // PLL locked indicator
    output logic        cxl_warm_rst_n,    // CXL warm reset
    output logic        cxl_cold_rst_n,    // CXL cold reset
    output logic [31:0] heartbeat,         // Heartbeat counter
    output logic        rocket_active      // RocketChip activity
);

    // ========================================================================
    // Internal Signals (512-bit wide - NO external pins!)
    // ========================================================================

    // Clocks from CXL IP
    logic ip2hdm_clk;
    logic ip2hdm_reset_n;
    logic nInit_done;

    // AXI4 Master from RocketChip to CXL IP (Channel 0)
    // These are INTERNAL signals - not exposed as I/O pins
    logic        cafu2ip_aximm0_awid;
    logic [63:0] cafu2ip_aximm0_awaddr;
    logic [9:0]  cafu2ip_aximm0_awlen;
    logic [2:0]  cafu2ip_aximm0_awsize;
    logic [1:0]  cafu2ip_aximm0_awburst;
    logic [2:0]  cafu2ip_aximm0_awprot;
    logic [3:0]  cafu2ip_aximm0_awqos;
    logic [5:0]  cafu2ip_aximm0_awuser;
    logic        cafu2ip_aximm0_awvalid;
    logic [3:0]  cafu2ip_aximm0_awcache;
    logic [1:0]  cafu2ip_aximm0_awlock;
    logic [3:0]  cafu2ip_aximm0_awregion;
    logic [5:0]  cafu2ip_aximm0_awatop;
    logic        ip2cafu_aximm0_awready;

    logic [511:0] cafu2ip_aximm0_wdata;   // 512-bit INTERNAL
    logic [63:0]  cafu2ip_aximm0_wstrb;
    logic         cafu2ip_aximm0_wlast;
    logic         cafu2ip_aximm0_wuser;
    logic         cafu2ip_aximm0_wvalid;
    logic         ip2cafu_aximm0_wready;

    logic [11:0] ip2cafu_aximm0_bid;
    logic [1:0]  ip2cafu_aximm0_bresp;
    logic [3:0]  ip2cafu_aximm0_buser;
    logic        ip2cafu_aximm0_bvalid;
    logic        cafu2ip_aximm0_bready;

    logic [11:0] cafu2ip_aximm0_arid;
    logic [63:0] cafu2ip_aximm0_araddr;
    logic [9:0]  cafu2ip_aximm0_arlen;
    logic [2:0]  cafu2ip_aximm0_arsize;
    logic [1:0]  cafu2ip_aximm0_arburst;
    logic [2:0]  cafu2ip_aximm0_arprot;
    logic [3:0]  cafu2ip_aximm0_arqos;
    logic [5:0]  cafu2ip_aximm0_aruser;
    logic        cafu2ip_aximm0_arvalid;
    logic [3:0]  cafu2ip_aximm0_arcache;
    logic [1:0]  cafu2ip_aximm0_arlock;
    logic [3:0]  cafu2ip_aximm0_arregion;
    logic        ip2cafu_aximm0_arready;

    logic [11:0]  ip2cafu_aximm0_rid;
    logic [511:0] ip2cafu_aximm0_rdata;   // 512-bit INTERNAL
    logic [1:0]   ip2cafu_aximm0_rresp;
    logic         ip2cafu_aximm0_rlast;
    logic         ip2cafu_aximm0_ruser;
    logic         ip2cafu_aximm0_rvalid;
    logic         cafu2ip_aximm0_rready;

    // CSR/Config interface (narrow)
    logic [95:0] cafu2ip_csr0_cfg_if;
    logic [5:0]  ip2cafu_csr0_cfg_if;

    // Quiesce interface
    logic ip2cafu_quiesce_req;
    logic cafu2ip_quiesce_ack;

    // AVMM CSR interface
    logic        ip2cafu_avmm_clk;
    logic        ip2cafu_avmm_rstn;
    logic        cafu2ip_avmm_waitrequest;
    logic [63:0] cafu2ip_avmm_readdata;
    logic        cafu2ip_avmm_readdatavalid;
    logic        ip2cafu_avmm_burstcount;
    logic [63:0] ip2cafu_avmm_writedata;
    logic        ip2cafu_avmm_poison;
    logic [21:0] ip2cafu_avmm_address;
    logic        ip2cafu_avmm_write;
    logic        ip2cafu_avmm_read;
    logic [7:0]  ip2cafu_avmm_byteenable;

    // AFU configuration
    logic [31:0] ccv_afu_conf_base_addr_high;
    logic        ccv_afu_conf_base_addr_high_valid;
    logic [27:0] ccv_afu_conf_base_addr_low;
    logic        ccv_afu_conf_base_addr_low_valid;

    // PCIe config
    logic [2:0]  pf0_max_payload_size;
    logic [2:0]  pf0_max_read_request_size;
    logic        pf0_bus_master_en;
    logic        pf0_memory_access_en;

    // nInit_done comes from system reset (not PCIe PERST#)
    assign nInit_done = sys_resetn;

    // ========================================================================
    // Intel CXL R-Tile IP Core
    // Handles CXL physical layer, link layer, and protocol
    // ========================================================================
    intel_rtile_cxl_top_cxltyp2_ed u_cxl_ip (
        // Clocks and resets
        .refclk0                           (refclk0),
        .refclk1                           (refclk1),
        .refclk4                           (refclk4),
        .resetn                            (pin_perst_n),  // PCIe PERST# - dedicated for HSSI
        .nInit_done                        (nInit_done),
        .pll_lock_o                        (pll_lock_o),

        // QoS
        .u2ip_0_qos_devload                (u2ip_0_qos_devload),
        .u2ip_1_qos_devload                (u2ip_1_qos_devload),

        // HDM clock and resets
        .ip2hdm_clk                        (ip2hdm_clk),
        .ip2hdm_reset_n                    (ip2hdm_reset_n),
        .cxl_warm_rst_n                    (cxl_warm_rst_n),
        .cxl_cold_rst_n                    (cxl_cold_rst_n),

        // Memory size config
        .mc2ip_memsize                     (mc2ip_memsize),

        // CXL physical interface
        .cxl_rx_n                          (cxl_rx_n),
        .cxl_rx_p                          (cxl_rx_p),
        .cxl_tx_n                          (cxl_tx_n),
        .cxl_tx_p                          (cxl_tx_p),

        // Memory controller status
        .mc2ip_0_sr_status                 (mc2ip_0_sr_status),
        .mc2ip_1_sr_status                 (mc2ip_1_sr_status),

        // Quiesce
        .ip2cafu_quiesce_req               (ip2cafu_quiesce_req),
        .cafu2ip_quiesce_ack               (cafu2ip_quiesce_ack),

        // AXI4 Master Channel 0 (from AFU/RocketChip)
        .cafu2ip_aximm0_awid               (cafu2ip_aximm0_awid),
        .cafu2ip_aximm0_awaddr             (cafu2ip_aximm0_awaddr),
        .cafu2ip_aximm0_awlen              (cafu2ip_aximm0_awlen),
        .cafu2ip_aximm0_awsize             (cafu2ip_aximm0_awsize),
        .cafu2ip_aximm0_awburst            (cafu2ip_aximm0_awburst),
        .cafu2ip_aximm0_awprot             (cafu2ip_aximm0_awprot),
        .cafu2ip_aximm0_awqos              (cafu2ip_aximm0_awqos),
        .cafu2ip_aximm0_awuser             (cafu2ip_aximm0_awuser),
        .cafu2ip_aximm0_awvalid            (cafu2ip_aximm0_awvalid),
        .cafu2ip_aximm0_awcache            (cafu2ip_aximm0_awcache),
        .cafu2ip_aximm0_awlock             (cafu2ip_aximm0_awlock),
        .cafu2ip_aximm0_awregion           (cafu2ip_aximm0_awregion),
        .cafu2ip_aximm0_awatop             (cafu2ip_aximm0_awatop),
        .ip2cafu_aximm0_awready            (ip2cafu_aximm0_awready),

        .cafu2ip_aximm0_wdata              (cafu2ip_aximm0_wdata),
        .cafu2ip_aximm0_wstrb              (cafu2ip_aximm0_wstrb),
        .cafu2ip_aximm0_wlast              (cafu2ip_aximm0_wlast),
        .cafu2ip_aximm0_wuser              (cafu2ip_aximm0_wuser),
        .cafu2ip_aximm0_wvalid             (cafu2ip_aximm0_wvalid),
        .ip2cafu_aximm0_wready             (ip2cafu_aximm0_wready),

        .ip2cafu_aximm0_bid                (ip2cafu_aximm0_bid),
        .ip2cafu_aximm0_bresp              (ip2cafu_aximm0_bresp),
        .ip2cafu_aximm0_buser              (ip2cafu_aximm0_buser),
        .ip2cafu_aximm0_bvalid             (ip2cafu_aximm0_bvalid),
        .cafu2ip_aximm0_bready             (cafu2ip_aximm0_bready),

        .cafu2ip_aximm0_arid               (cafu2ip_aximm0_arid),
        .cafu2ip_aximm0_araddr             (cafu2ip_aximm0_araddr),
        .cafu2ip_aximm0_arlen              (cafu2ip_aximm0_arlen),
        .cafu2ip_aximm0_arsize             (cafu2ip_aximm0_arsize),
        .cafu2ip_aximm0_arburst            (cafu2ip_aximm0_arburst),
        .cafu2ip_aximm0_arprot             (cafu2ip_aximm0_arprot),
        .cafu2ip_aximm0_arqos              (cafu2ip_aximm0_arqos),
        .cafu2ip_aximm0_aruser             (cafu2ip_aximm0_aruser),
        .cafu2ip_aximm0_arvalid            (cafu2ip_aximm0_arvalid),
        .cafu2ip_aximm0_arcache            (cafu2ip_aximm0_arcache),
        .cafu2ip_aximm0_arlock             (cafu2ip_aximm0_arlock),
        .cafu2ip_aximm0_arregion           (cafu2ip_aximm0_arregion),
        .ip2cafu_aximm0_arready            (ip2cafu_aximm0_arready),

        .ip2cafu_aximm0_rid                (ip2cafu_aximm0_rid),
        .ip2cafu_aximm0_rdata              (ip2cafu_aximm0_rdata),
        .ip2cafu_aximm0_rresp              (ip2cafu_aximm0_rresp),
        .ip2cafu_aximm0_rlast              (ip2cafu_aximm0_rlast),
        .ip2cafu_aximm0_ruser              (ip2cafu_aximm0_ruser),
        .ip2cafu_aximm0_rvalid             (ip2cafu_aximm0_rvalid),
        .cafu2ip_aximm0_rready             (cafu2ip_aximm0_rready),

        // Channel 1 - tied off (not used)
        .cafu2ip_aximm1_awid               (12'h0),
        .cafu2ip_aximm1_awaddr             (64'h0),
        .cafu2ip_aximm1_awlen              (10'h0),
        .cafu2ip_aximm1_awsize             (3'h0),
        .cafu2ip_aximm1_awburst            (2'h0),
        .cafu2ip_aximm1_awprot             (3'h0),
        .cafu2ip_aximm1_awqos              (4'h0),
        .cafu2ip_aximm1_awuser             (6'h0),
        .cafu2ip_aximm1_awvalid            (1'b0),
        .cafu2ip_aximm1_awcache            (4'h0),
        .cafu2ip_aximm1_awlock             (2'h0),
        .cafu2ip_aximm1_awregion           (4'h0),
        .cafu2ip_aximm1_awatop             (6'h0),
        .ip2cafu_aximm1_awready            (),

        .cafu2ip_aximm1_wdata              (512'h0),
        .cafu2ip_aximm1_wstrb              (64'h0),
        .cafu2ip_aximm1_wlast              (1'b0),
        .cafu2ip_aximm1_wuser              (1'b0),
        .cafu2ip_aximm1_wvalid             (1'b0),
        .ip2cafu_aximm1_wready             (),

        .ip2cafu_aximm1_bid                (),
        .ip2cafu_aximm1_bresp              (),
        .ip2cafu_aximm1_buser              (),
        .ip2cafu_aximm1_bvalid             (),
        .cafu2ip_aximm1_bready             (1'b1),

        .cafu2ip_aximm1_arid               (12'h0),
        .cafu2ip_aximm1_araddr             (64'h0),
        .cafu2ip_aximm1_arlen              (10'h0),
        .cafu2ip_aximm1_arsize             (3'h0),
        .cafu2ip_aximm1_arburst            (2'h0),
        .cafu2ip_aximm1_arprot             (3'h0),
        .cafu2ip_aximm1_arqos              (4'h0),
        .cafu2ip_aximm1_aruser             (6'h0),
        .cafu2ip_aximm1_arvalid            (1'b0),
        .cafu2ip_aximm1_arcache            (4'h0),
        .cafu2ip_aximm1_arlock             (2'h0),
        .cafu2ip_aximm1_arregion           (4'h0),
        .ip2cafu_aximm1_arready            (),

        .ip2cafu_aximm1_rid                (),
        .ip2cafu_aximm1_rdata              (),
        .ip2cafu_aximm1_rresp              (),
        .ip2cafu_aximm1_rlast              (),
        .ip2cafu_aximm1_ruser              (),
        .ip2cafu_aximm1_rvalid             (),
        .cafu2ip_aximm1_rready             (1'b1),

        // CSR configuration
        .cafu2ip_csr0_cfg_if               (cafu2ip_csr0_cfg_if),
        .ip2cafu_csr0_cfg_if               (ip2cafu_csr0_cfg_if),

        // CSR AVMM interface - tied off
        .ip2csr_avmm_clk                   (),
        .ip2csr_avmm_rstn                  (),
        .csr2ip_avmm_waitrequest           (1'b0),
        .csr2ip_avmm_readdata              (64'h0),
        .csr2ip_avmm_readdatavalid         (1'b0),
        .ip2csr_avmm_writedata             (),
        .ip2csr_avmm_poison                (),
        .ip2csr_avmm_address               (),
        .ip2csr_avmm_write                 (),
        .ip2csr_avmm_read                  (),
        .ip2csr_avmm_byteenable            (),

        // CAFU AVMM interface
        .ip2cafu_avmm_clk                  (ip2cafu_avmm_clk),
        .ip2cafu_avmm_rstn                 (ip2cafu_avmm_rstn),
        .cafu2ip_avmm_waitrequest          (cafu2ip_avmm_waitrequest),
        .cafu2ip_avmm_readdata             (cafu2ip_avmm_readdata),
        .cafu2ip_avmm_readdatavalid        (cafu2ip_avmm_readdatavalid),
        .ip2cafu_avmm_burstcount           (ip2cafu_avmm_burstcount),
        .ip2cafu_avmm_writedata            (ip2cafu_avmm_writedata),
        .ip2cafu_avmm_poison               (ip2cafu_avmm_poison),
        .ip2cafu_avmm_address              (ip2cafu_avmm_address),
        .ip2cafu_avmm_write                (ip2cafu_avmm_write),
        .ip2cafu_avmm_read                 (ip2cafu_avmm_read),
        .ip2cafu_avmm_byteenable           (ip2cafu_avmm_byteenable),

        // AFU configuration
        .ccv_afu_conf_base_addr_high       (ccv_afu_conf_base_addr_high),
        .ccv_afu_conf_base_addr_high_valid (ccv_afu_conf_base_addr_high_valid),
        .ccv_afu_conf_base_addr_low        (ccv_afu_conf_base_addr_low),
        .ccv_afu_conf_base_addr_low_valid  (ccv_afu_conf_base_addr_low_valid),

        // PCIe config
        .pf0_max_payload_size              (pf0_max_payload_size),
        .pf0_max_read_request_size         (pf0_max_read_request_size),
        .pf0_bus_master_en                 (pf0_bus_master_en),
        .pf0_memory_access_en              (pf0_memory_access_en),
        .pf1_max_payload_size              (),
        .pf1_max_read_request_size         (),
        .pf1_bus_master_en                 (),
        .pf1_memory_access_en              (),
        .pf0_msix_enable                   (),
        .pf0_msix_fn_mask                  (),
        .pf1_msix_enable                   (),
        .pf1_msix_fn_mask                  ()
    );

    // ========================================================================
    // RocketChip with TileLink-to-CXL Bridge
    // This is our full design - connects INTERNALLY to CXL IP
    // ========================================================================

    // AXI signals from our rv64_cxl_top
    logic [11:0]  m_axi_awid;
    logic [51:0]  m_axi_awaddr;
    logic [7:0]   m_axi_awlen;
    logic [2:0]   m_axi_awsize;
    logic [1:0]   m_axi_awburst;
    logic [1:0]   m_axi_awlock;
    logic [3:0]   m_axi_awcache;
    logic [2:0]   m_axi_awprot;
    logic [3:0]   m_axi_awqos;
    logic [3:0]   m_axi_awregion;
    logic [31:0]  m_axi_awuser;
    logic         m_axi_awvalid;
    logic         m_axi_awready;

    logic [511:0] m_axi_wdata;
    logic [63:0]  m_axi_wstrb;
    logic         m_axi_wlast;
    logic         m_axi_wvalid;
    logic         m_axi_wready;

    logic [11:0]  m_axi_bid;
    logic [1:0]   m_axi_bresp;
    logic         m_axi_bvalid;
    logic         m_axi_bready;

    logic [11:0]  m_axi_arid;
    logic [51:0]  m_axi_araddr;
    logic [7:0]   m_axi_arlen;
    logic [2:0]   m_axi_arsize;
    logic [1:0]   m_axi_arburst;
    logic [1:0]   m_axi_arlock;
    logic [3:0]   m_axi_arcache;
    logic [2:0]   m_axi_arprot;
    logic [3:0]   m_axi_arqos;
    logic [3:0]   m_axi_arregion;
    logic [31:0]  m_axi_aruser;
    logic         m_axi_arvalid;
    logic         m_axi_arready;

    logic [11:0]  m_axi_rid;
    logic [511:0] m_axi_rdata;
    logic [1:0]   m_axi_rresp;
    logic         m_axi_rlast;
    logic         m_axi_rvalid;
    logic         m_axi_rready;

    logic [31:0]  transaction_count;
    logic [31:0]  error_count;

    rv64_cxl_top u_rocket_cxl (
        // Use CXL IP provided clock
        .sys_clk                (ip2hdm_clk),
        .sys_rst_n              (ip2hdm_reset_n),
        .cxl_clk                (ip2hdm_clk),
        .cxl_rst_n              (ip2hdm_reset_n),

        // AXI4 Master (INTERNAL - not exposed as I/O)
        .m_axi_awvalid          (m_axi_awvalid),
        .m_axi_awready          (m_axi_awready),
        .m_axi_awid             (m_axi_awid),
        .m_axi_awaddr           (m_axi_awaddr),
        .m_axi_awlen            (m_axi_awlen),
        .m_axi_awsize           (m_axi_awsize),
        .m_axi_awburst          (m_axi_awburst),
        .m_axi_awlock           (m_axi_awlock),
        .m_axi_awcache          (m_axi_awcache),
        .m_axi_awprot           (m_axi_awprot),
        .m_axi_awqos            (m_axi_awqos),
        .m_axi_awregion         (m_axi_awregion),
        .m_axi_awuser           (m_axi_awuser),

        .m_axi_wvalid           (m_axi_wvalid),
        .m_axi_wready           (m_axi_wready),
        .m_axi_wdata            (m_axi_wdata),
        .m_axi_wstrb            (m_axi_wstrb),
        .m_axi_wlast            (m_axi_wlast),

        .m_axi_bvalid           (m_axi_bvalid),
        .m_axi_bready           (m_axi_bready),
        .m_axi_bid              (m_axi_bid),
        .m_axi_bresp            (m_axi_bresp),

        .m_axi_arvalid          (m_axi_arvalid),
        .m_axi_arready          (m_axi_arready),
        .m_axi_arid             (m_axi_arid),
        .m_axi_araddr           (m_axi_araddr),
        .m_axi_arlen            (m_axi_arlen),
        .m_axi_arsize           (m_axi_arsize),
        .m_axi_arburst          (m_axi_arburst),
        .m_axi_arlock           (m_axi_arlock),
        .m_axi_arcache          (m_axi_arcache),
        .m_axi_arprot           (m_axi_arprot),
        .m_axi_arqos            (m_axi_arqos),
        .m_axi_arregion         (m_axi_arregion),
        .m_axi_aruser           (m_axi_aruser),

        .m_axi_rvalid           (m_axi_rvalid),
        .m_axi_rready           (m_axi_rready),
        .m_axi_rid              (m_axi_rid),
        .m_axi_rdata            (m_axi_rdata),
        .m_axi_rresp            (m_axi_rresp),
        .m_axi_rlast            (m_axi_rlast),

        // CSR/Config interface - tied off for now
        .csr_req_valid          (1'b0),
        .csr_req_ready          (),
        .csr_req_write          (1'b0),
        .csr_req_addr           (12'h0),
        .csr_req_wdata          (32'h0),
        .csr_rsp_valid          (),
        .csr_rsp_ready          (1'b1),
        .csr_rsp_rdata          (),
        .csr_rsp_error          (),

        // Debug - tied off
        .debug_req              (1'b0),
        .debug_ready            (),

        // Interrupts - tied off
        .interrupts             (8'h0),

        // Status
        .transaction_count      (transaction_count),
        .error_count            (error_count)
    );

    // ========================================================================
    // AXI4 Protocol Adapter
    // Adapt our 52-bit addressing to CXL IP 64-bit
    // ========================================================================

    // Write address channel
    assign cafu2ip_aximm0_awid = m_axi_awid;
    assign cafu2ip_aximm0_awaddr = {12'h0, m_axi_awaddr};  // Zero-extend 52→64
    assign cafu2ip_aximm0_awlen = {2'b00, m_axi_awlen};    // Extend 8→10
    assign cafu2ip_aximm0_awsize = m_axi_awsize;
    assign cafu2ip_aximm0_awburst = m_axi_awburst;
    assign cafu2ip_aximm0_awprot = m_axi_awprot;
    assign cafu2ip_aximm0_awqos = m_axi_awqos;
    assign cafu2ip_aximm0_awuser = m_axi_awuser[5:0];     // Truncate 32→6
    assign cafu2ip_aximm0_awvalid = m_axi_awvalid;
    assign cafu2ip_aximm0_awcache = m_axi_awcache;
    assign cafu2ip_aximm0_awlock = m_axi_awlock;
    assign cafu2ip_aximm0_awregion = m_axi_awregion;
    assign cafu2ip_aximm0_awatop = 6'h0;  // Not used
    assign m_axi_awready = ip2cafu_aximm0_awready;

    // Write data channel
    assign cafu2ip_aximm0_wdata = m_axi_wdata;
    assign cafu2ip_aximm0_wstrb = m_axi_wstrb;
    assign cafu2ip_aximm0_wlast = m_axi_wlast;
    assign cafu2ip_aximm0_wuser = 1'b0;  // No poison
    assign cafu2ip_aximm0_wvalid = m_axi_wvalid;
    assign m_axi_wready = ip2cafu_aximm0_wready;

    // Write response channel
    assign m_axi_bid = ip2cafu_aximm0_bid;
    assign m_axi_bresp = ip2cafu_aximm0_bresp;
    assign m_axi_bvalid = ip2cafu_aximm0_bvalid;
    assign cafu2ip_aximm0_bready = m_axi_bready;

    // Read address channel
    assign cafu2ip_aximm0_arid = m_axi_arid;
    assign cafu2ip_aximm0_araddr = {12'h0, m_axi_araddr};  // Zero-extend 52→64
    assign cafu2ip_aximm0_arlen = {2'b00, m_axi_arlen};    // Extend 8→10
    assign cafu2ip_aximm0_arsize = m_axi_arsize;
    assign cafu2ip_aximm0_arburst = m_axi_arburst;
    assign cafu2ip_aximm0_arprot = m_axi_arprot;
    assign cafu2ip_aximm0_arqos = m_axi_arqos;
    assign cafu2ip_aximm0_aruser = m_axi_aruser[5:0];     // Truncate 32→6
    assign cafu2ip_aximm0_arvalid = m_axi_arvalid;
    assign cafu2ip_aximm0_arcache = m_axi_arcache;
    assign cafu2ip_aximm0_arlock = m_axi_arlock;
    assign cafu2ip_aximm0_arregion = m_axi_arregion;
    assign m_axi_arready = ip2cafu_aximm0_arready;

    // Read data channel
    assign m_axi_rid = ip2cafu_aximm0_rid;
    assign m_axi_rdata = ip2cafu_aximm0_rdata;
    assign m_axi_rresp = ip2cafu_aximm0_rresp;
    assign m_axi_rlast = ip2cafu_aximm0_rlast;
    assign m_axi_rvalid = ip2cafu_aximm0_rvalid;
    assign cafu2ip_aximm0_rready = m_axi_rready;

    // ========================================================================
    // Configuration and Control
    // ========================================================================

    // Quiesce handling
    assign cafu2ip_quiesce_ack = ip2cafu_quiesce_req;

    // CSR configuration - minimal setup
    assign cafu2ip_csr0_cfg_if = 96'h0;

    // AVMM CSR - simple response
    assign cafu2ip_avmm_waitrequest = 1'b0;
    assign cafu2ip_avmm_readdata = 64'h0;
    assign cafu2ip_avmm_readdatavalid = ip2cafu_avmm_read;

    // ========================================================================
    // Status Outputs
    // ========================================================================

    // Heartbeat from RocketChip
    assign heartbeat = transaction_count;
    assign rocket_active = m_axi_awvalid | m_axi_arvalid;

endmodule
