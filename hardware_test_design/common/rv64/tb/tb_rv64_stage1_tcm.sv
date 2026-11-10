`timescale 1ns/1ps

module tb_rv64_stage1_tcm;
    localparam logic [34:0] BASE = 35'h0_8000_1000;
    localparam logic [34:0] END_ADDR = 35'h0_8002_1000;
    localparam logic [34:0] MUTABLE_BASE = 35'h0_8000_b000;

    logic clk = 1'b0;
    logic rst_n = 1'b0;

    logic        awvalid;
    logic        awready;
    logic [3:0]  awid;
    logic [34:0] awaddr;
    logic [7:0]  awlen;
    logic [2:0]  awsize;
    logic [1:0]  awburst;
    logic        wvalid;
    logic        wready;
    logic [63:0] wdata;
    logic [7:0]  wstrb;
    logic        wlast;
    logic        bvalid;
    logic        bready;
    logic [3:0]  bid;
    logic [1:0]  bresp;
    logic        arvalid;
    logic        arready;
    logic [3:0]  arid;
    logic [34:0] araddr;
    logic [7:0]  arlen;
    logic [2:0]  arsize;
    logic [1:0]  arburst;
    logic        rvalid;
    logic        rready;
    logic [3:0]  rid;
    logic [63:0] rdata;
    logic [1:0]  rresp;
    logic        rlast;
    logic        write_selected;
    logic        read_selected;
    logic        scrub_request = 1'b0;
    logic        scrub_epoch = 1'b0;
    logic        firmware_quiesced = 1'b0;
    logic        local_reset_active = 1'b0;
    logic        scrub_busy;
    logic        scrub_done;
    logic        scrub_done_epoch;

    always #5 clk <= ~clk;

    rv64_stage1_tcm #(
        .BASE_ADDR(BASE),
        .END_ADDR(END_ADDR),
        .INIT_FILE("")
    ) dut (
        .clk, .rst_n,
        .s_axi_awvalid(awvalid), .s_axi_awready(awready),
        .s_axi_awid(awid), .s_axi_awaddr(awaddr),
        .s_axi_awlen(awlen), .s_axi_awsize(awsize),
        .s_axi_awburst(awburst),
        .s_axi_wvalid(wvalid), .s_axi_wready(wready),
        .s_axi_wdata(wdata), .s_axi_wstrb(wstrb),
        .s_axi_wlast(wlast),
        .s_axi_bvalid(bvalid), .s_axi_bready(bready),
        .s_axi_bid(bid), .s_axi_bresp(bresp),
        .s_axi_arvalid(arvalid), .s_axi_arready(arready),
        .s_axi_arid(arid), .s_axi_araddr(araddr),
        .s_axi_arlen(arlen), .s_axi_arsize(arsize),
        .s_axi_arburst(arburst),
        .s_axi_rvalid(rvalid), .s_axi_rready(rready),
        .s_axi_rid(rid), .s_axi_rdata(rdata),
        .s_axi_rresp(rresp), .s_axi_rlast(rlast),
        .write_selected, .read_selected,
        .scrub_request, .scrub_epoch, .firmware_quiesced,
        .local_reset_active, .scrub_busy, .scrub_done, .scrub_done_epoch
    );

    task automatic test_complete_mutable_scrub;
        int i;
        begin
            // A source change that shortens either end of the walker makes
            // this literal whole-range check fail.
            for (i = 0; i < 16384; i++)
                dut.u_memory.memory[i] = (i < 5120) ?
                    (64'h1111_0000_0000_0000 | i) :
                    (64'hffff_0000_0000_0000 | i);

            scrub_epoch = 1'b1;
            scrub_request = 1'b1;
            repeat (2) @(posedge clk);
            if (scrub_busy || scrub_done)
                $fatal(1, "scrub began before firmware quiesce/local reset");
            firmware_quiesced = 1'b1;
            local_reset_active = 1'b1;
            while (!scrub_done) @(posedge clk);
            if (scrub_done_epoch !== 1'b1)
                $fatal(1, "Stage-1 scrub done carried wrong epoch");
            for (i = 0; i < 5120; i++)
                if (dut.u_memory.memory[i] !==
                    (64'h1111_0000_0000_0000 | i))
                    $fatal(1, "immutable Stage-1 word %0d changed", i);
            for (i = 5120; i < 16384; i++)
                if (dut.u_memory.memory[i] !== 64'b0)
                    $fatal(1, "mutable Stage-1 word %0d not zero", i);
            if (dut.write_active || dut.s_axi_bvalid || dut.s_axi_rvalid ||
                dut.ram_read_data !== 64'b0)
                $fatal(1, "Stage-1 pipeline/hold survived scrub");
            scrub_request = 1'b0;
        end
    endtask

    task automatic send_aw(
        input logic [3:0] id,
        input logic [34:0] addr,
        input logic [7:0] len,
        input logic [2:0] size,
        input logic [1:0] burst
    );
        begin
            @(negedge clk);
            awid = id;
            awaddr = addr;
            awlen = len;
            awsize = size;
            awburst = burst;
            awvalid = 1'b1;
            while (!awready) @(negedge clk);
            @(posedge clk);
            @(negedge clk);
            awvalid = 1'b0;
        end
    endtask

    task automatic send_w(
        input logic [63:0] data,
        input logic [7:0] strb,
        input logic last
    );
        begin
            @(negedge clk);
            wdata = data;
            wstrb = strb;
            wlast = last;
            wvalid = 1'b1;
            while (!wready) @(negedge clk);
            @(posedge clk);
            @(negedge clk);
            wvalid = 1'b0;
        end
    endtask

    task automatic expect_b(
        input logic [3:0] expected_id,
        input logic [1:0] expected_resp
    );
        begin
            while (!bvalid) @(negedge clk);
            if (bid !== expected_id || bresp !== expected_resp)
                $fatal(1, "bad B response id=%0h resp=%0h", bid, bresp);
            bready = 1'b1;
            @(posedge clk);
            @(negedge clk);
            bready = 1'b0;
        end
    endtask

    task automatic send_ar(
        input logic [3:0] id,
        input logic [34:0] addr,
        input logic [7:0] len,
        input logic [2:0] size,
        input logic [1:0] burst
    );
        begin
            @(negedge clk);
            arid = id;
            araddr = addr;
            arlen = len;
            arsize = size;
            arburst = burst;
            arvalid = 1'b1;
            while (!arready) @(negedge clk);
            @(posedge clk);
            @(negedge clk);
            arvalid = 1'b0;
        end
    endtask

    task automatic expect_r(
        input logic [3:0] expected_id,
        input logic [63:0] expected_data,
        input logic [1:0] expected_resp,
        input logic expected_last
    );
        begin
            while (!rvalid) @(negedge clk);
            if (rid !== expected_id || rdata !== expected_data ||
                rresp !== expected_resp || rlast !== expected_last)
                $fatal(1, "bad R id=%0h data=%016h resp=%0h last=%0b",
                       rid, rdata, rresp, rlast);
            rready = 1'b1;
            @(posedge clk);
            @(negedge clk);
            rready = 1'b0;
        end
    endtask

    initial begin
        awvalid = 1'b0;
        wvalid = 1'b0;
        bready = 1'b0;
        arvalid = 1'b0;
        rready = 1'b0;
        awid = '0;
        awaddr = '0;
        awlen = '0;
        awsize = 3'd3;
        awburst = 2'b01;
        wdata = '0;
        wstrb = '0;
        wlast = 1'b0;
        arid = '0;
        araddr = '0;
        arlen = '0;
        arsize = 3'd3;
        arburst = 2'b01;

        repeat (3) @(posedge clk);
        rst_n = 1'b1;
        repeat (2) @(posedge clk);

        // Rocket cache-line traffic must work as incrementing 64-bit bursts.
        send_aw(4'h5, MUTABLE_BASE + 35'h20, 8'd3, 3'd3, 2'b01);
        if (!write_selected)
            $fatal(1, "write route was not held after AW");
        send_w(64'h1111_1111_1111_1111, 8'hff, 1'b0);
        send_w(64'h2222_2222_2222_2222, 8'hff, 1'b0);
        send_w(64'h3333_3333_3333_3333, 8'hff, 1'b0);
        send_w(64'h4444_4444_4444_4444, 8'hff, 1'b1);
        expect_b(4'h5, 2'b00);

        send_ar(4'ha, MUTABLE_BASE + 35'h20, 8'd3, 3'd3, 2'b01);
        if (!read_selected)
            $fatal(1, "read route was not held after AR");
        expect_r(4'ha, 64'h1111_1111_1111_1111, 2'b00, 1'b0);
        expect_r(4'ha, 64'h2222_2222_2222_2222, 2'b00, 1'b0);
        expect_r(4'ha, 64'h3333_3333_3333_3333, 2'b00, 1'b0);
        expect_r(4'ha, 64'h4444_4444_4444_4444, 2'b00, 1'b1);

        // Stack/data writes need real byte strobes, not whole-word clobbers.
        send_aw(4'h2, MUTABLE_BASE + 35'h28, 8'd0, 3'd3, 2'b01);
        send_w(64'haaaa_bbbb_cccc_dddd, 8'b0000_0011, 1'b1);
        expect_b(4'h2, 2'b00);
        send_ar(4'h3, MUTABLE_BASE + 35'h28, 8'd0, 3'd3, 2'b01);
        expect_r(4'h3, 64'h2222_2222_2222_dddd, 2'b00, 1'b1);

        // A malformed access is terminated locally and cannot escape to HDM.
        send_ar(4'h7, END_ADDR, 8'd0, 3'd3, 2'b01);
        expect_r(4'h7, 64'h0, 2'b10, 1'b1);
        send_aw(4'h8, MUTABLE_BASE, 8'd0, 3'd2, 2'b01);
        send_w(64'hdead_beef, 8'hff, 1'b1);
        expect_b(4'h8, 2'b10);

        // The immutable measured image is never writable by Rocket.
        send_aw(4'h9, BASE + 35'h40, 8'd0, 3'd3, 2'b01);
        send_w(64'hbad0_bad0_bad0_bad0, 8'hff, 1'b1);
        expect_b(4'h9, 2'b10);

        test_complete_mutable_scrub();

        $display("tb_rv64_stage1_tcm: PASS");
        $finish;
    end
endmodule
