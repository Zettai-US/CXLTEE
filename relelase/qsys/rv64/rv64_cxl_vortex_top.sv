// rv64_cxl_vortex_top.sv
// Top-level module for CXL Type-2 with Vortex GPU
// Replaces RocketChip with Vortex GPU for massive parallelism

`include "cxl_memuring_pkg.sv"
`include "cxl_memuring_vortex_pkg.sv"
`include "cxl_ed_defines.svh.iv"

module rv64_cxl_vortex_top
    import cxl_memuring_pkg::*;
    import cxl_memuring_vortex_pkg::*;
    import ed_mc_axi_if_pkg::*;
    import mc_ecc_pkg::*;
    import cafu_common_pkg::*;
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
    input  wire                 USER_CLK,        // 100MHz user clock

    // =========================================================================
    // DDR4 Port 0 Interface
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
    // DDR4 Port 1 Interface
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

    // =========================================================================
    // Status LEDs
    // =========================================================================
    output wire                 LED_G_L,         // Green LED (active low)
    output wire                 LED_R_L,         // Red LED (active low)

    // =========================================================================
    // Debug Interface
    // =========================================================================
    inout  wire                 DEBUG_TP         // Test point
);

    // ========================================================================
    // Internal Signals
    // ========================================================================

    // Reference clock from PLL (routed through fabric)
    logic refclk_pll_out;
    logic refclk_pll_locked;

    // CXL IP clocks and resets
    logic cxl_clk;
    logic cxl_rst_n;

    // AVMM Interface (CXL IP to MMIO Controller)
    logic        avmm_clk;
    logic        avmm_reset_n;
    logic [21:0] avmm_address;
    logic        avmm_read;
    logic        avmm_write;
    logic [63:0] avmm_writedata;
    logic [63:0] avmm_readdata;
    logic        avmm_readdatavalid;
    logic        avmm_waitrequest;

    // CAFU AXI4-MM Port0 (Host Memory)
    logic [11:0]  cafu_port0_awid;
    logic [63:0]  cafu_port0_awaddr;
    logic [7:0]   cafu_port0_awlen;
    logic [2:0]   cafu_port0_awsize;
    logic [1:0]   cafu_port0_awburst;
    logic         cafu_port0_awlock;
    logic [3:0]   cafu_port0_awcache;
    logic [2:0]   cafu_port0_awprot;
    logic         cafu_port0_awvalid;
    logic         cafu_port0_awready;
    logic [511:0] cafu_port0_wdata;
    logic [63:0]  cafu_port0_wstrb;
    logic         cafu_port0_wlast;
    logic         cafu_port0_wvalid;
    logic         cafu_port0_wready;
    logic [11:0]  cafu_port0_bid;
    logic [1:0]   cafu_port0_bresp;
    logic         cafu_port0_bvalid;
    logic         cafu_port0_bready;
    logic [11:0]  cafu_port0_arid;
    logic [63:0]  cafu_port0_araddr;
    logic [7:0]   cafu_port0_arlen;
    logic [2:0]   cafu_port0_arsize;
    logic [1:0]   cafu_port0_arburst;
    logic         cafu_port0_arlock;
    logic [3:0]   cafu_port0_arcache;
    logic [2:0]   cafu_port0_arprot;
    logic         cafu_port0_arvalid;
    logic         cafu_port0_arready;
    logic [11:0]  cafu_port0_rid;
    logic [511:0] cafu_port0_rdata;
    logic [1:0]   cafu_port0_rresp;
    logic         cafu_port0_rlast;
    logic         cafu_port0_rvalid;
    logic         cafu_port0_rready;

    // CAFU AXI4-MM Port1 (Device Memory)
    logic [11:0]  cafu_port1_awid;
    logic [63:0]  cafu_port1_awaddr;
    logic [7:0]   cafu_port1_awlen;
    logic [2:0]   cafu_port1_awsize;
    logic [1:0]   cafu_port1_awburst;
    logic         cafu_port1_awlock;
    logic [3:0]   cafu_port1_awcache;
    logic [2:0]   cafu_port1_awprot;
    logic         cafu_port1_awvalid;
    logic         cafu_port1_awready;
    logic [511:0] cafu_port1_wdata;
    logic [63:0]  cafu_port1_wstrb;
    logic         cafu_port1_wlast;
    logic         cafu_port1_wvalid;
    logic         cafu_port1_wready;
    logic [11:0]  cafu_port1_bid;
    logic [1:0]   cafu_port1_bresp;
    logic         cafu_port1_bvalid;
    logic         cafu_port1_bready;
    logic [11:0]  cafu_port1_arid;
    logic [63:0]  cafu_port1_araddr;
    logic [7:0]   cafu_port1_arlen;
    logic [2:0]   cafu_port1_arsize;
    logic [1:0]   cafu_port1_arburst;
    logic         cafu_port1_arlock;
    logic [3:0]   cafu_port1_arcache;
    logic [2:0]   cafu_port1_arprot;
    logic         cafu_port1_arvalid;
    logic         cafu_port1_arready;
    logic [11:0]  cafu_port1_rid;
    logic [511:0] cafu_port1_rdata;
    logic [1:0]   cafu_port1_rresp;
    logic         cafu_port1_rlast;
    logic         cafu_port1_rvalid;
    logic         cafu_port1_rready;

    // Vortex 4-bit ID signals (for width conversion)
    logic [3:0]   vx_port0_awid;
    logic [3:0]   vx_port0_arid;
    logic [3:0]   vx_port1_awid;
    logic [3:0]   vx_port1_arid;

    // Vortex GPU signals
    logic        vortex_csr_valid;
    logic        vortex_csr_ready;
    logic [11:0] vortex_csr_addr;
    logic [63:0] vortex_csr_wdata;
    logic        vortex_csr_write;
    logic [63:0] vortex_csr_rdata;

    logic        kernel_launch_valid;
    logic        kernel_launch_ready;
    sqe_vx_t     kernel_desc;

    logic                     kernel_done;
    logic [63:0]              kernel_cycles;
    logic [63:0]              kernel_perf_counters[8];
    vortex_kernel_args_t      kernel_args;
    logic [31:0]              kernel_status;
    vortex_perf_counters_t    perf_counters;

    // ========================================================================
    // Performance Counter and Kernel Args Wiring
    // ========================================================================
    // Connect kernel_cycles from perf_counters
    assign kernel_cycles = perf_counters.cycles;

    // Connect kernel_perf_counters array from perf_counters struct
    assign kernel_perf_counters[0] = perf_counters.cycles;
    assign kernel_perf_counters[1] = perf_counters.instrs;
    assign kernel_perf_counters[2] = perf_counters.mem_reads;
    assign kernel_perf_counters[3] = perf_counters.mem_writes;
    assign kernel_perf_counters[4] = perf_counters.cache_hits;
    assign kernel_perf_counters[5] = perf_counters.cache_misses;
    assign kernel_perf_counters[6] = perf_counters.branch_taken;
    assign kernel_perf_counters[7] = perf_counters.branch_not_taken;

    // Convert kernel_desc (sqe_vx_t) to kernel_args (vortex_kernel_args_t)
    assign kernel_args.pc_start        = kernel_desc.base_ptr;
    assign kernel_args.num_warps       = (kernel_desc.grid_x * kernel_desc.grid_y * kernel_desc.grid_z *
                                          kernel_desc.block_x * kernel_desc.block_y * kernel_desc.block_z + 31) / 32;
    assign kernel_args.num_threads     = kernel_desc.grid_x * kernel_desc.grid_y * kernel_desc.grid_z *
                                         kernel_desc.block_x * kernel_desc.block_y * kernel_desc.block_z;
    assign kernel_args.grid_x          = kernel_desc.grid_x;
    assign kernel_args.grid_y          = kernel_desc.grid_y;
    assign kernel_args.grid_z          = kernel_desc.grid_z;
    assign kernel_args.block_x         = kernel_desc.block_x;
    assign kernel_args.block_y         = kernel_desc.block_y;
    assign kernel_args.block_z         = kernel_desc.block_z;
    assign kernel_args.kernel_param_ptr = kernel_desc.kernel_param_ptr;

    // Queue Manager signals
    logic        doorbell_trigger;
    sqe_vx_t     sq_descriptor;
    logic        sq_valid;
    logic        sq_ready;

    cqe_t        cq_entry;
    logic        cq_valid;
    logic        cq_ready;

    // ========================================================================
    // HDM (Host Device Memory) AXI Interface Signals - CXL IP to mc_top
    // ========================================================================

    // HDM AXI4 interface structures for memory controller
    ed_mc_axi_if_pkg::t_to_mc_axi4   [1:0] hdm_to_mc_axi4;
    ed_mc_axi_if_pkg::t_from_mc_axi4 [1:0] mc_to_hdm_axi4;

    // Intermediate signals for HDM AXI ports with enum types (to avoid enum type mismatch)
    // Port 0 - Write Address Channel enum signals
    logic [2:0] hdm0_awsize;
    logic [1:0] hdm0_awburst;
    logic [2:0] hdm0_awprot;
    logic [3:0] hdm0_awqos;
    logic [3:0] hdm0_awcache;
    logic [1:0] hdm0_awlock;
    // Port 0 - Read Address Channel enum signals
    logic [2:0] hdm0_arsize;
    logic [1:0] hdm0_arburst;
    logic [2:0] hdm0_arprot;
    logic [3:0] hdm0_arqos;
    logic [3:0] hdm0_arcache;
    logic [1:0] hdm0_arlock;
    // Port 1 - Write Address Channel enum signals
    logic [2:0] hdm1_awsize;
    logic [1:0] hdm1_awburst;
    logic [2:0] hdm1_awprot;
    logic [3:0] hdm1_awqos;
    logic [3:0] hdm1_awcache;
    logic [1:0] hdm1_awlock;
    // Port 1 - Read Address Channel enum signals
    logic [2:0] hdm1_arsize;
    logic [1:0] hdm1_arburst;
    logic [2:0] hdm1_arprot;
    logic [3:0] hdm1_arqos;
    logic [3:0] hdm1_arcache;
    logic [1:0] hdm1_arlock;

    // Assign intermediate signals to struct fields (cast logic to enum)
    always_comb begin
        // Port 0 - Write Address
        hdm_to_mc_axi4[0].awsize  = cafu_common_pkg::t_cafu_axi4_burst_size_encoding'(hdm0_awsize);
        hdm_to_mc_axi4[0].awburst = cafu_common_pkg::t_cafu_axi4_burst_encoding'(hdm0_awburst);
        hdm_to_mc_axi4[0].awprot  = cafu_common_pkg::t_cafu_axi4_prot_encoding'(hdm0_awprot);
        hdm_to_mc_axi4[0].awqos   = cafu_common_pkg::t_cafu_axi4_qos_encoding'(hdm0_awqos);
        hdm_to_mc_axi4[0].awcache = cafu_common_pkg::t_cafu_axi4_awcache_encoding'(hdm0_awcache);
        hdm_to_mc_axi4[0].awlock  = cafu_common_pkg::t_cafu_axi4_lock_encoding'(hdm0_awlock);
        // Port 0 - Read Address
        hdm_to_mc_axi4[0].arsize  = cafu_common_pkg::t_cafu_axi4_burst_size_encoding'(hdm0_arsize);
        hdm_to_mc_axi4[0].arburst = cafu_common_pkg::t_cafu_axi4_burst_encoding'(hdm0_arburst);
        hdm_to_mc_axi4[0].arprot  = cafu_common_pkg::t_cafu_axi4_prot_encoding'(hdm0_arprot);
        hdm_to_mc_axi4[0].arqos   = cafu_common_pkg::t_cafu_axi4_qos_encoding'(hdm0_arqos);
        hdm_to_mc_axi4[0].arcache = cafu_common_pkg::t_cafu_axi4_arcache_encoding'(hdm0_arcache);
        hdm_to_mc_axi4[0].arlock  = cafu_common_pkg::t_cafu_axi4_lock_encoding'(hdm0_arlock);
        // Port 1 - Write Address
        hdm_to_mc_axi4[1].awsize  = cafu_common_pkg::t_cafu_axi4_burst_size_encoding'(hdm1_awsize);
        hdm_to_mc_axi4[1].awburst = cafu_common_pkg::t_cafu_axi4_burst_encoding'(hdm1_awburst);
        hdm_to_mc_axi4[1].awprot  = cafu_common_pkg::t_cafu_axi4_prot_encoding'(hdm1_awprot);
        hdm_to_mc_axi4[1].awqos   = cafu_common_pkg::t_cafu_axi4_qos_encoding'(hdm1_awqos);
        hdm_to_mc_axi4[1].awcache = cafu_common_pkg::t_cafu_axi4_awcache_encoding'(hdm1_awcache);
        hdm_to_mc_axi4[1].awlock  = cafu_common_pkg::t_cafu_axi4_lock_encoding'(hdm1_awlock);
        // Port 1 - Read Address
        hdm_to_mc_axi4[1].arsize  = cafu_common_pkg::t_cafu_axi4_burst_size_encoding'(hdm1_arsize);
        hdm_to_mc_axi4[1].arburst = cafu_common_pkg::t_cafu_axi4_burst_encoding'(hdm1_arburst);
        hdm_to_mc_axi4[1].arprot  = cafu_common_pkg::t_cafu_axi4_prot_encoding'(hdm1_arprot);
        hdm_to_mc_axi4[1].arqos   = cafu_common_pkg::t_cafu_axi4_qos_encoding'(hdm1_arqos);
        hdm_to_mc_axi4[1].arcache = cafu_common_pkg::t_cafu_axi4_arcache_encoding'(hdm1_arcache);
        hdm_to_mc_axi4[1].arlock  = cafu_common_pkg::t_cafu_axi4_lock_encoding'(hdm1_arlock);
    end

    // Memory controller status and size
    logic [63:0] mc_memsize;
    logic [4:0]  mc_sr_status [1:0];
    mc_ecc_pkg::mc_err_cnt_t [1:0] mc_err_cnt;

    // DDR4 internal signals (memory controller to physical interface)
    logic [1:0] mem_refclk;
    logic [1:0] mem_act_n;
    logic [1:0] mem_reset_n;
    logic [1:0] mem_par;
    logic [1:0] mem_oct_rzqin;
    logic [1:0] mem_alert_n;
    logic [1:0][0:0] mem_ck;
    logic [1:0][0:0] mem_ck_n;
    logic [1:0][16:0] mem_a;
    logic [1:0][1:0] mem_ba;
    logic [1:0][1:0] mem_bg;
    logic [1:0][0:0] mem_cke;
    logic [1:0][0:0] mem_cs_n;
    logic [1:0][0:0] mem_odt;
    wire [1:0][17:0] mem_dqs;
    wire [1:0][17:0] mem_dqs_n;
    wire [1:0][71:0] mem_dq;
    wire [1:0][8:0] mem_dbi_n;

    // ========================================================================
    // Reference Clock Connection
    // ========================================================================
    // The CXL IP's internal IOPLL uses coreclkin mode, requiring the reference
    // clock to be routed through the core fabric global clock network.
    // Direct connection from input pin to CXL IP to allow Quartus proper clock tracing.

    assign refclk_pll_out = PCIE_REFCLK0;
    assign refclk_pll_locked = 1'b1;

    // ========================================================================
    // Intel CXL R-Tile IP Instance
    // ========================================================================
    // The CXL IP requires a 100MHz reference clock on refclk0.
    // Direct connection from input pin - Quartus will route through global clock network.

    intel_rtile_cxl_top_cxltyp2_ed cxl_ip_inst (
        // Reference clock - direct connection from input pin (IA-780i PCIE_REFCLK0)
        .refclk0(PCIE_REFCLK0),
        .refclk1(PCIE_REFCLK1),  // Second refclk from IA-780i
        .refclk4(1'b0),  // Not used

        // Reset (active low) - IA-780i PERST_L
        .resetn(PERST_L),
        .nInit_done(1'b0),  // FPGA config done - active low, tie to 0 to indicate config complete

        // PLL lock output
        .pll_lock_o(),  // Unused

        // QoS device load (not used initially)
        .usr2ip_qos_devload(2'b00),

        // CXL physical interface (differential pairs) - IA-780i PCIe pins
        .cxl_rx_n(PCIE_RX_N),
        .cxl_rx_p(PCIE_RX_P),
        .cxl_tx_n(PCIE_TX_N),
        .cxl_tx_p(PCIE_TX_P),

        // CXL clocks and resets (outputs from IP)
        .ip2hdm_clk(cxl_clk),
        .ip2hdm_reset_n(cxl_rst_n),
        .cxl_warm_rst_n(),  // Unused
        .cxl_cold_rst_n(),  // Unused

        // HDM memory size (from mc_top)
        .mc2ip_memsize(mc_memsize),

        // Memory controller status (from mc_top)
        .mc2ip_0_sr_status(mc_sr_status[0]),
        .mc2ip_1_sr_status(mc_sr_status[1]),

        // HDM AXI-MM Port 0 (to mc_top channel 0)
        .ip2hdm_aximm0_awvalid(hdm_to_mc_axi4[0].awvalid),
        .ip2hdm_aximm0_awid(hdm_to_mc_axi4[0].awid),
        .ip2hdm_aximm0_awaddr(hdm_to_mc_axi4[0].awaddr),
        .ip2hdm_aximm0_awlen(hdm_to_mc_axi4[0].awlen),
        .ip2hdm_aximm0_awsize(hdm0_awsize),      // Use intermediate logic signal
        .ip2hdm_aximm0_awburst(hdm0_awburst),    // Use intermediate logic signal
        .ip2hdm_aximm0_awprot(hdm0_awprot),      // Use intermediate logic signal
        .ip2hdm_aximm0_awqos(hdm0_awqos),        // Use intermediate logic signal
        .ip2hdm_aximm0_awcache(hdm0_awcache),    // Use intermediate logic signal
        .ip2hdm_aximm0_awlock(hdm0_awlock),      // Use intermediate logic signal
        .ip2hdm_aximm0_awregion(hdm_to_mc_axi4[0].awregion),
        .ip2hdm_aximm0_awuser(hdm_to_mc_axi4[0].awuser),
        .hdm2ip_aximm0_awready(mc_to_hdm_axi4[0].awready),
        .ip2hdm_aximm0_wvalid(hdm_to_mc_axi4[0].wvalid),
        .ip2hdm_aximm0_wdata(hdm_to_mc_axi4[0].wdata),
        .ip2hdm_aximm0_wstrb(hdm_to_mc_axi4[0].wstrb),
        .ip2hdm_aximm0_wlast(hdm_to_mc_axi4[0].wlast),
        .ip2hdm_aximm0_wuser(hdm_to_mc_axi4[0].wuser),
        .hdm2ip_aximm0_wready(mc_to_hdm_axi4[0].wready),
        .hdm2ip_aximm0_bvalid(mc_to_hdm_axi4[0].bvalid),
        .hdm2ip_aximm0_bid(mc_to_hdm_axi4[0].bid),
        .hdm2ip_aximm0_bresp(mc_to_hdm_axi4[0].bresp),
        .hdm2ip_aximm0_buser(mc_to_hdm_axi4[0].buser),
        .ip2hdm_aximm0_bready(hdm_to_mc_axi4[0].bready),
        .ip2hdm_aximm0_arvalid(hdm_to_mc_axi4[0].arvalid),
        .ip2hdm_aximm0_arid(hdm_to_mc_axi4[0].arid),
        .ip2hdm_aximm0_araddr(hdm_to_mc_axi4[0].araddr),
        .ip2hdm_aximm0_arlen(hdm_to_mc_axi4[0].arlen),
        .ip2hdm_aximm0_arsize(hdm0_arsize),      // Use intermediate logic signal
        .ip2hdm_aximm0_arburst(hdm0_arburst),    // Use intermediate logic signal
        .ip2hdm_aximm0_arprot(hdm0_arprot),      // Use intermediate logic signal
        .ip2hdm_aximm0_arqos(hdm0_arqos),        // Use intermediate logic signal
        .ip2hdm_aximm0_arcache(hdm0_arcache),    // Use intermediate logic signal
        .ip2hdm_aximm0_arlock(hdm0_arlock),      // Use intermediate logic signal
        .ip2hdm_aximm0_arregion(hdm_to_mc_axi4[0].arregion),
        .ip2hdm_aximm0_aruser(hdm_to_mc_axi4[0].aruser),
        .hdm2ip_aximm0_arready(mc_to_hdm_axi4[0].arready),
        .hdm2ip_aximm0_rvalid(mc_to_hdm_axi4[0].rvalid),
        .hdm2ip_aximm0_rid(mc_to_hdm_axi4[0].rid),
        .hdm2ip_aximm0_rdata(mc_to_hdm_axi4[0].rdata),
        .hdm2ip_aximm0_rresp(mc_to_hdm_axi4[0].rresp),
        .hdm2ip_aximm0_rlast(mc_to_hdm_axi4[0].rlast),
        .hdm2ip_aximm0_ruser(mc_to_hdm_axi4[0].ruser),
        .ip2hdm_aximm0_rready(hdm_to_mc_axi4[0].rready),

        // HDM AXI-MM Port 1 (to mc_top channel 1)
        .ip2hdm_aximm1_awvalid(hdm_to_mc_axi4[1].awvalid),
        .ip2hdm_aximm1_awid(hdm_to_mc_axi4[1].awid),
        .ip2hdm_aximm1_awaddr(hdm_to_mc_axi4[1].awaddr),
        .ip2hdm_aximm1_awlen(hdm_to_mc_axi4[1].awlen),
        .ip2hdm_aximm1_awsize(hdm1_awsize),      // Use intermediate logic signal
        .ip2hdm_aximm1_awburst(hdm1_awburst),    // Use intermediate logic signal
        .ip2hdm_aximm1_awprot(hdm1_awprot),      // Use intermediate logic signal
        .ip2hdm_aximm1_awqos(hdm1_awqos),        // Use intermediate logic signal
        .ip2hdm_aximm1_awcache(hdm1_awcache),    // Use intermediate logic signal
        .ip2hdm_aximm1_awlock(hdm1_awlock),      // Use intermediate logic signal
        .ip2hdm_aximm1_awregion(hdm_to_mc_axi4[1].awregion),
        .ip2hdm_aximm1_awuser(hdm_to_mc_axi4[1].awuser),
        .hdm2ip_aximm1_awready(mc_to_hdm_axi4[1].awready),
        .ip2hdm_aximm1_wvalid(hdm_to_mc_axi4[1].wvalid),
        .ip2hdm_aximm1_wdata(hdm_to_mc_axi4[1].wdata),
        .ip2hdm_aximm1_wstrb(hdm_to_mc_axi4[1].wstrb),
        .ip2hdm_aximm1_wlast(hdm_to_mc_axi4[1].wlast),
        .ip2hdm_aximm1_wuser(hdm_to_mc_axi4[1].wuser),
        .hdm2ip_aximm1_wready(mc_to_hdm_axi4[1].wready),
        .hdm2ip_aximm1_bvalid(mc_to_hdm_axi4[1].bvalid),
        .hdm2ip_aximm1_bid(mc_to_hdm_axi4[1].bid),
        .hdm2ip_aximm1_bresp(mc_to_hdm_axi4[1].bresp),
        .hdm2ip_aximm1_buser(mc_to_hdm_axi4[1].buser),
        .ip2hdm_aximm1_bready(hdm_to_mc_axi4[1].bready),
        .ip2hdm_aximm1_arvalid(hdm_to_mc_axi4[1].arvalid),
        .ip2hdm_aximm1_arid(hdm_to_mc_axi4[1].arid),
        .ip2hdm_aximm1_araddr(hdm_to_mc_axi4[1].araddr),
        .ip2hdm_aximm1_arlen(hdm_to_mc_axi4[1].arlen),
        .ip2hdm_aximm1_arsize(hdm1_arsize),      // Use intermediate logic signal
        .ip2hdm_aximm1_arburst(hdm1_arburst),    // Use intermediate logic signal
        .ip2hdm_aximm1_arprot(hdm1_arprot),      // Use intermediate logic signal
        .ip2hdm_aximm1_arqos(hdm1_arqos),        // Use intermediate logic signal
        .ip2hdm_aximm1_arcache(hdm1_arcache),    // Use intermediate logic signal
        .ip2hdm_aximm1_arlock(hdm1_arlock),      // Use intermediate logic signal
        .ip2hdm_aximm1_arregion(hdm_to_mc_axi4[1].arregion),
        .ip2hdm_aximm1_aruser(hdm_to_mc_axi4[1].aruser),
        .hdm2ip_aximm1_arready(mc_to_hdm_axi4[1].arready),
        .hdm2ip_aximm1_rvalid(mc_to_hdm_axi4[1].rvalid),
        .hdm2ip_aximm1_rid(mc_to_hdm_axi4[1].rid),
        .hdm2ip_aximm1_rdata(mc_to_hdm_axi4[1].rdata),
        .hdm2ip_aximm1_rresp(mc_to_hdm_axi4[1].rresp),
        .hdm2ip_aximm1_rlast(mc_to_hdm_axi4[1].rlast),
        .hdm2ip_aximm1_ruser(mc_to_hdm_axi4[1].ruser),
        .ip2hdm_aximm1_rready(hdm_to_mc_axi4[1].rready),

        // Quiesce interface
        .ip2cafu_quiesce_req(),
        .cafu2ip_quiesce_ack(1'b0),

        // CAFU AXI-MM Port 0 - Write Address
        .cafu2ip_aximm0_awid(cafu_port0_awid),
        .cafu2ip_aximm0_awaddr(cafu_port0_awaddr),
        .cafu2ip_aximm0_awlen({2'b00, cafu_port0_awlen}),
        .cafu2ip_aximm0_awsize(cafu_port0_awsize),
        .cafu2ip_aximm0_awburst(cafu_port0_awburst),
        .cafu2ip_aximm0_awlock({1'b0, cafu_port0_awlock}),
        .cafu2ip_aximm0_awcache(cafu_port0_awcache),
        .cafu2ip_aximm0_awprot(cafu_port0_awprot),
        .cafu2ip_aximm0_awqos(4'h0),
        .cafu2ip_aximm0_awuser(6'h0),
        .cafu2ip_aximm0_awregion(4'h0),
        .cafu2ip_aximm0_awatop(6'h0),
        .cafu2ip_aximm0_awvalid(cafu_port0_awvalid),
        .ip2cafu_aximm0_awready(cafu_port0_awready),
        // Write Data
        .cafu2ip_aximm0_wdata(cafu_port0_wdata),
        .cafu2ip_aximm0_wstrb(cafu_port0_wstrb),
        .cafu2ip_aximm0_wlast(cafu_port0_wlast),
        .cafu2ip_aximm0_wuser(1'b0),
        .cafu2ip_aximm0_wvalid(cafu_port0_wvalid),
        .ip2cafu_aximm0_wready(cafu_port0_wready),
        // Write Response
        .ip2cafu_aximm0_bid(cafu_port0_bid),
        .ip2cafu_aximm0_bresp(cafu_port0_bresp),
        .ip2cafu_aximm0_buser(),
        .ip2cafu_aximm0_bvalid(cafu_port0_bvalid),
        .cafu2ip_aximm0_bready(cafu_port0_bready),
        // Read Address
        .cafu2ip_aximm0_arid(cafu_port0_arid),
        .cafu2ip_aximm0_araddr(cafu_port0_araddr),
        .cafu2ip_aximm0_arlen({2'b00, cafu_port0_arlen}),
        .cafu2ip_aximm0_arsize(cafu_port0_arsize),
        .cafu2ip_aximm0_arburst(cafu_port0_arburst),
        .cafu2ip_aximm0_arlock({1'b0, cafu_port0_arlock}),
        .cafu2ip_aximm0_arcache(cafu_port0_arcache),
        .cafu2ip_aximm0_arprot(cafu_port0_arprot),
        .cafu2ip_aximm0_arqos(4'h0),
        .cafu2ip_aximm0_aruser(6'h0),
        .cafu2ip_aximm0_arregion(4'h0),
        .cafu2ip_aximm0_arvalid(cafu_port0_arvalid),
        .ip2cafu_aximm0_arready(cafu_port0_arready),
        // Read Data
        .ip2cafu_aximm0_rid(cafu_port0_rid),
        .ip2cafu_aximm0_rdata(cafu_port0_rdata),
        .ip2cafu_aximm0_rresp(cafu_port0_rresp),
        .ip2cafu_aximm0_rlast(cafu_port0_rlast),
        .ip2cafu_aximm0_ruser(),
        .ip2cafu_aximm0_rvalid(cafu_port0_rvalid),
        .cafu2ip_aximm0_rready(cafu_port0_rready),

        // CAFU AXI-MM Port 1 - Write Address
        .cafu2ip_aximm1_awid(cafu_port1_awid),
        .cafu2ip_aximm1_awaddr(cafu_port1_awaddr),
        .cafu2ip_aximm1_awlen({2'b00, cafu_port1_awlen}),
        .cafu2ip_aximm1_awsize(cafu_port1_awsize),
        .cafu2ip_aximm1_awburst(cafu_port1_awburst),
        .cafu2ip_aximm1_awlock({1'b0, cafu_port1_awlock}),
        .cafu2ip_aximm1_awcache(cafu_port1_awcache),
        .cafu2ip_aximm1_awprot(cafu_port1_awprot),
        .cafu2ip_aximm1_awqos(4'h0),
        .cafu2ip_aximm1_awuser(6'h0),
        .cafu2ip_aximm1_awregion(4'h0),
        .cafu2ip_aximm1_awatop(6'h0),
        .cafu2ip_aximm1_awvalid(cafu_port1_awvalid),
        .ip2cafu_aximm1_awready(cafu_port1_awready),
        // Write Data
        .cafu2ip_aximm1_wdata(cafu_port1_wdata),
        .cafu2ip_aximm1_wstrb(cafu_port1_wstrb),
        .cafu2ip_aximm1_wlast(cafu_port1_wlast),
        .cafu2ip_aximm1_wuser(1'b0),
        .cafu2ip_aximm1_wvalid(cafu_port1_wvalid),
        .ip2cafu_aximm1_wready(cafu_port1_wready),
        // Write Response
        .ip2cafu_aximm1_bid(cafu_port1_bid),
        .ip2cafu_aximm1_bresp(cafu_port1_bresp),
        .ip2cafu_aximm1_buser(),
        .ip2cafu_aximm1_bvalid(cafu_port1_bvalid),
        .cafu2ip_aximm1_bready(cafu_port1_bready),
        // Read Address
        .cafu2ip_aximm1_arid(cafu_port1_arid),
        .cafu2ip_aximm1_araddr(cafu_port1_araddr),
        .cafu2ip_aximm1_arlen({2'b00, cafu_port1_arlen}),
        .cafu2ip_aximm1_arsize(cafu_port1_arsize),
        .cafu2ip_aximm1_arburst(cafu_port1_arburst),
        .cafu2ip_aximm1_arlock({1'b0, cafu_port1_arlock}),
        .cafu2ip_aximm1_arcache(cafu_port1_arcache),
        .cafu2ip_aximm1_arprot(cafu_port1_arprot),
        .cafu2ip_aximm1_arqos(4'h0),
        .cafu2ip_aximm1_aruser(6'h0),
        .cafu2ip_aximm1_arregion(4'h0),
        .cafu2ip_aximm1_arvalid(cafu_port1_arvalid),
        .ip2cafu_aximm1_arready(cafu_port1_arready),
        // Read Data
        .ip2cafu_aximm1_rid(cafu_port1_rid),
        .ip2cafu_aximm1_rdata(cafu_port1_rdata),
        .ip2cafu_aximm1_rresp(cafu_port1_rresp),
        .ip2cafu_aximm1_rlast(cafu_port1_rlast),
        .ip2cafu_aximm1_ruser(),
        .ip2cafu_aximm1_rvalid(cafu_port1_rvalid),
        .cafu2ip_aximm1_rready(cafu_port1_rready),

        // CAFU CSR
        .cafu2ip_csr0_cfg_if(96'h0),
        .ip2cafu_csr0_cfg_if(),

        // AFU CSR AVMM
        .ip2csr_avmm_clk(avmm_clk),
        .ip2csr_avmm_rstn(avmm_reset_n),
        .ip2csr_avmm_address(avmm_address),
        .ip2csr_avmm_read(avmm_read),
        .ip2csr_avmm_write(avmm_write),
        .ip2csr_avmm_writedata(avmm_writedata),
        .ip2csr_avmm_poison(),
        .ip2csr_avmm_byteenable(),
        .csr2ip_avmm_readdata(avmm_readdata),
        .csr2ip_avmm_readdatavalid(avmm_readdatavalid),
        .csr2ip_avmm_waitrequest(avmm_waitrequest),

        // CAFU AVMM (not used)
        .ip2cafu_avmm_clk(),
        .ip2cafu_avmm_rstn(),
        .ip2cafu_avmm_address(),
        .ip2cafu_avmm_read(),
        .ip2cafu_avmm_write(),
        .ip2cafu_avmm_writedata(),
        .ip2cafu_avmm_poison(),
        .ip2cafu_avmm_byteenable(),
        .ip2cafu_avmm_burstcount(),
        .cafu2ip_avmm_readdata(64'h0),
        .cafu2ip_avmm_readdatavalid(1'b0),
        .cafu2ip_avmm_waitrequest(1'b0),

        // CCV AFU
        .ccv_afu_conf_base_addr_high(),
        .ccv_afu_conf_base_addr_high_valid(),
        .ccv_afu_conf_base_addr_low(),
        .ccv_afu_conf_base_addr_low_valid(),

        // PCIe extended
        .pf0_max_payload_size(),
        .pf0_max_read_request_size(),
        .pf0_bus_master_en(),
        .pf0_memory_access_en(),
        .pf1_max_payload_size(),
        .pf1_max_read_request_size(),
        .pf1_bus_master_en(),
        .pf1_memory_access_en()
    );

    // Note: avmm_clk and avmm_reset_n are provided by CXL IP outputs
    // (ip2csr_avmm_clk and ip2csr_avmm_rstn)

    // ========================================================================
    // MMIO Controller (BAR0 Decoder for Vortex CSR Access)
    // ========================================================================

    // CSR Address Map (matching vortex_cxl.h and vortex_gpu_wrapper.sv):
    // 0x040: Doorbell register
    // 0x100-0x13F: Vortex GPU CSRs
    //   0x100: KERNEL_ADDR_LO    0x104: KERNEL_ADDR_HI
    //   0x108: KERNEL_ARGS_LO    0x10C: KERNEL_ARGS_HI
    //   0x110: GRID_DIM_X        0x114: GRID_DIM_Y        0x118: GRID_DIM_Z
    //   0x11C: BLOCK_DIM_X       0x120: BLOCK_DIM_Y       0x124: BLOCK_DIM_Z
    //   0x128: LAUNCH            0x12C: STATUS
    //   0x130: CYCLE_LO          0x134: CYCLE_HI
    //   0x138: INSTR_LO          0x13C: INSTR_HI

    localparam logic [11:0] MMIO_CSR_DOORBELL   = 12'h040;
    localparam logic [11:0] MMIO_CSR_RANGE_LO   = 12'h100;
    localparam logic [11:0] MMIO_CSR_RANGE_HI   = 12'h140;

    // State machine for MMIO transactions
    typedef enum logic [1:0] {
        MMIO_IDLE,
        MMIO_WAIT_CSR,
        MMIO_COMPLETE
    } mmio_state_t;

    mmio_state_t mmio_state;

    always_ff @(posedge avmm_clk or negedge avmm_reset_n) begin
        if (!avmm_reset_n) begin
            vortex_csr_valid <= 1'b0;
            vortex_csr_write <= 1'b0;
            vortex_csr_addr <= 12'h0;
            vortex_csr_wdata <= 64'h0;
            avmm_readdata <= 64'h0;
            avmm_readdatavalid <= 1'b0;
            avmm_waitrequest <= 1'b0;
            doorbell_trigger <= 1'b0;
            mmio_state <= MMIO_IDLE;
        end else begin
            // Default pulse signals
            doorbell_trigger <= 1'b0;
            avmm_readdatavalid <= 1'b0;

            case (mmio_state)
                MMIO_IDLE: begin
                    avmm_waitrequest <= 1'b0;
                    vortex_csr_valid <= 1'b0;

                    if (avmm_read || avmm_write) begin
                        // Doorbell register
                        if (avmm_write && avmm_address[11:0] == MMIO_CSR_DOORBELL) begin
                            doorbell_trigger <= 1'b1;
                            // Doorbell write completes immediately
                        end
                        // Vortex CSR range
                        else if (avmm_address[11:0] >= MMIO_CSR_RANGE_LO &&
                                 avmm_address[11:0] < MMIO_CSR_RANGE_HI) begin
                            vortex_csr_valid <= 1'b1;
                            vortex_csr_addr <= avmm_address[11:0];
                            vortex_csr_wdata <= avmm_writedata;
                            vortex_csr_write <= avmm_write;
                            avmm_waitrequest <= 1'b1;
                            mmio_state <= MMIO_WAIT_CSR;
                        end
                        // Unknown address - return 0
                        else if (avmm_read) begin
                            avmm_readdata <= 64'h0;
                            avmm_readdatavalid <= 1'b1;
                        end
                    end
                end

                MMIO_WAIT_CSR: begin
                    vortex_csr_valid <= 1'b0;  // Pulse for one cycle

                    if (vortex_csr_ready) begin
                        avmm_waitrequest <= 1'b0;
                        if (!vortex_csr_write) begin
                            avmm_readdata <= vortex_csr_rdata;
                            avmm_readdatavalid <= 1'b1;
                        end
                        mmio_state <= MMIO_COMPLETE;
                    end
                end

                MMIO_COMPLETE: begin
                    mmio_state <= MMIO_IDLE;
                end

                default: mmio_state <= MMIO_IDLE;
            endcase
        end
    end

    // ========================================================================
    // Queue Manager (Simplified)
    // ========================================================================

    // Simplified queue manager - full version would fetch from Host memory
    // For initial bringup, descriptors are written via MMIO

    always_ff @(posedge cxl_clk or negedge cxl_rst_n) begin
        if (!cxl_rst_n) begin
            sq_valid <= 1'b0;
            sq_descriptor <= '0;
        end else begin
            if (doorbell_trigger) begin
                // In full implementation, fetch SQE from Host memory
                // For now, create a test descriptor
                sq_valid <= 1'b1;

                // Test descriptor: simple kernel with 256 threads
                sq_descriptor.opcode <= OPCODE_KERNEL_CALL;
                sq_descriptor.flags.use_gpu <= 1'b1;
                sq_descriptor.flags.async <= 1'b1;
                sq_descriptor.kernel_id <= 16'h0;
                sq_descriptor.user_data <= 64'hDEADBEEF;
                sq_descriptor.grid_x <= 16'h1;
                sq_descriptor.grid_y <= 16'h1;
                sq_descriptor.grid_z <= 16'h1;
                sq_descriptor.block_x <= 16'h100;  // 256 threads
                sq_descriptor.block_y <= 16'h1;
                sq_descriptor.block_z <= 16'h1;
            end else if (sq_valid && sq_ready) begin
                sq_valid <= 1'b0;
            end
        end
    end

    // ========================================================================
    // Vortex Kernel Launcher
    // ========================================================================

    vortex_kernel_launcher kernel_launcher_inst (
        .clk(cxl_clk),
        .rst_n(cxl_rst_n),

        // Descriptor input
        .desc_valid(sq_valid),
        .desc_ready(sq_ready),
        .desc_in(sq_descriptor),

        // Vortex control
        .kernel_launch_valid(kernel_launch_valid),
        .kernel_launch_ready(kernel_launch_ready),
        .kernel_desc_out(kernel_desc),

        // Completion
        .kernel_done(kernel_done),
        .kernel_cycles(kernel_cycles),
        .kernel_perf_counters(kernel_perf_counters),

        // Completion output
        .completion_valid(cq_valid),
        .completion_ready(cq_ready),
        .completion_out(cq_entry),

        // Parameter allocation (unused in simplified version)
        .param_alloc_addr(),
        .param_alloc_valid(),
        .param_alloc_ready(1'b1)
    );

    // CQ ready - always ready in this simplified version
    assign cq_ready = 1'b1;

    // ========================================================================
    // Vortex GPU Wrapper
    // ========================================================================

    vortex_gpu_wrapper vortex_wrapper_inst (
        .clk(cxl_clk),
        .rst_n(cxl_rst_n),

        // CSR interface
        .csr_valid(vortex_csr_valid),
        .csr_write(vortex_csr_write),
        .csr_addr(vortex_csr_addr),
        .csr_wdata(vortex_csr_wdata),
        .csr_ready(vortex_csr_ready),
        .csr_rdata(vortex_csr_rdata),

        // Kernel launch
        .kernel_launch_valid(kernel_launch_valid),
        .kernel_args(kernel_args),
        .kernel_launch_ready(kernel_launch_ready),
        .kernel_done(kernel_done),
        .kernel_status(kernel_status),

        // Performance counters
        .perf_counters(perf_counters),

        // AXI Port0 (Host Memory) - Note: 4-bit to 12-bit ID conversion
        .m_axi_port0_awid(vx_port0_awid),
        .m_axi_port0_awaddr(cafu_port0_awaddr),
        .m_axi_port0_awlen(cafu_port0_awlen),
        .m_axi_port0_awsize(cafu_port0_awsize),
        .m_axi_port0_awburst(cafu_port0_awburst),
        .m_axi_port0_awlock(cafu_port0_awlock),
        .m_axi_port0_awcache(cafu_port0_awcache),
        .m_axi_port0_awprot(cafu_port0_awprot),
        .m_axi_port0_awvalid(cafu_port0_awvalid),
        .m_axi_port0_awready(cafu_port0_awready),
        .m_axi_port0_wdata(cafu_port0_wdata),
        .m_axi_port0_wstrb(cafu_port0_wstrb),
        .m_axi_port0_wlast(cafu_port0_wlast),
        .m_axi_port0_wvalid(cafu_port0_wvalid),
        .m_axi_port0_wready(cafu_port0_wready),
        .m_axi_port0_bid(cafu_port0_bid[3:0]),
        .m_axi_port0_bresp(cafu_port0_bresp),
        .m_axi_port0_bvalid(cafu_port0_bvalid),
        .m_axi_port0_bready(cafu_port0_bready),
        .m_axi_port0_arid(vx_port0_arid),
        .m_axi_port0_araddr(cafu_port0_araddr),
        .m_axi_port0_arlen(cafu_port0_arlen),
        .m_axi_port0_arsize(cafu_port0_arsize),
        .m_axi_port0_arburst(cafu_port0_arburst),
        .m_axi_port0_arlock(cafu_port0_arlock),
        .m_axi_port0_arcache(cafu_port0_arcache),
        .m_axi_port0_arprot(cafu_port0_arprot),
        .m_axi_port0_arvalid(cafu_port0_arvalid),
        .m_axi_port0_arready(cafu_port0_arready),
        .m_axi_port0_rid(cafu_port0_rid[3:0]),
        .m_axi_port0_rdata(cafu_port0_rdata),
        .m_axi_port0_rresp(cafu_port0_rresp),
        .m_axi_port0_rlast(cafu_port0_rlast),
        .m_axi_port0_rvalid(cafu_port0_rvalid),
        .m_axi_port0_rready(cafu_port0_rready),

        // AXI Port1 (Device Memory) - Note: 4-bit to 12-bit ID conversion
        .m_axi_port1_awid(vx_port1_awid),
        .m_axi_port1_awaddr(cafu_port1_awaddr),
        .m_axi_port1_awlen(cafu_port1_awlen),
        .m_axi_port1_awsize(cafu_port1_awsize),
        .m_axi_port1_awburst(cafu_port1_awburst),
        .m_axi_port1_awlock(cafu_port1_awlock),
        .m_axi_port1_awcache(cafu_port1_awcache),
        .m_axi_port1_awprot(cafu_port1_awprot),
        .m_axi_port1_awvalid(cafu_port1_awvalid),
        .m_axi_port1_awready(cafu_port1_awready),
        .m_axi_port1_wdata(cafu_port1_wdata),
        .m_axi_port1_wstrb(cafu_port1_wstrb),
        .m_axi_port1_wlast(cafu_port1_wlast),
        .m_axi_port1_wvalid(cafu_port1_wvalid),
        .m_axi_port1_wready(cafu_port1_wready),
        .m_axi_port1_bid(cafu_port1_bid[3:0]),
        .m_axi_port1_bresp(cafu_port1_bresp),
        .m_axi_port1_bvalid(cafu_port1_bvalid),
        .m_axi_port1_bready(cafu_port1_bready),
        .m_axi_port1_arid(vx_port1_arid),
        .m_axi_port1_araddr(cafu_port1_araddr),
        .m_axi_port1_arlen(cafu_port1_arlen),
        .m_axi_port1_arsize(cafu_port1_arsize),
        .m_axi_port1_arburst(cafu_port1_arburst),
        .m_axi_port1_arlock(cafu_port1_arlock),
        .m_axi_port1_arcache(cafu_port1_arcache),
        .m_axi_port1_arprot(cafu_port1_arprot),
        .m_axi_port1_arvalid(cafu_port1_arvalid),
        .m_axi_port1_arready(cafu_port1_arready),
        .m_axi_port1_rid(cafu_port1_rid[3:0]),
        .m_axi_port1_rdata(cafu_port1_rdata),
        .m_axi_port1_rresp(cafu_port1_rresp),
        .m_axi_port1_rlast(cafu_port1_rlast),
        .m_axi_port1_rvalid(cafu_port1_rvalid),
        .m_axi_port1_rready(cafu_port1_rready)
    );

    // Zero-extend 4-bit Vortex IDs to 12-bit CAFU IDs
    assign cafu_port0_awid = {8'h0, vx_port0_awid};
    assign cafu_port0_arid = {8'h0, vx_port0_arid};
    assign cafu_port1_awid = {8'h0, vx_port1_awid};
    assign cafu_port1_arid = {8'h0, vx_port1_arid};

    // ========================================================================
    // Status LEDs (Active Low on IA-780i)
    // ========================================================================

    // Green LED: On when CXL link is up (active low)
    // Red LED: On when kernel is running (active low)
    logic led_green_reg;
    logic led_red_reg;

    always_ff @(posedge cxl_clk or negedge cxl_rst_n) begin
        if (!cxl_rst_n) begin
            led_green_reg <= 1'b0;
            led_red_reg <= 1'b0;
        end else begin
            led_green_reg <= cxl_rst_n;           // CXL link up
            led_red_reg <= kernel_launch_valid;   // Kernel running
        end
    end

    // Active low outputs
    assign LED_G_L = ~led_green_reg;
    assign LED_R_L = ~led_red_reg;

    // ========================================================================
    // Memory Controller Top (mc_top) - DDR4 EMIF Interface
    // ========================================================================
    // Connect reference clocks from top-level ports
    assign mem_refclk[0] = P0_DDR4_REFCLK;
    assign mem_refclk[1] = P1_DDR4_REFCLK;

    // RZQ inputs
    assign mem_oct_rzqin[0] = P0_RZQ;
    assign mem_oct_rzqin[1] = P1_RZQ;

    // Alert inputs
    assign mem_alert_n[0] = P0_DDR4_ALERT_L;
    assign mem_alert_n[1] = P1_DDR4_ALERT_L;

    mc_top #(
        .MC_CHANNEL(2),
        .MC_HA_DDR4_ADDR_WIDTH(17),
        .MC_HA_DDR4_BA_WIDTH(2),
        .MC_HA_DDR4_BG_WIDTH(2),
        .MC_HA_DDR4_CK_WIDTH(1),
        .MC_HA_DDR4_CKE_WIDTH(1),
        .MC_HA_DDR4_CS_WIDTH(1),
        .MC_HA_DDR4_ODT_WIDTH(1),
        .MC_HA_DDR4_DQ_WIDTH(72),
        .MC_HA_DDR4_DQS_WIDTH(18),
        .MC_HA_DDR4_DBI_WIDTH(9)
    ) mc_top_inst (
        // Clock and reset
        .eclk(cxl_clk),
        .reset_n_eclk(cxl_rst_n),

        // Memory size output
        .mc2ha_memsize(mc_memsize),

        // Status and error counting
        .mc_sr_status_eclk(mc_sr_status),
        .mc_err_cnt(mc_err_cnt),

        // AXI interface from CXL IP
        .iafu2mc_to_mc_axi4(hdm_to_mc_axi4),
        .mc2iafu_from_mc_axi4(mc_to_hdm_axi4),

        // DDR4 Interface - Channel 0 and 1
        .mem_refclk(mem_refclk),
        .mem_act_n(mem_act_n),
        .mem_reset_n(mem_reset_n),
        .mem_par(mem_par),
        .mem_oct_rzqin(mem_oct_rzqin),
        .mem_alert_n(mem_alert_n),
        .mem_ck(mem_ck),
        .mem_ck_n(mem_ck_n),
        .mem_a(mem_a),
        .mem_ba(mem_ba),
        .mem_bg(mem_bg),
        .mem_cke(mem_cke),
        .mem_cs_n(mem_cs_n),
        .mem_odt(mem_odt),
        .mem_dqs(mem_dqs),
        .mem_dqs_n(mem_dqs_n),
        .mem_dq(mem_dq),
        .mem_dbi_n(mem_dbi_n)
    );

    // ========================================================================
    // DDR4 Physical Interface Connections
    // ========================================================================
    // Port 0 (Channel 0)
    assign P0_DDR4_CLK_P[0] = mem_ck[0][0];
    assign P0_DDR4_CLK_N[0] = mem_ck_n[0][0];
    assign P0_DDR4_CLK_P[1] = 1'b0;  // Second clock not used
    assign P0_DDR4_CLK_N[1] = 1'b0;
    assign P0_DDR4_A = mem_a[0];
    assign P0_DDR4_ACT_L = mem_act_n[0];
    assign P0_DDR4_BA = mem_ba[0];
    assign P0_DDR4_BG = mem_bg[0];
    assign P0_DDR4_CKE[0] = mem_cke[0][0];
    assign P0_DDR4_CKE[1] = 1'b0;
    assign P0_DDR4_CS_L[0] = mem_cs_n[0][0];
    assign P0_DDR4_CS_L[1] = 1'b1;
    assign P0_DDR4_ODT[0] = mem_odt[0][0];
    assign P0_DDR4_ODT[1] = 1'b0;
    assign P0_DDR4_RESET_L = mem_reset_n[0];
    assign P0_DDR4_PARITY = mem_par[0];

    // Port 1 (Channel 1)
    assign P1_DDR4_CLK_P[0] = mem_ck[1][0];
    assign P1_DDR4_CLK_N[0] = mem_ck_n[1][0];
    assign P1_DDR4_CLK_P[1] = 1'b0;
    assign P1_DDR4_CLK_N[1] = 1'b0;
    assign P1_DDR4_A = mem_a[1];
    assign P1_DDR4_ACT_L = mem_act_n[1];
    assign P1_DDR4_BA = mem_ba[1];
    assign P1_DDR4_BG = mem_bg[1];
    assign P1_DDR4_CKE[0] = mem_cke[1][0];
    assign P1_DDR4_CKE[1] = 1'b0;
    assign P1_DDR4_CS_L[0] = mem_cs_n[1][0];
    assign P1_DDR4_CS_L[1] = 1'b1;
    assign P1_DDR4_ODT[0] = mem_odt[1][0];
    assign P1_DDR4_ODT[1] = 1'b0;
    assign P1_DDR4_RESET_L = mem_reset_n[1];
    assign P1_DDR4_PARITY = mem_par[1];

    // Bidirectional DDR4 data signals - directly connect to mc_top internal wires
    // The EMIF IP inside mc_top handles the bidirectional I/O

    // Debug test point - unused
    assign DEBUG_TP = 1'bz;

endmodule
