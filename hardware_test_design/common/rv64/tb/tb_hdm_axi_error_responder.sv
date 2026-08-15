`timescale 1ns/1ps

module tb_hdm_axi_error_responder;
    localparam int ID_WIDTH = 8;
    localparam int LEN_WIDTH = 10;
    localparam int DATA_WIDTH = 512;

    logic clk = 1'b0;
    /* verilator lint_off BLKSEQ */
    always #2 clk = ~clk;
    /* verilator lint_on BLKSEQ */

    logic rst_n;
    logic awvalid, awready;
    logic [ID_WIDTH-1:0] awid;
    logic wvalid, wready, wlast;
    logic bvalid, bready;
    logic [ID_WIDTH-1:0] bid;
    logic buser;
    logic [1:0] bresp;
    logic arvalid, arready;
    logic [ID_WIDTH-1:0] arid;
    logic [LEN_WIDTH-1:0] arlen;
    logic rvalid, rready, rlast;
    logic [ID_WIDTH-1:0] rid;
    logic [DATA_WIDTH-1:0] rdata;
    logic ruser;
    logic [1:0] rresp;

    int errors = 0;

    hdm_axi_error_responder #(
        .ID_WIDTH(ID_WIDTH), .LEN_WIDTH(LEN_WIDTH), .DATA_WIDTH(DATA_WIDTH)
    ) dut (.*);

    task automatic check(input string name, input logic condition);
        if (condition !== 1'b1) begin
            $display("FAIL: %s", name);
            errors++;
        end else begin
            $display("PASS: %s", name);
        end
    endtask

    task automatic check_quiet(input string name, input logic condition);
        if (condition !== 1'b1) begin
            $display("FAIL: %s", name);
            errors++;
        end
    endtask

    task automatic drive_idle;
        awvalid = 1'b0;
        awid = '0;
        wvalid = 1'b0;
        wlast = 1'b0;
        bready = 1'b0;
        arvalid = 1'b0;
        arid = '0;
        arlen = '0;
        rready = 1'b0;
    endtask

    task automatic check_quiescent(input string label_text);
        check({label_text, ": AWREADY low"}, !awready);
        check({label_text, ": WREADY low"}, !wready);
        check({label_text, ": BVALID low"}, !bvalid);
        check({label_text, ": ARREADY low"}, !arready);
        check({label_text, ": RVALID low"}, !rvalid);
        check({label_text, ": RLAST low"}, !rlast);
    endtask

    task automatic assert_reset_from_state(
        input string label_text,
        input logic hold_b_until_clock,
        input logic hold_r_until_clock
    );
        @(negedge clk);
        rst_n = 1'b0;
        #1;
        if (hold_b_until_clock)
            check({label_text, ": synchronous reset retains B before clock"},
                  bvalid && bid == 8'h22 && bresp == 2'b11 && !buser);
        if (hold_r_until_clock)
            check({label_text, ": synchronous reset retains R before clock"},
                  rvalid && !rlast && rid == 8'h44 && rdata == '0 &&
                  rresp == 2'b11 && !ruser);
        @(posedge clk);
        #1;
        check_quiescent({label_text, ": first reset clock"});
        drive_idle();
        repeat (2) @(posedge clk);
        @(negedge clk);
        rst_n = 1'b1;
        @(posedge clk);
        #1;
        check({label_text, ": clean synchronous release"},
              awready && wready && arready && !bvalid && !rvalid);
        check({label_text, ": no stale response after reset"},
              !bvalid && !rvalid);
    endtask

    task automatic accept_aw(input logic [ID_WIDTH-1:0] id);
        @(negedge clk);
        awid = id;
        awvalid = 1'b1;
        @(posedge clk);
        #1;
        @(negedge clk);
        awvalid = 1'b0;
    endtask

    task automatic accept_w(input logic last);
        @(negedge clk);
        wlast = last;
        wvalid = 1'b1;
        @(posedge clk);
        #1;
        @(negedge clk);
        wvalid = 1'b0;
        wlast = 1'b0;
    endtask

    task automatic accept_ar(
        input logic [ID_WIDTH-1:0] id,
        input logic [LEN_WIDTH-1:0] len
    );
        @(negedge clk);
        arid = id;
        arlen = len;
        arvalid = 1'b1;
        @(posedge clk);
        #1;
        @(negedge clk);
        arvalid = 1'b0;
    endtask

    task automatic consume_b;
        @(negedge clk);
        bready = 1'b1;
        @(posedge clk);
        #1;
        @(negedge clk);
        bready = 1'b0;
    endtask

    initial begin
        drive_idle();
        rst_n = 1'b0;
        repeat (2) @(posedge clk);
        #1;
        check_quiescent("power-on reset");
        @(negedge clk);
        rst_n = 1'b1;
        @(posedge clk);
        #1;
        check("idle accepts independent channels", awready && wready && arready);

        // AW may arrive independently and its ID remains the write obligation.
        accept_aw(8'h31);
        check("AW-before-W holds address obligation", !awready && wready && !bvalid);
        accept_w(1'b1);
        check("AW-before-W produces DECERR", bvalid && bid == 8'h31 &&
              bresp == 2'b11 && !buser);

        // A stalled B response must remain stable and block new write accepts.
        repeat (4) begin
            @(posedge clk);
            #1;
            check("B backpressure holds valid/ID/response", bvalid &&
                  bid == 8'h31 && bresp == 2'b11 && !buser &&
                  !awready && !wready);
        end
        consume_b();
        check("B handshake reopens write channels", !bvalid && awready && wready);

        // WLAST may precede AW without losing the eventual response.
        accept_w(1'b1);
        check("W-before-AW holds data obligation", awready && !wready && !bvalid);
        accept_aw(8'ha6);
        check("W-before-AW produces matching DECERR", bvalid && bid == 8'ha6 &&
              bresp == 2'b11);
        consume_b();

        // A non-final W beat is accepted but cannot satisfy the write-data
        // obligation. AW stays captured, W remains open for later beats, and
        // no response appears until a WLAST transfer completes the request.
        accept_aw(8'h73);
        accept_w(1'b0);
        check("non-final W keeps write open without response",
              !awready && wready && !bvalid);
        accept_w(1'b0);
        check("multiple non-final W beats remain response-free",
              !awready && wready && !bvalid);
        accept_w(1'b1);
        check("final WLAST completes multibeat write with DECERR",
              bvalid && !awready && !wready && bid == 8'h73 &&
              bresp == 2'b11 && !buser);
        consume_b();

        // ARLEN is beats-minus-one. Check four beats, stable payload under
        // backpressure, and exact RLAST placement.
        accept_ar(8'h5c, 10'd3);
        check("multibeat read starts with DECERR payload", rvalid && !rlast &&
              rid == 8'h5c && rdata == '0 && !ruser && rresp == 2'b11);
        repeat (3) begin
            @(posedge clk);
            #1;
            check("R backpressure holds ID/data/response/last", rvalid &&
                  !rlast && rid == 8'h5c && rdata == '0 && !ruser &&
                  rresp == 2'b11);
        end
        for (int beat = 0; beat < 4; beat++) begin
            check("multibeat RLAST is exact", rvalid &&
                  (rlast == (beat == 3)) && rid == 8'h5c &&
                  rdata == '0 && rresp == 2'b11);
            @(negedge clk);
            rready = 1'b1;
            @(posedge clk);
            #1;
            @(negedge clk);
            rready = 1'b0;
        end
        check("final read beat retires obligation", !rvalid && !rlast);

        // Reset must synchronously cancel each kind of outstanding AXI
        // obligation, without requiring a pre-reset handshake afterward.
        @(negedge clk);
        awvalid = 1'b1;
        awid = 8'h11;
        assert_reset_from_state("AW channel state", 1'b0, 1'b0);

        @(negedge clk);
        wvalid = 1'b1;
        wlast = 1'b1;
        assert_reset_from_state("W channel state", 1'b0, 1'b0);

        accept_aw(8'h22);
        accept_w(1'b1);
        check("B reset setup reached response state", bvalid);
        assert_reset_from_state("B channel state", 1'b1, 1'b0);

        @(negedge clk);
        arvalid = 1'b1;
        arid = 8'h33;
        arlen = 10'd2;
        assert_reset_from_state("AR channel state", 1'b0, 1'b0);

        accept_ar(8'h44, 10'd4);
        check("R reset setup reached response state", rvalid && !rlast);
        @(negedge clk);
        rready = 1'b1;
        @(posedge clk);
        #1;
        @(negedge clk);
        rready = 1'b0;
        check("R reset setup advanced multibeat state", rvalid && !rlast);
        assert_reset_from_state("R channel state", 1'b0, 1'b1);

        // A fresh maximum-length response after repeated resets proves that
        // no stale beat counter or ID survives reset recovery.
        accept_ar(8'hef, {LEN_WIDTH{1'b1}});
        for (int beat = 0; beat < (1 << LEN_WIDTH); beat++) begin
            check_quiet("fresh maximum read response", rvalid &&
                  (rlast == (beat == ((1 << LEN_WIDTH) - 1))) &&
                  rid == 8'hef && rdata == '0 && rresp == 2'b11);
            @(negedge clk);
            rready = 1'b1;
            @(posedge clk);
            #1;
            @(negedge clk);
            rready = 1'b0;
        end
        check("fresh maximum read retires cleanly", !rvalid && !rlast);

        if (errors == 0)
            $display("ALL HDM AXI ERROR RESPONDER TESTS PASSED");
        else
            $fatal(1, "%0d HDM AXI error responder checks failed", errors);
        $finish;
    end
endmodule
