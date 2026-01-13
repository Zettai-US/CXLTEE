// =============================================================================
// zerocopy_pmp_wrapper.sv
// Wrapper to integrate Zero-Copy PMP with Intel CXL ed_mc_axi_if_pkg interfaces
// =============================================================================
//
// This wrapper adapts zerocopy_pmp_top to use the ed_mc_axi_if_pkg struct types
// used in the Intel CXL example design (ed_top_wrapper_typ2.sv).
//
// Integration: Replace the bypass path in ed_top_wrapper_typ2.sv:
//   OLD: assign iafu2mc_to_mc_axi4      = cxlip2iafu_to_mc_axi4;
//        assign iafu2cxlip_from_mc_axi4 = mc2iafu_from_mc_axi4;
//
//   NEW: zerocopy_pmp_wrapper u_pmp_wrapper (
//          .clk                    (ip2hdm_clk),
//          .rst_n                  (ip2hdm_reset_n_f),
//          .s_mc_axi4              (cxlip2iafu_to_mc_axi4),
//          .m_mc_axi4              (iafu2mc_to_mc_axi4),
//          .s_mc_axi4_resp         (iafu2cxlip_from_mc_axi4),
//          .m_mc_axi4_resp         (mc2iafu_from_mc_axi4),
//          ...
//        );
//
// =============================================================================

module zerocopy_pmp_wrapper
  import zerocopy_pmp_pkg::*;
  import ed_mc_axi_if_pkg::*;
  import ed_cxlip_top_pkg::*;
  import cafu_common_pkg::*;
