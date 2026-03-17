// rv64_cxl_fpga_top.sv - Full CXL FPGA Integration
// Architecture: DigitalTop (Rocket+L2) -> AXI4 Width Conv -> Intel R-Tile CXL IP
//
// This module integrates our RocketChip with Intel CXL R-Tile IP.
// All 512-bit AXI buses are INTERNAL - only ~100 pins exposed externally.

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
    input  logic [15:0] cxl_rx_p,          // CXL RX positive
    output logic [15:0] cxl_tx_n,          // CXL TX negative
    output logic [15:0] cxl_tx_p,          // CXL TX positive

    // ========================================================================
    // Configuration and Status (directly from host)
    // ========================================================================
    input  logic [63:0] mc2ip_memsize,     // Memory size configuration (16GB default)
    input  logic [4:0]  mc2ip_0_sr_status,
    input  logic [4:0]  mc2ip_1_sr_status,

    // ========================================================================
    // JTAG Debug Interface (directly exposed for debug)
    // ========================================================================
    input  logic        jtag_tck,
    input  logic        jtag_tms,
    input  logic        jtag_tdi,
    output logic        jtag_tdo,

    // ========================================================================
    // UART Console
    // ========================================================================
    output logic        uart_tx,
    input  logic        uart_rx,

    // ========================================================================
    // TEE Key Status (key loaded internally by Rocket firmware via MMIO)
    // ========================================================================
    output logic         tee_key_ready,    // Ready to accept key

    // ========================================================================
    // Status outputs
    // ========================================================================
    output logic        pll_lock_o,        // PLL locked indicator
    output logic        cxl_warm_rst_n,    // CXL warm reset
    output logic        cxl_cold_rst_n,    // CXL cold reset
    output logic [31:0] heartbeat,         // Transaction counter
    output logic        rocket_active,     // RocketChip activity indicator
    output logic        debug_dmactive,    // Debug module active
    output logic        crypto_ready,      // Crypto engine initialized
    output logic        crypto_error       // Authentication failure detected
);

    // ========================================================================
    // Internal Signals (512-bit wide - NO external pins!)
    // ========================================================================

    // Clocks from CXL IP
    logic ip2hdm_clk;
    logic ip2hdm_reset_n;
    logic nInit_done;

    // ========================================================================
    // FPGA Init-Done Sequencer
    // nInit_done is active-low: 0 = fabric ready, 1 = still initializing.
    // Counts up from 0 after FPGA configuration (~650 us @ 100 MHz refclk0).
    // No async reset — pin_perst_n is a dedicated HIP pin and cannot drive
    // core logic. Relies on FPGA power-on register initialization instead.
    // ========================================================================
    logic [15:0] init_delay_cnt   = 16'h0;  // power-on value
    logic        fpga_init_done_n = 1'b1;   // power-on: not ready

    always_ff @(posedge refclk0) begin
        if (init_delay_cnt != 16'hFFFF) begin
            init_delay_cnt   <= init_delay_cnt + 1;
            fpga_init_done_n <= 1'b1;   // still settling
        end else begin
            fpga_init_done_n <= 1'b0;   // fabric ready
        end
    end

    assign nInit_done = fpga_init_done_n;

    // Internal AXI4 signals (512-bit, internal to FPGA)
    logic        axi_awvalid;
    logic        axi_awready;
    logic [11:0] axi_awid;
    logic [63:0] axi_awaddr;
    logic [9:0]  axi_awlen;
    logic [2:0]  axi_awsize;
    logic [1:0]  axi_awburst;
    logic [2:0]  axi_awprot;
    logic [3:0]  axi_awqos;
    logic [6:0]  axi_awuser;
    logic [3:0]  axi_awcache;
    logic [1:0]  axi_awlock;
    logic [3:0]  axi_awregion;
    logic [5:0]  axi_awatop;

    logic [511:0] axi_wdata;
    logic [63:0]  axi_wstrb;
    logic         axi_wlast;
    logic         axi_wuser;
    logic         axi_wvalid;
    logic         axi_wready;

    logic [11:0] axi_bid;
    logic [1:0]  axi_bresp;
    logic [3:0]  axi_buser;
    logic        axi_bvalid;
    logic        axi_bready;

    logic [11:0] axi_arid;
    logic [63:0] axi_araddr;
    logic [9:0]  axi_arlen;
    logic [2:0]  axi_arsize;
    logic [1:0]  axi_arburst;
    logic [2:0]  axi_arprot;
    logic [3:0]  axi_arqos;
    logic [5:0]  axi_aruser;
    logic        axi_arvalid;
    logic [3:0]  axi_arcache;
    logic [1:0]  axi_arlock;
    logic [3:0]  axi_arregion;
    logic        axi_arready;

    logic [11:0]  axi_rid;
    logic [511:0] axi_rdata;
    logic [1:0]   axi_rresp;
    logic         axi_rlast;
    logic         axi_ruser;
    logic         axi_rvalid;
    logic         axi_rready;

    // AVMM CSR interface
    logic        ip2cafu_avmm_clk;
    logic        ip2cafu_avmm_rstn;

    // Quiesce interface
    logic ip2cafu_quiesce_req;
    logic cafu2ip_quiesce_ack;

    // CSR configuration
    logic [95:0] cafu2ip_csr0_cfg_if;
    logic [5:0]  ip2cafu_csr0_cfg_if;

    // ========================================================================
    // Intel CXL R-Tile IP Core
    // ========================================================================
    intel_rtile_cxl_top_cxltyp2_ed u_cxl_ip (
        // Clocks and resets
        .refclk0                           (refclk0),
        .refclk1                           (refclk1),
        .refclk4                           (refclk4),
        .resetn                            (pin_perst_n),
        .nInit_done                        (nInit_done),
        .pll_lock_o                        (pll_lock_o),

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

        // AXI4 Master Channel 0 (from RocketChip)
        .cafu2ip_aximm0_awid               (axi_awid),
        .cafu2ip_aximm0_awaddr             (axi_awaddr),
        .cafu2ip_aximm0_awlen              (axi_awlen),
        .cafu2ip_aximm0_awsize             (axi_awsize),
        .cafu2ip_aximm0_awburst            (axi_awburst),
        .cafu2ip_aximm0_awprot             (axi_awprot),
        .cafu2ip_aximm0_awqos              (axi_awqos),
        .cafu2ip_aximm0_awuser             (axi_awuser),
        .cafu2ip_aximm0_awvalid            (axi_awvalid),
        .cafu2ip_aximm0_awcache            (axi_awcache),
        .cafu2ip_aximm0_awlock             (axi_awlock),
        .cafu2ip_aximm0_awregion           (axi_awregion),
        .cafu2ip_aximm0_awatop             (axi_awatop),
        .ip2cafu_aximm0_awready            (axi_awready),

        .cafu2ip_aximm0_wdata              (axi_wdata),
        .cafu2ip_aximm0_wstrb              (axi_wstrb),
        .cafu2ip_aximm0_wlast              (axi_wlast),
        .cafu2ip_aximm0_wuser              (axi_wuser),
        .cafu2ip_aximm0_wvalid             (axi_wvalid),
        .ip2cafu_aximm0_wready             (axi_wready),

        .ip2cafu_aximm0_bid                (axi_bid),
        .ip2cafu_aximm0_bresp              (axi_bresp),
        .ip2cafu_aximm0_buser              (axi_buser),
        .ip2cafu_aximm0_bvalid             (axi_bvalid),
        .cafu2ip_aximm0_bready             (axi_bready),

        .cafu2ip_aximm0_arid               (axi_arid),
        .cafu2ip_aximm0_araddr             (axi_araddr),
        .cafu2ip_aximm0_arlen              (axi_arlen),
        .cafu2ip_aximm0_arsize             (axi_arsize),
        .cafu2ip_aximm0_arburst            (axi_arburst),
        .cafu2ip_aximm0_arprot             (axi_arprot),
        .cafu2ip_aximm0_arqos              (axi_arqos),
        .cafu2ip_aximm0_aruser             (axi_aruser),
        .cafu2ip_aximm0_arvalid            (axi_arvalid),
        .cafu2ip_aximm0_arcache            (axi_arcache),
        .cafu2ip_aximm0_arlock             (axi_arlock),
        .cafu2ip_aximm0_arregion           (axi_arregion),
        .ip2cafu_aximm0_arready            (axi_arready),

        .ip2cafu_aximm0_rid                (axi_rid),
        .ip2cafu_aximm0_rdata              (axi_rdata),
        .ip2cafu_aximm0_rresp              (axi_rresp),
        .ip2cafu_aximm0_rlast              (axi_rlast),
        .ip2cafu_aximm0_ruser              (axi_ruser),
        .ip2cafu_aximm0_rvalid             (axi_rvalid),
        .cafu2ip_aximm0_rready             (axi_rready),

        // Channel 1 - tied off (not used)
        .cafu2ip_aximm1_awid               (12'h0),
        .cafu2ip_aximm1_awaddr             (64'h0),
        .cafu2ip_aximm1_awlen              (10'h0),
        .cafu2ip_aximm1_awsize             (3'h0),
        .cafu2ip_aximm1_awburst            (2'h0),
        .cafu2ip_aximm1_awprot             (3'h0),
        .cafu2ip_aximm1_awqos              (4'h0),
        .cafu2ip_aximm1_awuser             (7'h0),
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
        .cafu2ip_avmm_waitrequest          (1'b0),
        .cafu2ip_avmm_readdata             (64'h0),
        .cafu2ip_avmm_readdatavalid        (1'b0),
        .ip2cafu_avmm_burstcount           (),
        .ip2cafu_avmm_writedata            (),
        .ip2cafu_avmm_poison               (),
        .ip2cafu_avmm_address              (),
        .ip2cafu_avmm_write                (),
        .ip2cafu_avmm_read                 (),
        .ip2cafu_avmm_byteenable           (),

        // AFU configuration - defaults
        .ccv_afu_conf_base_addr_high       (),
        .ccv_afu_conf_base_addr_high_valid (),
        .ccv_afu_conf_base_addr_low        (),
        .ccv_afu_conf_base_addr_low_valid  (),

        // PCIe config
        .pf0_max_payload_size              (),
        .pf0_max_read_request_size         (),
        .pf0_bus_master_en                 (),
        .pf0_memory_access_en              (),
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
    // RocketChip TEE SoC (AXI4-only, no TileLink SerDes)
    // ========================================================================

    // Intermediate signals from rv64_cxl_top (52-bit addr, 512-bit data)
    logic        m_axi_awvalid, m_axi_awready;
    logic [11:0] m_axi_awid;
    logic [51:0] m_axi_awaddr;
    logic [7:0]  m_axi_awlen;
    logic [2:0]  m_axi_awsize;
    logic [1:0]  m_axi_awburst, m_axi_awlock;
    logic [3:0]  m_axi_awcache, m_axi_awqos, m_axi_awregion;
    logic [2:0]  m_axi_awprot;
    logic [31:0] m_axi_awuser;

    logic        m_axi_wvalid, m_axi_wready, m_axi_wlast;
    logic [511:0] m_axi_wdata;
    logic [63:0]  m_axi_wstrb;

    logic        m_axi_bvalid, m_axi_bready;
    logic [11:0] m_axi_bid;
    logic [1:0]  m_axi_bresp;

    logic        m_axi_arvalid, m_axi_arready;
    logic [11:0] m_axi_arid;
    logic [51:0] m_axi_araddr;
    logic [7:0]  m_axi_arlen;
    logic [2:0]  m_axi_arsize;
    logic [1:0]  m_axi_arburst, m_axi_arlock;
    logic [3:0]  m_axi_arcache, m_axi_arprot_unused, m_axi_arqos, m_axi_arregion;
    logic [2:0]  m_axi_arprot;
    logic [31:0] m_axi_aruser;

    logic        m_axi_rvalid, m_axi_rready, m_axi_rlast;
    logic [11:0] m_axi_rid;
    logic [511:0] m_axi_rdata;
    logic [1:0]  m_axi_rresp;

    logic [31:0] transaction_count;
    logic [31:0] error_count;

    rv64_cxl_top u_rocket_tee (
        // Use CXL IP provided clock
        .sys_clk                (ip2hdm_clk),
        .sys_rst_n              (ip2hdm_reset_n),
        .cxl_clk                (ip2hdm_clk),      // Same clock domain
        .cxl_rst_n              (ip2hdm_reset_n),

        // AXI4 Master - connects to CXL IP internally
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

        // JTAG - directly exposed
        .jtag_tck               (jtag_tck),
        .jtag_tms               (jtag_tms),
        .jtag_tdi               (jtag_tdi),
        .jtag_tdo               (jtag_tdo),

        // TEE Key status (key loaded internally via MMIO)
        .tee_key_ready          (tee_key_ready),

        // UART - directly exposed
        .uart_tx                (uart_tx),
        .uart_rx                (uart_rx),

        // Status
        .debug_dmactive         (debug_dmactive),
        .crypto_ready           (crypto_ready),
        .crypto_error           (crypto_error),
        .transaction_count      (transaction_count),
        .error_count            (error_count)
    );

    // ========================================================================
    // AXI4 Protocol Adapter: rv64_cxl_top (52-bit) -> CXL IP (64-bit)
    // ========================================================================

    // Write address channel
    assign axi_awid     = m_axi_awid;
    assign axi_awaddr   = {12'h0, m_axi_awaddr};  // Zero-extend 52→64
    assign axi_awlen    = {2'b00, m_axi_awlen};   // Extend 8→10
    assign axi_awsize   = m_axi_awsize;
    assign axi_awburst  = m_axi_awburst;
    assign axi_awprot   = m_axi_awprot;
    assign axi_awqos    = m_axi_awqos;
    assign axi_awuser   = {1'b0, m_axi_awuser[5:0]};
    assign axi_awvalid  = m_axi_awvalid;
    assign axi_awcache  = m_axi_awcache;
    assign axi_awlock   = m_axi_awlock;
    assign axi_awregion = m_axi_awregion;
    assign axi_awatop   = 6'h0;
    assign m_axi_awready = axi_awready;

    // Write data channel
    assign axi_wdata  = m_axi_wdata;
    assign axi_wstrb  = m_axi_wstrb;
    assign axi_wlast  = m_axi_wlast;
    assign axi_wuser  = 1'b0;
    assign axi_wvalid = m_axi_wvalid;
    assign m_axi_wready = axi_wready;

    // Write response channel
    assign m_axi_bid   = axi_bid;
    assign m_axi_bresp = axi_bresp;
    assign m_axi_bvalid = axi_bvalid;
    assign axi_bready  = m_axi_bready;

    // Read address channel
    assign axi_arid     = m_axi_arid;
    assign axi_araddr   = {12'h0, m_axi_araddr};
    assign axi_arlen    = {2'b00, m_axi_arlen};
    assign axi_arsize   = m_axi_arsize;
    assign axi_arburst  = m_axi_arburst;
    assign axi_arprot   = m_axi_arprot;
    assign axi_arqos    = m_axi_arqos;
    assign axi_aruser   = m_axi_aruser[5:0];
    assign axi_arvalid  = m_axi_arvalid;
    assign axi_arcache  = m_axi_arcache;
    assign axi_arlock   = m_axi_arlock;
    assign axi_arregion = m_axi_arregion;
    assign m_axi_arready = axi_arready;

    // Read data channel
    assign m_axi_rid   = axi_rid;
    assign m_axi_rdata = axi_rdata;
    assign m_axi_rresp = axi_rresp;
    assign m_axi_rlast = axi_rlast;
    assign m_axi_rvalid = axi_rvalid;
    assign axi_rready  = m_axi_rready;

    // ========================================================================
    // Control Signals
    // ========================================================================

    // Quiesce handling
    assign cafu2ip_quiesce_ack = ip2cafu_quiesce_req;

    // CSR configuration - minimal
    assign cafu2ip_csr0_cfg_if = 96'h0;

    // Status outputs
    assign heartbeat = transaction_count;
    assign rocket_active = m_axi_awvalid | m_axi_arvalid | m_axi_wvalid;

endmodule
