// tb_vortex_cxl.sv
// Testbench for Vortex GPU + CXL Type-2 Integration
// For VCS simulation

`timescale 1ps/1ps

module tb_vortex_cxl;

    // Clock parameters
    parameter CLK_PERIOD = 5000;     // 200MHz = 5ns = 5000ps
    parameter CXL_PERIOD = 4000;     // 250MHz CXL reference clock

    // Test parameters
    parameter TIMEOUT_CYCLES = 100000;

    // ========================================================================
    // Signal Declarations
    // ========================================================================

    // Clocks and resets
    logic clk;
    logic rst_n;
    logic cxl_refclk_p;
    logic cxl_refclk_n;
    logic pcie_perst_n;

    // CXL Physical Interface (stub for simulation)
    logic [15:0] cxl_rx_p;
    logic [15:0] cxl_rx_n;
    logic [15:0] cxl_tx_p;
    logic [15:0] cxl_tx_n;

    // DDR4 Interface
    logic        ddr4_ck_p;
    logic        ddr4_ck_n;
    logic [16:0] ddr4_a;
    logic [1:0]  ddr4_ba;
    logic [1:0]  ddr4_bg;
    logic        ddr4_cke;
    logic        ddr4_cs_n;
    logic        ddr4_odt;
    logic        ddr4_ras_n;
    logic        ddr4_cas_n;
    logic        ddr4_we_n;
    logic        ddr4_reset_n;
    logic        ddr4_act_n;
    wire  [8:0]  ddr4_dqs_p;
    wire  [8:0]  ddr4_dqs_n;
    wire  [71:0] ddr4_dq;
    wire  [8:0]  ddr4_dm_n;

    // Status LEDs
    logic [3:0] led;

    // Test control
    int cycle_count;
    logic test_done;
    logic test_pass;

    // ========================================================================
    // Clock Generation
    // ========================================================================

    // Main system clock
    initial begin
        clk = 0;
        forever #(CLK_PERIOD/2) clk = ~clk;
    end

    // CXL reference clock (differential)
    initial begin
        cxl_refclk_p = 0;
        cxl_refclk_n = 1;
        forever begin
            #(CXL_PERIOD/2);
            cxl_refclk_p = ~cxl_refclk_p;
            cxl_refclk_n = ~cxl_refclk_n;
        end
    end

    // ========================================================================
    // DUT Instantiation
    // ========================================================================

    rv64_cxl_vortex_top dut (
        // Global clock and reset
        .clk(clk),
        .rst_n(rst_n),

        // CXL Physical Interface
        .cxl_rx_p(cxl_rx_p),
        .cxl_rx_n(cxl_rx_n),
        .cxl_tx_p(cxl_tx_p),
        .cxl_tx_n(cxl_tx_n),
        .cxl_refclk_p(cxl_refclk_p),
        .cxl_refclk_n(cxl_refclk_n),

        // PCIe Reset
        .pcie_perst_n(pcie_perst_n),

        // DDR4 Interface
        .ddr4_ck_p(ddr4_ck_p),
        .ddr4_ck_n(ddr4_ck_n),
        .ddr4_a(ddr4_a),
        .ddr4_ba(ddr4_ba),
        .ddr4_bg(ddr4_bg),
        .ddr4_cke(ddr4_cke),
        .ddr4_cs_n(ddr4_cs_n),
        .ddr4_odt(ddr4_odt),
        .ddr4_ras_n(ddr4_ras_n),
        .ddr4_cas_n(ddr4_cas_n),
        .ddr4_we_n(ddr4_we_n),
        .ddr4_reset_n(ddr4_reset_n),
        .ddr4_act_n(ddr4_act_n),
        .ddr4_dqs_p(ddr4_dqs_p),
        .ddr4_dqs_n(ddr4_dqs_n),
        .ddr4_dq(ddr4_dq),
        .ddr4_dm_n(ddr4_dm_n),

        // Status LEDs
        .led(led)
    );

    // ========================================================================
    // DDR4 Memory Model (Stub)
    // ========================================================================

    // Pull-ups for DDR4 bidirectional signals
    assign (weak1, weak0) ddr4_dq = '1;
    assign (weak1, weak0) ddr4_dqs_p = '1;
    assign (weak1, weak0) ddr4_dqs_n = '0;
    assign (weak1, weak0) ddr4_dm_n = '1;

    // ========================================================================
    // CXL PHY Stub
    // ========================================================================

    // Provide idle signals for CXL RX
    assign cxl_rx_p = 16'h0000;
    assign cxl_rx_n = 16'hFFFF;

    // ========================================================================
    // Test Sequence
    // ========================================================================

    initial begin
        // Initialize
        $display("========================================");
        $display("Vortex + CXL Type-2 Simulation Start");
        $display("========================================");

        // Initialize signals
        rst_n = 0;
        pcie_perst_n = 0;
        test_done = 0;
        test_pass = 0;
        cycle_count = 0;

        // Wait for clock to stabilize
        repeat(10) @(posedge clk);

        // Release reset
        $display("[%0t] Releasing system reset", $time);
        rst_n = 1;

        repeat(100) @(posedge clk);

        // Release PCIe reset
        $display("[%0t] Releasing PCIe reset", $time);
        pcie_perst_n = 1;

        // Wait for system to initialize
        $display("[%0t] Waiting for system initialization...", $time);
        repeat(1000) @(posedge clk);

        // Basic check - verify LED outputs
        $display("[%0t] LED status: %b", $time, led);

        // Run for specified cycles
        $display("[%0t] Running simulation for %0d cycles...", $time, TIMEOUT_CYCLES);

        while (cycle_count < TIMEOUT_CYCLES && !test_done) begin
            @(posedge clk);
            cycle_count++;

            // Periodic status
            if (cycle_count % 10000 == 0) begin
                $display("[%0t] Cycle %0d - LED: %b", $time, cycle_count, led);
            end
        end

        // Test complete
        $display("========================================");
        if (test_pass) begin
            $display("TEST PASSED");
        end else begin
            $display("TEST COMPLETED (basic simulation)");
        end
        $display("Total cycles: %0d", cycle_count);
        $display("========================================");

        $finish;
    end

    // ========================================================================
    // Timeout Watchdog
    // ========================================================================

    initial begin
        #(CLK_PERIOD * TIMEOUT_CYCLES * 2);
        $display("ERROR: Simulation timeout!");
        $finish;
    end

    // ========================================================================
    // Waveform Dump
    // ========================================================================

    initial begin
        if ($test$plusargs("DUMP_VCD")) begin
            $dumpfile("vortex_cxl.vcd");
            $dumpvars(0, tb_vortex_cxl);
        end

        `ifdef FSDB_DUMP
        if ($test$plusargs("DUMP_FSDB")) begin
            // For Verdi - requires FSDB library
            $fsdbDumpfile("vortex_cxl.fsdb");
            $fsdbDumpvars(0, tb_vortex_cxl);
        end
        `endif
    end

endmodule
