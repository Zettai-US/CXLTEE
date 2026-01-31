// =============================================================================
// axi4_to_axil_pmp_decoder.sv
// AXI4 Address Decoder + AXI4-to-AXI-Lite Bridge for PMP Config
// =============================================================================
//
// Sits between RISC-V rv64_qsys DDR master and the downstream afu_axi signals.
// Uses addr[34] (MSB of 35-bit address) to route:
//
//   addr[34] == 0  →  DDR Memory  (combinational pass-through, zero latency)
//   addr[34] == 1  →  PMP CSR     (AXI4 → AXI-Lite conversion via FSM)
//
// Address Map:
//   0x0_0000_0000 - 0x3_FFFF_FFFF : DDR Memory
//   0x4_0000_0000 - 0x4_0000_0FFF : PMP CSR registers (4KB)
//
// Bus Width Adaptation:
//   RISC-V side:  35-bit addr, 512-bit data, 12-bit ID
//   PMP AXI-Lite: 12-bit addr, 32-bit data
//
// =============================================================================

module axi4_to_axil_pmp_decoder #(
  parameter int unsigned AXI_ADDR_WIDTH  = 35,
  parameter int unsigned AXI_DATA_WIDTH  = 512,
  parameter int unsigned AXI_ID_WIDTH    = 12,
  parameter int unsigned AXI_STRB_WIDTH  = AXI_DATA_WIDTH / 8,
  parameter int unsigned AXIL_ADDR_WIDTH = 12,
  parameter int unsigned AXIL_DATA_WIDTH = 32
)(
  input  logic                              clk,
  input  logic                              rst_n,

  // =========================================================================
  // AXI4 Slave Interface (from rv64_qsys.ddr4_mm_*)
  // =========================================================================

  // Write address channel
  input  logic [AXI_ID_WIDTH-1:0]           s_axi_awid,
  input  logic [AXI_ADDR_WIDTH-1:0]         s_axi_awaddr,
  input  logic                              s_axi_awvalid,
  output logic                              s_axi_awready,

  // Write data channel
  input  logic [AXI_DATA_WIDTH-1:0]         s_axi_wdata,
  input  logic [AXI_STRB_WIDTH-1:0]         s_axi_wstrb,
  input  logic                              s_axi_wlast,
  input  logic                              s_axi_wvalid,
  output logic                              s_axi_wready,

  // Write response channel
  output logic [AXI_ID_WIDTH-1:0]           s_axi_bid,
  output logic [1:0]                        s_axi_bresp,
  output logic                              s_axi_bvalid,
  input  logic                              s_axi_bready,

  // Read address channel
  input  logic [AXI_ID_WIDTH-1:0]           s_axi_arid,
  input  logic [AXI_ADDR_WIDTH-1:0]         s_axi_araddr,
  input  logic                              s_axi_arvalid,
  output logic                              s_axi_arready,

  // Read data channel
  output logic [AXI_ID_WIDTH-1:0]           s_axi_rid,
  output logic [AXI_DATA_WIDTH-1:0]         s_axi_rdata,
  output logic [1:0]                        s_axi_rresp,
  output logic                              s_axi_rlast,
  output logic                              s_axi_rvalid,
  input  logic                              s_axi_rready,

  // =========================================================================
  // AXI4 Master Interface (to DDR / afu_axi_*)
  // =========================================================================

  // Write address channel
  output logic [AXI_ID_WIDTH-1:0]           m_axi_awid,
  output logic [AXI_ADDR_WIDTH-1:0]         m_axi_awaddr,
  output logic                              m_axi_awvalid,
  input  logic                              m_axi_awready,

  // Write data channel
  output logic [AXI_DATA_WIDTH-1:0]         m_axi_wdata,
  output logic [AXI_STRB_WIDTH-1:0]         m_axi_wstrb,
  output logic                              m_axi_wlast,
  output logic                              m_axi_wvalid,
  input  logic                              m_axi_wready,

  // Write response channel
  input  logic [AXI_ID_WIDTH-1:0]           m_axi_bid,
  input  logic [1:0]                        m_axi_bresp,
  input  logic                              m_axi_bvalid,
  output logic                              m_axi_bready,

  // Read address channel
  output logic [AXI_ID_WIDTH-1:0]           m_axi_arid,
  output logic [AXI_ADDR_WIDTH-1:0]         m_axi_araddr,
  output logic                              m_axi_arvalid,
  input  logic                              m_axi_arready,

  // Read data channel
  input  logic [AXI_ID_WIDTH-1:0]           m_axi_rid,
  input  logic [AXI_DATA_WIDTH-1:0]         m_axi_rdata,
  input  logic [1:0]                        m_axi_rresp,
  input  logic                              m_axi_rlast,
  input  logic                              m_axi_rvalid,
  output logic                              m_axi_rready,

  // =========================================================================
  // AXI-Lite Master Interface (to PMP CSR: cfg_axil_*)
  // =========================================================================

  output logic [AXIL_ADDR_WIDTH-1:0]        cfg_axil_awaddr,
  output logic                              cfg_axil_awvalid,
  input  logic                              cfg_axil_awready,

  output logic [AXIL_DATA_WIDTH-1:0]        cfg_axil_wdata,
  output logic [AXIL_DATA_WIDTH/8-1:0]      cfg_axil_wstrb,
  output logic                              cfg_axil_wvalid,
  input  logic                              cfg_axil_wready,

  input  logic [1:0]                        cfg_axil_bresp,
  input  logic                              cfg_axil_bvalid,
  output logic                              cfg_axil_bready,

  output logic [AXIL_ADDR_WIDTH-1:0]        cfg_axil_araddr,
  output logic                              cfg_axil_arvalid,
  input  logic                              cfg_axil_arready,

  input  logic [AXIL_DATA_WIDTH-1:0]        cfg_axil_rdata,
  input  logic [1:0]                        cfg_axil_rresp,
  input  logic                              cfg_axil_rvalid,
  output logic                              cfg_axil_rready
);

  // ---------------------------------------------------------------------------
  // Address decode: bit 34 selects DDR (0) vs PMP CSR (1)
  // ---------------------------------------------------------------------------

  localparam int unsigned DECODE_BIT = AXI_ADDR_WIDTH - 1;  // bit 34

  wire aw_is_cfg = s_axi_awaddr[DECODE_BIT];
  wire ar_is_cfg = s_axi_araddr[DECODE_BIT];

  // ---------------------------------------------------------------------------
  // FSM States
  // ---------------------------------------------------------------------------

  typedef enum logic [2:0] {
    IDLE,
    AXL_WRITE,      // Drive AXI-Lite write address + data
    AXL_WRESP,      // Wait for AXI-Lite write response
    AXL_READ,       // Drive AXI-Lite read address
    AXL_RRESP       // Wait for AXI-Lite read response
  } state_e;

  state_e state_q, state_d;

  // Latched transaction info for CSR path
  logic [AXI_ID_WIDTH-1:0]    saved_id_q;
  logic [AXIL_ADDR_WIDTH-1:0] saved_addr_q;
  logic [AXIL_DATA_WIDTH-1:0] saved_wdata_q;
  logic [AXIL_DATA_WIDTH/8-1:0] saved_wstrb_q;
  logic                        saved_is_write_q;

  // AXI-Lite handshake tracking
  logic axl_aw_done_q, axl_w_done_q;

  // ---------------------------------------------------------------------------
  // DDR Path: Combinational pass-through when FSM is IDLE or handling CSR
  //
  // When the FSM is busy with a CSR transaction, DDR traffic is stalled by
  // deasserting awready/arready on the slave side. This is safe because the
  // RISC-V core issues ordered transactions on the single ddr4_mm port.
  // ---------------------------------------------------------------------------

  // Write address channel — DDR pass-through
  always_comb begin
    if (!aw_is_cfg && state_q == IDLE) begin
      // DDR: direct pass-through
      m_axi_awid    = s_axi_awid;
      m_axi_awaddr  = s_axi_awaddr;
      m_axi_awvalid = s_axi_awvalid;
      s_axi_awready = m_axi_awready;
    end else if (aw_is_cfg && state_q == IDLE) begin
      // CSR: accept on slave side, block DDR master
      m_axi_awid    = '0;
      m_axi_awaddr  = '0;
      m_axi_awvalid = 1'b0;
      s_axi_awready = s_axi_wvalid;  // accept when both AW and W present
    end else begin
      // FSM busy: stall slave, idle master
      m_axi_awid    = '0;
      m_axi_awaddr  = '0;
      m_axi_awvalid = 1'b0;
      s_axi_awready = 1'b0;
    end
  end

  // Write data channel — DDR pass-through
  always_comb begin
    if (!aw_is_cfg && state_q == IDLE) begin
      m_axi_wdata  = s_axi_wdata;
      m_axi_wstrb  = s_axi_wstrb;
      m_axi_wlast  = s_axi_wlast;
      m_axi_wvalid = s_axi_wvalid;
      s_axi_wready = m_axi_wready;
    end else if (aw_is_cfg && state_q == IDLE) begin
      m_axi_wdata  = '0;
      m_axi_wstrb  = '0;
      m_axi_wlast  = 1'b0;
      m_axi_wvalid = 1'b0;
      s_axi_wready = s_axi_awvalid;  // accept when both AW and W present
    end else begin
      m_axi_wdata  = '0;
      m_axi_wstrb  = '0;
      m_axi_wlast  = 1'b0;
      m_axi_wvalid = 1'b0;
      s_axi_wready = 1'b0;
    end
  end

  // Write response channel — DDR pass-through or FSM-generated
  always_comb begin
    if (state_q == AXL_WRESP && cfg_axil_bvalid) begin
      // CSR write response: generate AXI4 B from AXI-Lite B
      s_axi_bid    = saved_id_q;
      s_axi_bresp  = cfg_axil_bresp;
      s_axi_bvalid = 1'b1;
      m_axi_bready = 1'b0;
    end else begin
      // DDR: pass-through
      s_axi_bid    = m_axi_bid;
      s_axi_bresp  = m_axi_bresp;
      s_axi_bvalid = m_axi_bvalid;
      m_axi_bready = s_axi_bready;
    end
  end

  // Read address channel — DDR pass-through
  always_comb begin
    if (!ar_is_cfg && state_q == IDLE) begin
      m_axi_arid    = s_axi_arid;
      m_axi_araddr  = s_axi_araddr;
      m_axi_arvalid = s_axi_arvalid;
      s_axi_arready = m_axi_arready;
    end else if (ar_is_cfg && state_q == IDLE) begin
      m_axi_arid    = '0;
      m_axi_araddr  = '0;
      m_axi_arvalid = 1'b0;
      s_axi_arready = 1'b1;  // accept immediately, FSM will handle
    end else begin
      m_axi_arid    = '0;
      m_axi_araddr  = '0;
      m_axi_arvalid = 1'b0;
      s_axi_arready = 1'b0;
    end
  end

  // Read data channel — DDR pass-through or FSM-generated
  always_comb begin
    if (state_q == AXL_RRESP && cfg_axil_rvalid) begin
      // CSR read response: zero-extend 32→512 bit, single beat
      s_axi_rid    = saved_id_q;
      s_axi_rdata  = {{(AXI_DATA_WIDTH - AXIL_DATA_WIDTH){1'b0}}, cfg_axil_rdata};
      s_axi_rresp  = cfg_axil_rresp;
      s_axi_rlast  = 1'b1;
      s_axi_rvalid = 1'b1;
      m_axi_rready = 1'b0;
    end else begin
      // DDR: pass-through
      s_axi_rid    = m_axi_rid;
      s_axi_rdata  = m_axi_rdata;
      s_axi_rresp  = m_axi_rresp;
      s_axi_rlast  = m_axi_rlast;
      s_axi_rvalid = m_axi_rvalid;
      m_axi_rready = s_axi_rready;
    end
  end

  // ---------------------------------------------------------------------------
  // AXI-Lite Output Defaults (overridden by FSM)
  // ---------------------------------------------------------------------------

  always_comb begin
    // Defaults: idle
    cfg_axil_awaddr  = saved_addr_q;
    cfg_axil_awvalid = 1'b0;
    cfg_axil_wdata   = saved_wdata_q;
    cfg_axil_wstrb   = saved_wstrb_q;
    cfg_axil_wvalid  = 1'b0;
    cfg_axil_bready  = 1'b0;
    cfg_axil_araddr  = saved_addr_q;
    cfg_axil_arvalid = 1'b0;
    cfg_axil_rready  = 1'b0;

    case (state_q)
      AXL_WRITE: begin
        cfg_axil_awvalid = ~axl_aw_done_q;
        cfg_axil_wvalid  = ~axl_w_done_q;
      end

      AXL_WRESP: begin
        cfg_axil_bready = s_axi_bready;
      end

      AXL_READ: begin
        cfg_axil_arvalid = 1'b1;
      end

      AXL_RRESP: begin
        cfg_axil_rready = s_axi_rready;
      end

      default: ;
    endcase
  end

  // ---------------------------------------------------------------------------
  // FSM Sequential Logic
  // ---------------------------------------------------------------------------

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      state_q        <= IDLE;
      saved_id_q     <= '0;
      saved_addr_q   <= '0;
      saved_wdata_q  <= '0;
      saved_wstrb_q  <= '0;
      saved_is_write_q <= 1'b0;
      axl_aw_done_q  <= 1'b0;
      axl_w_done_q   <= 1'b0;
    end else begin
      case (state_q)

        IDLE: begin
          axl_aw_done_q <= 1'b0;
          axl_w_done_q  <= 1'b0;

          // CSR write: latch when both AW and W are valid
          if (s_axi_awvalid && s_axi_wvalid && aw_is_cfg) begin
            saved_id_q       <= s_axi_awid;
            saved_addr_q     <= s_axi_awaddr[AXIL_ADDR_WIDTH-1:0];
            saved_wdata_q    <= s_axi_wdata[AXIL_DATA_WIDTH-1:0];
            saved_wstrb_q    <= s_axi_wstrb[AXIL_DATA_WIDTH/8-1:0];
            saved_is_write_q <= 1'b1;
            state_q          <= AXL_WRITE;
          end
          // CSR read
          else if (s_axi_arvalid && ar_is_cfg) begin
            saved_id_q       <= s_axi_arid;
            saved_addr_q     <= s_axi_araddr[AXIL_ADDR_WIDTH-1:0];
            saved_is_write_q <= 1'b0;
            state_q          <= AXL_READ;
          end
        end

        AXL_WRITE: begin
          // Track independent AW/W handshakes (AXI-Lite allows separate)
          if (cfg_axil_awready && !axl_aw_done_q)
            axl_aw_done_q <= 1'b1;
          if (cfg_axil_wready && !axl_w_done_q)
            axl_w_done_q <= 1'b1;

          // Both channels complete → wait for response
          if ((axl_aw_done_q || cfg_axil_awready) &&
              (axl_w_done_q  || cfg_axil_wready)) begin
            state_q <= AXL_WRESP;
          end
        end

        AXL_WRESP: begin
          if (cfg_axil_bvalid && s_axi_bready)
            state_q <= IDLE;
        end

        AXL_READ: begin
          if (cfg_axil_arready)
            state_q <= AXL_RRESP;
        end

        AXL_RRESP: begin
          if (cfg_axil_rvalid && s_axi_rready)
            state_q <= IDLE;
        end

        default: state_q <= IDLE;

      endcase
    end
  end

endmodule : axi4_to_axil_pmp_decoder
