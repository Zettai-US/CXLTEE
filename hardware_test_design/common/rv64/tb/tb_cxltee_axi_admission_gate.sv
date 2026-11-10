`timescale 1ns/1ps

module tb_cxltee_axi_admission_gate;
    localparam int DATA_WIDTH = 512;
    localparam int ADDR_WIDTH = 52;
    localparam int ID_WIDTH = 8;
    localparam int LEN_WIDTH = 10;

    localparam int USER_WIDTH = 4;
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
    logic [USER_WIDTH-1:0] s_awuser;
    logic s_wvalid, s_wready;
    logic [DATA_WIDTH-1:0] s_wdata;
    logic [DATA_WIDTH/8-1:0] s_wstrb;
    logic s_wlast;
    logic [USER_WIDTH-1:0] s_wuser;
    logic s_bvalid, s_bready;
    logic [ID_WIDTH-1:0] s_bid;
    logic [1:0] s_bresp;
    logic [USER_WIDTH-1:0] s_buser;
    logic s_arvalid, s_arready;
    logic [ID_WIDTH-1:0] s_arid;
    logic [ADDR_WIDTH-1:0] s_araddr;
    logic [LEN_WIDTH-1:0] s_arlen;
    logic [2:0] s_arsize;
    logic [1:0] s_arburst;
    logic [2:0] s_arprot;
    logic [3:0] s_arqos, s_arcache, s_arregion;
    logic [1:0] s_arlock;
    logic [USER_WIDTH-1:0] s_aruser;
    logic s_rvalid, s_rready;
    logic [ID_WIDTH-1:0] s_rid;
    logic [DATA_WIDTH-1:0] s_rdata;
    logic [1:0] s_rresp;
    logic s_rlast;
    logic [USER_WIDTH-1:0] s_ruser;

    logic m_awvalid, m_awready;
    logic [ID_WIDTH-1:0] m_awid;
    logic [ADDR_WIDTH-1:0] m_awaddr;
    logic [LEN_WIDTH-1:0] m_awlen;
    logic [2:0] m_awsize;
    logic [1:0] m_awburst;
    logic [2:0] m_awprot;
    logic [3:0] m_awqos, m_awcache, m_awregion;
    logic [1:0] m_awlock;
    logic [USER_WIDTH-1:0] m_awuser;
    logic m_wvalid, m_wready;
    logic [DATA_WIDTH-1:0] m_wdata;
    logic [DATA_WIDTH/8-1:0] m_wstrb;
    logic m_wlast;
    logic [USER_WIDTH-1:0] m_wuser;
    logic m_bvalid, m_bready;
    logic [ID_WIDTH-1:0] m_bid;
    logic [1:0] m_bresp;
    logic [USER_WIDTH-1:0] m_buser;
    logic m_arvalid, m_arready;
    logic [ID_WIDTH-1:0] m_arid;
    logic [ADDR_WIDTH-1:0] m_araddr;
    logic [LEN_WIDTH-1:0] m_arlen;
    logic [2:0] m_arsize;
    logic [1:0] m_arburst;
    logic [2:0] m_arprot;
    logic [3:0] m_arqos, m_arcache, m_arregion;
    logic [1:0] m_arlock;
    logic [USER_WIDTH-1:0] m_aruser;
    logic m_rvalid, m_rready;
    logic [ID_WIDTH-1:0] m_rid;
    logic [DATA_WIDTH-1:0] m_rdata;
    logic [1:0] m_rresp;
    logic m_rlast;
    logic [USER_WIDTH-1:0] m_ruser;
    logic write_busy, read_busy;

    cxltee_axi_admission_gate #(
        .DATA_WIDTH(DATA_WIDTH), .ADDR_WIDTH(ADDR_WIDTH),
        .ID_WIDTH(ID_WIDTH), .LEN_WIDTH(LEN_WIDTH), .USER_WIDTH(USER_WIDTH)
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

    task automatic issue_w(input logic [DATA_WIDTH-1:0] data, input logic last);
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


    typedef struct packed {
        logic [DATA_WIDTH-1:0] data;
        logic [DATA_WIDTH/8-1:0] strb;
        logic last;
        logic [USER_WIDTH-1:0] user;
    } beat_t;
    beat_t expected[$];
    beat_t held;
    bit was_stalled = 0;
    bit scoreboard = 1;
    int accepted = 0, forwarded = 0, overlap = 0, cycle = 0;
    int last_forward_cycle = -1;
    bit require_stream = 0;
    always @(posedge clk) begin
        cycle = cycle + 1;
        if (rst_n) begin
            if (was_stalled) begin
                if (!m_wvalid || {m_wdata,m_wstrb,m_wlast,m_wuser} !== held)
                    $fatal(1,"W_CUSTODY_STALL_STABILITY");
            end
            was_stalled = m_wvalid && !m_wready;
            held = {m_wdata,m_wstrb,m_wlast,m_wuser};
            if (m_wvalid && m_wready) begin
                if (!scoreboard || expected.size() == 0)
                    $fatal(1,"W_CUSTODY_NO_FALLTHROUGH_OR_DENY_LEAK");
                if ({m_wdata,m_wstrb,m_wlast,m_wuser} !== expected.pop_front())
                    $fatal(1,"W_CUSTODY_FIFO_BIT_EXACT_ORDER");
                if (require_stream && last_forward_cycle >= 0 && cycle != last_forward_cycle+1)
                    $fatal(1,"W_CUSTODY_STREAM_BUBBLE");
                last_forward_cycle = cycle;
                forwarded = forwarded+1;
            end
            if (scoreboard && s_wvalid && s_wready) begin
                expected.push_back({s_wdata,s_wstrb,s_wlast,s_wuser});
                accepted = accepted+1;
                if (m_wvalid && m_wready) overlap = overlap+1;
            end
            if (expected.size() > 2) $fatal(1,"W_CUSTODY_BOUNDED_TWO");
        end
    end

    // All checks use interface events. No DUT internals are observed.
    task automatic data_for(input int n, input bit last);
        for (int k=0; k<16; k++) s_wdata[k*32+:32] = 32'hc0010000 ^ (n*97+k);
        s_wstrb = 64'hf0c35a960f3ca569 ^ (64'(n) << (n%17));
        s_wlast = last;
        s_wuser = USER_WIDTH'(n ^ 10);
    endtask
    task automatic start_write(input int len, input bit grant=1);
        m_awready=0;
        issue_aw(8'h95,52'h123456789abc,LEN_WIDTH'(len));
        decide_write(grant);
        if (grant) begin
            #1;
            check(m_awvalid && m_awid==8'h95 && m_awaddr==52'h123456789abc &&
                  m_awlen==LEN_WIDTH'(len) && m_awsize==6 && m_awburst==1 &&
                  m_awprot==5 && m_awqos==6 && m_awcache==7 && m_awlock==2 &&
                  m_awregion==8 && m_awuser==4'hd,"AW full-width captured metadata");
            repeat(3) begin
                @(negedge clk); #1;
                check(m_awvalid && m_awid==8'h95 && m_awaddr==52'h123456789abc &&
                      m_awlen==LEN_WIDTH'(len) && !s_wready && !m_wvalid,
                      "AW stall retains metadata and blocks W before dispatch");
            end
            m_awready=1;
            @(posedge clk); @(negedge clk);
        end
    endtask
    task automatic finish_b(input logic [1:0] response);
        s_bready=0; m_bvalid=1; m_bid=8'h95; m_bresp=2'b10; m_buser=4'hb;
        while (expected.size()!=0) @(negedge clk);
        #1;
        check(s_bvalid && !m_bready && s_bid==8'h95 &&
              s_bresp==response && s_buser==4'hb,"real backend B and frontend stall");
        repeat(3) begin
            @(negedge clk); #1;
            check(write_busy && !s_awready && s_bvalid && !m_bready,
                  "frontend B stall retains transaction and prevents AW reuse");
        end
        s_bready=1;
        @(posedge clk); @(negedge clk); m_bvalid=0;
        #1; check(!write_busy && s_awready,"write retires only after genuine B handshake");
    endtask
    task automatic stream_burst(input int len, input int malformed);
        int before_count;
        start_write(len);
        before_count=forwarded; last_forward_cycle=-1; require_stream=1;
        s_wvalid=1;
        for(int n=0;n<=len;n++) begin
            data_for(n, malformed==1 ? (n==0) : malformed==2 ? 0 : (n==len));
            do @(posedge clk); while(!s_wready);
            @(negedge clk);
        end
        s_wvalid=0;
        while(expected.size()!=0) @(negedge clk);
        require_stream=0;
        check(forwarded-before_count==len+1,"declared LEN count preserved through retained custody");
        finish_b(malformed==0 ? 2'b10 : 2'b11);
    endtask

    initial begin
        write_decision_valid=0; write_decision_grant=0;
        read_decision_valid=0; read_decision_grant=0;
        s_awvalid=0; s_awid=0; s_awaddr=0; s_awlen=0;
        s_awsize=6; s_awburst=1; s_awprot=5; s_awqos=6; s_awcache=7;
        s_awlock=2; s_awregion=8; s_awuser=4'hd;
        s_wvalid=0; s_wdata=0; s_wstrb=0; s_wlast=0; s_wuser=0; s_bready=0;
        s_arvalid=0; s_arid=0; s_araddr=0; s_arlen=0;
        s_arsize=6; s_arburst=1; s_arprot=3; s_arqos=4; s_arcache=5;
        s_arlock=1; s_arregion=6; s_aruser=4'he; s_rready=0;
        m_awready=1; m_wready=0; m_bvalid=0; m_bid=8'h95; m_bresp=0; m_buser=0;
        m_arready=1; m_rvalid=0; m_rid=0; m_rdata=0; m_rresp=0; m_rlast=0; m_ruser=0;
        repeat(2) @(negedge clk); rst_n=1;
        start_write(3);
        #1;
        check(s_wready && !m_wvalid,"W_CUSTODY_LOCAL_CAPACITY accepts while backend WREADY is zero");
        s_wvalid=1; data_for(0,0);
        #1; check(!m_wvalid,"W_CUSTODY_NON_FALLTHROUGH empty slot cannot bypass");
        @(posedge clk); @(negedge clk); data_for(1,0);
        #1; check(s_wready && m_wvalid,"second retained local slot available");
        @(posedge clk); @(negedge clk); data_for(2,0);
        #1; check(!s_wready,"two retained slots backpressure third beat");
        repeat(4) begin
            @(negedge clk);
            write_decision_valid=1; write_decision_grant=0;
            #1; check(write_busy && !s_awready && !s_wready && !s_bvalid,
                      "policy decision change preserves accepted custody");
        end
        write_decision_valid=0;
        m_wready=1; #1; check(!s_wready,"full local READY independent of downstream READY");
        @(posedge clk); @(negedge clk);
        #1; check(s_wready,"local capacity opens only after registered pop");
        @(posedge clk); @(negedge clk); data_for(3,1);
        m_wready=0;
        @(posedge clk); @(negedge clk); s_wvalid=0;
        data_for(999,0); m_bvalid=1; s_bready=1;
        repeat(4) begin
            #1; check(write_busy && !s_awready && !s_wready && !s_bvalid && !m_bready,
                      "final accepted beat debt blocks early backend B and next AW");
            @(negedge clk);
        end
        // Read traffic progresses independently while final W slots are retained.
        issue_ar(8'hd9,52'habcdef123456,0); decide_read(1);
        #1; check(m_arvalid && m_araddr==52'habcdef123456 && m_arid==8'hd9,
                  "simultaneous read keeps full-width captured address");
        @(posedge clk); @(negedge clk);
        m_rvalid=1; m_rid=8'hd9; m_rdata='1; m_rlast=1; m_ruser=4'hc;
        #1; check(s_rvalid && s_rdata=='1 && s_ruser==4'hc && !m_rready,
                  "read response unaffected during retained W debt");
        s_rready=1; @(posedge clk); @(negedge clk); m_rvalid=0;
        s_bready=0; m_wready=1;
        finish_b(2'b10);
        check(overlap>0,"same-cycle local push and downstream pop covered");
        stream_burst(0,0); stream_burst(31,0); stream_burst(1023,0);
        stream_burst(3,1); stream_burst(3,2);
        // Denied bursts never enter downstream W custody and drain exact LEN.
        scoreboard=0; m_wready=0; start_write(31,0);
        s_wvalid=1;
        for(int n=0;n<32;n++) begin
            data_for(n,n==0);
            #1; check(s_wready && !m_awvalid && !m_wvalid && !m_bready,
                      "denied write local drain independent of backend READY");
            @(posedge clk); @(negedge clk);
        end
        s_wvalid=0;
        #1; check(s_bvalid && s_bresp==3 && s_bid==8'h95 && !s_wready,
                  "denied declared count produces captured-ID DECERR");
        s_bready=1; @(posedge clk); @(negedge clk); scoreboard=1;
        issue_ar(8'h47,52'h23456789abcd,2); decide_read(0); s_rready=0;
        for(int n=0;n<3;n++) begin
            #1; check(s_rvalid && s_rid==8'h47 && s_rdata==0 && s_rresp==0 &&
                      s_rlast==(n==2) && !m_arvalid,"denied reads retain zero-filled OKAY burst");
            s_rready=1; @(posedge clk); @(negedge clk);
        end
        #1; check(!read_busy && !write_busy && expected.size()==0 && accepted==forwarded,
                  "all accepted admitted W beats forwarded exactly once");
        $display("W_CUSTODY_COVERAGE accepted=%0d forwarded=%0d simultaneous_pop_push=%0d",accepted,forwarded,overlap);
        $display("ALL cxltee_axi_admission_gate TESTS PASSED"); $finish;
    end
    initial begin #1000000; $fatal(1,"W_CUSTODY_TIMEOUT"); end
endmodule
