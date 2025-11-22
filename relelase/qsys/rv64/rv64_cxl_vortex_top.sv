// rv64_cxl_vortex_top.sv
// Top-level module for CXL Type-2 with Vortex GPU
// Replaces RocketChip with Vortex GPU for massive parallelism

`include "cxl_memuring_pkg.sv"
`include "cxl_memuring_vortex_pkg.sv"

module rv64_cxl_vortex_top
    import cxl_memuring_pkg::*;
    import cxl_memuring_vortex_pkg::*;
(
    // Global clock and reset
    input  logic clk,
    input  logic rst_n,

    // CXL Physical Interface (16 lanes, x16)
    input  logic [15:0] cxl_rx_p,
    input  logic [15:0] cxl_rx_n,
    output logic [15:0] cxl_tx_p,
    output logic [15:0] cxl_tx_n,
    input  logic        cxl_refclk_p,
    input  logic        cxl_refclk_n,

    // PCIe Reset
    input  logic        pcie_perst_n,

    // DDR4 Interface (Device local memory)
    output logic        ddr4_ck_p,
    output logic        ddr4_ck_n,
    output logic [16:0] ddr4_a,
    output logic [1:0]  ddr4_ba,
    output logic [1:0]  ddr4_bg,
    output logic        ddr4_cke,
    output logic        ddr4_cs_n,
    output logic        ddr4_odt,
    output logic        ddr4_ras_n,
    output logic        ddr4_cas_n,
    output logic        ddr4_we_n,
    output logic        ddr4_reset_n,
    output logic        ddr4_act_n,
    inout  logic [8:0]  ddr4_dqs_p,
    inout  logic [8:0]  ddr4_dqs_n,
    inout  logic [71:0] ddr4_dq,
    inout  logic [8:0]  ddr4_dm_n,

    // Status LEDs
    output logic [3:0] led
);

    // ========================================================================
    // Internal Signals
    // ========================================================================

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

    logic        kernel_done;
    logic [63:0] kernel_cycles;
    logic [63:0] kernel_perf_counters[8];

    // Queue Manager signals
    logic        doorbell_trigger;
    sqe_vx_t     sq_descriptor;
    logic        sq_valid;
    logic        sq_ready;

    cqe_t        cq_entry;
    logic        cq_valid;
    logic        cq_ready;

    // ========================================================================
    // Intel CXL R-Tile IP Instance
    // ========================================================================

    intel_rtile_cxl_top_cxltyp2_ed cxl_ip_inst (
        // Reference clocks
        .refclk0(cxl_refclk_p),
        .refclk1(1'b0),  // Not used
        .refclk4(1'b0),  // Not used

        // Reset (active low)
        .resetn(pcie_perst_n),
        .nInit_done(rst_n),  // FPGA config done

        // PLL lock output
        .pll_lock_o(),  // Unused

        // QoS device load (not used initially)
        .u2ip_0_qos_devload(2'b00),
        .u2ip_1_qos_devload(2'b00),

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

    // Clock assignments
    assign avmm_clk = cxl_clk;
    // Note: avmm_reset_n is provided by CXL IP output (ip2csr_avmm_rstn)

    // ========================================================================
    // MMIO Controller (BAR0-3 Decoder)
    // ========================================================================

    // Simplified MMIO controller for Vortex CSR access
    // Full implementation would include SQ/CQ/Loader windows

    always_ff @(posedge avmm_clk or negedge avmm_reset_n) begin
        if (!avmm_reset_n) begin
            vortex_csr_valid <= 1'b0;
            avmm_readdata <= 64'h0;
            avmm_readdatavalid <= 1'b0;
            avmm_waitrequest <= 1'b0;
            doorbell_trigger <= 1'b0;
        end else begin
            // Default
            vortex_csr_valid <= 1'b0;
            avmm_readdatavalid <= 1'b0;
            doorbell_trigger <= 1'b0;

            // AVMM transaction handling
            if (avmm_read || avmm_write) begin
                // Check if address is in Vortex CSR range (0x090-0x150)
                if (avmm_address >= 12'h090 && avmm_address < 12'h160) begin
                    vortex_csr_valid <= 1'b1;
                    vortex_csr_addr <= avmm_address[11:0];
                    vortex_csr_wdata <= avmm_writedata;
                    vortex_csr_write <= avmm_write;
                end

                // Doorbell register (triggers SQ processing)
                if (avmm_write && avmm_address == CSR_DOORBELL) begin
                    doorbell_trigger <= 1'b1;
                end

                // Read response (next cycle)
                if (avmm_read && vortex_csr_ready) begin
                    avmm_readdata <= vortex_csr_rdata;
                    avmm_readdatavalid <= 1'b1;
                end
            end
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

        // AXI Port0 (Host Memory)
        .m_axi_port0_awid(cafu_port0_awid),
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
        .m_axi_port0_bid(cafu_port0_bid),
        .m_axi_port0_bresp(cafu_port0_bresp),
        .m_axi_port0_bvalid(cafu_port0_bvalid),
        .m_axi_port0_bready(cafu_port0_bready),
        .m_axi_port0_arid(cafu_port0_arid),
        .m_axi_port0_araddr(cafu_port0_araddr),
        .m_axi_port0_arlen(cafu_port0_arlen),
        .m_axi_port0_arsize(cafu_port0_arsize),
        .m_axi_port0_arburst(cafu_port0_arburst),
        .m_axi_port0_arlock(cafu_port0_arlock),
        .m_axi_port0_arcache(cafu_port0_arcache),
        .m_axi_port0_arprot(cafu_port0_arprot),
        .m_axi_port0_arvalid(cafu_port0_arvalid),
        .m_axi_port0_arready(cafu_port0_arready),
        .m_axi_port0_rid(cafu_port0_rid),
        .m_axi_port0_rdata(cafu_port0_rdata),
        .m_axi_port0_rresp(cafu_port0_rresp),
        .m_axi_port0_rlast(cafu_port0_rlast),
        .m_axi_port0_rvalid(cafu_port0_rvalid),
        .m_axi_port0_rready(cafu_port0_rready),

        // AXI Port1 (Device Memory) - similar connections
        .m_axi_port1_awid(cafu_port1_awid),
        .m_axi_port1_awaddr(cafu_port1_awaddr),
        // ... (all other Port1 signals)
        .m_axi_port1_rready(cafu_port1_rready)
    );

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
