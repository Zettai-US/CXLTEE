// tb_hdm_stream_ingress.sv — Verilator-compatible tests for the write-only
// HDM AXI ingress used by the no-DDR CXL stream path.

`timescale 1ns/1ps

module tb_hdm_stream_ingress;
    localparam int ID_W = 8;
    localparam int ADDR_W = 52;
    localparam int DATA_W = 512;
    localparam int STRB_W = 64;
    localparam int LEN_W = 10;

    logic clk = 1'b0;
    always #2 clk = ~clk;

    logic rst_n = 1'b0;
    logic keys_valid = 1'b0;

    logic                 s_awvalid;
    logic                 s_awready;
    logic [ID_W-1:0]      s_awid;
    logic [ADDR_W-1:0]    s_awaddr;
    logic [LEN_W-1:0]     s_awlen;
    logic [2:0]           s_awsize;
    logic [1:0]           s_awburst;

    logic                 s_wvalid;
    logic                 s_wready;
    logic [DATA_W-1:0]    s_wdata;
    logic [STRB_W-1:0]    s_wstrb;
    logic                 s_wlast;

    logic                 s_bvalid;
    logic                 s_bready;
    logic [ID_W-1:0]      s_bid;
    logic [1:0]           s_bresp;
    logic                 s_buser;

    logic                 s_arvalid;
    logic                 s_arready;
    logic [ID_W-1:0]      s_arid;
    logic [ADDR_W-1:0]    s_araddr;
    logic [LEN_W-1:0]     s_arlen;

    logic                 s_rvalid;
    logic                 s_rready;
    logic [ID_W-1:0]      s_rid;
    logic [DATA_W-1:0]    s_rdata;
    logic [1:0]           s_rresp;
    logic                 s_rlast;
    logic                 s_ruser;

    logic                 stream_valid;
    logic                 stream_ready;
    logic [63:0]          stream_data;
    logic [7:0]           error_status;

    hdm_stream_ingress #(
        .ID_W(ID_W),
        .ADDR_W(ADDR_W),
        .DATA_W(DATA_W),
        .STRB_W(STRB_W),
        .LEN_W(LEN_W)
    ) dut (
        .clk(clk),
        .rst_n(rst_n),
        .keys_valid(keys_valid),
        .s_awvalid(s_awvalid),
        .s_awready(s_awready),
        .s_awid(s_awid),
        .s_awaddr(s_awaddr),
        .s_awlen(s_awlen),
        .s_awsize(s_awsize),
        .s_awburst(s_awburst),
        .s_wvalid(s_wvalid),
        .s_wready(s_wready),
        .s_wdata(s_wdata),
        .s_wstrb(s_wstrb),
        .s_wlast(s_wlast),
        .s_bvalid(s_bvalid),
        .s_bready(s_bready),
        .s_bid(s_bid),
        .s_bresp(s_bresp),
        .s_buser(s_buser),
        .s_arvalid(s_arvalid),
        .s_arready(s_arready),
        .s_arid(s_arid),
        .s_araddr(s_araddr),
        .s_arlen(s_arlen),
        .s_rvalid(s_rvalid),
        .s_rready(s_rready),
        .s_rid(s_rid),
        .s_rdata(s_rdata),
        .s_rresp(s_rresp),
        .s_rlast(s_rlast),
        .s_ruser(s_ruser),
        .stream_valid(stream_valid),
        .stream_ready(stream_ready),
        .stream_data(stream_data),
        .error_status(error_status)
    );

    int errors = 0;

    task automatic check(input string name, input logic cond);
        if (!cond) begin
            $display("FAIL: %s", name);
            errors++;
        end else begin
            $display("PASS: %s", name);
        end
    endtask

    task automatic issue_read(input logic [ID_W-1:0] id);
        @(negedge clk);
        s_arid = id;
        s_araddr = 52'h1000;
        s_arlen = '0;
        s_arvalid = 1'b1;
        s_rready = 1'b1;
        @(posedge clk);
        while (!s_arready) @(posedge clk);
        @(negedge clk);
        s_arvalid = 1'b0;
        @(posedge clk);
        while (!s_rvalid) @(posedge clk);
        check("read returns matching id", s_rid == id);
        check("read returns DECERR", s_rresp == 2'b11);
        check("read returns last", s_rlast == 1'b1);
        @(negedge clk);
        s_rready = 1'b0;
    endtask

    task automatic wait_b_response(
        input logic [ID_W-1:0] id,
        input logic [1:0] expected_resp
    );
        int cycles;
        cycles = 0;
        @(posedge clk);
        while (!s_bvalid) begin
            @(posedge clk);
            cycles++;
            if (cycles > 40) begin
                $display("FAIL: write response timeout");
                errors++;
                break;
            end
        end
        check("write returns matching id", s_bid == id);
        check("write returns expected response", s_bresp == expected_resp);
        @(negedge clk);
        s_bready = 1'b0;
    endtask

    task automatic issue_write_expect_resp(
        input logic [ID_W-1:0] id,
        input logic [DATA_W-1:0] data,
        input logic [1:0] expected_resp
    );
        int cycles;
        bit aw_done;
        bit w_done;

        @(negedge clk);
        s_awid = id;
        s_awaddr = 52'h2000;
        s_awlen = '0;
        s_awsize = 3'b110;
        s_awburst = 2'b01;
        s_awvalid = 1'b1;
        s_wdata = data;
        s_wstrb = '1;
        s_wlast = 1'b1;
        s_wvalid = 1'b1;
        s_bready = 1'b1;
        cycles = 0;
        aw_done = 1'b0;
        w_done = 1'b0;
        while (!(aw_done && w_done)) begin
            @(posedge clk);
            if (s_awvalid && s_awready) aw_done = 1'b1;
            if (s_wvalid && s_wready)   w_done = 1'b1;
            @(negedge clk);
            if (aw_done) s_awvalid = 1'b0;
            if (w_done)  s_wvalid = 1'b0;
            cycles++;
            if (cycles > 40) begin
                $display("FAIL: write accept timeout");
                errors++;
                break;
            end
        end
        s_awvalid = 1'b0;
        s_wvalid = 1'b0;
        wait_b_response(id, expected_resp);
    endtask

    task automatic issue_write(input logic [ID_W-1:0] id, input logic [DATA_W-1:0] data);
        issue_write_expect_resp(id, data, 2'b00);
    endtask

    task automatic issue_split_aw_then_w(input logic [ID_W-1:0] id, input logic [DATA_W-1:0] data);
        int cycles;

        @(negedge clk);
        s_awid = id;
        s_awaddr = 52'h3000;
        s_awlen = '0;
        s_awsize = 3'b110;
        s_awburst = 2'b01;
        s_awvalid = 1'b1;
        s_bready = 1'b1;
        cycles = 0;
        while (s_awvalid) begin
            @(posedge clk);
            if (s_awready) begin
                @(negedge clk);
                s_awvalid = 1'b0;
            end else begin
                cycles++;
                if (cycles > 40) begin
                    $display("FAIL: split write AW accept timeout");
                    errors++;
                    @(negedge clk);
                    s_awvalid = 1'b0;
                end
            end
        end

        repeat (3) @(posedge clk);
        check("split AW alone does not produce B", s_bvalid == 1'b0);

        @(negedge clk);
        s_wdata = data;
        s_wstrb = '1;
        s_wlast = 1'b1;
        s_wvalid = 1'b1;
        cycles = 0;
        while (s_wvalid) begin
            @(posedge clk);
            if (s_wready) begin
                @(negedge clk);
                s_wvalid = 1'b0;
            end else begin
                cycles++;
                if (cycles > 40) begin
                    $display("FAIL: split write W accept timeout");
                    errors++;
                    @(negedge clk);
                    s_wvalid = 1'b0;
                end
            end
        end

        wait_b_response(id, 2'b00);
    endtask

    task automatic expect_stream_word(input logic [63:0] expected);
        int cycles;
        stream_ready = 1'b1;
        cycles = 0;
        @(posedge clk);
        while (!stream_valid) begin
            @(posedge clk);
            cycles++;
            if (cycles > 40) begin
                $display("FAIL: stream_valid timeout");
                errors++;
                break;
            end
        end
        if (stream_data != expected) begin
            $display("stream mismatch: got 0x%016h expected 0x%016h", stream_data, expected);
        end
        check("stream data match", stream_data == expected);
        @(negedge clk);
        stream_ready = 1'b0;
    endtask

    initial begin
        s_awvalid = 1'b0;
        s_awid = '0;
        s_awaddr = '0;
        s_awlen = '0;
        s_awsize = 3'b110;
        s_awburst = 2'b01;
        s_wvalid = 1'b0;
        s_wdata = '0;
        s_wstrb = '1;
        s_wlast = 1'b1;
        s_bready = 1'b0;
        s_arvalid = 1'b0;
        s_arid = '0;
        s_araddr = '0;
        s_arlen = '0;
        s_rready = 1'b0;
        stream_ready = 1'b0;

        repeat (8) @(posedge clk);
        rst_n = 1'b1;
        repeat (2) @(posedge clk);

        issue_read(8'h5a);
        check("read sets error bit", error_status[1] == 1'b1);

        begin
            logic [DATA_W-1:0] prekey;
            prekey = '0;
            prekey[63:0] = 64'hBAD0_BAD0_BAD0_BAD0;
            issue_write_expect_resp(8'h21, prekey, 2'b10);
            check("pre-key write sets error bit", error_status[0] == 1'b1);
            check("pre-key write does not enter stream", stream_valid == 1'b0);
        end

        keys_valid = 1'b1;
        repeat (2) @(posedge clk);

        begin
            logic [DATA_W-1:0] beat;
            beat = '0;
            for (int i = 0; i < 8; i++) begin
                beat[i*64 +: 64] = 64'hDADA_0000_0000_0000 | 64'(i);
            end
            issue_write(8'h33, beat);
            for (int i = 0; i < 8; i++) begin
                expect_stream_word(64'hDADA_0000_0000_0000 | 64'(i));
            end
        end

        begin
            logic [DATA_W-1:0] split_beat;
            split_beat = '0;
            for (int i = 0; i < 8; i++) begin
                split_beat[i*64 +: 64] = 64'h5A5A_0000_0000_0000 | 64'(i);
            end
            issue_split_aw_then_w(8'h34, split_beat);
            for (int i = 0; i < 8; i++) begin
                expect_stream_word(64'h5A5A_0000_0000_0000 | 64'(i));
            end
        end

        begin
            logic [DATA_W-1:0] held;
            held = '0;
            held[63:0] = 64'hABCD;
            stream_ready = 1'b0;
            issue_write(8'h44, held);
            @(posedge clk);
            check("held beat asserts stream_valid", stream_valid == 1'b1);
            check("held beat captures first lane", dut.held_data[63:0] == 64'hABCD);
            @(negedge clk);
            s_awvalid = 1'b1;
            s_wvalid = 1'b1;
            @(posedge clk);
            check("serializer backpressures next AW", s_awready == 1'b0);
            check("serializer backpressures next W", s_wready == 1'b0);
            @(negedge clk);
            s_awvalid = 1'b0;
            s_wvalid = 1'b0;
            expect_stream_word(64'hABCD);
        end

        if (errors == 0) begin
            $display("ALL hdm_stream_ingress TESTS PASSED");
        end else begin
            $display("%0d hdm_stream_ingress TESTS FAILED", errors);
        end
        $finish;
    end

    initial begin
        #200000;
        $display("TIMEOUT");
        $finish;
    end
endmodule
