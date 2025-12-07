// tb_vortex_cxl_vip.sv
// Testbench for Vortex + CXL Type-2 with Synopsys CXL VIP
//
// This testbench connects the Synopsys CXL VIP as a Root Complex
// to the rv64_cxl_vortex_top as an Endpoint device.

`timescale 1ps/1ps

// VIP topology selection - use defines from compile file
// The VIP will be configured via the UVM environment

module tb_vortex_cxl_vip;

    // Clock and reset
    logic clk;
    logic rst_n;

    // Reference clocks
    logic refclk_p, refclk_n;

    // CXL serial interface (connect VIP RC to DUT EP)
    logic [15:0] cxl_rc2ep_p, cxl_rc2ep_n;  // RC -> EP
    logic [15:0] cxl_ep2rc_p, cxl_ep2rc_n;  // EP -> RC

    // DDR4 interface (stub for Type-2 device local memory)
    wire [8:0]  ddr4_dqs_p;
    wire [8:0]  ddr4_dqs_n;
    wire [71:0] ddr4_dq;
    wire [8:0]  ddr4_dm_n;

    // Status
    logic [3:0] led;

    //=========================================================================
    // Clock Generation
    //=========================================================================

    // System clock - 100MHz
    initial begin
        clk = 0;
        forever #5000 clk = ~clk;  // 100MHz (10ns period)
    end

    // Reference clock - 100MHz
    initial begin
        refclk_p = 0;
        refclk_n = 1;
        forever begin
            #5000;
            refclk_p = ~refclk_p;
            refclk_n = ~refclk_n;
        end
    end

    //=========================================================================
    // Reset Generation
    //=========================================================================

    initial begin
        rst_n = 1'b0;
        repeat(100) @(posedge clk);
        rst_n = 1'b1;
        $display("[TB] Reset released at time %0t", $time);
    end

    //=========================================================================
    // DUT: Vortex GPU with CXL Type-2 Interface
    //=========================================================================

    rv64_cxl_vortex_top dut (
        .clk(clk),
        .rst_n(rst_n),

        // CXL physical interface
        .cxl_rx_p(cxl_rc2ep_p),
        .cxl_rx_n(cxl_rc2ep_n),
        .cxl_tx_p(cxl_ep2rc_p),
        .cxl_tx_n(cxl_ep2rc_n),
        .cxl_refclk_p(refclk_p),
        .cxl_refclk_n(refclk_n),

        // PCIe reset
        .pcie_perst_n(rst_n),

        // DDR4 interface (stub)
        .ddr4_ck_p(),
        .ddr4_ck_n(),
        .ddr4_a(),
        .ddr4_ba(),
        .ddr4_bg(),
        .ddr4_cke(),
        .ddr4_cs_n(),
        .ddr4_odt(),
        .ddr4_ras_n(),
        .ddr4_cas_n(),
        .ddr4_we_n(),
        .ddr4_reset_n(),
        .ddr4_act_n(),
        .ddr4_dqs_p(ddr4_dqs_p),
        .ddr4_dqs_n(ddr4_dqs_n),
        .ddr4_dq(ddr4_dq),
        .ddr4_dm_n(ddr4_dm_n),

        // Status
        .led(led)
    );

    // DDR4 pulldown for simulation
    assign (weak0, weak1) ddr4_dqs_p = '0;
    assign (weak0, weak1) ddr4_dqs_n = '1;
    assign (weak0, weak1) ddr4_dq = '0;
    assign (weak0, weak1) ddr4_dm_n = '1;

    //=========================================================================
    // VIP: Synopsys CXL Root Complex
    //=========================================================================

    // The VIP is instantiated via the UVM environment
    // The topology file (*.svi) defines how the VIP connects
    //
    // For integration, you need to:
    // 1. Include the appropriate topology file
    // 2. Connect the VIP serial interface to the DUT
    // 3. Configure the VIP via UVM configuration

    // Placeholder for VIP interface connection
    // The actual VIP instantiation is handled by the UVM testbench
    // which is included via the compile files

    //=========================================================================
    // Test Control
    //=========================================================================

    initial begin
        $display("============================================");
        $display("Vortex + CXL Type-2 VIP Testbench");
        $display("============================================");
        $display("");

        // Wait for reset
        wait(rst_n == 1'b1);
        $display("[TB] System ready at time %0t", $time);

        // The actual test sequence is driven by UVM
        // VIP will send CXL transactions to the DUT

        // Timeout
        #100000000;
        $display("[TB] Simulation timeout at time %0t", $time);
        $finish;
    end

    //=========================================================================
    // Waveform Dump
    //=========================================================================

    initial begin
        if ($test$plusargs("DUMP_VCD")) begin
            $dumpfile("vortex_cxl_vip.vcd");
            $dumpvars(0, tb_vortex_cxl_vip);
        end
    end

endmodule


// NOTE: To fully integrate with Synopsys CXL VIP:
//
// 1. The VIP uses UVM methodology. You need to:
//    - Include VIP compile files
//    - Use VIP topology files
//    - Create/modify UVM tests and sequences
//
// 2. Example compile command:
//    vcs -full64 -sverilog -timescale=1ps/1ps \
//        +incdir+${DESIGNWARE_HOME}/vip/svt/common/... \
//        -f ${CXL_SUBSYSTEM_VIP}/examples/.../compile_snps_vip_pcie_serial.f \
//        -f vortex_cxl_vip.f \
//        +UVM_NO_RELNOTES -ntb_opts uvm-1.2 \
//        ...
//
// 3. The VIP provides:
//    - CXL Root Complex agent
//    - Protocol checkers
//    - Coverage collection
//    - Transaction recording
//
// 4. For CXL Type-2 devices, you need to handle:
//    - CXL.io (via PCIe) - configuration, MMIO
//    - CXL.cache/CXL.mem - HDM access
//
// 5. Refer to VIP documentation at:
//    ${CXL_SUBSYSTEM_VIP}/doc/
