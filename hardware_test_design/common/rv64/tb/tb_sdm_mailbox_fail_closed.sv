`timescale 1ns/1ps

module tb_sdm_mailbox_fail_closed;
    logic clk = 0;
    logic reset = 1;
    always #5 clk <= ~clk;

    logic [3:0] address;
    logic write, read;
    logic [31:0] writedata;
    logic [31:0] prod_readdata, sim_readdata;
    logic prod_valid, sim_valid;
    logic prod_wait, prod_irq, sim_wait, sim_irq;

    sdm_mailbox prod (
        .clk_clk(clk), .reset_reset(reset), .avmm_address(address),
        .avmm_write(write), .avmm_read(read), .avmm_writedata(writedata),
        .avmm_readdata(prod_readdata), .avmm_readdatavalid(prod_valid),
        .avmm_waitrequest(prod_wait), .irq_irq(prod_irq)
    );
    sdm_mailbox #(
        .ALLOW_SIMULATION_MODEL(1),
        .SIM_IDCODE(32'h1234_abcd)
    ) sim (
        .clk_clk(clk), .reset_reset(reset), .avmm_address(address),
        .avmm_write(write), .avmm_read(read), .avmm_writedata(writedata),
        .avmm_readdata(sim_readdata), .avmm_readdatavalid(sim_valid),
        .avmm_waitrequest(sim_wait), .irq_irq(sim_irq)
    );

    task automatic check(input logic condition, input string name);
        if (!condition) begin $error("FAIL: %s", name); $fatal(1); end
        $display("PASS: %s", name);
    endtask

    initial begin
        address = 0; write = 0; read = 0; writedata = 0;
        repeat (2) @(negedge clk);
        reset = 0;
        @(negedge clk); address = 2; read = 1;
        @(negedge clk); read = 0;
        check(prod_valid && prod_readdata == 0 &&
              !prod_wait && !prod_irq && !sim_wait && !sim_irq,
              "production shim advertises no command FIFO space");
        @(negedge clk); address = 6; read = 1;
        @(negedge clk); read = 0;
        check(prod_valid && prod_readdata == 0,
              "production shim never fabricates an SDM response");

        @(negedge clk); address = 2; read = 1;
        @(negedge clk); read = 0;
        check(sim_valid && sim_readdata == 1,
              "simulation model exposes one command slot");

        // Header-only GET_IDCODE request: write the command header to CMD_EOP.
        @(negedge clk); address = 1; writedata = 32'h10; write = 1;
        @(negedge clk); write = 0;
        repeat (2) @(negedge clk);
        address = 6; read = 1;
        @(negedge clk); read = 0;
        check(sim_valid && sim_readdata == 32'h0000_0009,
              "response FIFO reports header SOP and two words");

        @(negedge clk); address = 5; read = 1;
        @(negedge clk); read = 0;
        check(sim_valid && sim_readdata == 32'h0000_1000,
              "simulation response header reports one payload word");
        @(negedge clk); address = 6; read = 1;
        @(negedge clk); read = 0;
        check(sim_readdata == 32'h0000_0006,
              "response FIFO marks IDCODE payload as EOP");
        @(negedge clk); address = 5; read = 1;
        @(negedge clk); read = 0;
        check(sim_valid && sim_readdata == 32'h1234_abcd,
              "simulation model returns only the configured test IDCODE");
        @(negedge clk); address = 6; read = 1;
        @(negedge clk); read = 0;
        check(sim_readdata == 0, "reading EOP drains the response FIFO");

        $display("ALL sdm_mailbox fail-closed TESTS PASSED");
        $finish;
    end
endmodule
