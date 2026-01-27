// rv64_cxl_vortex_top.sv
// Top-level module for CXL Type-2 with Vortex GPU
// Simplified structure based on pcie_g4x8x2 reference design
// DDR4 is NOT included - uses `ifdef not_yet` pattern like the reference

`include "cxl_ed_defines.svh.iv"

module rv64_cxl_vortex_top
(
    // =========================================================================
    // PCIe / CXL Interface (directly to R-tile pins)
    // =========================================================================
    input  wire                 PERST_L,
    input  wire                 PCIE_REFCLK0,
    input  wire                 PCIE_REFCLK1,
    input  wire [15:0]          PCIE_RX_P,
    input  wire [15:0]          PCIE_RX_N,
    output wire [15:0]          PCIE_TX_P,
    output wire [15:0]          PCIE_TX_N,

    // =========================================================================
    // General Clocks
    // =========================================================================
    input  wire                 USER_CLK        // 100MHz user clock

`ifdef ENABLE_DDR4
    // DDR4 ports - disabled by default to avoid EMIF placement conflicts
    // with IA-780i board pinout. Enable only when EMIF IP is properly
    // configured for the board.
    ,
    // =========================================================================
    // DDR4 Port 0 Interface (x64 single-rank)
    // =========================================================================
    input  wire                 P0_DDR4_REFCLK,
    output wire [1:0]           P0_DDR4_CLK_P,
    output wire [1:0]           P0_DDR4_CLK_N,
    output wire [16:0]          P0_DDR4_A,
    output wire [0:0]           P0_DDR4_ACT_L,
    output wire [1:0]           P0_DDR4_BA,
    output wire [1:0]           P0_DDR4_BG,
    output wire [1:0]           P0_DDR4_CKE,
    output wire [1:0]           P0_DDR4_CS_L,
    output wire [1:0]           P0_DDR4_ODT,
    output wire [0:0]           P0_DDR4_RESET_L,
    output wire [0:0]           P0_DDR4_PARITY,
    input  wire [0:0]           P0_DDR4_ALERT_L,
    inout  wire [7:0]           P0_DDR4_DM,
    inout  wire [7:0]           P0_DDR4_DQS_P,
    inout  wire [7:0]           P0_DDR4_DQS_N,
    inout  wire [63:0]          P0_DDR4_DQ,
    input  wire                 P0_RZQ,
    // =========================================================================
    // DDR4 Port 1 Interface (x64 single-rank)
    // =========================================================================
    input  wire                 P1_DDR4_REFCLK,
    output wire [1:0]           P1_DDR4_CLK_P,
    output wire [1:0]           P1_DDR4_CLK_N,
    output wire [16:0]          P1_DDR4_A,
    output wire [0:0]           P1_DDR4_ACT_L,
    output wire [1:0]           P1_DDR4_BA,
    output wire [1:0]           P1_DDR4_BG,
    output wire [1:0]           P1_DDR4_CKE,
    output wire [1:0]           P1_DDR4_CS_L,
    output wire [1:0]           P1_DDR4_ODT,
    output wire [0:0]           P1_DDR4_RESET_L,
    output wire [0:0]           P1_DDR4_PARITY,
    input  wire [0:0]           P1_DDR4_ALERT_L,
    inout  wire [7:0]           P1_DDR4_DM,
    inout  wire [7:0]           P1_DDR4_DQS_P,
    inout  wire [7:0]           P1_DDR4_DQS_N,
    inout  wire [63:0]          P1_DDR4_DQ,
    input  wire                 P1_RZQ,
    // Status LEDs
    output wire                 LED_G_L,
    output wire                 LED_R_L,
    // Debug
    inout  wire                 DEBUG_TP
