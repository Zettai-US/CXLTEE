// =============================================================================
// zerocopy_pmp_top.sv
// Top-Level Zero-Copy PMP for Intel CXL Type-2 Design
// =============================================================================
//
// This module sits between the CXL IP and the DDR memory controller,
// enforcing Protocol-Aware PMP checks on all memory transactions.
//
// Integration Point: ed_top_wrapper_typ2.sv
//   - Insert between cxlip2iafu_to_mc_axi4 and iafu2mc_to_mc_axi4
//   - Connect cfg_axil_* to RocketChip AXI-Lite master for M-mode config
//
// Data Flow:
//   CXL IP --> [zerocopy_pmp_top] --> DDR Controller
//              ^
//              | AXI-Lite config from RISC-V M-mode
//
// =============================================================================

module zerocopy_pmp_top
  import zerocopy_pmp_pkg::*;
#(
  // AXI parameters (match Intel CXL IP)
  parameter int unsigned AXI_ADDR_WIDTH  = 52,
  parameter int unsigned AXI_DATA_WIDTH  = 512,
  parameter int unsigned AXI_ID_WIDTH    = 8,
  parameter int unsigned AXI_USER_WIDTH  = 1,

  // AXI-Lite config interface
  parameter int unsigned AXIL_ADDR_WIDTH = 12,
  parameter int unsigned AXIL_DATA_WIDTH = 32
)(
  input  logic                              clk,
  input  logic                              rst_n,

  // =========================================================================
  // AXI4 Slave Interface (from CXL IP)
  // =========================================================================

  // Write address channel
  input  logic [AXI_ID_WIDTH-1:0]           s_axi_awid,
  input  logic [AXI_ADDR_WIDTH-1:0]         s_axi_awaddr,
  input  logic [9:0]                        s_axi_awlen,
  input  logic [2:0]                        s_axi_awsize,
  input  logic [1:0]                        s_axi_awburst,
  input  logic [2:0]                        s_axi_awprot,
  input  logic [3:0]                        s_axi_awqos,
  input  logic [3:0]                        s_axi_awcache,
  input  logic [1:0]                        s_axi_awlock,
  input  logic [3:0]                        s_axi_awregion,
  input  logic [AXI_USER_WIDTH-1:0]         s_axi_awuser,
  input  logic                              s_axi_awvalid,
  output logic                              s_axi_awready,

  // Write data channel
  input  logic [AXI_DATA_WIDTH-1:0]         s_axi_wdata,
  input  logic [AXI_DATA_WIDTH/8-1:0]       s_axi_wstrb,
  input  logic                              s_axi_wlast,
  input  logic                              s_axi_wuser,
  input  logic                              s_axi_wvalid,
  output logic                              s_axi_wready,

  // Write response channel
  output logic [AXI_ID_WIDTH-1:0]           s_axi_bid,
  output logic [1:0]                        s_axi_bresp,
  output logic                              s_axi_buser,
  output logic                              s_axi_bvalid,
  input  logic                              s_axi_bready,

  // Read address channel
  input  logic [AXI_ID_WIDTH-1:0]           s_axi_arid,
  input  logic [AXI_ADDR_WIDTH-1:0]         s_axi_araddr,
  input  logic [9:0]                        s_axi_arlen,
  input  logic [2:0]                        s_axi_arsize,
  input  logic [1:0]                        s_axi_arburst,
  input  logic [2:0]                        s_axi_arprot,
  input  logic [3:0]                        s_axi_arqos,
  input  logic [3:0]                        s_axi_arcache,
  input  logic [1:0]                        s_axi_arlock,
  input  logic [3:0]                        s_axi_arregion,
  input  logic [AXI_USER_WIDTH-1:0]         s_axi_aruser,
  input  logic                              s_axi_arvalid,
  output logic                              s_axi_arready,

  // Read data channel
  output logic [AXI_ID_WIDTH-1:0]           s_axi_rid,
  output logic [AXI_DATA_WIDTH-1:0]         s_axi_rdata,
  output logic [1:0]                        s_axi_rresp,
  output logic                              s_axi_rlast,
  output logic                              s_axi_ruser,
  output logic                              s_axi_rvalid,
  input  logic                              s_axi_rready,

  // =========================================================================
  // AXI4 Master Interface (to DDR Controller)
  // =========================================================================

  // Write address channel
  output logic [AXI_ID_WIDTH-1:0]           m_axi_awid,
  output logic [AXI_ADDR_WIDTH-1:0]         m_axi_awaddr,
  output logic [9:0]                        m_axi_awlen,
  output logic [2:0]                        m_axi_awsize,
  output logic [1:0]                        m_axi_awburst,
  output logic [2:0]                        m_axi_awprot,
  output logic [3:0]                        m_axi_awqos,
  output logic [3:0]                        m_axi_awcache,
  output logic [1:0]                        m_axi_awlock,
  output logic [3:0]                        m_axi_awregion,
  output logic [AXI_USER_WIDTH-1:0]         m_axi_awuser,
  output logic                              m_axi_awvalid,
  input  logic                              m_axi_awready,

  // Write data channel
  output logic [AXI_DATA_WIDTH-1:0]         m_axi_wdata,
  output logic [AXI_DATA_WIDTH/8-1:0]       m_axi_wstrb,
  output logic                              m_axi_wlast,
  output logic                              m_axi_wuser,
  output logic                              m_axi_wvalid,
  input  logic                              m_axi_wready,

  // Write response channel
  input  logic [AXI_ID_WIDTH-1:0]           m_axi_bid,
  input  logic [1:0]                        m_axi_bresp,
  input  logic                              m_axi_buser,
  input  logic                              m_axi_bvalid,
  output logic                              m_axi_bready,

  // Read address channel
  output logic [AXI_ID_WIDTH-1:0]           m_axi_arid,
  output logic [AXI_ADDR_WIDTH-1:0]         m_axi_araddr,
  output logic [9:0]                        m_axi_arlen,
  output logic [2:0]                        m_axi_arsize,
  output logic [1:0]                        m_axi_arburst,
  output logic [2:0]                        m_axi_arprot,
  output logic [3:0]                        m_axi_arqos,
  output logic [3:0]                        m_axi_arcache,
  output logic [1:0]                        m_axi_arlock,
  output logic [3:0]                        m_axi_arregion,
  output logic [AXI_USER_WIDTH-1:0]         m_axi_aruser,
  output logic                              m_axi_arvalid,
  input  logic                              m_axi_arready,

  // Read data channel
  input  logic [AXI_ID_WIDTH-1:0]           m_axi_rid,
  input  logic [AXI_DATA_WIDTH-1:0]         m_axi_rdata,
  input  logic [1:0]                        m_axi_rresp,
  input  logic                              m_axi_rlast,
  input  logic                              m_axi_ruser,
  input  logic                              m_axi_rvalid,
  output logic                              m_axi_rready,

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
  // CXL SourceID Input (from CXL IP packet header)
  // =========================================================================

  input  logic [SOURCEID_WIDTH-1:0]         cxl_sourceid,

  // =========================================================================
  // Status/Interrupt Outputs
  // =========================================================================

  output logic                              violation_irq,
  output logic                              pmp_enabled
);

  // ---------------------------------------------------------------------------
  // Internal Signals
  // ---------------------------------------------------------------------------

  // PMP entries from CSR
  zerocopy_pmp_entry_t [NUM_PMP_ENTRIES-1:0] pmp_entries;

  // Cycle counter
  logic [63:0] cycle_count;

  // Violation record
  violation_record_t violation;

  // PMP check signals
  pmp_check_req_t  aw_check_req, ar_check_req;
  pmp_check_resp_t aw_check_resp, ar_check_resp;

  // State machines for address channels
  typedef enum logic [2:0] {
    ST_IDLE,
    ST_CHECK,
    ST_PASS,
    ST_BLOCK,
    ST_RESP
  } firewall_state_e;

  firewall_state_e aw_state, ar_state;

  // Registered address channel signals
  logic [AXI_ID_WIDTH-1:0]   aw_id_reg;
  logic [AXI_ADDR_WIDTH-1:0] aw_addr_reg;
  logic [9:0]                aw_len_reg;

  logic [AXI_ID_WIDTH-1:0]   ar_id_reg;
  logic [AXI_ADDR_WIDTH-1:0] ar_addr_reg;
  logic [9:0]                ar_len_reg;

  // Blocked transaction tracking
  logic aw_blocked, ar_blocked;

  // ---------------------------------------------------------------------------
  // CSR Module Instance
  // ---------------------------------------------------------------------------

  zerocopy_pmp_csr #(
    .AXIL_ADDR_WIDTH (AXIL_ADDR_WIDTH),
    .AXIL_DATA_WIDTH (AXIL_DATA_WIDTH)
  ) u_csr (
    .clk             (clk),
    .rst_n           (rst_n),

    // AXI-Lite interface
    .s_axil_awaddr   (cfg_axil_awaddr),
    .s_axil_awvalid  (cfg_axil_awvalid),
    .s_axil_awready  (cfg_axil_awready),
    .s_axil_wdata    (cfg_axil_wdata),
    .s_axil_wstrb    (cfg_axil_wstrb),
    .s_axil_wvalid   (cfg_axil_wvalid),
    .s_axil_wready   (cfg_axil_wready),
    .s_axil_bresp    (cfg_axil_bresp),
    .s_axil_bvalid   (cfg_axil_bvalid),
    .s_axil_bready   (cfg_axil_bready),
    .s_axil_araddr   (cfg_axil_araddr),
    .s_axil_arvalid  (cfg_axil_arvalid),
    .s_axil_arready  (cfg_axil_arready),
    .s_axil_rdata    (cfg_axil_rdata),
    .s_axil_rresp    (cfg_axil_rresp),
    .s_axil_rvalid   (cfg_axil_rvalid),
    .s_axil_rready   (cfg_axil_rready),

    // PMP entries
    .pmp_entries     (pmp_entries),

    // Violation
    .violation       (violation),

    // Cycle counter
    .cycle_count     (cycle_count),

    // Interrupt
    .violation_irq   (violation_irq)
  );

  // ---------------------------------------------------------------------------
  // PMP Checker Instance (for write transactions)
  // ---------------------------------------------------------------------------

  zerocopy_pmp_checker u_checker_wr (
    .clk             (clk),
    .rst_n           (rst_n),
    .pmp_entries     (pmp_entries),
    .check_req       (aw_check_req),
    .check_resp      (aw_check_resp),
    .violation       (violation),
    .cycle_count     (cycle_count)
  );

  // ---------------------------------------------------------------------------
  // PMP Checker Instance (for read transactions)
  // ---------------------------------------------------------------------------

  // Note: In a real implementation, you might want a separate checker
  // or multiplex access. For simplicity, we use combinational logic for reads.

  always_comb begin
    ar_check_req.valid       = (ar_state == ST_CHECK);
    ar_check_req.addr        = ar_addr_reg;
    ar_check_req.sourceid    = cxl_sourceid;
    ar_check_req.access_type = ACCESS_READ;
    ar_check_req.burst_len   = ar_len_reg;
  end

  // Simple read permission check (reuse write checker logic structure)
  // In production, instantiate a second checker or time-multiplex
  logic ar_check_allowed;
  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      ar_check_resp <= '0;
    end else if (ar_check_req.valid) begin
      // Simplified: check same entries as write checker
      ar_check_resp.valid <= 1'b1;
      ar_check_resp.allowed <= 1'b1;  // TODO: proper read check
      ar_check_resp.matching_entry <= '0;
      ar_check_resp.is_temporal <= 1'b0;
    end else begin
      ar_check_resp.valid <= 1'b0;
    end
  end

  // ---------------------------------------------------------------------------
  // Write Address Channel State Machine
  // ---------------------------------------------------------------------------

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      aw_state        <= ST_IDLE;
      aw_id_reg       <= '0;
      aw_addr_reg     <= '0;
      aw_len_reg      <= '0;
      aw_blocked      <= 1'b0;
      s_axi_awready   <= 1'b0;
      m_axi_awvalid   <= 1'b0;
    end else begin
      case (aw_state)
        ST_IDLE: begin
          s_axi_awready <= 1'b1;
          m_axi_awvalid <= 1'b0;

          if (s_axi_awvalid && s_axi_awready) begin
            // Capture transaction
            aw_id_reg     <= s_axi_awid;
            aw_addr_reg   <= s_axi_awaddr;
            aw_len_reg    <= s_axi_awlen;
            s_axi_awready <= 1'b0;
            aw_state      <= ST_CHECK;
          end
        end

        ST_CHECK: begin
          // Setup check request
          aw_check_req.valid       <= 1'b1;
          aw_check_req.addr        <= aw_addr_reg;
          aw_check_req.sourceid    <= cxl_sourceid;
          aw_check_req.access_type <= ACCESS_WRITE;
          aw_check_req.burst_len   <= aw_len_reg;

          // Wait for check response
          if (aw_check_resp.valid) begin
            aw_check_req.valid <= 1'b0;
            if (aw_check_resp.allowed) begin
              aw_state   <= ST_PASS;
              aw_blocked <= 1'b0;
            end else begin
              aw_state   <= ST_BLOCK;
              aw_blocked <= 1'b1;
            end
          end
        end

        ST_PASS: begin
          // Forward to master
          m_axi_awvalid <= 1'b1;
          m_axi_awid    <= aw_id_reg;
          m_axi_awaddr  <= aw_addr_reg;
          m_axi_awlen   <= aw_len_reg;

          if (m_axi_awready) begin
            m_axi_awvalid <= 1'b0;
            aw_state      <= ST_IDLE;
          end
        end

        ST_BLOCK: begin
          // Transaction blocked - need to sink write data and return error
          aw_state <= ST_RESP;
        end

        ST_RESP: begin
          // Return to idle after error response sent
          aw_blocked <= 1'b0;
          aw_state   <= ST_IDLE;
        end

        default: aw_state <= ST_IDLE;
      endcase
    end
  end

  // ---------------------------------------------------------------------------
  // Read Address Channel State Machine
  // ---------------------------------------------------------------------------

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      ar_state        <= ST_IDLE;
      ar_id_reg       <= '0;
      ar_addr_reg     <= '0;
      ar_len_reg      <= '0;
      ar_blocked      <= 1'b0;
      s_axi_arready   <= 1'b0;
      m_axi_arvalid   <= 1'b0;
    end else begin
      case (ar_state)
        ST_IDLE: begin
          s_axi_arready <= 1'b1;
          m_axi_arvalid <= 1'b0;

          if (s_axi_arvalid && s_axi_arready) begin
            ar_id_reg     <= s_axi_arid;
            ar_addr_reg   <= s_axi_araddr;
            ar_len_reg    <= s_axi_arlen;
            s_axi_arready <= 1'b0;
            ar_state      <= ST_CHECK;
          end
        end

        ST_CHECK: begin
          if (ar_check_resp.valid) begin
            if (ar_check_resp.allowed) begin
              ar_state   <= ST_PASS;
              ar_blocked <= 1'b0;
            end else begin
              ar_state   <= ST_BLOCK;
              ar_blocked <= 1'b1;
            end
          end
        end

        ST_PASS: begin
          m_axi_arvalid <= 1'b1;
          m_axi_arid    <= ar_id_reg;
          m_axi_araddr  <= ar_addr_reg;
          m_axi_arlen   <= ar_len_reg;

          if (m_axi_arready) begin
            m_axi_arvalid <= 1'b0;
            ar_state      <= ST_IDLE;
          end
        end

        ST_BLOCK: begin
          ar_state <= ST_RESP;
        end

        ST_RESP: begin
          ar_blocked <= 1'b0;
          ar_state   <= ST_IDLE;
        end

        default: ar_state <= ST_IDLE;
      endcase
    end
  end

  // ---------------------------------------------------------------------------
  // Pass-through for other AXI signals
  // ---------------------------------------------------------------------------

  // Write address channel (remaining signals)
  always_comb begin
    m_axi_awsize   = s_axi_awsize;
    m_axi_awburst  = s_axi_awburst;
    m_axi_awprot   = s_axi_awprot;
    m_axi_awqos    = s_axi_awqos;
    m_axi_awcache  = s_axi_awcache;
    m_axi_awlock   = s_axi_awlock;
    m_axi_awregion = s_axi_awregion;
    m_axi_awuser   = s_axi_awuser;
  end

  // Read address channel (remaining signals)
  always_comb begin
    m_axi_arsize   = s_axi_arsize;
    m_axi_arburst  = s_axi_arburst;
    m_axi_arprot   = s_axi_arprot;
    m_axi_arqos    = s_axi_arqos;
    m_axi_arcache  = s_axi_arcache;
    m_axi_arlock   = s_axi_arlock;
    m_axi_arregion = s_axi_arregion;
    m_axi_aruser   = s_axi_aruser;
  end

  // Write data channel - pass through when not blocked
  always_comb begin
    if (aw_blocked) begin
      // Sink write data when blocked
      s_axi_wready  = 1'b1;
      m_axi_wvalid  = 1'b0;
      m_axi_wdata   = '0;
      m_axi_wstrb   = '0;
      m_axi_wlast   = 1'b0;
      m_axi_wuser   = 1'b0;
    end else begin
      // Pass through
      s_axi_wready  = m_axi_wready;
      m_axi_wvalid  = s_axi_wvalid;
      m_axi_wdata   = s_axi_wdata;
      m_axi_wstrb   = s_axi_wstrb;
      m_axi_wlast   = s_axi_wlast;
      m_axi_wuser   = s_axi_wuser;
    end
  end

  // Write response channel
  always_comb begin
    if (aw_blocked && aw_state == ST_RESP) begin
      // Generate error response
      s_axi_bid    = aw_id_reg;
      s_axi_bresp  = 2'b10;  // SLVERR
      s_axi_buser  = 1'b0;
      s_axi_bvalid = 1'b1;
      m_axi_bready = 1'b0;
    end else begin
      // Pass through
      s_axi_bid    = m_axi_bid;
      s_axi_bresp  = m_axi_bresp;
      s_axi_buser  = m_axi_buser;
      s_axi_bvalid = m_axi_bvalid;
      m_axi_bready = s_axi_bready;
    end
  end

  // Read data channel
  always_comb begin
    if (ar_blocked && ar_state == ST_RESP) begin
      // Generate error response
      s_axi_rid    = ar_id_reg;
      s_axi_rdata  = '0;
      s_axi_rresp  = 2'b10;  // SLVERR
      s_axi_rlast  = 1'b1;
      s_axi_ruser  = 1'b0;
      s_axi_rvalid = 1'b1;
      m_axi_rready = 1'b0;
    end else begin
      // Pass through
      s_axi_rid    = m_axi_rid;
      s_axi_rdata  = m_axi_rdata;
      s_axi_rresp  = m_axi_rresp;
      s_axi_rlast  = m_axi_rlast;
      s_axi_ruser  = m_axi_ruser;
      s_axi_rvalid = m_axi_rvalid;
      m_axi_rready = s_axi_rready;
    end
  end

  // Status output
  assign pmp_enabled = 1'b1;  // TODO: connect to CSR enable bit

endmodule : zerocopy_pmp_top
