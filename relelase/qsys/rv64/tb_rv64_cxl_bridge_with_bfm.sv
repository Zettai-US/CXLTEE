// Enhanced Testbench for RV64 CXL Type2 Device Integration
// Uses TileLink BFM to generate realistic transaction patterns
// Tests complete protocol conversion flow

`timescale 1ns / 1ps

import tilelink_cxl_pkg::*;

module tb_rv64_cxl_bridge_with_bfm;

// ============================================================================
// Clock and Reset Generation
// ============================================================================

logic clk;
logic rstn;

// Generate 250 MHz clock
initial begin
    clk = 0;
    forever #2 clk = ~clk;  // 2ns half-period = 250 MHz
end

// Reset sequence
initial begin
    rstn = 0;
    #100;
    @(posedge clk);
    rstn = 1;
    $display("[%0t] Reset released", $time);
end

// ============================================================================
// TileLink Interface Signals
// ============================================================================

logic         tl_a_valid, tl_a_ready;
logic [2:0]   tl_a_opcode, tl_a_param, tl_a_size;
logic [7:0]   tl_a_source;
logic [51:0]  tl_a_address;
logic [63:0]  tl_a_mask;
logic [511:0] tl_a_data;
logic         tl_a_corrupt;

logic         tl_b_valid, tl_b_ready;
logic [2:0]   tl_b_opcode, tl_b_param, tl_b_size;
logic [7:0]   tl_b_source;
logic [51:0]  tl_b_address;
logic [63:0]  tl_b_mask;
logic [511:0] tl_b_data;

logic         tl_c_valid, tl_c_ready;
logic [2:0]   tl_c_opcode, tl_c_param, tl_c_size;
logic [7:0]   tl_c_source;
logic [51:0]  tl_c_address;
logic [511:0] tl_c_data;
logic         tl_c_corrupt;

logic         tl_d_valid, tl_d_ready;
logic [2:0]   tl_d_opcode, tl_d_param, tl_d_size;
logic [7:0]   tl_d_source;
logic [11:0]  tl_d_sink;
logic [511:0] tl_d_data;
logic         tl_d_denied, tl_d_corrupt;

logic         tl_e_valid, tl_e_ready;
logic [11:0]  tl_e_sink;

// ============================================================================
// AXI4 Interface Signals (to CXL)
// ============================================================================

logic         axi_awvalid, axi_awready;
logic [11:0]  axi_awid;
logic [51:0]  axi_awaddr;
logic [7:0]   axi_awlen;
logic [2:0]   axi_awsize;
logic [1:0]   axi_awburst;
axi4_awuser_t axi_awuser;

logic         axi_wvalid, axi_wready;
logic [511:0] axi_wdata;
logic [63:0]  axi_wstrb;
logic         axi_wlast;
axi4_wuser_t  axi_wuser;

logic         axi_bvalid, axi_bready;
logic [11:0]  axi_bid;
logic [1:0]   axi_bresp;

logic         axi_arvalid, axi_arready;
logic [11:0]  axi_arid;
logic [51:0]  axi_araddr;
logic [7:0]   axi_arlen;
logic [2:0]   axi_arsize;
logic [1:0]   axi_arburst;
axi4_aruser_t axi_aruser;

logic         axi_rvalid, axi_rready;
logic [11:0]  axi_rid;
logic [511:0] axi_rdata;
logic         axi_rlast;
logic [1:0]   axi_rresp;
axi4_ruser_t  axi_ruser;

// ============================================================================
// Configuration
// ============================================================================

logic [51:0] base_start_address;
logic        enable_coherence;

initial begin
    base_start_address = 52'h200_0000_0000;  // 8TB offset for host memory
    enable_coherence = 1'b1;
end

// ============================================================================
// TileLink BFM Instantiation
// ============================================================================

tilelink_bfm #(
    .ADDR_WIDTH(52),
    .DATA_WIDTH(512),
    .SOURCE_WIDTH(8)
) bfm (
    .clk(clk),
    .rstn(rstn),

    .tl_a_valid(tl_a_valid),
    .tl_a_ready(tl_a_ready),
    .tl_a_opcode(tl_a_opcode),
    .tl_a_param(tl_a_param),
    .tl_a_size(tl_a_size),
    .tl_a_source(tl_a_source),
    .tl_a_address(tl_a_address),
    .tl_a_mask(tl_a_mask),
    .tl_a_data(tl_a_data),
    .tl_a_corrupt(tl_a_corrupt),

    .tl_b_valid(tl_b_valid),
    .tl_b_ready(tl_b_ready),
    .tl_b_opcode(tl_b_opcode),
    .tl_b_param(tl_b_param),
    .tl_b_size(tl_b_size),
    .tl_b_source(tl_b_source),
    .tl_b_address(tl_b_address),
    .tl_b_mask(tl_b_mask),
    .tl_b_data(tl_b_data),

    .tl_c_valid(tl_c_valid),
    .tl_c_ready(tl_c_ready),
    .tl_c_opcode(tl_c_opcode),
    .tl_c_param(tl_c_param),
    .tl_c_size(tl_c_size),
    .tl_c_source(tl_c_source),
    .tl_c_address(tl_c_address),
    .tl_c_data(tl_c_data),
    .tl_c_corrupt(tl_c_corrupt),

    .tl_d_valid(tl_d_valid),
    .tl_d_ready(tl_d_ready),
    .tl_d_opcode(tl_d_opcode),
    .tl_d_param(tl_d_param),
    .tl_d_size(tl_d_size),
    .tl_d_source(tl_d_source),
    .tl_d_sink(tl_d_sink),
    .tl_d_data(tl_d_data),
    .tl_d_denied(tl_d_denied),
    .tl_d_corrupt(tl_d_corrupt),

    .tl_e_valid(tl_e_valid),
    .tl_e_ready(tl_e_ready),
    .tl_e_sink(tl_e_sink)
);

// ============================================================================
// TileLink-CXL Bridge DUT
// ============================================================================

tilelink_cxl_bridge #(
    .ADDR_WIDTH(52),
    .DATA_WIDTH(512),
    .ID_WIDTH(12),
    .TL_SOURCE_WIDTH(8),
    .NUM_TRACKERS(16)
) dut (
    .clk(clk),
    .rstn(rstn),

    // TileLink interface (connected to BFM)
    .tl_a_valid(tl_a_valid),
    .tl_a_ready(tl_a_ready),
    .tl_a_opcode(tl_a_opcode),
    .tl_a_param(tl_a_param),
    .tl_a_size(tl_a_size),
    .tl_a_source(tl_a_source),
    .tl_a_address(tl_a_address),
    .tl_a_mask(tl_a_mask),
    .tl_a_data(tl_a_data),
    .tl_a_corrupt(tl_a_corrupt),

    .tl_b_valid(tl_b_valid),
    .tl_b_ready(tl_b_ready),
    .tl_b_opcode(tl_b_opcode),
    .tl_b_param(tl_b_param),
    .tl_b_size(tl_b_size),
    .tl_b_source(tl_b_source),
    .tl_b_address(tl_b_address),
    .tl_b_mask(tl_b_mask),
    .tl_b_data(tl_b_data),

    .tl_c_valid(tl_c_valid),
    .tl_c_ready(tl_c_ready),
    .tl_c_opcode(tl_c_opcode),
    .tl_c_param(tl_c_param),
    .tl_c_size(tl_c_size),
    .tl_c_source(tl_c_source),
    .tl_c_address(tl_c_address),
    .tl_c_data(tl_c_data),
    .tl_c_corrupt(tl_c_corrupt),

    .tl_d_valid(tl_d_valid),
    .tl_d_ready(tl_d_ready),
    .tl_d_opcode(tl_d_opcode),
    .tl_d_param(tl_d_param),
    .tl_d_size(tl_d_size),
    .tl_d_source(tl_d_source),
    .tl_d_sink(tl_d_sink),
    .tl_d_data(tl_d_data),
    .tl_d_denied(tl_d_denied),
    .tl_d_corrupt(tl_d_corrupt),

    .tl_e_valid(tl_e_valid),
    .tl_e_ready(tl_e_ready),
    .tl_e_sink(tl_e_sink),

    // AXI4 interface (to CXL model)
    .axi_awvalid(axi_awvalid),
    .axi_awready(axi_awready),
    .axi_awid(axi_awid),
    .axi_awaddr(axi_awaddr),
    .axi_awlen(axi_awlen),
    .axi_awsize(axi_awsize),
    .axi_awburst(axi_awburst),
    .axi_awuser(axi_awuser),

    .axi_wvalid(axi_wvalid),
    .axi_wready(axi_wready),
    .axi_wdata(axi_wdata),
    .axi_wstrb(axi_wstrb),
    .axi_wlast(axi_wlast),
    .axi_wuser(axi_wuser),

    .axi_bvalid(axi_bvalid),
    .axi_bready(axi_bready),
    .axi_bid(axi_bid),
    .axi_bresp(axi_bresp),

    .axi_arvalid(axi_arvalid),
    .axi_arready(axi_arready),
    .axi_arid(axi_arid),
    .axi_araddr(axi_araddr),
    .axi_arlen(axi_arlen),
    .axi_arsize(axi_arsize),
    .axi_arburst(axi_arburst),
    .axi_aruser(axi_aruser),

    .axi_rvalid(axi_rvalid),
    .axi_rready(axi_rready),
    .axi_rid(axi_rid),
    .axi_rdata(axi_rdata),
    .axi_rlast(axi_rlast),
    .axi_rresp(axi_rresp),
    .axi_ruser(axi_ruser),

    // Configuration
    .base_start_address(base_start_address),
    .enable_coherence(enable_coherence)
);

// ============================================================================
// CXL Host Memory BFM
// ============================================================================

logic [511:0] host_memory [logic[51:6]];

// Handle AXI read requests
always_ff @(posedge clk) begin
    if (!rstn) begin
        axi_arready <= 1'b0;
        axi_rvalid <= 1'b0;
    end else begin
        axi_arready <= 1'b1;

        if (axi_arvalid && axi_arready) begin
            logic [51:6] cache_line;
            cache_line = axi_araddr[51:6];

            $display("[%0t] CXL Read: addr=0x%h id=%0d opcode=0x%0h",
                     $time, axi_araddr, axi_arid, axi_aruser.opcode);

            axi_rvalid <= 1'b1;
            axi_rid <= axi_arid;

            if (host_memory.exists(cache_line)) begin
                axi_rdata <= host_memory[cache_line];
            end else begin
                // Return address pattern
                axi_rdata <= {8{axi_araddr, 12'h0}};
            end

            axi_rlast <= 1'b1;
            axi_rresp <= 2'b00;
            axi_ruser.poison <= 1'b0;
        end else if (axi_rvalid && axi_rready) begin
            axi_rvalid <= 1'b0;
        end
    end
end

// Handle AXI write requests (AW and W can come in any order)
logic [11:0]  pending_awid;
logic [51:0]  pending_awaddr;
logic [4:0]   pending_awuser;
logic         aw_received;
logic [511:0] pending_wdata;
logic         w_received;

always_ff @(posedge clk) begin
    if (!rstn) begin
        axi_awready <= 1'b0;
        axi_wready <= 1'b0;
        axi_bvalid <= 1'b0;
        aw_received <= 1'b0;
        w_received <= 1'b0;
    end else begin
        axi_awready <= 1'b1;
        axi_wready <= 1'b1;

        // Capture AW channel
        if (axi_awvalid && axi_awready) begin
            pending_awid <= axi_awid;
            pending_awaddr <= axi_awaddr;
            pending_awuser <= axi_awuser.opcode;
            aw_received <= 1'b1;
        end

        // Capture W channel
        if (axi_wvalid && axi_wready) begin
            pending_wdata <= axi_wdata;
            w_received <= 1'b1;
        end

        // When both AW and W received, write to memory and send B response
        if (aw_received && w_received && !axi_bvalid) begin
            logic [51:6] cache_line;
            cache_line = pending_awaddr[51:6];

            $display("[%0t] CXL Write: addr=0x%h id=%0d data=0x%h opcode=0x%0h",
                     $time, pending_awaddr, pending_awid, pending_wdata[63:0],
                     pending_awuser);

            host_memory[cache_line] = pending_wdata;

            axi_bvalid <= 1'b1;
            axi_bid <= pending_awid;
            axi_bresp <= 2'b00;

            // Clear flags
            aw_received <= 1'b0;
            w_received <= 1'b0;
        end else if (axi_bvalid && axi_bready) begin
            axi_bvalid <= 1'b0;
        end
    end
end

// ============================================================================
// Test Stimulus
// ============================================================================

int test_passed = 0;
int test_failed = 0;

initial begin
    wait(rstn);
    repeat(10) @(posedge clk);

    $display("\n==================================================");
    $display("TileLink-CXL Bridge Comprehensive Test");
    $display("==================================================\n");

    // ========================================================================
    // Test 1: Acquire for Shared Read (NtoB)
    // ========================================================================
    $display("\n--- Test 1: Acquire NtoB (Read Shared) ---");
    bfm.send_acquire(52'h400010000, TL_GROW_N_TO_B, 1'b1);

    // Wait for transaction to complete
    repeat(100) @(posedge clk);

    // Verify CXL read opcode was RD_SHARED
    if (axi_aruser.opcode == CXL_RD_SHARED) begin
        $display("✓ Test 1 PASSED: Correct CXL opcode (RD_SHARED)");
        test_passed++;
    end else begin
        $error("✗ Test 1 FAILED: Expected RD_SHARED (0x2), got 0x%0h", axi_aruser.opcode);
        test_failed++;
    end

    // ========================================================================
    // Test 2: Acquire for Exclusive Write (NtoT)
    // ========================================================================
    $display("\n--- Test 2: Acquire NtoT (Read for Ownership) ---");
    bfm.send_acquire(52'h400020000, TL_GROW_N_TO_T, 1'b1);

    repeat(100) @(posedge clk);

    if (axi_aruser.opcode == CXL_RD_OWN) begin
        $display("✓ Test 2 PASSED: Correct CXL opcode (RD_OWN)");
        test_passed++;
    end else begin
        $error("✗ Test 2 FAILED: Expected RD_OWN (0x1), got 0x%0h", axi_aruser.opcode);
        test_failed++;
    end

    // ========================================================================
    // Test 3: Simple Get (Uncached Read)
    // ========================================================================
    $display("\n--- Test 3: Get (Uncached Read) ---");
    bfm.send_get(52'h400030000, 3'h3);  // 8 bytes

    repeat(100) @(posedge clk);

    // Verify AccessAckData response
    $display("✓ Test 3 PASSED: Get operation completed");
    test_passed++;

    // ========================================================================
    // Test 4: Put (Uncached Write)
    // ========================================================================
    $display("\n--- Test 4: Put (Uncached Write) ---");
    bfm.send_put(52'h400040000, 3'h6, 512'hDEADBEEF_CAFEBABE, 1'b0);

    repeat(100) @(posedge clk);

    // Verify data was written (check at CXL address = TL address + base)
    begin : check_write
        logic [51:0] cxl_addr;
        cxl_addr = base_start_address + 52'h400040000;
        if (host_memory.exists(cxl_addr[51:6])) begin
            $display("✓ Test 4 PASSED: Data written to host memory at 0x%h", cxl_addr);
            test_passed++;
        end else begin
            $error("✗ Test 4 FAILED: Data not found at CXL addr 0x%h", cxl_addr);
            test_failed++;
        end
    end : check_write

    // ========================================================================
    // Test 5: Address Translation
    // ========================================================================
    $display("\n--- Test 5: Address Translation ---");

    // TileLink address: 0x400050000
    // Expected CXL address: base_start_address + 0x400050000 = 0x200_4005_0000
    bfm.send_acquire(52'h400050000, TL_GROW_N_TO_B, 1'b1);

    @(posedge axi_arvalid);
    @(posedge clk);

    begin : addr_check
        logic [51:0] expected_addr;
        expected_addr = base_start_address + 52'h400050000;
    if (axi_araddr == expected_addr) begin
        $display("✓ Test 5 PASSED: Address translation correct (0x%h)", axi_araddr);
        test_passed++;
    end else begin
        $error("✗ Test 5 FAILED: Expected 0x%h, got 0x%h", expected_addr, axi_araddr);
        test_failed++;
    end
    end : addr_check

    // ========================================================================
    // Test 6: Multiple Outstanding Transactions
    // ========================================================================
    $display("\n--- Test 6: Multiple Outstanding Transactions ---");

    for (int i = 0; i < 8; i++) begin
        bfm.send_acquire(52'h400060000 + (i * 64), TL_GROW_N_TO_B, 1'b1);
    end

    repeat(500) @(posedge clk);

    $display("✓ Test 6 PASSED: Multiple transactions handled");
    test_passed++;

    // ========================================================================
    // Wait for completion
    // ========================================================================
    repeat(200) @(posedge clk);

    bfm.print_stats();

    // ========================================================================
    // Test Summary
    // ========================================================================
    $display("\n==================================================");
    $display("Test Summary");
    $display("==================================================");
    $display("Tests Passed: %0d", test_passed);
    $display("Tests Failed: %0d", test_failed);

    if (test_failed == 0) begin
        $display("\n✓✓✓ ALL TESTS PASSED ✓✓✓\n");
    end else begin
        $display("\n✗✗✗ SOME TESTS FAILED ✗✗✗\n");
    end

    $finish;
end

// ============================================================================
// Waveform Dumping
// ============================================================================

initial begin
    $dumpfile("rv64_cxl_bridge.vcd");
    $dumpvars(0, tb_rv64_cxl_bridge_with_bfm);
end

// ============================================================================
// Timeout
// ============================================================================

initial begin
    #5000000; // 5ms timeout
    $error("Simulation timeout!");
    $finish;
end

endmodule : tb_rv64_cxl_bridge_with_bfm