`endif
);

    // ========================================================================
    // Internal Signals
    // ========================================================================

    // CXL IP clocks and resets
    wire cxl_clk;
    wire cxl_rst_n;

    // Reset Release signal - critical for proper initialization
    wire nInit_done;

    // GPF Phase 2 handshake signals - required for power management init
    wire ip2usr_gpf_ph2_req;
    reg  gpf_ph2_req_q;
    reg  usr2ip_gpf_ph2_ack;

    // ========================================================================
    // Intel Reset Release IP - Required for Agilex 7 designs
    // ========================================================================
    // This IP ensures the FPGA is fully configured before releasing the design.
    // The CXL IP needs this signal to know when configuration is complete.

    intel_reset_release reset_release_inst (
        .ninit_done(nInit_done)
    );

    // ========================================================================
    // GPF Phase 2 Handshake Logic - Required for power management init
    // ========================================================================
    // Simple loopback: acknowledge GPF Phase 2 request after one cycle delay
    // This tells the CXL IP that power management initialization is complete
    always @(posedge cxl_clk or negedge cxl_rst_n) begin
        if (!cxl_rst_n) begin
            gpf_ph2_req_q     <= 1'b0;
            usr2ip_gpf_ph2_ack <= 1'b0;
        end else begin
            gpf_ph2_req_q     <= ip2usr_gpf_ph2_req;
            usr2ip_gpf_ph2_ack <= gpf_ph2_req_q;
        end
    end

    // ========================================================================
    // Intel CXL R-Tile IP Instance
    // ========================================================================
    // Following the pcie_g4x8x2 reference design pattern - simple direct
    // instantiation of the CXL IP with minimal external connections.
    // HDM (Host Device Memory) ports are tied off since DDR4 is disabled.

    intel_rtile_cxl_top_cxltyp2_ed cxl_ip_inst (
        // Reference clocks - IA-780i PCIe reference clocks
        .refclk0(PCIE_REFCLK0),
        .refclk1(PCIE_REFCLK1),
        .refclk4(USER_CLK),  // 100MHz fabric PLL reference clock (on-board oscillator)

        // Reset (active low) - IA-780i PERST_L
        .resetn(PERST_L),
        .nInit_done(nInit_done),  // From Reset Release IP

        // PLL lock output
        .pll_lock_o(),

        // QoS device load (not used)
        .usr2ip_qos_devload(2'b00),

        // CXL physical interface (differential pairs) - IA-780i PCIe pins
        .cxl_rx_n(PCIE_RX_N),
        .cxl_rx_p(PCIE_RX_P),
        .cxl_tx_n(PCIE_TX_N),
        .cxl_tx_p(PCIE_TX_P),

        // CXL clocks and resets (outputs from IP)
        .ip2hdm_clk(cxl_clk),
        .ip2hdm_reset_n(cxl_rst_n),
        .cxl_warm_rst_n(),
        .cxl_cold_rst_n(),

        // HDM memory size - 1GB for enumeration (actual memory not connected)
        .mc2ip_memsize(64'h40000000),  // 1GB = 0x40000000 bytes

        // Memory controller status - report ready for enumeration
        // Bit[4]=RAM_INIT_DONE, Bit[3]=PLL_LOCKED, Bit[2]=RESET_DONE, Bit[1]=CAL_SUCCESS, Bit[0]=CAL_FAIL
        .mc2ip_0_sr_status(5'b11110),  // All ready, no cal fail
        .mc2ip_1_sr_status(5'b11110),  // All ready, no cal fail

        // Quiesce interface
        .ip2cafu_quiesce_req(),
        .cafu2ip_quiesce_ack(1'b1),

        // =====================================================================
        // HDM AXI-MM Port 0 - Tied off (no memory controller)
        // IP outputs to HDM (unused, left unconnected)
        // HDM inputs to IP (tied to safe values)
        // =====================================================================
        .ip2hdm_aximm0_awvalid(),
        .ip2hdm_aximm0_awid(),
        .ip2hdm_aximm0_awaddr(),
        .ip2hdm_aximm0_awlen(),
        .ip2hdm_aximm0_awsize(),
        .ip2hdm_aximm0_awburst(),
        .ip2hdm_aximm0_awprot(),
        .ip2hdm_aximm0_awqos(),
        .ip2hdm_aximm0_awcache(),
        .ip2hdm_aximm0_awlock(),
        .ip2hdm_aximm0_awregion(),
        .ip2hdm_aximm0_awuser(),
        .hdm2ip_aximm0_awready(1'b0),
        .ip2hdm_aximm0_wvalid(),
        .ip2hdm_aximm0_wdata(),
        .ip2hdm_aximm0_wstrb(),
        .ip2hdm_aximm0_wlast(),
        .ip2hdm_aximm0_wuser(),
        .hdm2ip_aximm0_wready(1'b0),
        .hdm2ip_aximm0_bvalid(1'b0),
        .hdm2ip_aximm0_bid(8'h0),
        .hdm2ip_aximm0_bresp(2'b00),
        .hdm2ip_aximm0_buser(1'b0),
        .ip2hdm_aximm0_bready(),
        .ip2hdm_aximm0_arvalid(),
        .ip2hdm_aximm0_arid(),
        .ip2hdm_aximm0_araddr(),
        .ip2hdm_aximm0_arlen(),
        .ip2hdm_aximm0_arsize(),
        .ip2hdm_aximm0_arburst(),
        .ip2hdm_aximm0_arprot(),
        .ip2hdm_aximm0_arqos(),
        .ip2hdm_aximm0_arcache(),
        .ip2hdm_aximm0_arlock(),
        .ip2hdm_aximm0_arregion(),
        .ip2hdm_aximm0_aruser(),
        .hdm2ip_aximm0_arready(1'b0),
        .hdm2ip_aximm0_rvalid(1'b0),
        .hdm2ip_aximm0_rid(8'h0),
        .hdm2ip_aximm0_rdata(512'h0),
        .hdm2ip_aximm0_rresp(2'b00),
        .hdm2ip_aximm0_rlast(1'b0),
        .hdm2ip_aximm0_ruser(1'b0),
        .ip2hdm_aximm0_rready(),

        // =====================================================================
        // HDM AXI-MM Port 1 - Tied off (no memory controller)
        // =====================================================================
        .ip2hdm_aximm1_awvalid(),
        .ip2hdm_aximm1_awid(),
        .ip2hdm_aximm1_awaddr(),
        .ip2hdm_aximm1_awlen(),
        .ip2hdm_aximm1_awsize(),
        .ip2hdm_aximm1_awburst(),
        .ip2hdm_aximm1_awprot(),
        .ip2hdm_aximm1_awqos(),
        .ip2hdm_aximm1_awcache(),
        .ip2hdm_aximm1_awlock(),
        .ip2hdm_aximm1_awregion(),
        .ip2hdm_aximm1_awuser(),
        .hdm2ip_aximm1_awready(1'b0),
        .ip2hdm_aximm1_wvalid(),
        .ip2hdm_aximm1_wdata(),
        .ip2hdm_aximm1_wstrb(),
        .ip2hdm_aximm1_wlast(),
        .ip2hdm_aximm1_wuser(),
        .hdm2ip_aximm1_wready(1'b0),
        .hdm2ip_aximm1_bvalid(1'b0),
        .hdm2ip_aximm1_bid(8'h0),
        .hdm2ip_aximm1_bresp(2'b00),
        .hdm2ip_aximm1_buser(1'b0),
        .ip2hdm_aximm1_bready(),
        .ip2hdm_aximm1_arvalid(),
        .ip2hdm_aximm1_arid(),
        .ip2hdm_aximm1_araddr(),
        .ip2hdm_aximm1_arlen(),
        .ip2hdm_aximm1_arsize(),
        .ip2hdm_aximm1_arburst(),
        .ip2hdm_aximm1_arprot(),
        .ip2hdm_aximm1_arqos(),
        .ip2hdm_aximm1_arcache(),
        .ip2hdm_aximm1_arlock(),
        .ip2hdm_aximm1_arregion(),
        .ip2hdm_aximm1_aruser(),
        .hdm2ip_aximm1_arready(1'b0),
        .hdm2ip_aximm1_rvalid(1'b0),
        .hdm2ip_aximm1_rid(8'h0),
        .hdm2ip_aximm1_rdata(512'h0),
        .hdm2ip_aximm1_rresp(2'b00),
        .hdm2ip_aximm1_rlast(1'b0),
        .hdm2ip_aximm1_ruser(1'b0),
        .ip2hdm_aximm1_rready(),

        // =====================================================================
        // CAFU AXI-MM Port 0 (Host Memory Access) - Tied off for now
        // Will be connected to Vortex GPU when DDR4 is enabled
        // cafu2ip_* are inputs (from CAFU to IP)
        // ip2cafu_* are outputs (from IP to CAFU)
        // =====================================================================
        // Write address channel
        .cafu2ip_aximm0_awid(12'h0),
        .cafu2ip_aximm0_awaddr(64'h0),
        .cafu2ip_aximm0_awlen(10'h0),
        .cafu2ip_aximm0_awsize(3'h0),
        .cafu2ip_aximm0_awburst(2'h0),
        .cafu2ip_aximm0_awprot(3'h0),
        .cafu2ip_aximm0_awqos(4'h0),
        .cafu2ip_aximm0_awuser(7'h0),
        .cafu2ip_aximm0_awvalid(1'b0),
        .cafu2ip_aximm0_awcache(4'h0),
        .cafu2ip_aximm0_awlock(2'h0),
        .cafu2ip_aximm0_awregion(4'h0),
        .cafu2ip_aximm0_awatop(6'h0),
        .ip2cafu_aximm0_awready(),
        // Write data channel
        .cafu2ip_aximm0_wdata(512'h0),
        .cafu2ip_aximm0_wstrb(64'h0),
        .cafu2ip_aximm0_wlast(1'b0),
        .cafu2ip_aximm0_wuser(1'b0),
        .cafu2ip_aximm0_wvalid(1'b0),
        .ip2cafu_aximm0_wready(),
        // Write response channel
        .ip2cafu_aximm0_bid(),
        .ip2cafu_aximm0_bresp(),
        .ip2cafu_aximm0_buser(),
        .ip2cafu_aximm0_bvalid(),
        .cafu2ip_aximm0_bready(1'b1),
        // Read address channel
        .cafu2ip_aximm0_arid(12'h0),
        .cafu2ip_aximm0_araddr(64'h0),
        .cafu2ip_aximm0_arlen(10'h0),
        .cafu2ip_aximm0_arsize(3'h0),
        .cafu2ip_aximm0_arburst(2'h0),
        .cafu2ip_aximm0_arprot(3'h0),
        .cafu2ip_aximm0_arqos(4'h0),
        .cafu2ip_aximm0_aruser(6'h0),
        .cafu2ip_aximm0_arvalid(1'b0),
        .cafu2ip_aximm0_arcache(4'h0),
        .cafu2ip_aximm0_arlock(2'h0),
        .cafu2ip_aximm0_arregion(4'h0),
        .ip2cafu_aximm0_arready(),
        // Read data channel
        .ip2cafu_aximm0_rid(),
        .ip2cafu_aximm0_rdata(),
        .ip2cafu_aximm0_rresp(),
        .ip2cafu_aximm0_rlast(),
        .ip2cafu_aximm0_ruser(),
        .ip2cafu_aximm0_rvalid(),
        .cafu2ip_aximm0_rready(1'b1),

        // =====================================================================
        // CAFU AXI-MM Port 1 - Tied off for now
        // =====================================================================
        // Write address channel
        .cafu2ip_aximm1_awid(12'h0),
        .cafu2ip_aximm1_awaddr(64'h0),
        .cafu2ip_aximm1_awlen(10'h0),
        .cafu2ip_aximm1_awsize(3'h0),
        .cafu2ip_aximm1_awburst(2'h0),
        .cafu2ip_aximm1_awprot(3'h0),
        .cafu2ip_aximm1_awqos(4'h0),
        .cafu2ip_aximm1_awuser(7'h0),
        .cafu2ip_aximm1_awvalid(1'b0),
        .cafu2ip_aximm1_awcache(4'h0),
        .cafu2ip_aximm1_awlock(2'h0),
        .cafu2ip_aximm1_awregion(4'h0),
        .cafu2ip_aximm1_awatop(6'h0),
        .ip2cafu_aximm1_awready(),
        // Write data channel
        .cafu2ip_aximm1_wdata(512'h0),
        .cafu2ip_aximm1_wstrb(64'h0),
        .cafu2ip_aximm1_wlast(1'b0),
        .cafu2ip_aximm1_wuser(1'b0),
        .cafu2ip_aximm1_wvalid(1'b0),
        .ip2cafu_aximm1_wready(),
        // Write response channel
        .ip2cafu_aximm1_bid(),
        .ip2cafu_aximm1_bresp(),
        .ip2cafu_aximm1_buser(),
        .ip2cafu_aximm1_bvalid(),
        .cafu2ip_aximm1_bready(1'b1),
        // Read address channel
        .cafu2ip_aximm1_arid(12'h0),
        .cafu2ip_aximm1_araddr(64'h0),
        .cafu2ip_aximm1_arlen(10'h0),
        .cafu2ip_aximm1_arsize(3'h0),
        .cafu2ip_aximm1_arburst(2'h0),
        .cafu2ip_aximm1_arprot(3'h0),
        .cafu2ip_aximm1_arqos(4'h0),
        .cafu2ip_aximm1_aruser(6'h0),
        .cafu2ip_aximm1_arvalid(1'b0),
        .cafu2ip_aximm1_arcache(4'h0),
        .cafu2ip_aximm1_arlock(2'h0),
        .cafu2ip_aximm1_arregion(4'h0),
        .ip2cafu_aximm1_arready(),
        // Read data channel
        .ip2cafu_aximm1_rid(),
        .ip2cafu_aximm1_rdata(),
        .ip2cafu_aximm1_rresp(),
        .ip2cafu_aximm1_rlast(),
        .ip2cafu_aximm1_ruser(),
        .ip2cafu_aximm1_rvalid(),
        .cafu2ip_aximm1_rready(1'b1),

        // =====================================================================
        // DVSEC Configuration Interface - Critical for CXL enumeration
        // cafu2ip_csr0_cfg_if[95:64] = dvsec_fbcap_hdr2 (FlexBus Capability)
        // cafu2ip_csr0_cfg_if[63:32] = dvsec_fbctrl2_status2 (Control/Status 2)
        // cafu2ip_csr0_cfg_if[31:0]  = dvsec_fbctrl_status (Control/Status)
        // =====================================================================
        // dvsec_fbcap_hdr2: pm_init_comp=1, hdm_count=1, mem_hwInit=1, mem_capable=1, cache_capable=1
        // dvsec_fbctrl2_status2: power_mgt_init_complete=1
        // dvsec_fbctrl_status: mem_enable=1, cache_enable=1
        .cafu2ip_csr0_cfg_if(96'h801D0000_80000000_00000005),
        .ip2cafu_csr0_cfg_if(),

        // =====================================================================
        // Device Serial Number - for PCIe Device Serial Number capability
        // =====================================================================
        .dev_serial_num(64'h0000_0001_0000_0001),  // Unique device serial number
        .dev_serial_num_valid(1'b1),               // Serial number is valid

        // =====================================================================
        // CXL Reset Interface - Critical for proper initialization
        // =====================================================================
        .usr2ip_cxlreset_initiate(1'b0),  // Don't initiate CXL reset
        .ip2usr_cxlreset_req(),           // Reset request from IP (unused)
        .usr2ip_cxlreset_ack(1'b0),       // Reset acknowledge
        .ip2usr_cxlreset_error(),         // Reset error status (unused)
        .ip2usr_cxlreset_complete(),      // Reset complete status (unused)

        // =====================================================================
        // Application Error Interface - Tied off (no errors)
        // =====================================================================
        .usr2ip_app_err_valid(1'b0),      // No application errors
        .usr2ip_app_err_hdr(32'h0),
        .usr2ip_app_err_info(14'h0),
        .usr2ip_app_err_func_num(3'h0),
        .ip2usr_app_err_ready(),

        // =====================================================================
        // GPF Phase 2 Handshake - Required for power management initialization
        // =====================================================================
        .ip2usr_gpf_ph2_req_o(ip2usr_gpf_ph2_req),  // Request from IP
        .usr2ip_gpf_ph2_ack_i(usr2ip_gpf_ph2_ack),  // Acknowledge to IP

        // =====================================================================
        // Cache Eviction Policy - Set to normal eviction
        // =====================================================================
        .usr2ip_cache_evict_policy(2'b00),  // Normal eviction policy

        // =====================================================================
        // AXI-ST Streaming Interfaces - Accept any data from IP (for cache coherency)
        // =====================================================================
        // Data channel 0
        .ip2cafu_axistd0_tvalid(),
        .ip2cafu_axistd0_tdata(),
        .ip2cafu_axistd0_tstrb(),
        .ip2cafu_axistd0_tdest(),
        .ip2cafu_axistd0_tkeep(),
        .ip2cafu_axistd0_tlast(),
        .ip2cafu_axistd0_tid(),
        .ip2cafu_axistd0_tuser(),
        .cafu2ip_axistd0_tready(1'b1),  // Always ready to accept
        // Header channel 0
        .ip2cafu_axisth0_tvalid(),
        .ip2cafu_axisth0_tdata(),
        .ip2cafu_axisth0_tstrb(),
        .ip2cafu_axisth0_tdest(),
        .ip2cafu_axisth0_tkeep(),
        .ip2cafu_axisth0_tlast(),
        .ip2cafu_axisth0_tid(),
        .ip2cafu_axisth0_tuser(),
        .cafu2ip_axisth0_tready(1'b1),  // Always ready to accept
        // Data channel 1
        .ip2cafu_axistd1_tvalid(),
        .ip2cafu_axistd1_tdata(),
        .ip2cafu_axistd1_tstrb(),
        .ip2cafu_axistd1_tdest(),
        .ip2cafu_axistd1_tkeep(),
        .ip2cafu_axistd1_tlast(),
        .ip2cafu_axistd1_tid(),
        .ip2cafu_axistd1_tuser(),
        .cafu2ip_axistd1_tready(1'b1),  // Always ready to accept
        // Header channel 1
        .ip2cafu_axisth1_tvalid(),
        .ip2cafu_axisth1_tdata(),
        .ip2cafu_axisth1_tstrb(),
        .ip2cafu_axisth1_tdest(),
        .ip2cafu_axisth1_tkeep(),
        .ip2cafu_axisth1_tlast(),
        .ip2cafu_axisth1_tid(),
        .ip2cafu_axisth1_tuser(),
        .cafu2ip_axisth1_tready(1'b1),  // Always ready to accept

        // =====================================================================
        // CSR AVMM Interface - Tied off for now (AFU CSR access)
        // =====================================================================
        .ip2csr_avmm_clk(),
        .ip2csr_avmm_rstn(),
        .csr2ip_avmm_waitrequest(1'b0),
        .csr2ip_avmm_readdata(64'h0),
        .csr2ip_avmm_readdatavalid(1'b0),
        .ip2csr_avmm_writedata(),
        .ip2csr_avmm_poison(),
        .ip2csr_avmm_address(),
        .ip2csr_avmm_write(),
        .ip2csr_avmm_read(),
        .ip2csr_avmm_byteenable(),

        // =====================================================================
        // CAFU AVMM Interface - Tied off for now (CAFU CSR access)
        // =====================================================================
        .ip2cafu_avmm_clk(),
        .ip2cafu_avmm_rstn(),
        .cafu2ip_avmm_waitrequest(1'b0),
        .cafu2ip_avmm_readdata(64'h0),
        .cafu2ip_avmm_readdatavalid(1'b0),
        .ip2cafu_avmm_burstcount(),
        .ip2cafu_avmm_writedata(),
        .ip2cafu_avmm_poison(),
        .ip2cafu_avmm_address(),
        .ip2cafu_avmm_write(),
        .ip2cafu_avmm_read(),
        .ip2cafu_avmm_byteenable()
    );

endmodule // rv64_cxl_vortex_top
