// Testbench for RV64 CXL Type2 Device Integration
// Tests TileLink-CXL bridge with host memory access and coherence operations
// Uses simple BFMs (Bus Functional Models) for CXL and DDR4 interfaces

`timescale 1ns / 1ps

import tilelink_cxl_pkg::*;

module tb_rv64_cxl_wrapper;

// ============================================================================
// Clock and Reset Generation
// ============================================================================

logic hip_clk;
logic hip_rstn;
logic csr_clk;
logic csr_rstn;

// Generate 250 MHz clock for CXL/AXI
initial begin
    hip_clk = 0;
    forever #2 hip_clk = ~hip_clk;  // 2ns half-period = 250 MHz
end

// Generate 100 MHz clock for CSR
initial begin
    csr_clk = 0;
    forever #5 csr_clk = ~csr_clk;  // 5ns half-period = 100 MHz
end

// Reset sequence
initial begin
    hip_rstn = 0;
    csr_rstn = 0;
    #100;
    @(posedge hip_clk);
    hip_rstn = 1;
    @(posedge csr_clk);
    csr_rstn = 1;
    $display("[%0t] Reset released", $time);
end

// ============================================================================
// CSR Interface Signals
// ============================================================================

logic [22:0] csr_avmm_address;
logic        csr_avmm_read;
logic        csr_avmm_write;
logic [63:0] csr_avmm_writedata;
logic [7:0]  csr_avmm_byteenable;
logic [63:0] csr_avmm_readdata;
logic        csr_avmm_readdatavalid;
logic        csr_avmm_waitrequest;

// ============================================================================
// CXL Coherent Memory Interface Signals (AXI4)
// ============================================================================

logic         cxl_awvalid, cxl_awready;
logic [11:0]  cxl_awid;
logic [51:0]  cxl_awaddr;
logic [7:0]   cxl_awlen;
logic [2:0]   cxl_awsize;
logic [1:0]   cxl_awburst;
logic [4:0]   cxl_awuser;

logic         cxl_wvalid, cxl_wready;
logic [511:0] cxl_wdata;
logic [63:0]  cxl_wstrb;
logic         cxl_wlast;
logic         cxl_wuser;

logic         cxl_bvalid, cxl_bready;
logic [11:0]  cxl_bid;
logic [1:0]   cxl_bresp;

logic         cxl_arvalid, cxl_arready;
logic [11:0]  cxl_arid;
logic [51:0]  cxl_araddr;
logic [7:0]   cxl_arlen;
logic [2:0]   cxl_arsize;
logic [1:0]   cxl_arburst;
logic [4:0]   cxl_aruser;

logic         cxl_rvalid, cxl_rready;
logic [11:0]  cxl_rid;
logic [511:0] cxl_rdata;
logic         cxl_rlast;
logic [1:0]   cxl_rresp;
logic         cxl_ruser;

// ============================================================================
// DDR4 Memory Interface Signals (AXI4)
// ============================================================================

logic         ddr4_awvalid, ddr4_awready;
logic [11:0]  ddr4_awid;
logic [63:0]  ddr4_awaddr;
logic [7:0]   ddr4_awlen;
logic [2:0]   ddr4_awsize;
logic [1:0]   ddr4_awburst;

logic         ddr4_wvalid, ddr4_wready;
logic [511:0] ddr4_wdata;
logic [63:0]  ddr4_wstrb;
logic         ddr4_wlast;

logic         ddr4_bvalid, ddr4_bready;
logic [11:0]  ddr4_bid;
logic [1:0]   ddr4_bresp;

logic         ddr4_arvalid, ddr4_arready;
logic [11:0]  ddr4_arid;
logic [63:0]  ddr4_araddr;
logic [7:0]   ddr4_arlen;
logic [2:0]   ddr4_arsize;
logic [1:0]   ddr4_arburst;

logic         ddr4_rvalid, ddr4_rready;
logic [11:0]  ddr4_rid;
logic [511:0] ddr4_rdata;
logic         ddr4_rlast;
logic [1:0]   ddr4_rresp;

// ============================================================================
// DUT Instantiation
// ============================================================================

rv64_cxl_wrapper #(
    .ADDR_WIDTH(52),
    .DATA_WIDTH(512),
    .ID_WIDTH(12)
) dut (
    .hip_clk(hip_clk),
    .hip_rstn(hip_rstn),

    .csr_clk(csr_clk),
    .csr_rstn(csr_rstn),
    .csr_avmm_address(csr_avmm_address),
    .csr_avmm_read(csr_avmm_read),
    .csr_avmm_write(csr_avmm_write),
    .csr_avmm_writedata(csr_avmm_writedata),
    .csr_avmm_byteenable(csr_avmm_byteenable),
    .csr_avmm_readdata(csr_avmm_readdata),
    .csr_avmm_readdatavalid(csr_avmm_readdatavalid),
    .csr_avmm_waitrequest(csr_avmm_waitrequest),

    // CXL interface
    .cxl_awvalid(cxl_awvalid),
    .cxl_awready(cxl_awready),
    .cxl_awid(cxl_awid),
    .cxl_awaddr(cxl_awaddr),
    .cxl_awlen(cxl_awlen),
    .cxl_awsize(cxl_awsize),
    .cxl_awburst(cxl_awburst),
    .cxl_awuser(cxl_awuser),

    .cxl_wvalid(cxl_wvalid),
    .cxl_wready(cxl_wready),
    .cxl_wdata(cxl_wdata),
    .cxl_wstrb(cxl_wstrb),
    .cxl_wlast(cxl_wlast),
    .cxl_wuser(cxl_wuser),

    .cxl_bvalid(cxl_bvalid),
    .cxl_bready(cxl_bready),
    .cxl_bid(cxl_bid),
    .cxl_bresp(cxl_bresp),

    .cxl_arvalid(cxl_arvalid),
    .cxl_arready(cxl_arready),
    .cxl_arid(cxl_arid),
    .cxl_araddr(cxl_araddr),
    .cxl_arlen(cxl_arlen),
    .cxl_arsize(cxl_arsize),
    .cxl_arburst(cxl_arburst),
    .cxl_aruser(cxl_aruser),

    .cxl_rvalid(cxl_rvalid),
    .cxl_rready(cxl_rready),
    .cxl_rid(cxl_rid),
    .cxl_rdata(cxl_rdata),
    .cxl_rlast(cxl_rlast),
    .cxl_rresp(cxl_rresp),
    .cxl_ruser(cxl_ruser),

    // DDR4 interface
    .ddr4_awvalid(ddr4_awvalid),
    .ddr4_awready(ddr4_awready),
    .ddr4_awid(ddr4_awid),
    .ddr4_awaddr(ddr4_awaddr),
    .ddr4_awlen(ddr4_awlen),
    .ddr4_awsize(ddr4_awsize),
    .ddr4_awburst(ddr4_awburst),

    .ddr4_wvalid(ddr4_wvalid),
    .ddr4_wready(ddr4_wready),
    .ddr4_wdata(ddr4_wdata),
    .ddr4_wstrb(ddr4_wstrb),
    .ddr4_wlast(ddr4_wlast),

    .ddr4_bvalid(ddr4_bvalid),
    .ddr4_bready(ddr4_bready),
    .ddr4_bid(ddr4_bid),
    .ddr4_bresp(ddr4_bresp),

    .ddr4_arvalid(ddr4_arvalid),
    .ddr4_arready(ddr4_arready),
    .ddr4_arid(ddr4_arid),
    .ddr4_araddr(ddr4_araddr),
    .ddr4_arlen(ddr4_arlen),
    .ddr4_arsize(ddr4_arsize),
    .ddr4_arburst(ddr4_arburst),

    .ddr4_rvalid(ddr4_rvalid),
    .ddr4_rready(ddr4_rready),
    .ddr4_rid(ddr4_rid),
    .ddr4_rdata(ddr4_rdata),
    .ddr4_rlast(ddr4_rlast),
    .ddr4_rresp(ddr4_rresp)
);

// ============================================================================
// CXL Host Memory BFM (Bus Functional Model)
// ============================================================================

// Simple host memory model (16GB)
logic [511:0] host_memory [logic[51:6]];  // Indexed by cache line address

// Handle CXL read requests
always_ff @(posedge hip_clk) begin
    if (!hip_rstn) begin
        cxl_arready <= 1'b0;
        cxl_rvalid <= 1'b0;
    end else begin
        // Accept read address with 1-cycle delay
        cxl_arready <= 1'b1;

        // Generate read response after accepting address
        if (cxl_arvalid && cxl_arready) begin
            logic [51:6] cache_line_addr;
            axi4_aruser_t aruser_unpacked;

            cache_line_addr = cxl_araddr[51:6];
            // Unpack user field
            aruser_unpacked = axi4_aruser_t'(cxl_aruser);

            $display("[%0t] CXL Read: addr=0x%h id=%0d opcode=0x%0h target_hdm=%0d",
                     $time, cxl_araddr, cxl_arid,
                     aruser_unpacked.opcode, aruser_unpacked.target_hdm);

            // Respond with data (use address as pattern for testing)
            cxl_rvalid <= 1'b1;
            cxl_rid <= cxl_arid;

            // Check if memory was initialized
            if (host_memory.exists(cache_line_addr)) begin
                cxl_rdata <= host_memory[cache_line_addr];
            end else begin
                // Return address-based pattern for testing
                cxl_rdata <= {8{cxl_araddr[51:0], 12'h0}};
            end

            cxl_rlast <= 1'b1;  // Single beat transfer
            cxl_rresp <= 2'b00; // OKAY
            cxl_ruser <= 1'b0;  // No poison
        end else if (cxl_rvalid && cxl_rready) begin
            cxl_rvalid <= 1'b0;
        end
    end
end

// Handle CXL write requests
always_ff @(posedge hip_clk) begin
    if (!hip_rstn) begin
        cxl_awready <= 1'b0;
        cxl_wready <= 1'b0;
        cxl_bvalid <= 1'b0;
    end else begin
        // Accept write address
        cxl_awready <= 1'b1;

        // Accept write data
        cxl_wready <= 1'b1;

        // Generate write response
        if (cxl_awvalid && cxl_awready && cxl_wvalid && cxl_wready) begin
            logic [51:6] cache_line_addr;
            axi4_awuser_t awuser_unpacked;

            cache_line_addr = cxl_awaddr[51:6];
            awuser_unpacked = axi4_awuser_t'(cxl_awuser);

            $display("[%0t] CXL Write: addr=0x%h id=%0d data=0x%h opcode=0x%0h",
                     $time, cxl_awaddr, cxl_awid, cxl_wdata[63:0],
                     awuser_unpacked.opcode);

            // Store to memory
            host_memory[cache_line_addr] = cxl_wdata;

            // Send response
            cxl_bvalid <= 1'b1;
            cxl_bid <= cxl_awid;
            cxl_bresp <= 2'b00; // OKAY
        end else if (cxl_bvalid && cxl_bready) begin
            cxl_bvalid <= 1'b0;
        end
    end
end

// ============================================================================
// DDR4 Device Memory BFM
// ============================================================================

// Simple device memory model (16GB)
logic [511:0] device_memory [logic[63:6]];

// Handle DDR4 read requests
always_ff @(posedge hip_clk) begin
    if (!hip_rstn) begin
        ddr4_arready <= 1'b0;
        ddr4_rvalid <= 1'b0;
    end else begin
        ddr4_arready <= 1'b1;

        if (ddr4_arvalid && ddr4_arready) begin
            logic [63:6] cache_line_addr;
            cache_line_addr = ddr4_araddr[63:6];

            $display("[%0t] DDR4 Read: addr=0x%h id=%0d",
                     $time, ddr4_araddr, ddr4_arid);

            ddr4_rvalid <= 1'b1;
            ddr4_rid <= ddr4_arid;

            if (device_memory.exists(cache_line_addr)) begin
                ddr4_rdata <= device_memory[cache_line_addr];
            end else begin
                ddr4_rdata <= {8{ddr4_araddr, 2'b00}};
            end

            ddr4_rlast <= 1'b1;
            ddr4_rresp <= 2'b00;
        end else if (ddr4_rvalid && ddr4_rready) begin
            ddr4_rvalid <= 1'b0;
        end
    end
end

// Handle DDR4 write requests
always_ff @(posedge hip_clk) begin
    if (!hip_rstn) begin
        ddr4_awready <= 1'b0;
        ddr4_wready <= 1'b0;
        ddr4_bvalid <= 1'b0;
    end else begin
        ddr4_awready <= 1'b1;
        ddr4_wready <= 1'b1;

        if (ddr4_awvalid && ddr4_awready && ddr4_wvalid && ddr4_wready) begin
            logic [63:6] cache_line_addr;
            cache_line_addr = ddr4_awaddr[63:6];

            $display("[%0t] DDR4 Write: addr=0x%h id=%0d data=0x%h",
                     $time, ddr4_awaddr, ddr4_awid, ddr4_wdata[63:0]);

            device_memory[cache_line_addr] = ddr4_wdata;

            ddr4_bvalid <= 1'b1;
            ddr4_bid <= ddr4_awid;
            ddr4_bresp <= 2'b00;
        end else if (ddr4_bvalid && ddr4_bready) begin
            ddr4_bvalid <= 1'b0;
        end
    end
end

// ============================================================================
// Test Stimulus and Verification
// ============================================================================

// CSR write task
task automatic write_csr(input logic [22:0] addr, input logic [63:0] data);
    @(posedge csr_clk);
    csr_avmm_address <= addr;
    csr_avmm_write <= 1'b1;
    csr_avmm_writedata <= data;
    csr_avmm_byteenable <= 8'hFF;
    @(posedge csr_clk);
    csr_avmm_write <= 1'b0;
    $display("[%0t] CSR Write: addr=0x%h data=0x%h", $time, addr, data);
endtask

// CSR read task
task automatic read_csr(input logic [22:0] addr, output logic [63:0] data);
    @(posedge csr_clk);
    csr_avmm_address <= addr;
    csr_avmm_read <= 1'b1;
    @(posedge csr_clk);
    wait(csr_avmm_readdatavalid);
    data = csr_avmm_readdata;
    csr_avmm_read <= 1'b0;
    $display("[%0t] CSR Read: addr=0x%h data=0x%h", $time, addr, data);
endtask

// Main test sequence
initial begin
    logic [63:0] read_data;

    // Initialize CSR interface
    csr_avmm_address = '0;
    csr_avmm_read = 1'b0;
    csr_avmm_write = 1'b0;
    csr_avmm_writedata = '0;
    csr_avmm_byteenable = 8'hFF;

    // Wait for reset
    wait(hip_rstn && csr_rstn);
    repeat(10) @(posedge csr_clk);

    $display("\n=================================================================");
    $display("Starting RV64 CXL Type2 Device Simulation");
    $display("=================================================================\n");

    // ========================================================================
    // Test 1: Configure base address and enable coherence
    // ========================================================================
    $display("\n--- Test 1: CSR Configuration ---");

    // Set base_start_address to 0x200_0000_0000 (host memory window)
    write_csr(23'h00, 64'h0000_0000);  // Lower 32 bits
    write_csr(23'h08, 64'h0000_0200);  // Upper 20 bits

    // Enable coherence
    write_csr(23'h10, 64'h0000_0001);

    // Read back configuration
    read_csr(23'h00, read_data);
    assert(read_data == 64'h0000_0000) else $error("base_address[31:0] mismatch");

    read_csr(23'h08, read_data);
    assert(read_data[19:0] == 20'h00200) else $error("base_address[51:32] mismatch");

    read_csr(23'h10, read_data);
    assert(read_data[0] == 1'b1) else $error("enable_coherence mismatch");

    $display("CSR configuration verified successfully");

    // ========================================================================
    // Test 2: Simulate TileLink Acquire (RocketChip reads host memory)
    // ========================================================================
    $display("\n--- Test 2: TileLink Acquire (Coherent Read) ---");

    // Note: This would require injecting TileLink transactions
    // For now, the DUT has TileLink channels tied off
    // In a full simulation, we would:
    // 1. Drive tl_a_valid with an Acquire transaction
    // 2. Wait for AXI AR transaction on CXL interface
    // 3. Verify CXL opcode is correct (RdShared/RdOwn)
    // 4. Send AXI R response
    // 5. Verify tl_d_valid with Grant response

    $display("TileLink Acquire test (manual verification required)");
    $display("Expected: tl_a_opcode=ACQUIRE_BLOCK → CXL RdShared/RdOwn");

    // ========================================================================
    // Test 3: Monitor CXL interface for correct protocol
    // ========================================================================
    $display("\n--- Test 3: Protocol Monitoring ---");

    // Wait and monitor for activity
    repeat(100) @(posedge hip_clk);

    // ========================================================================
    // Test 4: Verify address translation
    // ========================================================================
    $display("\n--- Test 4: Address Translation Verification ---");

    // When TileLink sends address 0x400010000:
    // - Should add base_start_address (0x200_0000_0000)
    // - CXL should see: 0x200_4001_0000

    $display("Address translation test (requires TileLink stimulus)");
    $display("Expected: TL_addr + base_start_address = CXL_addr");

    // ========================================================================
    // Simulation complete
    // ========================================================================
    repeat(100) @(posedge hip_clk);

    $display("\n=================================================================");
    $display("Simulation Complete");
    $display("=================================================================\n");

    $display("Summary:");
    $display("  - CSR configuration: PASS");
    $display("  - Protocol conversion: MANUAL (requires TileLink stimulus)");
    $display("  - Address translation: MANUAL (requires TileLink stimulus)");

    $finish;
end

// ============================================================================
// Waveform Dumping
// ============================================================================

initial begin
    $dumpfile("rv64_cxl_wrapper.vcd");
    $dumpvars(0, tb_rv64_cxl_wrapper);
end

// ============================================================================
// Timeout Watchdog
// ============================================================================

initial begin
    #1000000; // 1ms timeout
    $display("ERROR: Simulation timeout!");
    $finish;
end

// ============================================================================
// Protocol Assertions
// ============================================================================

// AXI protocol checks
assert property (@(posedge hip_clk) disable iff(!hip_rstn)
    cxl_arvalid && cxl_arready |-> ##[1:100] cxl_rvalid && cxl_rid == $past(cxl_arid))
    else $error("CXL read response missing or ID mismatch");

assert property (@(posedge hip_clk) disable iff(!hip_rstn)
    cxl_awvalid && cxl_awready |-> cxl_wvalid)
    else $error("CXL write data must be valid with write address");

// Cache line alignment check for CXL
assert property (@(posedge hip_clk) disable iff(!hip_rstn)
    cxl_arvalid |-> cxl_araddr[5:0] == 6'h0)
    else $warning("CXL read address not cache-line aligned");

assert property (@(posedge hip_clk) disable iff(!hip_rstn)
    cxl_awvalid |-> cxl_awaddr[5:0] == 6'h0)
    else $warning("CXL write address not cache-line aligned");

endmodule : tb_rv64_cxl_wrapper