#(
  parameter int unsigned NUM_CHANNELS = MC_CHANNEL,  // Usually 2
  parameter int unsigned AXIL_ADDR_WIDTH = 12,
  parameter int unsigned AXIL_DATA_WIDTH = 32
)(
  input  logic                              clk,
  input  logic                              rst_n,

  // =========================================================================
  // AXI4 from CXL IP (using ed_mc_axi_if_pkg structs)
  // =========================================================================

  input  t_to_mc_axi4   [NUM_CHANNELS-1:0]  s_mc_axi4,       // From CXL IP
  output t_to_mc_axi4   [NUM_CHANNELS-1:0]  m_mc_axi4,       // To DDR MC

  input  t_from_mc_axi4 [NUM_CHANNELS-1:0]  m_mc_axi4_resp,  // From DDR MC
  output t_from_mc_axi4 [NUM_CHANNELS-1:0]  s_mc_axi4_resp,  // To CXL IP

  // =========================================================================
  // AXI-Lite Configuration Interface (from RISC-V M-mode)
  // =========================================================================

  input  logic [AXIL_ADDR_WIDTH-1:0]        cfg_axil_awaddr,
  input  logic                              cfg_axil_awvalid,
  output logic                              cfg_axil_awready,

  input  logic [AXIL_DATA_WIDTH-1:0]        cfg_axil_wdata,
  input  logic [AXIL_DATA_WIDTH/8-1:0]      cfg_axil_wstrb,
  input  logic                              cfg_axil_wvalid,
  output logic                              cfg_axil_wready,

  output logic [1:0]                        cfg_axil_bresp,
  output logic                              cfg_axil_bvalid,
  input  logic                              cfg_axil_bready,

  input  logic [AXIL_ADDR_WIDTH-1:0]        cfg_axil_araddr,
  input  logic                              cfg_axil_arvalid,
  output logic                              cfg_axil_arready,

  output logic [AXIL_DATA_WIDTH-1:0]        cfg_axil_rdata,
  output logic [1:0]                        cfg_axil_rresp,
  output logic                              cfg_axil_rvalid,
  input  logic                              cfg_axil_rready,

  // =========================================================================
  // CXL SourceID (extract from CXL packet headers)
  // =========================================================================

  input  logic [15:0]                       cxl_sourceid,

  // =========================================================================
  // Status/Interrupt
  // =========================================================================

  output logic                              violation_irq,
  output logic                              pmp_enabled
);

  // ---------------------------------------------------------------------------
  // Generate PMP instance for each channel
  // ---------------------------------------------------------------------------

  generate
    for (genvar ch = 0; ch < NUM_CHANNELS; ch++) begin : gen_channel_pmp

      // Internal wires for zerocopy_pmp_top
      // (Only channel 0 gets the config interface, others share PMP config)

      if (ch == 0) begin : gen_ch0_pmp

        // =====================================================================
        // Intermediate wires for enum-typed outputs (Quartus synthesis fix)
        // Module outputs are plain logic, struct fields are enums - need casts
        // =====================================================================

        // Slave response channel (s_mc_axi4_resp) - outputs from PMP
        logic [1:0] s_bresp_wire;
        logic [1:0] s_rresp_wire;

        // Master channel (m_mc_axi4) - outputs from PMP
        logic [2:0] m_awsize_wire;
        logic [1:0] m_awburst_wire;
        logic [2:0] m_awprot_wire;
        logic [3:0] m_awqos_wire;
        logic [3:0] m_awcache_wire;
        logic [1:0] m_awlock_wire;
        logic [2:0] m_arsize_wire;
        logic [1:0] m_arburst_wire;
        logic [2:0] m_arprot_wire;
        logic [3:0] m_arqos_wire;
        logic [3:0] m_arcache_wire;
        logic [1:0] m_arlock_wire;

        // =====================================================================
        // Explicit type casts from wires to enum struct fields
        // =====================================================================

        // Slave response assignments
        assign s_mc_axi4_resp[ch].bresp = t_cafu_axi4_resp_encoding'(s_bresp_wire);
        assign s_mc_axi4_resp[ch].rresp = t_cafu_axi4_resp_encoding'(s_rresp_wire);

        // Master channel assignments
        assign m_mc_axi4[ch].awsize  = t_cafu_axi4_burst_size_encoding'(m_awsize_wire);
        assign m_mc_axi4[ch].awburst = t_cafu_axi4_burst_encoding'(m_awburst_wire);
        assign m_mc_axi4[ch].awprot  = t_cafu_axi4_prot_encoding'(m_awprot_wire);
        assign m_mc_axi4[ch].awqos   = t_cafu_axi4_qos_encoding'(m_awqos_wire);
        assign m_mc_axi4[ch].awcache = t_cafu_axi4_awcache_encoding'(m_awcache_wire);
        assign m_mc_axi4[ch].awlock  = t_cafu_axi4_lock_encoding'(m_awlock_wire);
        assign m_mc_axi4[ch].arsize  = t_cafu_axi4_burst_size_encoding'(m_arsize_wire);
        assign m_mc_axi4[ch].arburst = t_cafu_axi4_burst_encoding'(m_arburst_wire);
        assign m_mc_axi4[ch].arprot  = t_cafu_axi4_prot_encoding'(m_arprot_wire);
        assign m_mc_axi4[ch].arqos   = t_cafu_axi4_qos_encoding'(m_arqos_wire);
        assign m_mc_axi4[ch].arcache = t_cafu_axi4_arcache_encoding'(m_arcache_wire);
        assign m_mc_axi4[ch].arlock  = t_cafu_axi4_lock_encoding'(m_arlock_wire);

        // =====================================================================
        // PMP Instance
        // =====================================================================

        zerocopy_pmp_top #(
          .AXI_ADDR_WIDTH  (52),
          .AXI_DATA_WIDTH  (512),
          .AXI_ID_WIDTH    (8),
          .AXI_USER_WIDTH  (1),
          .AXIL_ADDR_WIDTH (AXIL_ADDR_WIDTH),
          .AXIL_DATA_WIDTH (AXIL_DATA_WIDTH)
        ) u_pmp (
          .clk             (clk),
          .rst_n           (rst_n),

          // AXI4 Slave (from CXL IP) - inputs use struct fields directly
          .s_axi_awid      (s_mc_axi4[ch].awid),
          .s_axi_awaddr    (s_mc_axi4[ch].awaddr),
          .s_axi_awlen     (s_mc_axi4[ch].awlen),
          .s_axi_awsize    (s_mc_axi4[ch].awsize),
          .s_axi_awburst   (s_mc_axi4[ch].awburst),
          .s_axi_awprot    (s_mc_axi4[ch].awprot),
          .s_axi_awqos     (s_mc_axi4[ch].awqos),
          .s_axi_awcache   (s_mc_axi4[ch].awcache),
          .s_axi_awlock    (s_mc_axi4[ch].awlock),
          .s_axi_awregion  (s_mc_axi4[ch].awregion),
          .s_axi_awuser    (s_mc_axi4[ch].awuser),
          .s_axi_awvalid   (s_mc_axi4[ch].awvalid),
          .s_axi_awready   (s_mc_axi4_resp[ch].awready),

          .s_axi_wdata     (s_mc_axi4[ch].wdata),
          .s_axi_wstrb     (s_mc_axi4[ch].wstrb),
          .s_axi_wlast     (s_mc_axi4[ch].wlast),
          .s_axi_wuser     (s_mc_axi4[ch].wuser),
          .s_axi_wvalid    (s_mc_axi4[ch].wvalid),
          .s_axi_wready    (s_mc_axi4_resp[ch].wready),

          .s_axi_bid       (s_mc_axi4_resp[ch].bid),
          .s_axi_bresp     (s_bresp_wire),  // Use intermediate wire
          .s_axi_buser     (s_mc_axi4_resp[ch].buser),
          .s_axi_bvalid    (s_mc_axi4_resp[ch].bvalid),
          .s_axi_bready    (s_mc_axi4[ch].bready),

          .s_axi_arid      (s_mc_axi4[ch].arid),
          .s_axi_araddr    (s_mc_axi4[ch].araddr),
          .s_axi_arlen     (s_mc_axi4[ch].arlen),
          .s_axi_arsize    (s_mc_axi4[ch].arsize),
          .s_axi_arburst   (s_mc_axi4[ch].arburst),
          .s_axi_arprot    (s_mc_axi4[ch].arprot),
          .s_axi_arqos     (s_mc_axi4[ch].arqos),
          .s_axi_arcache   (s_mc_axi4[ch].arcache),
          .s_axi_arlock    (s_mc_axi4[ch].arlock),
          .s_axi_arregion  (s_mc_axi4[ch].arregion),
          .s_axi_aruser    (s_mc_axi4[ch].aruser),
          .s_axi_arvalid   (s_mc_axi4[ch].arvalid),
          .s_axi_arready   (s_mc_axi4_resp[ch].arready),

          .s_axi_rid       (s_mc_axi4_resp[ch].rid),
          .s_axi_rdata     (s_mc_axi4_resp[ch].rdata),
          .s_axi_rresp     (s_rresp_wire),  // Use intermediate wire
          .s_axi_rlast     (s_mc_axi4_resp[ch].rlast),
          .s_axi_ruser     (s_mc_axi4_resp[ch].ruser),
          .s_axi_rvalid    (s_mc_axi4_resp[ch].rvalid),
          .s_axi_rready    (s_mc_axi4[ch].rready),

          // AXI4 Master (to DDR MC) - enum outputs use intermediate wires
          .m_axi_awid      (m_mc_axi4[ch].awid),
          .m_axi_awaddr    (m_mc_axi4[ch].awaddr),
          .m_axi_awlen     (m_mc_axi4[ch].awlen),
          .m_axi_awsize    (m_awsize_wire),   // Use intermediate wire
          .m_axi_awburst   (m_awburst_wire),  // Use intermediate wire
          .m_axi_awprot    (m_awprot_wire),   // Use intermediate wire
          .m_axi_awqos     (m_awqos_wire),    // Use intermediate wire
          .m_axi_awcache   (m_awcache_wire),  // Use intermediate wire
          .m_axi_awlock    (m_awlock_wire),   // Use intermediate wire
          .m_axi_awregion  (m_mc_axi4[ch].awregion),
          .m_axi_awuser    (m_mc_axi4[ch].awuser),
          .m_axi_awvalid   (m_mc_axi4[ch].awvalid),
          .m_axi_awready   (m_mc_axi4_resp[ch].awready),

          .m_axi_wdata     (m_mc_axi4[ch].wdata),
          .m_axi_wstrb     (m_mc_axi4[ch].wstrb),
          .m_axi_wlast     (m_mc_axi4[ch].wlast),
          .m_axi_wuser     (m_mc_axi4[ch].wuser),
          .m_axi_wvalid    (m_mc_axi4[ch].wvalid),
          .m_axi_wready    (m_mc_axi4_resp[ch].wready),

          .m_axi_bid       (m_mc_axi4_resp[ch].bid),
          .m_axi_bresp     (m_mc_axi4_resp[ch].bresp),
          .m_axi_buser     (m_mc_axi4_resp[ch].buser),
          .m_axi_bvalid    (m_mc_axi4_resp[ch].bvalid),
          .m_axi_bready    (m_mc_axi4[ch].bready),

          .m_axi_arid      (m_mc_axi4[ch].arid),
          .m_axi_araddr    (m_mc_axi4[ch].araddr),
          .m_axi_arlen     (m_mc_axi4[ch].arlen),
          .m_axi_arsize    (m_arsize_wire),   // Use intermediate wire
          .m_axi_arburst   (m_arburst_wire),  // Use intermediate wire
          .m_axi_arprot    (m_arprot_wire),   // Use intermediate wire
          .m_axi_arqos     (m_arqos_wire),    // Use intermediate wire
          .m_axi_arcache   (m_arcache_wire),  // Use intermediate wire
          .m_axi_arlock    (m_arlock_wire),   // Use intermediate wire
          .m_axi_arregion  (m_mc_axi4[ch].arregion),
          .m_axi_aruser    (m_mc_axi4[ch].aruser),
          .m_axi_arvalid   (m_mc_axi4[ch].arvalid),
          .m_axi_arready   (m_mc_axi4_resp[ch].arready),

          .m_axi_rid       (m_mc_axi4_resp[ch].rid),
          .m_axi_rdata     (m_mc_axi4_resp[ch].rdata),
          .m_axi_rresp     (m_mc_axi4_resp[ch].rresp),
          .m_axi_rlast     (m_mc_axi4_resp[ch].rlast),
          .m_axi_ruser     (m_mc_axi4_resp[ch].ruser),
          .m_axi_rvalid    (m_mc_axi4_resp[ch].rvalid),
          .m_axi_rready    (m_mc_axi4[ch].rready),

          // Config interface (only on channel 0)
          .cfg_axil_awaddr (cfg_axil_awaddr),
          .cfg_axil_awvalid(cfg_axil_awvalid),
          .cfg_axil_awready(cfg_axil_awready),
          .cfg_axil_wdata  (cfg_axil_wdata),
          .cfg_axil_wstrb  (cfg_axil_wstrb),
          .cfg_axil_wvalid (cfg_axil_wvalid),
          .cfg_axil_wready (cfg_axil_wready),
          .cfg_axil_bresp  (cfg_axil_bresp),
          .cfg_axil_bvalid (cfg_axil_bvalid),
          .cfg_axil_bready (cfg_axil_bready),
          .cfg_axil_araddr (cfg_axil_araddr),
          .cfg_axil_arvalid(cfg_axil_arvalid),
          .cfg_axil_arready(cfg_axil_arready),
          .cfg_axil_rdata  (cfg_axil_rdata),
          .cfg_axil_rresp  (cfg_axil_rresp),
          .cfg_axil_rvalid (cfg_axil_rvalid),
          .cfg_axil_rready (cfg_axil_rready),

          // SourceID
          .cxl_sourceid    (cxl_sourceid),

          // Status
          .violation_irq   (violation_irq),
          .pmp_enabled     (pmp_enabled)
        );

      end else begin : gen_ch_bypass

        // For additional channels, bypass for now
        // (In production, share PMP config across channels)
        assign m_mc_axi4[ch]       = s_mc_axi4[ch];
        assign s_mc_axi4_resp[ch]  = m_mc_axi4_resp[ch];

      end

    end
  endgenerate

endmodule : zerocopy_pmp_wrapper
