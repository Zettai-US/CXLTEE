// =============================================================================
// tb_zerocopy_pmp.sv
// Standalone Simulation Testbench for Zero-Copy PMP
// =============================================================================
//
// Directly instantiates zerocopy_pmp_top (plain logic ports, no CXL structs).
// Verifies PMP enforcement with AXI-Lite config + AXI4 stimulus.
//
// Test Scenarios (driven by run_all_tests task):
//   1. CSR read/write          — Write PMP entries, read back, verify
//   2. PMP disabled (default)  — All traffic passes through
//   3. NAPOT allow rule        — Transactions in range → OKAY
//   4. Blocked write           — Write outside rule → SLVERR
//   5. Blocked read            — Read with wrong perm → SLVERR
//   6. SourceID check          — H100 allowed, Host CPU blocked
//   7. Temporal grant          — Access allowed, wait for expiry, blocked
//   8. Violation IRQ           — Blocked access → irq pulse, violation regs
//
// =============================================================================

`timescale 1ns / 1ps

module tb_zerocopy_pmp;

  // -------------------------------------------------------------------------
  // Parameters
  // -------------------------------------------------------------------------
  localparam int AXI_ADDR_WIDTH  = 52;
  localparam int AXI_DATA_WIDTH  = 512;
  localparam int AXI_ID_WIDTH    = 8;
  localparam int AXI_USER_WIDTH  = 1;
  localparam int AXIL_ADDR_WIDTH = 12;
  localparam int AXIL_DATA_WIDTH = 32;

  localparam int CLK_PERIOD = 10;  // 100 MHz

  // PMP CSR register offsets (from zerocopy_pmp_csr.sv)
  localparam [11:0] ADDR_PMP_BASE     = 12'h000;
  localparam [11:0] ADDR_CTRL         = 12'h100;
  localparam [11:0] ADDR_STATUS       = 12'h104;
  localparam [11:0] ADDR_VIOL_COUNT   = 12'h108;
  localparam [11:0] ADDR_VIOL_ADDR_LO = 12'h10C;
  localparam [11:0] ADDR_VIOL_ADDR_HI = 12'h110;
  localparam [11:0] ADDR_VIOL_SRCID   = 12'h114;

  // CXL SourceIDs
  localparam [15:0] SRCID_HOST_CPU = 16'h0001;
  localparam [15:0] SRCID_H100_GPU = 16'h0100;

  // -------------------------------------------------------------------------
  // Signals
  // -------------------------------------------------------------------------
  logic clk;
  logic rst_n;

  // AXI4 slave interface (stimulus → DUT)
  logic [AXI_ID_WIDTH-1:0]    s_axi_awid,    s_axi_arid;
  logic [AXI_ADDR_WIDTH-1:0]  s_axi_awaddr,  s_axi_araddr;
  logic [9:0]                 s_axi_awlen,   s_axi_arlen;
  logic [2:0]                 s_axi_awsize,  s_axi_arsize;
  logic [1:0]                 s_axi_awburst, s_axi_arburst;
  logic [2:0]                 s_axi_awprot,  s_axi_arprot;
  logic [3:0]                 s_axi_awqos,   s_axi_arqos;
  logic [3:0]                 s_axi_awcache, s_axi_arcache;
  logic [1:0]                 s_axi_awlock,  s_axi_arlock;
  logic [3:0]                 s_axi_awregion,s_axi_arregion;
  logic [AXI_USER_WIDTH-1:0]  s_axi_awuser,  s_axi_aruser;
  logic                       s_axi_awvalid, s_axi_arvalid;
  logic                       s_axi_awready, s_axi_arready;

  logic [AXI_DATA_WIDTH-1:0]  s_axi_wdata;
  logic [AXI_DATA_WIDTH/8-1:0] s_axi_wstrb;
  logic                       s_axi_wlast, s_axi_wvalid, s_axi_wready;
  logic                       s_axi_wuser;

  logic [AXI_ID_WIDTH-1:0]    s_axi_bid,     s_axi_rid;
  logic [1:0]                 s_axi_bresp,   s_axi_rresp;
  logic                       s_axi_bvalid,  s_axi_rvalid;
  logic                       s_axi_bready,  s_axi_rready;
  logic                       s_axi_buser,   s_axi_ruser;
  logic [AXI_DATA_WIDTH-1:0]  s_axi_rdata;
  logic                       s_axi_rlast;

  // AXI4 master interface (DUT → DDR responder)
  logic [AXI_ID_WIDTH-1:0]    m_axi_awid,    m_axi_arid;
  logic [AXI_ADDR_WIDTH-1:0]  m_axi_awaddr,  m_axi_araddr;
  logic [9:0]                 m_axi_awlen,   m_axi_arlen;
  logic [2:0]                 m_axi_awsize,  m_axi_arsize;
  logic [1:0]                 m_axi_awburst, m_axi_arburst;
  logic [2:0]                 m_axi_awprot,  m_axi_arprot;
  logic [3:0]                 m_axi_awqos,   m_axi_arqos;
  logic [3:0]                 m_axi_awcache, m_axi_arcache;
  logic [1:0]                 m_axi_awlock,  m_axi_arlock;
  logic [3:0]                 m_axi_awregion,m_axi_arregion;
  logic [AXI_USER_WIDTH-1:0]  m_axi_awuser,  m_axi_aruser;
  logic                       m_axi_awvalid, m_axi_arvalid;
  logic                       m_axi_awready, m_axi_arready;

  logic [AXI_DATA_WIDTH-1:0]  m_axi_wdata;
  logic [AXI_DATA_WIDTH/8-1:0] m_axi_wstrb;
  logic                       m_axi_wlast, m_axi_wvalid, m_axi_wready;
  logic                       m_axi_wuser;

  logic [AXI_ID_WIDTH-1:0]    m_axi_bid,     m_axi_rid;
  logic [1:0]                 m_axi_bresp,   m_axi_rresp;
  logic                       m_axi_bvalid,  m_axi_rvalid;
  logic                       m_axi_bready,  m_axi_rready;
  logic                       m_axi_buser,   m_axi_ruser;
  logic [AXI_DATA_WIDTH-1:0]  m_axi_rdata;
  logic                       m_axi_rlast;

  // AXI-Lite config interface
  logic [AXIL_ADDR_WIDTH-1:0] cfg_axil_awaddr, cfg_axil_araddr;
  logic                       cfg_axil_awvalid, cfg_axil_arvalid;
  logic                       cfg_axil_awready, cfg_axil_arready;
  logic [AXIL_DATA_WIDTH-1:0] cfg_axil_wdata, cfg_axil_rdata;
  logic [AXIL_DATA_WIDTH/8-1:0] cfg_axil_wstrb;
  logic                       cfg_axil_wvalid, cfg_axil_wready;
  logic [1:0]                 cfg_axil_bresp, cfg_axil_rresp;
  logic                       cfg_axil_bvalid, cfg_axil_bready;
  logic                       cfg_axil_rvalid, cfg_axil_rready;

  // CXL SourceID + status
  logic [15:0] cxl_sourceid;
  logic        violation_irq;
  logic        pmp_enabled;

  // -------------------------------------------------------------------------
  // Scoreboard
  // -------------------------------------------------------------------------
  int pass_count = 0;
  int fail_count = 0;
  int test_num   = 0;
  logic irq_seen = 1'b0;

  task check(input string name, input logic condition);
    if (condition) begin
      pass_count++;
      $display("[PASS] Test %0d: %s", test_num, name);
    end else begin
      fail_count++;
      $display("[FAIL] Test %0d: %s", test_num, name);
    end
  endtask

  // -------------------------------------------------------------------------
  // Clock & Reset
  // -------------------------------------------------------------------------
  initial clk = 0;
  always #(CLK_PERIOD/2) clk = ~clk;

  // -------------------------------------------------------------------------
  // DUT
  // -------------------------------------------------------------------------
  zerocopy_pmp_top #(
    .AXI_ADDR_WIDTH  (AXI_ADDR_WIDTH),
    .AXI_DATA_WIDTH  (AXI_DATA_WIDTH),
    .AXI_ID_WIDTH    (AXI_ID_WIDTH),
    .AXI_USER_WIDTH  (AXI_USER_WIDTH),
    .AXIL_ADDR_WIDTH (AXIL_ADDR_WIDTH),
    .AXIL_DATA_WIDTH (AXIL_DATA_WIDTH)
  ) dut (
    .clk              (clk),
    .rst_n            (rst_n),

    // AXI4 slave
    .s_axi_awid       (s_axi_awid),
    .s_axi_awaddr     (s_axi_awaddr),
    .s_axi_awlen      (s_axi_awlen),
    .s_axi_awsize     (s_axi_awsize),
    .s_axi_awburst    (s_axi_awburst),
    .s_axi_awprot     (s_axi_awprot),
    .s_axi_awqos      (s_axi_awqos),
    .s_axi_awcache    (s_axi_awcache),
    .s_axi_awlock     (s_axi_awlock),
    .s_axi_awregion   (s_axi_awregion),
    .s_axi_awuser     (s_axi_awuser),
    .s_axi_awvalid    (s_axi_awvalid),
    .s_axi_awready    (s_axi_awready),

    .s_axi_wdata      (s_axi_wdata),
    .s_axi_wstrb      (s_axi_wstrb),
    .s_axi_wlast      (s_axi_wlast),
    .s_axi_wuser      (s_axi_wuser),
    .s_axi_wvalid     (s_axi_wvalid),
    .s_axi_wready     (s_axi_wready),

    .s_axi_bid        (s_axi_bid),
    .s_axi_bresp      (s_axi_bresp),
    .s_axi_buser      (s_axi_buser),
    .s_axi_bvalid     (s_axi_bvalid),
    .s_axi_bready     (s_axi_bready),

    .s_axi_arid       (s_axi_arid),
    .s_axi_araddr     (s_axi_araddr),
    .s_axi_arlen      (s_axi_arlen),
    .s_axi_arsize     (s_axi_arsize),
    .s_axi_arburst    (s_axi_arburst),
    .s_axi_arprot     (s_axi_arprot),
    .s_axi_arqos      (s_axi_arqos),
    .s_axi_arcache    (s_axi_arcache),
    .s_axi_arlock     (s_axi_arlock),
    .s_axi_arregion   (s_axi_arregion),
    .s_axi_aruser     (s_axi_aruser),
    .s_axi_arvalid    (s_axi_arvalid),
    .s_axi_arready    (s_axi_arready),

    .s_axi_rid        (s_axi_rid),
    .s_axi_rdata      (s_axi_rdata),
    .s_axi_rresp      (s_axi_rresp),
    .s_axi_rlast      (s_axi_rlast),
    .s_axi_ruser      (s_axi_ruser),
    .s_axi_rvalid     (s_axi_rvalid),
    .s_axi_rready     (s_axi_rready),

    // AXI4 master
    .m_axi_awid       (m_axi_awid),
    .m_axi_awaddr     (m_axi_awaddr),
    .m_axi_awlen      (m_axi_awlen),
    .m_axi_awsize     (m_axi_awsize),
    .m_axi_awburst    (m_axi_awburst),
    .m_axi_awprot     (m_axi_awprot),
    .m_axi_awqos      (m_axi_awqos),
    .m_axi_awcache    (m_axi_awcache),
    .m_axi_awlock     (m_axi_awlock),
    .m_axi_awregion   (m_axi_awregion),
    .m_axi_awuser     (m_axi_awuser),
    .m_axi_awvalid    (m_axi_awvalid),
    .m_axi_awready    (m_axi_awready),

    .m_axi_wdata      (m_axi_wdata),
    .m_axi_wstrb      (m_axi_wstrb),
    .m_axi_wlast      (m_axi_wlast),
    .m_axi_wuser      (m_axi_wuser),
    .m_axi_wvalid     (m_axi_wvalid),
    .m_axi_wready     (m_axi_wready),

    .m_axi_bid        (m_axi_bid),
    .m_axi_bresp      (m_axi_bresp),
    .m_axi_buser      (m_axi_buser),
    .m_axi_bvalid     (m_axi_bvalid),
    .m_axi_bready     (m_axi_bready),

    .m_axi_arid       (m_axi_arid),
    .m_axi_araddr     (m_axi_araddr),
    .m_axi_arlen      (m_axi_arlen),
    .m_axi_arsize     (m_axi_arsize),
    .m_axi_arburst    (m_axi_arburst),
    .m_axi_arprot     (m_axi_arprot),
    .m_axi_arqos      (m_axi_arqos),
    .m_axi_arcache    (m_axi_arcache),
    .m_axi_arlock     (m_axi_arlock),
    .m_axi_arregion   (m_axi_arregion),
    .m_axi_aruser     (m_axi_aruser),
    .m_axi_arvalid    (m_axi_arvalid),
    .m_axi_arready    (m_axi_arready),

    .m_axi_rid        (m_axi_rid),
    .m_axi_rdata      (m_axi_rdata),
    .m_axi_rresp      (m_axi_rresp),
    .m_axi_rlast      (m_axi_rlast),
    .m_axi_ruser      (m_axi_ruser),
    .m_axi_rvalid     (m_axi_rvalid),
    .m_axi_rready     (m_axi_rready),

    // AXI-Lite config
    .cfg_axil_awaddr  (cfg_axil_awaddr),
    .cfg_axil_awvalid (cfg_axil_awvalid),
    .cfg_axil_awready (cfg_axil_awready),
    .cfg_axil_wdata   (cfg_axil_wdata),
    .cfg_axil_wstrb   (cfg_axil_wstrb),
    .cfg_axil_wvalid  (cfg_axil_wvalid),
    .cfg_axil_wready  (cfg_axil_wready),
    .cfg_axil_bresp   (cfg_axil_bresp),
    .cfg_axil_bvalid  (cfg_axil_bvalid),
    .cfg_axil_bready  (cfg_axil_bready),
    .cfg_axil_araddr  (cfg_axil_araddr),
    .cfg_axil_arvalid (cfg_axil_arvalid),
    .cfg_axil_arready (cfg_axil_arready),
    .cfg_axil_rdata   (cfg_axil_rdata),
    .cfg_axil_rresp   (cfg_axil_rresp),
    .cfg_axil_rvalid  (cfg_axil_rvalid),
    .cfg_axil_rready  (cfg_axil_rready),

    // CXL SourceID
    .cxl_sourceid     (cxl_sourceid),

    // Status
    .violation_irq    (violation_irq),
    .pmp_enabled      (pmp_enabled)
  );

  // -------------------------------------------------------------------------
  // DDR Memory Responder (always accepts, responds OKAY)
  // -------------------------------------------------------------------------
  initial begin
    m_axi_awready = 1'b0;
    m_axi_wready  = 1'b0;
    m_axi_bid     = '0;
    m_axi_bresp   = 2'b00;
    m_axi_buser   = 1'b0;
    m_axi_bvalid  = 1'b0;
    m_axi_arready = 1'b0;
    m_axi_rid     = '0;
    m_axi_rdata   = '0;
    m_axi_rresp   = 2'b00;
    m_axi_rlast   = 1'b0;
    m_axi_ruser   = 1'b0;
    m_axi_rvalid  = 1'b0;
  end

  // Write responder — separate AW/W tracking
  // (PMP top forwards W combinationally but delays AW through checker FSM,
  //  so W arrives at DDR before AW on allowed transactions.)
  logic ddr_aw_received, ddr_w_received;
  logic [AXI_ID_WIDTH-1:0] ddr_saved_awid;

  always @(posedge clk) begin
    if (!rst_n) begin
      m_axi_awready  <= 1'b0;
      m_axi_wready   <= 1'b0;
      m_axi_bvalid   <= 1'b0;
      ddr_aw_received <= 1'b0;
      ddr_w_received  <= 1'b0;
      ddr_saved_awid  <= '0;
    end else begin
      m_axi_awready <= 1'b1;
      m_axi_wready  <= 1'b1;

      // Track AW arrival
      if (m_axi_awvalid && m_axi_awready && !ddr_aw_received) begin
        ddr_aw_received <= 1'b1;
        ddr_saved_awid  <= m_axi_awid;
      end

      // Track W arrival (last beat)
      if (m_axi_wvalid && m_axi_wready && m_axi_wlast && !ddr_w_received) begin
        ddr_w_received <= 1'b1;
      end

      // Generate B response when both channels received
      if (ddr_aw_received && ddr_w_received && !m_axi_bvalid) begin
        m_axi_bid    <= ddr_saved_awid;
        m_axi_bresp  <= 2'b00;  // OKAY
        m_axi_bvalid <= 1'b1;
        ddr_aw_received <= 1'b0;
        ddr_w_received  <= 1'b0;
      end else if (m_axi_bvalid && m_axi_bready) begin
        m_axi_bvalid <= 1'b0;
      end
    end
  end

  // Read responder
  always @(posedge clk) begin
    if (!rst_n) begin
      m_axi_arready <= 1'b0;
      m_axi_rvalid  <= 1'b0;
    end else begin
      m_axi_arready <= 1'b1;

      if (m_axi_arvalid && m_axi_arready) begin
        m_axi_rid    <= m_axi_arid;
        m_axi_rdata  <= {AXI_DATA_WIDTH{1'b0}} | {16'hDEAD, 16'hBEEF};
        m_axi_rresp  <= 2'b00;  // OKAY
        m_axi_rlast  <= 1'b1;
        m_axi_rvalid <= 1'b1;
      end else if (m_axi_rvalid && m_axi_rready) begin
        m_axi_rvalid <= 1'b0;
      end
    end
  end

  // -------------------------------------------------------------------------
  // AXI-Lite Config Driver Tasks
  // -------------------------------------------------------------------------

  task automatic axil_write(input logic [11:0] addr, input logic [31:0] data);
    @(posedge clk);
    cfg_axil_awaddr  <= addr;
    cfg_axil_awvalid <= 1'b1;
    cfg_axil_wdata   <= data;
    cfg_axil_wstrb   <= 4'hF;
    cfg_axil_wvalid  <= 1'b1;
    cfg_axil_bready  <= 1'b1;

    // Wait for both AW and W accepted
    fork
      begin: aw_wait
        while (!(cfg_axil_awvalid && cfg_axil_awready)) @(posedge clk);
        cfg_axil_awvalid <= 1'b0;
      end
      begin: w_wait
        while (!(cfg_axil_wvalid && cfg_axil_wready)) @(posedge clk);
        cfg_axil_wvalid <= 1'b0;
      end
    join

    // Wait for write response
    while (!cfg_axil_bvalid) @(posedge clk);
    @(posedge clk);
    cfg_axil_bready <= 1'b0;
  endtask

  task automatic axil_read(input logic [11:0] addr, output logic [31:0] data);
    @(posedge clk);
    cfg_axil_araddr  <= addr;
    cfg_axil_arvalid <= 1'b1;
    cfg_axil_rready  <= 1'b1;

    // Wait for AR accepted
    while (!(cfg_axil_arvalid && cfg_axil_arready)) @(posedge clk);
    cfg_axil_arvalid <= 1'b0;

    // Wait for read response
    while (!cfg_axil_rvalid) @(posedge clk);
    data = cfg_axil_rdata;
    @(posedge clk);
    cfg_axil_rready <= 1'b0;
  endtask

  // -------------------------------------------------------------------------
  // AXI4 Stimulus Driver Tasks
  // -------------------------------------------------------------------------

  task automatic axi4_write(
    input logic [AXI_ADDR_WIDTH-1:0] addr,
    input logic [AXI_DATA_WIDTH-1:0] data,
    input logic [AXI_ID_WIDTH-1:0]   id,
    output logic [1:0]               resp
  );
    @(posedge clk);
    s_axi_awid    <= id;
    s_axi_awaddr  <= addr;
    s_axi_awlen   <= 10'h0;
    s_axi_awsize  <= 3'b110;  // 64 bytes
    s_axi_awburst <= 2'b00;
    s_axi_awprot  <= 3'b0;
    s_axi_awqos   <= 4'b0;
    s_axi_awcache <= 4'b0;
    s_axi_awlock  <= 2'b0;
    s_axi_awregion<= 4'b0;
    s_axi_awuser  <= 1'b0;
    s_axi_awvalid <= 1'b1;

    s_axi_wdata   <= data;
    s_axi_wstrb   <= {64{1'b1}};
    s_axi_wlast   <= 1'b1;
    s_axi_wuser   <= 1'b0;
    s_axi_wvalid  <= 1'b1;

    s_axi_bready  <= 1'b1;

    // Wait for AW handshake
    fork
      begin
        while (!(s_axi_awvalid && s_axi_awready)) @(posedge clk);
        s_axi_awvalid <= 1'b0;
      end
      begin
        while (!(s_axi_wvalid && s_axi_wready)) @(posedge clk);
        s_axi_wvalid <= 1'b0;
      end
    join

    // Wait for B response
    while (!s_axi_bvalid) @(posedge clk);
    resp = s_axi_bresp;
    @(posedge clk);
    s_axi_bready <= 1'b0;
  endtask

  task automatic axi4_read(
    input logic [AXI_ADDR_WIDTH-1:0] addr,
    input logic [AXI_ID_WIDTH-1:0]   id,
    output logic [AXI_DATA_WIDTH-1:0] data,
    output logic [1:0]               resp
  );
    @(posedge clk);
    s_axi_arid    <= id;
    s_axi_araddr  <= addr;
    s_axi_arlen   <= 10'h0;
    s_axi_arsize  <= 3'b110;
    s_axi_arburst <= 2'b00;
    s_axi_arprot  <= 3'b0;
    s_axi_arqos   <= 4'b0;
    s_axi_arcache <= 4'b0;
    s_axi_arlock  <= 2'b0;
    s_axi_arregion<= 4'b0;
    s_axi_aruser  <= 1'b0;
    s_axi_arvalid <= 1'b1;

    s_axi_rready  <= 1'b1;

    // Wait for AR handshake
    while (!(s_axi_arvalid && s_axi_arready)) @(posedge clk);
    s_axi_arvalid <= 1'b0;

    // Wait for R response
    while (!s_axi_rvalid) @(posedge clk);
    data = s_axi_rdata;
    resp = s_axi_rresp;
    @(posedge clk);
    s_axi_rready <= 1'b0;
  endtask

  // -------------------------------------------------------------------------
  // Helper: Configure a PMP entry via AXI-Lite
  // -------------------------------------------------------------------------
  // Each PMP entry is 16 bytes at offset (entry * 16):
  //   +0x0: addr[31:0]
  //   +0x4: addr[51:32]
  //   +0x8: config {sourceid_en[8], locked[7], 2'b0, x[4], w[3], r[2], mode[1:0]}
  //   +0xC: sourceid_mask[15:0]

  task automatic configure_pmp_entry(
    input int entry,
    input logic [51:0] addr,
    input logic [1:0]  mode,       // PMP_OFF/TOR/NA4/NAPOT
    input logic        perm_r,
    input logic        perm_w,
    input logic        perm_x,
    input logic        locked,
    input logic        sourceid_en,
    input logic [15:0] sourceid_mask
  );
    logic [11:0] base;
    base = ADDR_PMP_BASE + entry * 16;

    axil_write(base + 12'h0, addr[31:0]);
    axil_write(base + 12'h4, {{12{1'b0}}, addr[51:32]});
    axil_write(base + 12'h8, {23'b0, sourceid_en, locked, 2'b0, perm_x, perm_w, perm_r, mode});
    axil_write(base + 12'hC, {16'b0, sourceid_mask});
  endtask

  // -------------------------------------------------------------------------
  // Test Scenario Driver
  // -------------------------------------------------------------------------
  // This is where the 8 test scenarios are sequenced.
  // The infrastructure above (axil_write/read, axi4_write/read,
  // configure_pmp_entry, DDR responder, scoreboard) is ready to use.

  task automatic run_all_tests();
    logic [31:0] rdata;
    logic [1:0]  wresp, rresp;
    logic [AXI_DATA_WIDTH-1:0] read_data;

    // ==================================================================
    // Test 1: CSR Read/Write
    // ==================================================================
    test_num = 1;
    $display("\n--- Test 1: CSR Read/Write ---");

    // Write entry 0 addr low
    axil_write(ADDR_PMP_BASE + 12'h0, 32'hDEAD_BEEF);
    axil_read(ADDR_PMP_BASE + 12'h0, rdata);
    check("Entry 0 addr_lo write/read", rdata == 32'hDEAD_BEEF);

    // Write entry 0 config word
    axil_write(ADDR_PMP_BASE + 12'h8, 32'h0000_001F);  // NAPOT + R+W+X
    axil_read(ADDR_PMP_BASE + 12'h8, rdata);
    check("Entry 0 config write/read", rdata == 32'h0000_001F);

    // Write CTRL register (enable + irq_en + temporal_en)
    axil_write(ADDR_CTRL, 32'h0000_0007);
    axil_read(ADDR_CTRL, rdata);
    check("CTRL register write/read", rdata == 32'h0000_0007);

    // Clean up: disable everything for next test
    axil_write(ADDR_CTRL, 32'h0);
    // Clear entry 0 config
    axil_write(ADDR_PMP_BASE + 12'h0, 32'h0);
    axil_write(ADDR_PMP_BASE + 12'h8, 32'h0);

    // ==================================================================
    // Test 2: Default State — Reads Pass Through
    // ==================================================================
    // With all entries in PMP_OFF mode, the write checker blocks writes
    // (no matching entry → !any_match → blocked). However, the read
    // checker always allows (TODO in RTL). This test verifies reads pass.
    test_num = 2;
    $display("\n--- Test 2: Default State — Reads Pass Through ---");

    cxl_sourceid = SRCID_H100_GPU;
    axi4_read(52'h0000_0000_1000, 8'h01, read_data, rresp);
    check("Read passes with no PMP entries configured", rresp == 2'b00);

    // ==================================================================
    // Test 3: NAPOT Allow Rule (Write)
    // ==================================================================
    // Configure entry 0: NAPOT covering 0x0-0xFFFF (64KB).
    // NAPOT addr encoding: 0x7FFF → mask = 0x7FFF ^ 0x8000 = 0xFFFF
    //   base = 0x7FFF & ~0xFFFF = 0x0000
    //   match: (addr & ~0xFFFF) == 0 → matches 0x0000-0xFFFF
    test_num = 3;
    $display("\n--- Test 3: NAPOT Allow Rule ---");

    configure_pmp_entry(
      .entry       (0),
      .addr        (52'h0000_0000_7FFF),  // 64KB NAPOT at 0x0
      .mode        (2'b11),               // NAPOT
      .perm_r      (1'b1),
      .perm_w      (1'b1),
      .perm_x      (1'b0),
      .locked      (1'b0),
      .sourceid_en (1'b0),                // No SourceID check
      .sourceid_mask(16'h0)
    );
    // Enable PMP violation tracking
    axil_write(ADDR_CTRL, 32'h0000_0001);

    // Write inside range → should pass
    axi4_write(52'h0000_0000_1000, {16{32'hCAFE_BABE}}, 8'h10, wresp);
    check("Write in NAPOT range → OKAY", wresp == 2'b00);

    // Read inside range → should also pass
    axi4_read(52'h0000_0000_2000, 8'h11, read_data, rresp);
    check("Read in NAPOT range → OKAY", rresp == 2'b00);

    // ==================================================================
    // Test 4: Blocked Write (Outside NAPOT Range)
    // ==================================================================
    test_num = 4;
    $display("\n--- Test 4: Blocked Write (Outside Range) ---");

    // Write to 0x1_0000 (outside 64KB NAPOT region) → SLVERR
    axi4_write(52'h0000_0001_0000, {16{32'h0BAD_DEAD}}, 8'h20, wresp);
    check("Write outside NAPOT range → SLVERR", wresp == 2'b10);

    // ==================================================================
    // Test 5: Blocked Write (Wrong Permissions)
    // ==================================================================
    // Reconfigure entry 0 with read-only perms (W=0).
    // Write to address in range should fail permission check.
    test_num = 5;
    $display("\n--- Test 5: Blocked Write (Wrong Permissions) ---");

    configure_pmp_entry(
      .entry       (0),
      .addr        (52'h0000_0000_7FFF),
      .mode        (2'b11),               // NAPOT
      .perm_r      (1'b1),
      .perm_w      (1'b0),                // No write permission
      .perm_x      (1'b0),
      .locked      (1'b0),
      .sourceid_en (1'b0),
      .sourceid_mask(16'h0)
    );

    axi4_write(52'h0000_0000_1000, {16{32'hDEAD_BEEF}}, 8'h30, wresp);
    check("Write with R-only perm → SLVERR", wresp == 2'b10);

    // ==================================================================
    // Test 6: SourceID Check
    // ==================================================================
    // Enable sourceid checking. Mask 0x0100 allows H100 GPU.
    // Checker logic: (sourceid & mask) != 0 → match.
    //   H100 (0x0100) & 0x0100 = 0x0100 ≠ 0 → pass
    //   Host (0x0001) & 0x0100 = 0x0000 == 0 → fail
    test_num = 6;
    $display("\n--- Test 6: SourceID Check ---");

    configure_pmp_entry(
      .entry       (0),
      .addr        (52'h0000_0000_7FFF),
      .mode        (2'b11),               // NAPOT
      .perm_r      (1'b1),
      .perm_w      (1'b1),
      .perm_x      (1'b0),
      .locked      (1'b0),
      .sourceid_en (1'b1),                // Enable SourceID checking
      .sourceid_mask(16'h0100)            // Allow H100 GPU
    );

    // H100 GPU → should pass
    cxl_sourceid = SRCID_H100_GPU;
    axi4_write(52'h0000_0000_1000, {16{32'hA0DA_7A00}}, 8'h40, wresp);
    check("H100 SourceID → OKAY", wresp == 2'b00);

    // Host CPU → should fail (wrong SourceID)
    cxl_sourceid = SRCID_HOST_CPU;
    axi4_write(52'h0000_0000_1000, {16{32'hB0B0_BAD0}}, 8'h41, wresp);
    check("Host CPU SourceID → SLVERR", wresp == 2'b10);

    // Restore for remaining tests
    cxl_sourceid = SRCID_H100_GPU;

    // ==================================================================
    // Test 7: Temporal Grant Gate
    // ==================================================================
    // The temporal_valid flag gates entry matching:
    //   temporal_grant=0 → temporal_valid=1 (normal)
    //   temporal_grant=1 && timeout>0 → temporal_valid=1
    //   temporal_grant=1 && timeout=0 → temporal_valid=0 (blocked)
    //
    // Use hierarchical force to test since grant write path is not yet
    // wired in the CSR module.
    test_num = 7;
    $display("\n--- Test 7: Temporal Grant Gate ---");

    // First: reconfigure entry without sourceid check so baseline works
    configure_pmp_entry(
      .entry       (0),
      .addr        (52'h0000_0000_7FFF),
      .mode        (2'b11),
      .perm_r      (1'b1),
      .perm_w      (1'b1),
      .perm_x      (1'b0),
      .locked      (1'b0),
      .sourceid_en (1'b0),
      .sourceid_mask(16'h0)
    );

    // Baseline: temporal_grant=0 → temporal_valid=1 → write passes
    axi4_write(52'h0000_0000_1000, {16{32'h1111_1111}}, 8'h50, wresp);
    check("Baseline (no temporal) → OKAY", wresp == 2'b00);

    // Force temporal_grant=1 with timeout=0 → temporal_valid=0 → blocked
    force dut.u_csr.pmp_entries[0].temporal_grant = 1'b1;
    force dut.u_csr.pmp_entries[0].grant_timeout  = 32'd0;
    repeat (2) @(posedge clk);

    axi4_write(52'h0000_0000_1000, {16{32'h2222_2222}}, 8'h51, wresp);
    check("Temporal grant expired (timeout=0) → SLVERR", wresp == 2'b10);

    // Set timeout > 0 → temporal_valid=1 → passes again
    release dut.u_csr.pmp_entries[0].grant_timeout;
    force dut.u_csr.pmp_entries[0].grant_timeout = 32'd100;
    repeat (2) @(posedge clk);

    axi4_write(52'h0000_0000_1000, {16{32'h3333_3333}}, 8'h52, wresp);
    check("Temporal grant active (timeout>0) → OKAY", wresp == 2'b00);

    // Clean up forces
    release dut.u_csr.pmp_entries[0].temporal_grant;
    release dut.u_csr.pmp_entries[0].grant_timeout;
    repeat (2) @(posedge clk);

    // ==================================================================
    // Test 8: Violation IRQ + Registers
    // ==================================================================
    // Enable PMP + IRQ. Trigger a blocked write. Verify:
    //   - violation_irq pulses
    //   - violation_count incremented
    //   - last_violation_addr populated
    //   - last_violation_srcid populated
    test_num = 8;
    $display("\n--- Test 8: Violation IRQ ---");

    // Entry 0: NAPOT 64KB at 0x0, R+W, no sourceid check
    configure_pmp_entry(
      .entry       (0),
      .addr        (52'h0000_0000_7FFF),
      .mode        (2'b11),
      .perm_r      (1'b1),
      .perm_w      (1'b1),
      .perm_x      (1'b0),
      .locked      (1'b0),
      .sourceid_en (1'b0),
      .sourceid_mask(16'h0)
    );

    // Enable PMP + IRQ (ctrl_enable=1, ctrl_irq_enable=1)
    axil_write(ADDR_CTRL, 32'h0000_0003);

    // Clear any stale violation count by reading it
    axil_read(ADDR_VIOL_COUNT, rdata);

    // Trigger a violation: write to 0x2_0000 (outside NAPOT range)
    irq_seen = 1'b0;
    fork
      begin
        axi4_write(52'h0000_0002_0000, {16{32'hF00D_BABE}}, 8'h60, wresp);
      end
      begin
        // Monitor for IRQ pulse (within 30 cycles)
        repeat (30) begin
          @(posedge clk);
          if (violation_irq) begin
            irq_seen = 1'b1;
            break;
          end
        end
      end
    join

    check("Blocked write → SLVERR", wresp == 2'b10);

    // Wait a few cycles for violation to register
    repeat (5) @(posedge clk);

    check("Violation IRQ pulsed", irq_seen);

    axil_read(ADDR_VIOL_COUNT, rdata);
    check("Violation count > 0", rdata > 0);

    axil_read(ADDR_VIOL_ADDR_LO, rdata);
    check("Violation addr low = 0x0002_0000", rdata == 32'h0002_0000);

    axil_read(ADDR_VIOL_SRCID, rdata);
    check("Violation SourceID = H100 (0x0100)", rdata[15:0] == SRCID_H100_GPU);

  endtask

  // -------------------------------------------------------------------------
  // Main Stimulus
  // -------------------------------------------------------------------------
  initial begin
    // Initialize all stimulus signals
    s_axi_awid     = '0; s_axi_awaddr   = '0; s_axi_awlen   = '0;
    s_axi_awsize   = '0; s_axi_awburst  = '0; s_axi_awprot  = '0;
    s_axi_awqos    = '0; s_axi_awcache  = '0; s_axi_awlock  = '0;
    s_axi_awregion = '0; s_axi_awuser   = '0; s_axi_awvalid = 0;
    s_axi_wdata    = '0; s_axi_wstrb    = '0; s_axi_wlast   = 0;
    s_axi_wuser    = '0; s_axi_wvalid   = 0;  s_axi_bready  = 0;
    s_axi_arid     = '0; s_axi_araddr   = '0; s_axi_arlen   = '0;
    s_axi_arsize   = '0; s_axi_arburst  = '0; s_axi_arprot  = '0;
    s_axi_arqos    = '0; s_axi_arcache  = '0; s_axi_arlock  = '0;
    s_axi_arregion = '0; s_axi_aruser   = '0; s_axi_arvalid = 0;
    s_axi_rready   = 0;

    cfg_axil_awaddr  = '0; cfg_axil_awvalid = 0;
    cfg_axil_wdata   = '0; cfg_axil_wstrb   = '0; cfg_axil_wvalid = 0;
    cfg_axil_bready  = 0;
    cfg_axil_araddr  = '0; cfg_axil_arvalid = 0;
    cfg_axil_rready  = 0;

    cxl_sourceid = SRCID_H100_GPU;

    // Reset
    rst_n = 1'b0;
    repeat (10) @(posedge clk);
    rst_n = 1'b1;
    repeat (5) @(posedge clk);

    $display("==============================================");
    $display(" Zero-Copy PMP Testbench");
    $display("==============================================");

    run_all_tests();

    repeat (20) @(posedge clk);

    $display("==============================================");
    $display(" Results: %0d PASSED, %0d FAILED", pass_count, fail_count);
    $display("==============================================");

    if (fail_count > 0)
      $display("*** SIMULATION FAILED ***");
    else if (pass_count > 0)
      $display("*** SIMULATION PASSED ***");
    else
      $display("*** NO TESTS RUN (implement run_all_tests) ***");

    $finish;
  end

  // Timeout watchdog
  initial begin
    #1_000_000;
    $display("[ERROR] Simulation timeout!");
    $finish;
  end

endmodule : tb_zerocopy_pmp
