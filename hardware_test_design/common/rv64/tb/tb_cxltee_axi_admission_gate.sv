`timescale 1ns/1ps

module tb_cxltee_axi_admission_gate;
    localparam int DATA_WIDTH = 32;
    localparam int ADDR_WIDTH = 16;
    localparam int ID_WIDTH = 4;
    localparam int LEN_WIDTH = 4;

    logic clk = 0;
    logic rst_n = 0;
    always #5 clk = ~clk;

    logic write_permit, read_permit;
    logic s_awvalid, s_awready;
    logic [ID_WIDTH-1:0] s_awid;
    logic [ADDR_WIDTH-1:0] s_awaddr;
    logic [LEN_WIDTH-1:0] s_awlen;
    logic [2:0] s_awsize;
    logic [1:0] s_awburst;
    logic [2:0] s_awprot;
    logic [3:0] s_awqos, s_awcache, s_awregion;
    logic [1:0] s_awlock;
    logic s_awuser;
    logic s_wvalid, s_wready;
    logic [DATA_WIDTH-1:0] s_wdata;
    logic [DATA_WIDTH/8-1:0] s_wstrb;
    logic s_wlast, s_wuser;
    logic s_bvalid, s_bready;
    logic [ID_WIDTH-1:0] s_bid;
    logic [1:0] s_bresp;
    logic s_buser;
    logic s_arvalid, s_arready;
    logic [ID_WIDTH-1:0] s_arid;
    logic [ADDR_WIDTH-1:0] s_araddr;
    logic [LEN_WIDTH-1:0] s_arlen;
    logic [2:0] s_arsize;
    logic [1:0] s_arburst;
    logic [2:0] s_arprot;
    logic [3:0] s_arqos, s_arcache, s_arregion;
    logic [1:0] s_arlock;
    logic s_aruser;
    logic s_rvalid, s_rready;
    logic [ID_WIDTH-1:0] s_rid;
    logic [DATA_WIDTH-1:0] s_rdata;
    logic [1:0] s_rresp;
    logic s_rlast, s_ruser;

    logic m_awvalid, m_awready;
    logic [ID_WIDTH-1:0] m_awid;
    logic [ADDR_WIDTH-1:0] m_awaddr;
    logic [LEN_WIDTH-1:0] m_awlen;
    logic [2:0] m_awsize;
    logic [1:0] m_awburst;
    logic [2:0] m_awprot;
    logic [3:0] m_awqos, m_awcache, m_awregion;
    logic [1:0] m_awlock;
    logic m_awuser;
    logic m_wvalid, m_wready;
    logic [DATA_WIDTH-1:0] m_wdata;
    logic [DATA_WIDTH/8-1:0] m_wstrb;
    logic m_wlast, m_wuser;
    logic m_bvalid, m_bready;
    logic [ID_WIDTH-1:0] m_bid;
    logic [1:0] m_bresp;
    logic m_buser;
    logic m_arvalid, m_arready;
    logic [ID_WIDTH-1:0] m_arid;
    logic [ADDR_WIDTH-1:0] m_araddr;
    logic [LEN_WIDTH-1:0] m_arlen;
    logic [2:0] m_arsize;
    logic [1:0] m_arburst;
    logic [2:0] m_arprot;
    logic [3:0] m_arqos, m_arcache, m_arregion;
    logic [1:0] m_arlock;
    logic m_aruser;
    logic m_rvalid, m_rready;
    logic [ID_WIDTH-1:0] m_rid;
    logic [DATA_WIDTH-1:0] m_rdata;
    logic [1:0] m_rresp;
    logic m_rlast, m_ruser;
    logic write_busy, read_busy;

    cxltee_axi_admission_gate #(
        .DATA_WIDTH(DATA_WIDTH), .ADDR_WIDTH(ADDR_WIDTH),
        .ID_WIDTH(ID_WIDTH), .LEN_WIDTH(LEN_WIDTH)
    ) dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin
            $error("FAIL: %s", name);
            $fatal(1);
        end
        $display("PASS: %s", name);
    endtask

    task automatic issue_aw(input logic permit, input logic [ID_WIDTH-1:0] id,
                            input logic [LEN_WIDTH-1:0] len);
        @(negedge clk);
        write_permit = permit;
        s_awid = id;
        s_awlen = len;
        s_awvalid = 1;
        do @(posedge clk); while (!s_awready);
        @(negedge clk);
        s_awvalid = 0;
    endtask

    task automatic issue_w(input logic [31:0] data, input logic last);
        s_wdata = data;
        s_wlast = last;
        s_wvalid = 1;
        do @(posedge clk); while (!s_wready);
        @(negedge clk);
        s_wvalid = 0;
    endtask

    task automatic issue_ar(input logic permit, input logic [ID_WIDTH-1:0] id,
                            input logic [LEN_WIDTH-1:0] len);
        @(negedge clk);
        read_permit = permit;
        s_arid = id;
        s_arlen = len;
        s_arvalid = 1;
        do @(posedge clk); while (!s_arready);
        @(negedge clk);
        s_arvalid = 0;
    endtask

    initial begin
        write_permit = 0; read_permit = 0;
        s_awvalid = 0; s_awid = 0; s_awaddr = 16'h1200; s_awlen = 0;
        s_awsize = 2; s_awburst = 1; s_awprot = 0; s_awqos = 0;
        s_awcache = 0; s_awlock = 0; s_awregion = 0; s_awuser = 0;
        s_wvalid = 0; s_wdata = 0; s_wstrb = '1; s_wlast = 0; s_wuser = 0;
        s_bready = 1;
        s_arvalid = 0; s_arid = 0; s_araddr = 16'h1400; s_arlen = 0;
        s_arsize = 2; s_arburst = 1; s_arprot = 0; s_arqos = 0;
        s_arcache = 0; s_arlock = 0; s_arregion = 0; s_aruser = 0;
        s_rready = 1;
        m_awready = 1; m_wready = 1; m_bvalid = 0; m_bid = 0;
        m_bresp = 0; m_buser = 0;
        m_arready = 1; m_rvalid = 0; m_rid = 0; m_rdata = 0;
        m_rresp = 0; m_rlast = 0; m_ruser = 0;

        repeat (2) @(negedge clk);
        rst_n = 1;

        issue_aw(0, 4'h3, 1);
        check(write_busy && !m_awvalid, "denied AW is contained locally");
        issue_w(32'h11111111, 0);
        issue_w(32'h22222222, 1);
        #1;
        check(s_bvalid && s_bid == 4'h3 && s_bresp == 2'b11,
              "denied write drains and returns DECERR");
        @(negedge clk);
        check(!write_busy, "denied write retires after response");

        issue_aw(1, 4'h5, 1);
        check(write_busy, "permitted write is active");
        write_permit = 0;
        issue_w(32'haaaaaaaa, 0);
        check(m_wdata == 32'haaaaaaaa,
              "accepted write keeps its snapshotted admission");
        issue_w(32'hbbbbbbbb, 1);
        m_bid = 4'h5; m_bresp = 0; m_bvalid = 1;
        #1;
        check(s_bvalid && s_bresp == 0 && m_bready,
              "permitted downstream response is forwarded");
        @(negedge clk); m_bvalid = 0;

        issue_ar(0, 4'h7, 2);
        check(read_busy && !m_arvalid, "denied AR is contained locally");
        for (int beat = 0; beat < 3; beat++) begin
            #1;
            check(s_rvalid && s_rid == 4'h7 && s_rdata == 0 &&
                  s_rresp == 2'b11 && s_rlast == (beat == 2),
                  "denied read synthesizes exact DECERR burst");
            @(negedge clk);
        end
        check(!read_busy, "denied read retires after final beat");

        issue_ar(1, 4'h9, 0);
        read_permit = 0;
        m_rid = 4'h9; m_rdata = 32'hcafef00d; m_rresp = 0;
        m_rlast = 1; m_rvalid = 1;
        #1;
        check(s_rvalid && s_rdata == 32'hcafef00d && s_rlast && m_rready,
              "accepted read drains after live policy closes");
        @(negedge clk); m_rvalid = 0;

        s_wvalid = 1;
        #1;
        check(!s_wready && !m_wvalid, "write data cannot pass without AW");
        s_wvalid = 0;

        $display("ALL cxltee_axi_admission_gate TESTS PASSED");
        $finish;
    end
endmodule
