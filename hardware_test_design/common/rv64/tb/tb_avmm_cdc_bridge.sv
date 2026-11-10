`timescale 1ns/1ps

module tb_avmm_cdc_bridge;
    localparam int ADDR_W = 8;
    localparam int DATA_W = 64;
    localparam int BE_W = 8;
    localparam int BURST_W = 3;

    logic m_clk = 1'b0;
    logic s_clk = 1'b0;
    always #5 m_clk = ~m_clk;
    always #3 s_clk = ~s_clk;

    logic m_rst_n, m_read, m_write, m_ready, m_readdatavalid;
    logic [ADDR_W-1:0] m_address;
    logic [DATA_W-1:0] m_writedata, m_readdata;
    logic [BE_W-1:0] m_byteenable;
    logic [BURST_W-1:0] m_burstcount;
    logic s_rst_n, s_read, s_write, s_ready, s_readdatavalid;
    logic [ADDR_W-1:0] s_address;
    logic [DATA_W-1:0] s_writedata, s_readdata;
    logic [BE_W-1:0] s_byteenable;
    logic [BURST_W-1:0] s_burstcount;

    logic m_flush_active, m_flush_epoch, m_flush_done, m_flush_ack_epoch;
    logic s_flush_active, s_flush_epoch, s_flush_done, s_flush_ack_epoch;

    avmm_cdc_bridge #(
        .ADDR_W(ADDR_W), .DATA_W(DATA_W), .BE_W(BE_W), .BURST_W(BURST_W)
    ) dut (.*);

    int errors = 0;

    task automatic check(input string name, input logic condition);
        if (condition) $display("PASS: %s", name);
        else begin $display("FAIL: %s", name); errors++; end
    endtask

    task automatic launch_write;
        @(negedge m_clk);
        m_address = 8'h5a;
        m_writedata = 64'hdead_beef_cafe_f00d;
        m_byteenable = 8'hf3;
        m_burstcount = 3'd3;
        m_write = 1'b1;
        @(posedge m_clk);
        @(negedge m_clk);
        m_write = 1'b0;
    endtask

    task automatic launch_read;
        @(negedge m_clk);
        m_address = 8'ha5;
        m_byteenable = 8'hff;
        m_burstcount = 3'd1;
        m_read = 1'b1;
        @(posedge m_clk);
        @(negedge m_clk);
        m_read = 1'b0;
    endtask

    initial begin
        m_rst_n = 1'b0;
        s_rst_n = 1'b0;
        m_read = 1'b0;
        m_write = 1'b0;
        m_address = '0;
        m_writedata = '0;
        m_byteenable = '0;
        m_burstcount = '0;
        s_ready = 1'b0;
        s_readdata = '0;
        s_readdatavalid = 1'b0;
        m_flush_active = 1'b0;
        m_flush_epoch = 1'b0;
        s_flush_active = 1'b0;
        s_flush_epoch = 1'b0;

        repeat (4) @(posedge m_clk);
        m_rst_n = 1'b1;
        s_rst_n = 1'b1;
        repeat (4) @(posedge m_clk);

        launch_write();
        wait (s_write);
        check("write request reaches destination before flush", s_address == 8'h5a);

        m_flush_epoch = 1'b1;
        s_flush_epoch = 1'b1;
        m_flush_active = 1'b1;
        s_flush_active = 1'b1;
        repeat (4) @(posedge m_clk);
        repeat (4) @(posedge s_clk);
        check("master flush acknowledges exact epoch",
              m_flush_done && m_flush_ack_epoch == 1'b1);
        check("slave flush acknowledges exact epoch",
              s_flush_done && s_flush_ack_epoch == 1'b1);
        check("flush discards source payload and toggle",
              dut.req_read_r == 1'b0 && dut.req_write_r == 1'b0 &&
              dut.req_addr_r == '0 && dut.req_wdata_r == '0 &&
              dut.req_be_r == '0 && dut.req_burst_r == '0 &&
              dut.req_toggle_m == dut.ack_sync[1]);
        check("flush discards destination payload and valid",
              !s_read && !s_write && s_address == '0 && s_writedata == '0 &&
              s_byteenable == '0 && s_burstcount == '0 &&
              dut.s_state == 2'd0 && dut.rdata_cap == '0);
        check("master remains closed while teardown active", !m_ready);

        s_ready = 1'b1;
        s_readdata = 64'hbad0_bad0_bad0_bad0;
        s_readdatavalid = 1'b1;
        repeat (3) @(posedge s_clk);
        s_readdatavalid = 1'b0;
        repeat (3) @(posedge m_clk);
        check("stale completion cannot publish response", !m_readdatavalid);

        m_flush_active = 1'b0;
        s_flush_active = 1'b0;
        repeat (3) @(posedge m_clk);
        check("matching flushed epochs reopen master", m_ready);

        s_ready = 1'b0;
        launch_read();
        begin
            int wait_cycles = 0;
            while (!s_read && wait_cycles < 40) begin
                @(posedge s_clk);
                wait_cycles++;
            end
            check("post-flush read reaches destination", s_read);
            if (!s_read)
                $fatal(1, "post-flush read stalled: ready=%0b busy=%0b req=%0b ack=%0b",
                       m_ready, dut.m_busy, dut.req_toggle_m, dut.ack_sync[1]);
        end
        s_ready = 1'b1;
        @(posedge s_clk);
        s_ready = 1'b0;
        wait (dut.s_state == 2'd2);
        m_flush_epoch = 1'b0;
        s_flush_epoch = 1'b0;
        repeat (4) @(posedge m_clk);
        repeat (4) @(posedge s_clk);
        check("epoch mismatch alone flushes both halves",
              m_flush_ack_epoch == 1'b0 && s_flush_ack_epoch == 1'b0);
        s_readdata = 64'h1111_2222_3333_4444;
        s_readdatavalid = 1'b1;
        @(posedge s_clk);
        s_readdatavalid = 1'b0;
        repeat (4) @(posedge m_clk);
        check("late old-epoch read data is discarded",
              !m_readdatavalid && m_readdata == '0 && dut.rdata_cap == '0);

        // Fault-inject the unused enum encoding while a write is presented.
        // Recovery must withdraw the request and return to the closed idle
        // state instead of retaining a side effect indefinitely.
        s_ready = 1'b0;
        launch_write();
        wait (s_write);
        @(negedge s_clk);
        /* verilator lint_off ENUMVALUE */
        force dut.s_state = 2'b11;
        /* verilator lint_on ENUMVALUE */
        @(posedge s_clk);
        @(negedge s_clk);
        release dut.s_state;
        @(posedge s_clk);
        #1;
        check("illegal destination state fails closed",
              dut.s_state == 2'd3 && !s_read && !s_write && !m_ready &&
              s_address == '0 && s_writedata == '0 &&
              s_byteenable == '0 && s_burstcount == '0 &&
              dut.rdata_cap == '0);

        if (errors == 0) begin
            $display("ALL avmm_cdc_bridge TESTS PASSED");
            $finish;
        end else begin
            $fatal(1, "%0d avmm_cdc_bridge TESTS FAILED", errors);
        end
    end

    initial begin
        #20000;
        $fatal(1, "TIMEOUT");
    end
endmodule
