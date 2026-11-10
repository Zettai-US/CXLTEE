// tb_key_install_mailbox.sv — Verilator TB for the AVMM mailbox.
//
// Coverage:
//   T1 — Write 19 × 8B payload, wait quiet, msg_ready asserts.
//   T2 — Partial write (12 of 19 words), msg_ready stays low.
//   T3 — Consume → msg_ready clears and payload storage is zeroized.
//   T4 — Status read at 0xFF0 returns msg_ready bit.
//   T5 — Host reads of key payload words return zero.

`timescale 1ns/1ps

module tb_key_install_mailbox;

    logic clk = 0; always #2 clk = ~clk;     // 250 MHz
    logic rst_n = 0;

    // AVMM slave (TB drives)
    logic [21:0]  avmm_address = 0;
    logic         avmm_write   = 0;
    logic         avmm_read    = 0;
    logic [63:0]  avmm_writedata = 0;
    logic [7:0]   avmm_byteenable = 8'hFF;
    logic         avmm_waitrequest;
    logic [63:0]  avmm_readdata;
    logic         avmm_readdatavalid;

    // Rocket-side
    logic              msg_ready;
    logic [18:0][63:0] msg_data;
    logic              msg_consume = 0;
    logic              scrub_request = 0;
    logic              scrub_epoch = 0;
    logic              scrub_done;
    logic              scrub_ack_epoch;

    key_install_mailbox dut (.*);

    int errors = 0;
    int test_num = 0;

    task automatic check(string name, logic cond);
        if (!cond) begin $display("FAIL test %0d: %s", test_num, name); errors++; end
        else       $display("PASS test %0d: %s", test_num, name);
    endtask

    task automatic avmm_wr8(input [21:0] addr, input [63:0] data);
        @(negedge clk);
        avmm_write = 1'b1;
        avmm_address = addr;
        avmm_writedata = data;
        @(posedge clk);
        while (avmm_waitrequest) @(posedge clk);
        @(negedge clk);
        avmm_write = 1'b0;
    endtask

    task automatic avmm_rd8(input [21:0] addr, output [63:0] data);
        @(negedge clk);
        avmm_read = 1'b1;
        avmm_address = addr;
        @(posedge clk);
        while (avmm_waitrequest) @(posedge clk);
        @(negedge clk);
        avmm_read = 1'b0;
        @(posedge clk);
        while (!avmm_readdatavalid) @(posedge clk);
        data = avmm_readdata;
    endtask

    initial begin
        repeat (8) @(posedge clk); rst_n = 1; repeat (4) @(posedge clk);

        // ----------------------------------------------------------
        // T1: full payload write → msg_ready
        // ----------------------------------------------------------
        $display("==== T1: full payload write ====");
        test_num = 1;
        for (int i = 0; i < 19; i++)
            avmm_wr8(22'(i * 8), 64'hAA00_0000_0000_0000 | 64'(i));
        repeat (5) @(posedge clk);
        check("T1 msg_ready after full write", msg_ready == 1'b1);
        for (int i = 0; i < 19; i++)
            check($sformatf("T1 msg_data[%0d] match", i),
                  msg_data[i] == (64'hAA00_0000_0000_0000 | 64'(i)));

        // ----------------------------------------------------------
        // T5: payload is write-only from the untrusted host side
        // ----------------------------------------------------------
        $display("==== T5: payload readback blocked ====");
        test_num = 5;
        begin
            logic [63:0] payload_read;
            avmm_rd8(22'h000, payload_read);
            check("T5 payload read returns zero", payload_read == 64'h0);
        end

        // ----------------------------------------------------------
        // T3 (renumbered): consume → msg_ready clears
        // ----------------------------------------------------------
        $display("==== T3: consume clears msg_ready ====");
        test_num = 3;
        @(negedge clk); msg_consume = 1'b1;
        @(posedge clk); @(posedge clk);
        @(negedge clk); msg_consume = 1'b0;
        repeat (3) @(posedge clk);
        check("T3 msg_ready cleared after consume", msg_ready == 1'b0);
        for (int i = 0; i < 19; i++)
            check($sformatf("T3 msg_data[%0d] zeroized", i),
                  msg_data[i] == 64'h0);

        // ----------------------------------------------------------
        // T2: partial write (12 words) → msg_ready stays 0
        // ----------------------------------------------------------
        $display("==== T2: partial write ====");
        test_num = 2;
        for (int i = 0; i < 12; i++)
            avmm_wr8(22'(i * 8), 64'hBB00_0000_0000_0000 | 64'(i));
        repeat (10) @(posedge clk);
        check("T2 msg_ready stays low on partial", msg_ready == 1'b0);
        // finish the message
        for (int i = 12; i < 19; i++)
            avmm_wr8(22'(i * 8), 64'hBB00_0000_0000_0000 | 64'(i));
        repeat (5) @(posedge clk);
        check("T2 msg_ready after completing", msg_ready == 1'b1);

        // ----------------------------------------------------------
        // T4: status register at 0xFF0
        // ----------------------------------------------------------
        $display("==== T4: status read ====");
        test_num = 4;
        begin
            logic [63:0] stat;
            avmm_rd8(22'hFF0, stat);
            check("T4 status[0]=msg_ready=1", stat[0] == 1'b1);
        end
        @(negedge clk); msg_consume = 1'b1;
        @(posedge clk); @(posedge clk);
        @(negedge clk); msg_consume = 1'b0;
        repeat (3) @(posedge clk);
        begin
            logic [63:0] stat;
            avmm_rd8(22'hFF0, stat);
            check("T4 status[0]=msg_ready=0 after consume", stat[0] == 1'b0);
        end

        // Recoverable teardown must erase all 19 payload words, completion
        // bitmap, ready flag, and write-idle tracking before exact-epoch ack.
        test_num = 6;
        for (int i = 0; i < 19; i++)
            avmm_wr8(22'(i * 8), 64'hCC00_0000_0000_0000 | 64'(i));
        repeat (5) @(posedge clk);
        check("T6 every mailbox holder class is preloaded",
              msg_ready && dut.word_written == {19{1'b1}} &&
              dut.idle_cnt != 0 && msg_data[0] != 0 && msg_data[18] != 0);
        scrub_epoch = 1;
        repeat (2) @(posedge clk);
        check("T6 withheld client blocks epoch acknowledgement",
              !scrub_done && scrub_ack_epoch == 0);
        scrub_request = 1;
        @(posedge clk); @(negedge clk);
        check("T6 matching epoch acknowledged", scrub_done && scrub_ack_epoch);
        check("T6 all mailbox storage and metadata erased",
              !msg_ready && dut.word_written == 0 && dut.idle_cnt == 0 &&
              msg_data == 0);
        repeat (3) @(posedge clk);
        check("T6 held scrub request remains idempotent",
              scrub_done && scrub_ack_epoch);
        scrub_request = 0;

        if (errors == 0) $display("\n*** ALL TESTS PASSED ***");
        else             $fatal(1, "\n*** %0d FAILURES ***", errors);
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "TIMEOUT");
    end

endmodule
