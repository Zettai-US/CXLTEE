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
    sdm_mailbox #(.ALLOW_INSECURE_SIMULATION(1)) sim (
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
        @(negedge clk); address = 3; read = 1;
        @(negedge clk); read = 0;
        check(prod_valid && prod_readdata == 32'h2 &&
              !prod_wait && !prod_irq && !sim_wait && !sim_irq,
              "production default reports entropy unavailable");

        @(negedge clk); address = 0; writedata = 32'h10; write = 1;
        @(negedge clk); write = 0;
        repeat (5) @(negedge clk);
        address = 3; read = 1;
        @(negedge clk); read = 0;
        check(sim_valid && sim_readdata[0] && !sim_readdata[1],
              "simulation-only model completes explicit random command");
        @(negedge clk); address = 4; read = 1;
        @(negedge clk); read = 0;
        check(sim_readdata != 0, "simulation-only model returns a test word");

        $display("ALL sdm_mailbox fail-closed TESTS PASSED");
        $finish;
    end
endmodule
