// vortex_gpu_wrapper.sv
// Wrapper module for Vortex GPU integration with FireSim CXL infrastructure
// Provides CSR interface, kernel launch control, and dual AXI4-MM ports

`include "VX_define.vh"

module vortex_gpu_wrapper
    import cxl_memuring_vortex_pkg::*;
(
    input  logic        clk,
    input  logic        rst_n,

    // CSR interface (from MMIO controller)
    input  logic        csr_valid,
    input  logic        csr_write,
    input  logic [11:0] csr_addr,
    input  logic [63:0] csr_wdata,
    output logic        csr_ready,
    output logic [63:0] csr_rdata,

    // Kernel launch interface (from Kernel Launcher)
    input  logic                kernel_launch_valid,
    input  vortex_kernel_args_t kernel_args,
    output logic                kernel_launch_ready,
    output logic                kernel_done,
    output logic [31:0]         kernel_status,

    // Performance counter output
    output vortex_perf_counters_t perf_counters,

    // AXI4-MM Master Port 0 (Host Memory via CAFU Port0)
    output logic [3:0]   m_axi_port0_awid,
    output logic [63:0]  m_axi_port0_awaddr,
    output logic [7:0]   m_axi_port0_awlen,
    output logic [2:0]   m_axi_port0_awsize,
    output logic [1:0]   m_axi_port0_awburst,
    output logic         m_axi_port0_awlock,
    output logic [3:0]   m_axi_port0_awcache,
    output logic [2:0]   m_axi_port0_awprot,
    output logic         m_axi_port0_awvalid,
    input  logic         m_axi_port0_awready,
    output logic [511:0] m_axi_port0_wdata,
    output logic [63:0]  m_axi_port0_wstrb,
    output logic         m_axi_port0_wlast,
    output logic         m_axi_port0_wvalid,
    input  logic         m_axi_port0_wready,
    input  logic [3:0]   m_axi_port0_bid,
    input  logic [1:0]   m_axi_port0_bresp,
    input  logic         m_axi_port0_bvalid,
    output logic         m_axi_port0_bready,
    output logic [3:0]   m_axi_port0_arid,
    output logic [63:0]  m_axi_port0_araddr,
    output logic [7:0]   m_axi_port0_arlen,
    output logic [2:0]   m_axi_port0_arsize,
    output logic [1:0]   m_axi_port0_arburst,
    output logic         m_axi_port0_arlock,
    output logic [3:0]   m_axi_port0_arcache,
    output logic [2:0]   m_axi_port0_arprot,
    output logic         m_axi_port0_arvalid,
    input  logic         m_axi_port0_arready,
    input  logic [3:0]   m_axi_port0_rid,
    input  logic [511:0] m_axi_port0_rdata,
    input  logic [1:0]   m_axi_port0_rresp,
    input  logic         m_axi_port0_rlast,
    input  logic         m_axi_port0_rvalid,
    output logic         m_axi_port0_rready,

    // AXI4-MM Master Port 1 (Device Memory via CAFU Port1)
    output logic [3:0]   m_axi_port1_awid,
    output logic [63:0]  m_axi_port1_awaddr,
    output logic [7:0]   m_axi_port1_awlen,
    output logic [2:0]   m_axi_port1_awsize,
    output logic [1:0]   m_axi_port1_awburst,
    output logic         m_axi_port1_awlock,
    output logic [3:0]   m_axi_port1_awcache,
    output logic [2:0]   m_axi_port1_awprot,
    output logic         m_axi_port1_awvalid,
    input  logic         m_axi_port1_awready,
    output logic [511:0] m_axi_port1_wdata,
    output logic [63:0]  m_axi_port1_wstrb,
    output logic         m_axi_port1_wlast,
    output logic         m_axi_port1_wvalid,
    input  logic         m_axi_port1_wready,
    input  logic [3:0]   m_axi_port1_bid,
    input  logic [1:0]   m_axi_port1_bresp,
    input  logic         m_axi_port1_bvalid,
    output logic         m_axi_port1_bready,
    output logic [3:0]   m_axi_port1_arid,
    output logic [63:0]  m_axi_port1_araddr,
    output logic [7:0]   m_axi_port1_arlen,
    output logic [2:0]   m_axi_port1_arsize,
    output logic [1:0]   m_axi_port1_arburst,
    output logic         m_axi_port1_arlock,
    output logic [3:0]   m_axi_port1_arcache,
    output logic [2:0]   m_axi_port1_arprot,
    output logic         m_axi_port1_arvalid,
    input  logic         m_axi_port1_arready,
    input  logic [3:0]   m_axi_port1_rid,
    input  logic [511:0] m_axi_port1_rdata,
    input  logic [1:0]   m_axi_port1_rresp,
    input  logic         m_axi_port1_rlast,
    input  logic         m_axi_port1_rvalid,
    output logic         m_axi_port1_rready
);

    // CSR register file
    logic [63:0] csr_registers [32];

    // Vortex GPU core signals
    logic        vx_busy;
    logic        vx_reset;
    logic [63:0] vx_pc_start;

    // Memory request/response interfaces
    logic        vx_mem_req_valid;
    logic        vx_mem_req_ready;
    logic        vx_mem_req_rw;
    logic [3:0]  vx_mem_req_byteen;
    logic [63:0] vx_mem_req_addr;
    logic [31:0] vx_mem_req_data;
    logic [31:0] vx_mem_req_tag;

    logic        vx_mem_rsp_valid;
    logic        vx_mem_rsp_ready;
    logic [31:0] vx_mem_rsp_data;
    logic [31:0] vx_mem_rsp_tag;

    // Address routing
    logic route_to_port0;
    logic route_to_port1;

    // AXI conversion state machines
    typedef enum logic [2:0] {
        AXI_IDLE,
        AXI_WRITE_ADDR,
        AXI_WRITE_DATA,
        AXI_WRITE_RESP,
        AXI_READ_ADDR,
        AXI_READ_DATA
    } axi_state_t;

    axi_state_t axi_port0_state, axi_port1_state;

    //=========================================================================
    // CSR Register File Implementation
    //=========================================================================

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            for (int i = 0; i < 32; i++) begin
                csr_registers[i] <= 64'h0;
            end
            csr_ready <= 1'b0;
            csr_rdata <= 64'h0;
        end else begin
            csr_ready <= 1'b0;

            if (csr_valid && !csr_ready) begin
                csr_ready <= 1'b1;

                if (csr_write) begin
                    // Write to CSR
                    case (csr_addr)
                        12'h090: csr_registers[0] <= csr_wdata;  // VORTEX_CSR_CONTROL
                        12'h098: csr_registers[1] <= csr_wdata;  // VORTEX_CSR_STATUS
                        12'h0A0: csr_registers[2] <= csr_wdata;  // VORTEX_CSR_PC_START
                        12'h0A8: csr_registers[3] <= csr_wdata;  // VORTEX_CSR_NUM_WARPS
                        12'h0B0: csr_registers[4] <= csr_wdata;  // VORTEX_CSR_NUM_THREADS
                        12'h0B8: csr_registers[5] <= csr_wdata;  // VORTEX_CSR_WARP_SIZE
                        default: begin
                            // Ignore writes to read-only or undefined registers
                        end
                    endcase
                end else begin
                    // Read from CSR
                    case (csr_addr)
                        12'h090: csr_rdata <= csr_registers[0];  // VORTEX_CSR_CONTROL
                        12'h098: csr_rdata <= {63'h0, vx_busy};  // VORTEX_CSR_STATUS
                        12'h0A0: csr_rdata <= csr_registers[2];  // VORTEX_CSR_PC_START
                        12'h0A8: csr_rdata <= csr_registers[3];  // VORTEX_CSR_NUM_WARPS
                        12'h0B0: csr_rdata <= csr_registers[4];  // VORTEX_CSR_NUM_THREADS
                        12'h0B8: csr_rdata <= csr_registers[5];  // VORTEX_CSR_WARP_SIZE
                        12'h100: csr_rdata <= perf_counters.cycles;
                        12'h108: csr_rdata <= perf_counters.instrs;
                        12'h110: csr_rdata <= perf_counters.mem_reads;
                        12'h118: csr_rdata <= perf_counters.mem_writes;
                        12'h120: csr_rdata <= perf_counters.cache_hits;
                        12'h128: csr_rdata <= perf_counters.cache_misses;
                        default: csr_rdata <= 64'h0;
                    endcase
                end
            end
        end
    end

    //=========================================================================
    // Kernel Launch Control
    //=========================================================================

    logic kernel_running;
    logic [31:0] kernel_timeout_counter;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            kernel_running <= 1'b0;
            kernel_done <= 1'b0;
            kernel_status <= 32'h0;
            kernel_launch_ready <= 1'b1;
            vx_reset <= 1'b1;
            vx_pc_start <= 64'h0;
            kernel_timeout_counter <= 32'h0;
        end else begin
            kernel_done <= 1'b0;

            if (kernel_launch_valid && kernel_launch_ready && !kernel_running) begin
                // Start new kernel
                kernel_running <= 1'b1;
                kernel_launch_ready <= 1'b0;
                vx_reset <= 1'b0;
                vx_pc_start <= kernel_args.pc_start;
                kernel_timeout_counter <= 32'h0;

                // Note: CSRs should be configured via CSR interface before launching

            end else if (kernel_running) begin
                kernel_timeout_counter <= kernel_timeout_counter + 1;

                // Check for completion or timeout
                if (!vx_busy || kernel_timeout_counter == 32'hFFFFFFFF) begin
                    kernel_running <= 1'b0;
                    kernel_done <= 1'b1;
                    kernel_launch_ready <= 1'b1;
                    vx_reset <= 1'b1;
                    kernel_status <= vx_busy ? 32'h2 : 32'h0;  // 0=success, 2=timeout
                end
            end
        end
    end

    //=========================================================================
    // Address Routing Logic
    //=========================================================================

    // Route based on address bit[40]:
    // 1 = Host memory (CAFU Port0, CXL.cache coherent)
    // 0 = Device memory (CAFU Port1, local DDR)
    assign route_to_port0 = vx_mem_req_addr[40];
    assign route_to_port1 = !vx_mem_req_addr[40];

    //=========================================================================
    // AXI4-MM Port0 Interface (Host Memory)
    //=========================================================================

    logic [63:0] port0_addr_latch;
    logic [31:0] port0_data_latch;
    logic        port0_rw_latch;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            axi_port0_state <= AXI_IDLE;
            m_axi_port0_awvalid <= 1'b0;
            m_axi_port0_wvalid <= 1'b0;
            m_axi_port0_bready <= 1'b0;
            m_axi_port0_arvalid <= 1'b0;
            m_axi_port0_rready <= 1'b0;
            port0_addr_latch <= 64'h0;
            port0_data_latch <= 32'h0;
            port0_rw_latch <= 1'b0;
        end else begin
            case (axi_port0_state)
                AXI_IDLE: begin
                    if (vx_mem_req_valid && route_to_port0) begin
                        port0_addr_latch <= {24'h0, vx_mem_req_addr[39:0]};  // Mask to 40-bit
                        port0_data_latch <= vx_mem_req_data;
                        port0_rw_latch <= vx_mem_req_rw;

                        if (vx_mem_req_rw) begin
                            // Write transaction
                            axi_port0_state <= AXI_WRITE_ADDR;
                            m_axi_port0_awvalid <= 1'b1;
                            m_axi_port0_awaddr <= {24'h0, vx_mem_req_addr[39:0]};
                            m_axi_port0_awid <= 4'h0;
                            m_axi_port0_awlen <= 8'h0;  // Single beat
                            m_axi_port0_awsize <= 3'b010;  // 4 bytes
                            m_axi_port0_awburst <= 2'b01;  // INCR
                        end else begin
                            // Read transaction
                            axi_port0_state <= AXI_READ_ADDR;
                            m_axi_port0_arvalid <= 1'b1;
                            m_axi_port0_araddr <= {24'h0, vx_mem_req_addr[39:0]};
                            m_axi_port0_arid <= 4'h0;
                            m_axi_port0_arlen <= 8'h0;  // Single beat
                            m_axi_port0_arsize <= 3'b010;  // 4 bytes
                            m_axi_port0_arburst <= 2'b01;  // INCR
                        end
                    end
                end

                AXI_WRITE_ADDR: begin
                    if (m_axi_port0_awready) begin
                        m_axi_port0_awvalid <= 1'b0;
                        axi_port0_state <= AXI_WRITE_DATA;
                        m_axi_port0_wvalid <= 1'b1;
                        m_axi_port0_wdata <= {480'h0, port0_data_latch};
                        m_axi_port0_wstrb <= 64'hF;  // 4 bytes enabled
                        m_axi_port0_wlast <= 1'b1;
                    end
                end

                AXI_WRITE_DATA: begin
                    if (m_axi_port0_wready) begin
                        m_axi_port0_wvalid <= 1'b0;
                        axi_port0_state <= AXI_WRITE_RESP;
                        m_axi_port0_bready <= 1'b1;
                    end
                end

                AXI_WRITE_RESP: begin
                    if (m_axi_port0_bvalid) begin
                        m_axi_port0_bready <= 1'b0;
                        axi_port0_state <= AXI_IDLE;
                    end
                end

                AXI_READ_ADDR: begin
                    if (m_axi_port0_arready) begin
                        m_axi_port0_arvalid <= 1'b0;
                        axi_port0_state <= AXI_READ_DATA;
                        m_axi_port0_rready <= 1'b1;
                    end
                end

                AXI_READ_DATA: begin
                    if (m_axi_port0_rvalid) begin
                        m_axi_port0_rready <= 1'b0;
                        axi_port0_state <= AXI_IDLE;
                    end
                end
            endcase
        end
    end

    // Unused Port0 signals
    assign m_axi_port0_awlock = 1'b0;
    assign m_axi_port0_awcache = 4'h0;
    assign m_axi_port0_awprot = 3'h0;
    assign m_axi_port0_arlock = 1'b0;
    assign m_axi_port0_arcache = 4'h0;
    assign m_axi_port0_arprot = 3'h0;

    //=========================================================================
    // AXI4-MM Port1 Interface (Device Memory) - Similar to Port0
    //=========================================================================

    logic [63:0] port1_addr_latch;
    logic [31:0] port1_data_latch;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            axi_port1_state <= AXI_IDLE;
            m_axi_port1_awvalid <= 1'b0;
            m_axi_port1_wvalid <= 1'b0;
            m_axi_port1_bready <= 1'b0;
            m_axi_port1_arvalid <= 1'b0;
            m_axi_port1_rready <= 1'b0;
            port1_addr_latch <= 64'h0;
            port1_data_latch <= 32'h0;
        end else begin
            case (axi_port1_state)
                AXI_IDLE: begin
                    if (vx_mem_req_valid && route_to_port1) begin
                        port1_addr_latch <= {24'h0, vx_mem_req_addr[39:0]};
                        port1_data_latch <= vx_mem_req_data;

                        if (vx_mem_req_rw) begin
                            axi_port1_state <= AXI_WRITE_ADDR;
                            m_axi_port1_awvalid <= 1'b1;
                            m_axi_port1_awaddr <= {24'h0, vx_mem_req_addr[39:0]};
                            m_axi_port1_awid <= 4'h0;
                            m_axi_port1_awlen <= 8'h0;
                            m_axi_port1_awsize <= 3'b010;
                            m_axi_port1_awburst <= 2'b01;
                        end else begin
                            axi_port1_state <= AXI_READ_ADDR;
                            m_axi_port1_arvalid <= 1'b1;
                            m_axi_port1_araddr <= {24'h0, vx_mem_req_addr[39:0]};
                            m_axi_port1_arid <= 4'h0;
                            m_axi_port1_arlen <= 8'h0;
                            m_axi_port1_arsize <= 3'b010;
                            m_axi_port1_arburst <= 2'b01;
                        end
                    end
                end

                AXI_WRITE_ADDR: begin
                    if (m_axi_port1_awready) begin
                        m_axi_port1_awvalid <= 1'b0;
                        axi_port1_state <= AXI_WRITE_DATA;
                        m_axi_port1_wvalid <= 1'b1;
                        m_axi_port1_wdata <= {480'h0, port1_data_latch};
                        m_axi_port1_wstrb <= 64'hF;
                        m_axi_port1_wlast <= 1'b1;
                    end
                end

                AXI_WRITE_DATA: begin
                    if (m_axi_port1_wready) begin
                        m_axi_port1_wvalid <= 1'b0;
                        axi_port1_state <= AXI_WRITE_RESP;
                        m_axi_port1_bready <= 1'b1;
                    end
                end

                AXI_WRITE_RESP: begin
                    if (m_axi_port1_bvalid) begin
                        m_axi_port1_bready <= 1'b0;
                        axi_port1_state <= AXI_IDLE;
                    end
                end

                AXI_READ_ADDR: begin
                    if (m_axi_port1_arready) begin
                        m_axi_port1_arvalid <= 1'b0;
                        axi_port1_state <= AXI_READ_DATA;
                        m_axi_port1_rready <= 1'b1;
                    end
                end

                AXI_READ_DATA: begin
                    if (m_axi_port1_rvalid) begin
                        m_axi_port1_rready <= 1'b0;
                        axi_port1_state <= AXI_IDLE;
                    end
                end
            endcase
        end
    end

    // Unused Port1 signals
    assign m_axi_port1_awlock = 1'b0;
    assign m_axi_port1_awcache = 4'h0;
    assign m_axi_port1_awprot = 3'h0;
    assign m_axi_port1_arlock = 1'b0;
    assign m_axi_port1_arcache = 4'h0;
    assign m_axi_port1_arprot = 3'h0;

    //=========================================================================
    // Memory Request/Response Arbitration
    //=========================================================================

    assign vx_mem_req_ready = (route_to_port0 && axi_port0_state == AXI_IDLE) ||
                               (route_to_port1 && axi_port1_state == AXI_IDLE);

    assign vx_mem_rsp_valid = (m_axi_port0_rvalid && m_axi_port0_rready) ||
                               (m_axi_port1_rvalid && m_axi_port1_rready);

    assign vx_mem_rsp_data = m_axi_port0_rvalid ? m_axi_port0_rdata[31:0] :
                              m_axi_port1_rvalid ? m_axi_port1_rdata[31:0] : 32'h0;

    //=========================================================================
    // Performance Counter Collection
    //=========================================================================

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            perf_counters.cycles <= 64'h0;
            perf_counters.instrs <= 64'h0;
            perf_counters.mem_reads <= 64'h0;
            perf_counters.mem_writes <= 64'h0;
            perf_counters.cache_hits <= 64'h0;
            perf_counters.cache_misses <= 64'h0;
        end else begin
            if (kernel_running) begin
                perf_counters.cycles <= perf_counters.cycles + 1;

                if (vx_mem_req_valid && vx_mem_req_ready) begin
                    if (vx_mem_req_rw) begin
                        perf_counters.mem_writes <= perf_counters.mem_writes + 1;
                    end else begin
                        perf_counters.mem_reads <= perf_counters.mem_reads + 1;
                    end
                end
            end

            // Reset counters when new kernel starts
            if (kernel_launch_valid && kernel_launch_ready) begin
                perf_counters.cycles <= 64'h0;
                perf_counters.instrs <= 64'h0;
                perf_counters.mem_reads <= 64'h0;
                perf_counters.mem_writes <= 64'h0;
                perf_counters.cache_hits <= 64'h0;
                perf_counters.cache_misses <= 64'h0;
            end
        end
    end

    //=========================================================================
    // Vortex GPU Core Instantiation (Placeholder)
    //=========================================================================
    // NOTE: This will be replaced with actual Vortex RTL when integrated

    assign vx_busy = kernel_running;
    assign vx_mem_req_valid = 1'b0;  // Placeholder - will be driven by Vortex
    assign vx_mem_req_rw = 1'b0;
    assign vx_mem_req_byteen = 4'hF;
    assign vx_mem_req_addr = 64'h0;
    assign vx_mem_req_data = 32'h0;
    assign vx_mem_req_tag = 32'h0;
    assign vx_mem_rsp_ready = 1'b1;

    /*
    // When Vortex RTL is integrated, replace placeholder with:
    Vortex vortex_core (
        .clk(clk),
        .reset(vx_reset),
        .busy(vx_busy),

        // Memory interface
        .mem_req_valid(vx_mem_req_valid),
        .mem_req_ready(vx_mem_req_ready),
        .mem_req_rw(vx_mem_req_rw),
        .mem_req_byteen(vx_mem_req_byteen),
        .mem_req_addr(vx_mem_req_addr),
        .mem_req_data(vx_mem_req_data),
        .mem_req_tag(vx_mem_req_tag),

        .mem_rsp_valid(vx_mem_rsp_valid),
        .mem_rsp_ready(vx_mem_rsp_ready),
        .mem_rsp_data(vx_mem_rsp_data),
        .mem_rsp_tag(vx_mem_rsp_tag)
    );
    */

endmodule
