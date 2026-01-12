// =============================================================================
// zerocopy_pmp_csr.sv
// CSR Interface for Zero-Copy PMP Configuration
// =============================================================================
//
// This module provides an AXI-Lite interface for M-mode firmware to configure
// the Protocol-Aware PMP entries and manage temporal grants.
//
// Register Map (32-bit aligned):
//   0x000-0x0FF : PMP Entry 0-15 configuration (16 bytes per entry)
//   0x100       : Control register
//   0x104       : Status register
//   0x108       : Violation count
//   0x10C       : Last violation address (low)
//   0x110       : Last violation address (high)
//   0x114       : Last violation SourceID
//   0x118       : Grant request register
//   0x11C       : Grant response register
//   0x120       : Cycle counter (low)
//   0x124       : Cycle counter (high)
//
// =============================================================================

module zerocopy_pmp_csr
  import zerocopy_pmp_pkg::*;
#(
  parameter int unsigned AXIL_ADDR_WIDTH = 12,
  parameter int unsigned AXIL_DATA_WIDTH = 32
)(
  input  logic                              clk,
  input  logic                              rst_n,

  // AXI-Lite slave interface
  input  logic [AXIL_ADDR_WIDTH-1:0]        s_axil_awaddr,
  input  logic                              s_axil_awvalid,
  output logic                              s_axil_awready,

  input  logic [AXIL_DATA_WIDTH-1:0]        s_axil_wdata,
  input  logic [AXIL_DATA_WIDTH/8-1:0]      s_axil_wstrb,
  input  logic                              s_axil_wvalid,
  output logic                              s_axil_wready,

  output logic [1:0]                        s_axil_bresp,
  output logic                              s_axil_bvalid,
  input  logic                              s_axil_bready,

  input  logic [AXIL_ADDR_WIDTH-1:0]        s_axil_araddr,
  input  logic                              s_axil_arvalid,
  output logic                              s_axil_arready,

  output logic [AXIL_DATA_WIDTH-1:0]        s_axil_rdata,
  output logic [1:0]                        s_axil_rresp,
  output logic                              s_axil_rvalid,
  input  logic                              s_axil_rready,

  // PMP entries output (to checker)
  output zerocopy_pmp_entry_t [NUM_PMP_ENTRIES-1:0] pmp_entries,

  // Violation input (from checker)
  input  violation_record_t                 violation,

  // Cycle counter
  output logic [63:0]                       cycle_count,

  // Interrupt output
  output logic                              violation_irq
);

  // ---------------------------------------------------------------------------
  // Register addresses
  // ---------------------------------------------------------------------------

  localparam ADDR_PMP_BASE     = 12'h000;  // 16 entries * 16 bytes = 0x100
  localparam ADDR_CTRL         = 12'h100;
  localparam ADDR_STATUS       = 12'h104;
  localparam ADDR_VIOL_COUNT   = 12'h108;
  localparam ADDR_VIOL_ADDR_LO = 12'h10C;
  localparam ADDR_VIOL_ADDR_HI = 12'h110;
  localparam ADDR_VIOL_SRCID   = 12'h114;
  localparam ADDR_GRANT_REQ    = 12'h118;
  localparam ADDR_GRANT_RESP   = 12'h11C;
  localparam ADDR_CYCLE_LO     = 12'h120;
  localparam ADDR_CYCLE_HI     = 12'h124;

  // ---------------------------------------------------------------------------
  // Internal Registers
  // ---------------------------------------------------------------------------

  // Control register bits
  logic        ctrl_enable;
  logic        ctrl_irq_enable;
  logic        ctrl_temporal_enable;

  // Status register
  logic [31:0] violation_count;
  logic [ADDR_WIDTH-1:0] last_violation_addr;
  logic [SOURCEID_WIDTH-1:0] last_violation_srcid;

  // AXI-Lite state machine
  typedef enum logic [1:0] {
    IDLE,
    WRITE_RESP,
    READ_RESP
  } axil_state_e;

  axil_state_e state;
  logic [AXIL_ADDR_WIDTH-1:0] addr_reg;
  logic [AXIL_DATA_WIDTH-1:0] wdata_reg;

  // ---------------------------------------------------------------------------
  // Cycle Counter
  // ---------------------------------------------------------------------------

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      cycle_count <= '0;
    end else begin
      cycle_count <= cycle_count + 1'b1;
    end
  end

  // ---------------------------------------------------------------------------
  // Temporal Grant Timeout Decrement
  // ---------------------------------------------------------------------------

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      for (int i = 0; i < NUM_PMP_ENTRIES; i++) begin
        pmp_entries[i].grant_timeout <= '0;
        pmp_entries[i].temporal_grant <= 1'b0;
      end
    end else if (ctrl_temporal_enable) begin
      for (int i = 0; i < NUM_PMP_ENTRIES; i++) begin
        if (pmp_entries[i].temporal_grant && pmp_entries[i].grant_timeout > 0) begin
          pmp_entries[i].grant_timeout <= pmp_entries[i].grant_timeout - 1'b1;
          if (pmp_entries[i].grant_timeout == 1) begin
            // Grant expired - revoke
            pmp_entries[i].temporal_grant <= 1'b0;
          end
        end
      end
    end
  end

  // ---------------------------------------------------------------------------
  // Violation Tracking
  // ---------------------------------------------------------------------------

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      violation_count     <= '0;
      last_violation_addr <= '0;
      last_violation_srcid<= '0;
      violation_irq       <= 1'b0;
    end else begin
      violation_irq <= 1'b0;  // Pulse

      if (violation.valid && ctrl_enable) begin
        violation_count     <= violation_count + 1'b1;
        last_violation_addr <= violation.addr;
        last_violation_srcid<= violation.sourceid;

        if (ctrl_irq_enable) begin
          violation_irq <= 1'b1;
        end
      end
    end
  end

  // ---------------------------------------------------------------------------
  // AXI-Lite State Machine
  // ---------------------------------------------------------------------------

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      state          <= IDLE;
      addr_reg       <= '0;
      wdata_reg      <= '0;
      s_axil_awready <= 1'b0;
      s_axil_wready  <= 1'b0;
      s_axil_bvalid  <= 1'b0;
      s_axil_bresp   <= 2'b00;
      s_axil_arready <= 1'b0;
      s_axil_rvalid  <= 1'b0;
      s_axil_rresp   <= 2'b00;
      s_axil_rdata   <= '0;

      // Initialize control
      ctrl_enable          <= 1'b0;
      ctrl_irq_enable      <= 1'b0;
      ctrl_temporal_enable <= 1'b0;

      // Initialize PMP entries to disabled
      for (int i = 0; i < NUM_PMP_ENTRIES; i++) begin
        pmp_entries[i].addr        <= '0;
        pmp_entries[i].addr_mode   <= PMP_OFF;
        pmp_entries[i].perm        <= '0;
        pmp_entries[i].locked      <= 1'b0;
        pmp_entries[i].sourceid_en <= 1'b0;
        pmp_entries[i].sourceid_mask <= '0;
      end

    end else begin
      // Default assignments
      s_axil_awready <= 1'b0;
      s_axil_wready  <= 1'b0;
      s_axil_arready <= 1'b0;

      case (state)
        IDLE: begin
          // Write transaction
          if (s_axil_awvalid && s_axil_wvalid) begin
            s_axil_awready <= 1'b1;
            s_axil_wready  <= 1'b1;
            addr_reg       <= s_axil_awaddr;
            wdata_reg      <= s_axil_wdata;
            state          <= WRITE_RESP;
          end
          // Read transaction
          else if (s_axil_arvalid) begin
            s_axil_arready <= 1'b1;
            addr_reg       <= s_axil_araddr;
            state          <= READ_RESP;
          end
        end

        WRITE_RESP: begin
          s_axil_bvalid <= 1'b1;
          s_axil_bresp  <= 2'b00;  // OKAY

          // Process write
          if (addr_reg >= ADDR_PMP_BASE && addr_reg < ADDR_CTRL) begin
            // PMP entry write
            automatic int entry_idx = (addr_reg - ADDR_PMP_BASE) >> 4;  // 16 bytes per entry
            automatic int reg_offset = (addr_reg - ADDR_PMP_BASE) & 4'hF;

            if (entry_idx < NUM_PMP_ENTRIES && !pmp_entries[entry_idx].locked) begin
              case (reg_offset)
                4'h0: pmp_entries[entry_idx].addr[31:0]  <= wdata_reg;
                4'h4: pmp_entries[entry_idx].addr[ADDR_WIDTH-1:32] <= wdata_reg[ADDR_WIDTH-33:0];
                4'h8: begin
                  pmp_entries[entry_idx].addr_mode   <= pmp_addr_mode_e'(wdata_reg[1:0]);
                  pmp_entries[entry_idx].perm.r      <= wdata_reg[2];
                  pmp_entries[entry_idx].perm.w      <= wdata_reg[3];
                  pmp_entries[entry_idx].perm.x      <= wdata_reg[4];
                  pmp_entries[entry_idx].locked      <= wdata_reg[7];
                  pmp_entries[entry_idx].sourceid_en <= wdata_reg[8];
                end
                4'hC: pmp_entries[entry_idx].sourceid_mask <= wdata_reg[SOURCEID_WIDTH-1:0];
              endcase
            end
          end else begin
            case (addr_reg)
              ADDR_CTRL: begin
                ctrl_enable          <= wdata_reg[0];
                ctrl_irq_enable      <= wdata_reg[1];
                ctrl_temporal_enable <= wdata_reg[2];
              end
              // Other registers are read-only or handled specially
            endcase
          end

          if (s_axil_bready) begin
            s_axil_bvalid <= 1'b0;
            state         <= IDLE;
          end
        end

        READ_RESP: begin
          s_axil_rvalid <= 1'b1;
          s_axil_rresp  <= 2'b00;  // OKAY

          // Process read
          if (addr_reg >= ADDR_PMP_BASE && addr_reg < ADDR_CTRL) begin
            automatic int entry_idx = (addr_reg - ADDR_PMP_BASE) >> 4;
            automatic int reg_offset = (addr_reg - ADDR_PMP_BASE) & 4'hF;

            if (entry_idx < NUM_PMP_ENTRIES) begin
              case (reg_offset)
                4'h0: s_axil_rdata <= pmp_entries[entry_idx].addr[31:0];
                4'h4: s_axil_rdata <= {{(32-(ADDR_WIDTH-32)){1'b0}},
                                       pmp_entries[entry_idx].addr[ADDR_WIDTH-1:32]};
                4'h8: s_axil_rdata <= {23'b0,
                                       pmp_entries[entry_idx].sourceid_en,
                                       pmp_entries[entry_idx].locked,
                                       2'b0,
                                       pmp_entries[entry_idx].perm.x,
                                       pmp_entries[entry_idx].perm.w,
                                       pmp_entries[entry_idx].perm.r,
                                       pmp_entries[entry_idx].addr_mode};
                4'hC: s_axil_rdata <= {{(32-SOURCEID_WIDTH){1'b0}},
                                       pmp_entries[entry_idx].sourceid_mask};
                default: s_axil_rdata <= '0;
              endcase
            end else begin
              s_axil_rdata <= '0;
            end
          end else begin
            case (addr_reg)
              ADDR_CTRL:         s_axil_rdata <= {29'b0, ctrl_temporal_enable,
                                                  ctrl_irq_enable, ctrl_enable};
              ADDR_STATUS:       s_axil_rdata <= {31'b0, ctrl_enable};
              ADDR_VIOL_COUNT:   s_axil_rdata <= violation_count;
              ADDR_VIOL_ADDR_LO: s_axil_rdata <= last_violation_addr[31:0];
              ADDR_VIOL_ADDR_HI: s_axil_rdata <= {{(32-(ADDR_WIDTH-32)){1'b0}},
                                                  last_violation_addr[ADDR_WIDTH-1:32]};
              ADDR_VIOL_SRCID:   s_axil_rdata <= {{(32-SOURCEID_WIDTH){1'b0}},
                                                  last_violation_srcid};
              ADDR_CYCLE_LO:     s_axil_rdata <= cycle_count[31:0];
              ADDR_CYCLE_HI:     s_axil_rdata <= cycle_count[63:32];
              default:           s_axil_rdata <= '0;
            endcase
          end

          if (s_axil_rready) begin
            s_axil_rvalid <= 1'b0;
            state         <= IDLE;
          end
        end

        default: state <= IDLE;
      endcase
    end
  end

endmodule : zerocopy_pmp_csr
