`timescale 1ns/1ps

module tb_cxltee_axi_admission_gate;
    localparam int DATA_WIDTH = 32;
    localparam int ADDR_WIDTH = 16;
    localparam int ID_WIDTH = 4;
    localparam int LEN_WIDTH = 4;

    logic clk = 0;
    logic rst_n = 0;
    always #5 clk = ~clk;

    logic write_decision_valid, write_decision_grant;
    logic read_decision_valid, read_decision_grant;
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

    task automatic issue_aw(input logic [ID_WIDTH-1:0] id,
                            input logic [ADDR_WIDTH-1:0] address,
                            input logic [LEN_WIDTH-1:0] len);
        @(negedge clk);
        s_awid = id;
        s_awaddr = address;
        s_awlen = len;
        s_awvalid = 1'b1;
        do @(posedge clk); while (!s_awready);
        @(negedge clk);
        s_awvalid = 1'b0;
        s_awid = '1;
        s_awaddr = '1;
        s_awlen = '1;
    endtask

    task automatic decide_write(input logic grant_value);
        @(negedge clk);
        write_decision_grant = grant_value;
        write_decision_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        write_decision_valid = 1'b0;
        write_decision_grant = 1'b0;
    endtask

    task automatic issue_w(input logic [31:0] data, input logic last);
        @(negedge clk);
        s_wdata = data;
        s_wlast = last;
        s_wvalid = 1'b1;
        do @(posedge clk); while (!s_wready);
        @(negedge clk);
        s_wvalid = 1'b0;
    endtask

    task automatic issue_ar(input logic [ID_WIDTH-1:0] id,
                            input logic [ADDR_WIDTH-1:0] address,
                            input logic [LEN_WIDTH-1:0] len);
        @(negedge clk);
        s_arid = id;
        s_araddr = address;
        s_arlen = len;
        s_arvalid = 1'b1;
        do @(posedge clk); while (!s_arready);
        @(negedge clk);
        s_arvalid = 1'b0;
        s_arid = '1;
        s_araddr = '1;
        s_arlen = '1;
    endtask

    task automatic decide_read(input logic grant_value);
        @(negedge clk);
        read_decision_grant = grant_value;
        read_decision_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        read_decision_valid = 1'b0;
        read_decision_grant = 1'b0;
    endtask

    initial begin
        write_decision_valid = 0; write_decision_grant = 0;
        read_decision_valid = 0; read_decision_grant = 0;
        s_awvalid = 0; s_awid = 0; s_awaddr = 16'h1200; s_awlen = 0;
        s_awsize = 2; s_awburst = 1; s_awprot = 3'h5; s_awqos = 4'h6;
        s_awcache = 4'h7; s_awlock = 2'h2; s_awregion = 4'h8; s_awuser = 1;
        s_wvalid = 0; s_wdata = 0; s_wstrb = '1; s_wlast = 0; s_wuser = 1;
        s_bready = 1;
        s_arvalid = 0; s_arid = 0; s_araddr = 16'h1400; s_arlen = 0;
        s_arsize = 2; s_arburst = 1; s_arprot = 3'h3; s_arqos = 4'h4;
        s_arcache = 4'h5; s_arlock = 2'h1; s_arregion = 4'h6; s_aruser = 1;
        s_rready = 1;
        m_awready = 1; m_wready = 1; m_bvalid = 0; m_bid = 0;
        m_bresp = 0; m_buser = 0;
        m_arready = 1; m_rvalid = 0; m_rid = 0; m_rdata = 0;
        m_rresp = 0; m_rlast = 0; m_ruser = 0;

        repeat (2) @(negedge clk);
        rst_n = 1;
        #1;
        check(s_awready && s_arready,
              "empty gate advertises registered local capacity");
        m_awready = 0;
        m_arready = 0;
        write_decision_valid = 1;
        write_decision_grant = 0;
        read_decision_valid = 1;
        read_decision_grant = 0;
        #1;
        check(s_awready && s_arready,
              "CXL READY is independent of policy and downstream READY");
        write_decision_valid = 0;
        read_decision_valid = 0;

        // A captured admitted AW must be held bit-exact while downstream
        // stalls. W is not accepted until that AW has been delivered.
        issue_aw(4'h5, 16'h1234, 1);
        #1;
        check(write_busy && !s_awready && !m_awvalid,
              "captured AW waits for registered classification");
        decide_write(1);
        repeat (3) begin
            #1;
            check(m_awvalid && m_awid == 4'h5 && m_awaddr == 16'h1234 &&
                  m_awlen == 1 && m_awsize == 2 && m_awburst == 1 &&
                  m_awprot == 3'h5 && m_awqos == 4'h6 &&
                  m_awcache == 4'h7 && m_awlock == 2'h2 &&
                  m_awregion == 4'h8 && m_awuser,
                  "captured AW payload is stable under downstream stall");
            check(!s_wready && !m_wvalid,
                  "W is blocked until admitted AW handshakes");
            @(posedge clk);
        end
        @(negedge clk);
        m_awready = 1;
        @(posedge clk);
        @(negedge clk);
        issue_w(32'haaaaaaaa, 0);
        check(m_wdata == 32'haaaaaaaa,
              "admitted write forwards first data beat");
        issue_w(32'hbbbbbbbb, 1);
        m_bid = 4'h5; m_bresp = 0; m_bvalid = 1;
        #1;
        check(s_bvalid && s_bresp == 0 && m_bready,
              "admitted downstream response is forwarded");
        @(negedge clk); m_bvalid = 0;

        // A denied write consumes exactly the captured burst and never
        // asserts a downstream address or data VALID.
        issue_aw(4'h3, 16'h2000, 1);
        decide_write(0);
        #1;
        check(write_busy && !m_awvalid && !m_wvalid,
              "denied AW is contained locally");
        issue_w(32'h11111111, 0);
        issue_w(32'h22222222, 1);
        #1;
        check(s_bvalid && s_bid == 4'h3 && s_bresp == 2'b11,
              "denied write drains and returns captured-ID DECERR");
        @(negedge clk);
        check(!write_busy, "denied write retires after response");

        // The read channel has the same registered capture/dispatch contract.
        issue_ar(4'h9, 16'h3456, 0);
        #1;
        check(read_busy && !s_arready && !m_arvalid,
              "captured AR waits for registered classification");
        decide_read(1);
        repeat (3) begin
            #1;
            check(m_arvalid && m_arid == 4'h9 && m_araddr == 16'h3456 &&
                  m_arlen == 0 && m_arsize == 2 && m_arburst == 1 &&
                  m_arprot == 3'h3 && m_arqos == 4'h4 &&
                  m_arcache == 4'h5 && m_arlock == 2'h1 &&
                  m_arregion == 4'h6 && m_aruser,
                  "captured AR payload is stable under downstream stall");
            @(posedge clk);
        end
        @(negedge clk);
        m_arready = 1;
        @(posedge clk);
        @(negedge clk);
        m_rid = 4'h9; m_rdata = 32'hcafef00d; m_rresp = 0;
        m_rlast = 1; m_rvalid = 1;
        #1;
        check(s_rvalid && s_rdata == 32'hcafef00d && s_rlast && m_rready,
              "admitted read response is forwarded");
        @(negedge clk); m_rvalid = 0;

        issue_ar(4'h7, 16'h4000, 2);
        decide_read(0);
        check(read_busy && !m_arvalid,
              "denied AR is contained locally");
        for (int beat = 0; beat < 3; beat++) begin
            #1;
            check(s_rvalid && s_rid == 4'h7 && s_rdata == 0 &&
                  s_rresp == 2'b00 && s_rlast == (beat == 2) &&
                  !m_arvalid,
                  "pre-session read synthesizes zero-filled OKAY burst locally");
            @(negedge clk);
        end
        check(!read_busy, "denied read retires after final beat");

        s_wvalid = 1;
        #1;
        check(!s_wready && !m_wvalid, "write data cannot pass without AW");
        s_wvalid = 0;

        $display("ALL cxltee_axi_admission_gate TESTS PASSED");
        $finish;
    end
endmodule
