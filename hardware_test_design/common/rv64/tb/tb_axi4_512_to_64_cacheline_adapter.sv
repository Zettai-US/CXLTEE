`timescale 1ns/1ps

module tb_axi4_512_to_64_cacheline_adapter;
    logic clk = 1'b0;
    /* verilator lint_off BLKSEQ */
    always #1 clk = ~clk;
    /* verilator lint_on BLKSEQ */

    logic rst_n;

    logic        s_axi_awvalid, s_axi_awready;
    logic [11:0] s_axi_awid;
    logic [34:0] s_axi_awaddr;
    logic [7:0]  s_axi_awlen;
    logic [2:0]  s_axi_awsize;
    logic [1:0]  s_axi_awburst;
    logic        s_axi_awlock;
    logic [3:0]  s_axi_awcache;
    logic [2:0]  s_axi_awprot;
    logic [3:0]  s_axi_awqos;
    logic        s_axi_wvalid, s_axi_wready;
    logic [511:0] s_axi_wdata;
    logic [63:0]  s_axi_wstrb;
    logic         s_axi_wlast;
    logic        s_axi_bvalid, s_axi_bready;
    logic [11:0] s_axi_bid;
    logic [1:0]  s_axi_bresp;
    logic        s_axi_arvalid, s_axi_arready;
    logic [11:0] s_axi_arid;
    logic [34:0] s_axi_araddr;
    logic [7:0]  s_axi_arlen;
    logic [2:0]  s_axi_arsize;
    logic [1:0]  s_axi_arburst;
    logic        s_axi_arlock;
    logic [3:0]  s_axi_arcache;
    logic [2:0]  s_axi_arprot;
    logic [3:0]  s_axi_arqos;
    logic        s_axi_rvalid, s_axi_rready, s_axi_rlast;
    logic [11:0] s_axi_rid;
    logic [511:0] s_axi_rdata;
    logic [1:0]  s_axi_rresp;

    logic        m_axi_awvalid, m_axi_awready;
    logic [3:0]  m_axi_awid;
    logic [34:0] m_axi_awaddr;
    logic [7:0]  m_axi_awlen;
    logic [2:0]  m_axi_awsize;
    logic [1:0]  m_axi_awburst;
    logic        m_axi_awlock;
    logic [3:0]  m_axi_awcache;
    logic [2:0]  m_axi_awprot;
    logic [3:0]  m_axi_awqos;
    logic        m_axi_wvalid, m_axi_wready, m_axi_wlast;
    logic [63:0] m_axi_wdata;
    logic [7:0]  m_axi_wstrb;
    logic        m_axi_bvalid, m_axi_bready;
    logic [3:0]  m_axi_bid;
    logic [1:0]  m_axi_bresp;
    logic        m_axi_arvalid, m_axi_arready;
    logic [3:0]  m_axi_arid;
    logic [34:0] m_axi_araddr;
    logic [7:0]  m_axi_arlen;
    logic [2:0]  m_axi_arsize;
    logic [1:0]  m_axi_arburst;
    logic        m_axi_arlock;
    logic [3:0]  m_axi_arcache;
    logic [2:0]  m_axi_arprot;
    logic [3:0]  m_axi_arqos;
    logic        m_axi_rvalid, m_axi_rready, m_axi_rlast;
    logic [3:0]  m_axi_rid;
    logic [63:0] m_axi_rdata;
    logic [1:0]  m_axi_rresp;

    int errors;

    axi4_512_to_64_cacheline_adapter dut (.*);

    task automatic check(input string name, input logic condition);
        if (condition !== 1'b1) begin
            $display("FAIL: %s", name);
            errors++;
        end else begin
            $display("PASS: %s", name);
        end
    endtask

    task automatic idle_source;
        s_axi_awvalid = 1'b0;
        s_axi_awid = '0;
        s_axi_awaddr = '0;
        s_axi_awlen = '0;
        s_axi_awsize = '0;
        s_axi_awburst = '0;
        s_axi_awlock = 1'b0;
        s_axi_awcache = '0;
        s_axi_awprot = '0;
        s_axi_awqos = '0;
        s_axi_wvalid = 1'b0;
        s_axi_wdata = '0;
        s_axi_wstrb = '0;
        s_axi_wlast = 1'b0;
        s_axi_bready = 1'b0;
        s_axi_arvalid = 1'b0;
        s_axi_arid = '0;
        s_axi_araddr = '0;
        s_axi_arlen = '0;
        s_axi_arsize = '0;
        s_axi_arburst = '0;
        s_axi_arlock = 1'b0;
        s_axi_arcache = '0;
        s_axi_arprot = '0;
        s_axi_arqos = '0;
        s_axi_rready = 1'b0;
    endtask

    task automatic send_aw(
        input logic [11:0] id,
        input logic [34:0] addr,
        input logic [7:0] len,
        input logic [2:0] size,
        input logic [1:0] burst
    );
        @(negedge clk);
        s_axi_awid = id;
        s_axi_awaddr = addr;
        s_axi_awlen = len;
        s_axi_awsize = size;
        s_axi_awburst = burst;
        s_axi_awvalid = 1'b1;
        while (!s_axi_awready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        s_axi_awvalid = 1'b0;
    endtask

    task automatic send_w(input logic [511:0] data, input logic last);
        @(negedge clk);
        s_axi_wdata = data;
        s_axi_wstrb = 64'hffff_ffff_ffff_ffff;
        s_axi_wlast = last;
        s_axi_wvalid = 1'b1;
        while (!s_axi_wready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        s_axi_wvalid = 1'b0;
        s_axi_wlast = 1'b0;
    endtask

    task automatic expect_b(input logic [11:0] id, input logic [1:0] resp);
        s_axi_bready = 1'b0;
        while (!s_axi_bvalid) @(negedge clk);
        check("B ID is preserved", s_axi_bid == id);
        check("B response is expected", s_axi_bresp == resp);
        repeat (3) begin
            @(negedge clk);
            check("stalled B remains stable", s_axi_bvalid &&
                  s_axi_bid == id && s_axi_bresp == resp);
        end
        s_axi_bready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        s_axi_bready = 1'b0;
        check("B retires", !s_axi_bvalid);
    endtask

    task automatic valid_write;
        logic [511:0] line;
        logic [63:0] expected_word;
        line = '0;
        for (int i = 0; i < 8; i++)
            line[i*64 +: 64] = 64'h1000_0000_0000_0000 + 64'(i);

        send_aw(12'hab5, 35'h0001_2000, 8'd0, 3'd6, 2'b00);
        send_w(line, 1'b1);

        m_axi_awready = 1'b0;
        while (!m_axi_awvalid) @(negedge clk);
        repeat (3) begin
            @(negedge clk);
            check("stalled target AW remains valid", m_axi_awvalid &&
                  m_axi_awid == 4'h5 && m_axi_awaddr == 35'h0001_2000 &&
                  m_axi_awlen == 8'd7 && m_axi_awsize == 3'd3 &&
                  m_axi_awburst == 2'b01 && !m_axi_awlock &&
                  m_axi_awcache == 4'h0 && m_axi_awprot == 3'h0 &&
                  m_axi_awqos == 4'h0);
        end
        m_axi_awready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        m_axi_awready = 1'b0;

        m_axi_wready = 1'b0;
        while (!m_axi_wvalid) @(negedge clk);
        expected_word = line[63:0];
        repeat (2) begin
            @(negedge clk);
            check("stalled target W holds first lane", m_axi_wvalid &&
                  m_axi_wdata == expected_word && !m_axi_wlast);
        end
        m_axi_wready = 1'b1;
        for (int i = 0; i < 8; i++) begin
            while (!m_axi_wvalid) @(negedge clk);
            check("target W data lane is ordered",
                  m_axi_wdata == line[i*64 +: 64]);
            check("target W strobe is full lane",
                  m_axi_wstrb == 8'hff);
            check("target WLAST is exact", m_axi_wlast == (i == 7));
            @(posedge clk);
            @(negedge clk);
        end
        m_axi_wready = 1'b0;

        m_axi_bid = 4'h5;
        m_axi_bresp = 2'b00;
        m_axi_bvalid = 1'b1;
        while (!m_axi_bready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        m_axi_bvalid = 1'b0;
        expect_b(12'hab5, 2'b00);
    endtask

    task automatic send_ar(
        input logic [11:0] id,
        input logic [34:0] addr,
        input logic [7:0] len,
        input logic [2:0] size,
        input logic [1:0] burst
    );
        @(negedge clk);
        s_axi_arid = id;
        s_axi_araddr = addr;
        s_axi_arlen = len;
        s_axi_arsize = size;
        s_axi_arburst = burst;
        s_axi_arvalid = 1'b1;
        while (!s_axi_arready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        s_axi_arvalid = 1'b0;
    endtask

    task automatic valid_read;
        logic [511:0] expected_line;
        expected_line = '0;
        for (int i = 0; i < 8; i++)
            expected_line[i*64 +: 64] = 64'h2000_0000_0000_0000 + 64'(i);

        send_ar(12'hd3a, 35'h0002_0040, 8'd0, 3'd6, 2'b01);
        m_axi_arready = 1'b0;
        while (!m_axi_arvalid) @(negedge clk);
        repeat (2) begin
            @(negedge clk);
            check("stalled target AR remains valid", m_axi_arvalid &&
                  m_axi_arid == 4'ha && m_axi_arlen == 8'd7 &&
                  m_axi_arsize == 3'd3 && m_axi_araddr == 35'h0002_0040 &&
                  m_axi_arburst == 2'b01 && !m_axi_arlock &&
                  m_axi_arcache == 4'h0 && m_axi_arprot == 3'h0 &&
                  m_axi_arqos == 4'h0);
        end
        m_axi_arready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        m_axi_arready = 1'b0;

        m_axi_rid = 4'ha;
        m_axi_rresp = 2'b00;
        m_axi_rvalid = 1'b1;
        for (int i = 0; i < 8; i++) begin
            m_axi_rdata = expected_line[i*64 +: 64];
            m_axi_rlast = (i == 7);
            while (!m_axi_rready) @(negedge clk);
            @(posedge clk);
            @(negedge clk);
        end
        m_axi_rvalid = 1'b0;
        m_axi_rlast = 1'b0;

        s_axi_rready = 1'b0;
        while (!s_axi_rvalid) @(negedge clk);
        repeat (3) begin
            @(negedge clk);
            check("stalled source R remains stable", s_axi_rvalid &&
                  s_axi_rid == 12'hd3a && s_axi_rdata == expected_line &&
                  s_axi_rresp == 2'b00 && s_axi_rlast);
        end
        s_axi_rready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        s_axi_rready = 1'b0;
        check("R retires", !s_axi_rvalid);
    endtask

    task automatic target_error_read;
        logic [511:0] expected_line;
        expected_line = '0;
        for (int i = 0; i < 8; i++)
            expected_line[i*64 +: 64] = 64'h3000_0000_0000_0000 + 64'(i);

        send_ar(12'he21, 35'h0002_0080, 8'd0, 3'd6, 2'b01);
        m_axi_arready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        m_axi_arready = 1'b0;

        m_axi_rid = 4'h1;
        m_axi_rvalid = 1'b1;
        for (int i = 0; i < 8; i++) begin
            m_axi_rdata = expected_line[i*64 +: 64];
            m_axi_rresp = (i == 0) ? 2'b10 : 2'b00;
            m_axi_rlast = (i == 7);
            while (!m_axi_rready) @(negedge clk);
            @(posedge clk);
            @(negedge clk);
        end
        m_axi_rvalid = 1'b0;
        m_axi_rlast = 1'b0;

        s_axi_rready = 1'b1;
        while (!s_axi_rvalid) @(negedge clk);
        check("target read error is preserved", s_axi_rresp == 2'b10 &&
              s_axi_rid == 12'he21 && s_axi_rdata == expected_line &&
              s_axi_rlast);
        @(posedge clk);
        @(negedge clk);
        s_axi_rready = 1'b0;
        check("target-error R retires", !s_axi_rvalid);
    endtask

    task automatic malformed_write(
        input logic [11:0] id,
        input logic [7:0] len,
        input logic [2:0] size,
        input logic [1:0] burst,
        input logic [34:0] addr
    );
        send_aw(id, addr, len, size, burst);
        send_w('0, 1'b1);
        repeat (2) begin
            @(negedge clk);
            check("malformed write does not reach target",
                  !m_axi_awvalid && !m_axi_wvalid);
        end
        expect_b(id, 2'b11);
    endtask

    task automatic malformed_read(
        input logic [11:0] id,
        input logic [7:0] len,
        input logic [2:0] size,
        input logic [1:0] burst,
        input logic [34:0] addr
    );
        send_ar(id, addr, len, size, burst);
        repeat (2) begin
            @(negedge clk);
            check("malformed read does not reach target", !m_axi_arvalid);
        end
        s_axi_rready = 1'b0;
        while (!s_axi_rvalid) @(negedge clk);
        check("malformed R ID is preserved", s_axi_rid == id);
        check("malformed R is DECERR", s_axi_rresp == 2'b11 &&
              s_axi_rlast && s_axi_rdata == '0);
        s_axi_rready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        s_axi_rready = 1'b0;
    endtask

    initial begin
        idle_source();
        m_axi_awready = 1'b0;
        m_axi_wready = 1'b0;
        m_axi_bvalid = 1'b0;
        m_axi_bid = '0;
        m_axi_bresp = '0;
        m_axi_arready = 1'b0;
        m_axi_rvalid = 1'b0;
        m_axi_rid = '0;
        m_axi_rdata = '0;
        m_axi_rresp = '0;
        m_axi_rlast = 1'b0;
        errors = 0;
        rst_n = 1'b0;
        repeat (3) @(posedge clk);
        @(negedge clk);
        rst_n = 1'b1;
        @(negedge clk);
        check("reset releases both source address channels",
              s_axi_awready && s_axi_arready);

        valid_write();
        valid_read();
        target_error_read();

        malformed_write(12'h901, 8'd1, 3'd6, 2'b01, 35'h0003_0000);
        malformed_write(12'h902, 8'd0, 3'd5, 2'b01, 35'h0003_0040);
        malformed_write(12'h903, 8'd0, 3'd6, 2'b01, 35'h0003_0008);
        malformed_write(12'h904, 8'd0, 3'd6, 2'b10, 35'h0003_0080);

        malformed_read(12'ha01, 8'd1, 3'd6, 2'b01, 35'h0004_0000);
        malformed_read(12'ha02, 8'd0, 3'd5, 2'b01, 35'h0004_0040);
        malformed_read(12'ha03, 8'd0, 3'd6, 2'b10, 35'h0004_0080);
        malformed_read(12'ha04, 8'd0, 3'd6, 2'b01, 35'h0004_0008);

        if (errors == 0)
            $display("ALL AXI 512-TO-64 CACHELINE ADAPTER TESTS PASSED");
        else
            $fatal(1, "%0d adapter checks failed", errors);
        $finish;
    end
endmodule
