// rv64_cxl_vortex_top.sv
// Top-level module for CXL Type-2 with Vortex GPU
// Replaces RocketChip with Vortex GPU for massive parallelism

`include "cxl_memuring_pkg.sv"
`include "cxl_memuring_vortex_pkg.sv"

module rv64_cxl_vortex_top
    import cxl_memuring_pkg::*;
    import cxl_memuring_vortex_pkg::*;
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
    // Reference Clock Connection
    // ========================================================================
    // The CXL IP's internal IOPLL uses coreclkin mode, requiring the reference
    // clock to be routed through the core fabric global clock network.
    // Direct connection from input pin to CXL IP to allow Quartus proper clock tracing.

    assign refclk_pll_out = refclk0;
    assign refclk_pll_locked = 1'b1;

    // ========================================================================
    // Intel CXL R-Tile IP Instance
    // ========================================================================
    // The CXL IP requires a 100MHz reference clock on refclk0.
    // Direct connection from input pin - Quartus will route through global clock network.

    intel_rtile_cxl_top_cxltyp2_ed cxl_ip_inst (
        // Reference clock - direct connection from input pin
        .refclk0(refclk0),
        .refclk1(1'b0),  // Not used
        .refclk4(1'b0),  // Not used

        // Reset (active low)
        .resetn(pcie_perst_n),
        .nInit_done(1'b0),  // FPGA config done - active low, tie to 0 to indicate config complete

        // PLL lock output
        .pll_lock_o(),  // Unused

        // QoS device load (not used initially)
        .usr2ip_qos_devload(2'b00),

        // CXL physical interface (differential pairs)
        .cxl_rx_n(cxl_rx_n),
        .cxl_rx_p(cxl_rx_p),
        .cxl_tx_n(cxl_tx_n),
        .cxl_tx_p(cxl_tx_p),

        // CXL clocks and resets (outputs from IP)
        .ip2hdm_clk(cxl_clk),
        .ip2hdm_reset_n(cxl_rst_n),
        .cxl_warm_rst_n(),  // Unused
        .cxl_cold_rst_n(),  // Unused

        // HDM memory size
        .mc2ip_memsize(64'h40000000),  // 1GB device memory

        // Memory controller status (not used)
        .mc2ip_0_sr_status(5'h0),
        .mc2ip_1_sr_status(5'h0),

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
    // Status LEDs
    // ========================================================================

    always_ff @(posedge cxl_clk) begin
        led[0] <= cxl_rst_n;              // Power on
        led[1] <= kernel_launch_valid;    // Kernel launching
        led[2] <= kernel_done;            // Kernel complete
        led[3] <= cq_valid;               // Completion available
    end

endmodule
