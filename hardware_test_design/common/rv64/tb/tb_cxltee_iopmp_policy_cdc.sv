`timescale 1ns/1ps

module tb_cxltee_iopmp_policy_cdc;
    logic src_clk = 0, dst_clk = 0;
    always #5 src_clk = ~src_clk;
    always #3 dst_clk = ~dst_clk;

    logic src_rst_n, dst_rst_n;
    logic src_cfg_write, src_lock, src_ready, src_overflow;
    logic [1:0] src_cfg_index;
    logic src_entry_enable, src_allow_read, src_allow_write;
    logic [63:0] src_base, src_limit;
    logic [15:0] src_source_mask;
    logic dst_cfg_write, dst_lock, dst_overflow;
    logic [1:0] dst_cfg_index;
    logic dst_entry_enable, dst_allow_read, dst_allow_write;
    logic [63:0] dst_base, dst_limit;
    logic [15:0] dst_source_mask;
    int errors = 0;

    cxltee_iopmp_policy_cdc dut (.*);

    task automatic check(input string name, input logic condition);
        if (condition) $display("PASS: %s", name);
        else begin $display("FAIL: %s", name); errors++; end
    endtask

    task automatic pulse_write;
        @(negedge src_clk); while (!src_ready) @(negedge src_clk);
        src_cfg_write = 1;
        @(posedge src_clk); @(negedge src_clk); src_cfg_write = 0;
    endtask

    task automatic wait_ready;
        while (!src_ready) @(posedge src_clk);
    endtask

    initial begin
        src_rst_n=0; dst_rst_n=0; src_cfg_write=0; src_lock=0;
        src_cfg_index=2; src_entry_enable=1; src_allow_read=1;
        src_allow_write=0; src_base=64'h1000; src_limit=64'h1fff;
        src_source_mask=16'h0004;
        repeat (4) @(posedge src_clk); src_rst_n=1; dst_rst_n=1;
        repeat (2) @(posedge src_clk);

        pulse_write();
        wait (dst_cfg_write);
        check("configuration event crosses once", dst_cfg_write && !dst_lock);
        check("configuration payload is atomic",
              dst_cfg_index==2 && dst_entry_enable && dst_allow_read &&
              !dst_allow_write && dst_base==64'h1000 &&
              dst_limit==64'h1fff && dst_source_mask==16'h0004);
        wait_ready();

        @(negedge src_clk); src_lock=1;
        @(posedge src_clk); @(negedge src_clk); src_lock=0;
        wait (dst_lock);
        check("lock is a distinct ordered event", dst_lock && !dst_cfg_write);
        wait_ready();

        // Deliberately overflow the single-entry mailbox. The error must be
        // sticky in both domains so the live grant can fail closed.
        @(negedge src_clk); src_cfg_write=1;
        @(posedge src_clk); @(negedge src_clk);
        src_cfg_write=0; src_lock=1;
        @(posedge src_clk); @(negedge src_clk); src_lock=0;
        check("busy source detects policy-event overflow", src_overflow);
        wait (dst_overflow);
        check("overflow propagates to CXL domain", dst_overflow);

        if (errors == 0)
            $display("ALL cxltee_iopmp_policy_cdc TESTS PASSED");
        else
            $display("%0d cxltee_iopmp_policy_cdc TESTS FAILED", errors);
        $finish;
    end

    initial begin #10000; $display("TIMEOUT"); $finish; end
endmodule
