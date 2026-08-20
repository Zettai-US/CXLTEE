// tb_stream_router.sv — Verilator-compatible self-checking TB for stream_router.
//
// Coverage:
//   T1 — FIFO-only fast path: write 8 beats / read 8 beats with rates matching;
//        confirm spill_writes=0.
//   T2 — Spill trigger: with FIFO_DEPTH=16, write 20 beats with no reads.
//        Beats 17..20 must hit the spill master.
//   T3 — Drain: GPU pull catches up. Reads should return all 20 beats in order.
//   T4 — Underrun: read past write_log_ptr → returns zeros + SLVERR (rresp=2'b10).
//
// Build with Verilator binary mode:
//   cd hardware_test_design/common/rv64
//   /path/to/verilator --binary -sv tb/tb_stream_router.sv stream_router.sv \
//                      --top-module tb_stream_router -o sim_stream_router
//   ./obj_dir/sim_stream_router

`timescale 1ns/1ps

module tb_stream_router;

    localparam int ADDR_W      = 52;
    localparam int DATA_W      = 512;
    localparam int ID_W        = 12;
    localparam int LEN_W       = 8;
    localparam int FIFO_DEPTH  = 16;
    localparam int SPILL_LOG2  = 12;   // 4 KB spill (64 beats) — small for testing

    logic clk = 0; always #2 clk = ~clk;     // 250 MHz
    logic rst_n = 0;

    // ------------------------------------------------------------------
    // Write-in slave wires (TB drives)
    // ------------------------------------------------------------------
    logic               wi_awvalid; logic wi_awready;
    logic [ID_W-1:0]    wi_awid    = 0;
    logic [ADDR_W-1:0]  wi_awaddr  = 0;
    logic [LEN_W-1:0]   wi_awlen   = 0;
    logic [2:0]         wi_awsize  = 3'b110;
    logic [1:0]         wi_awburst = 2'b01;
    logic [3:0]         wi_awcache = 4'b0011;
    logic [2:0]         wi_awprot  = 3'b010;
    logic [3:0]         wi_awqos   = 0, wi_awregion = 0;
    logic               wi_awuser  = 0;
    logic [1:0]         wi_awlock  = 0;

    logic               wi_wvalid; logic wi_wready;
    logic [DATA_W-1:0]  wi_wdata = 0;
    logic [DATA_W/8-1:0] wi_wstrb = '1;
    logic               wi_wlast = 1;
    logic               wi_wuser = 0;

    logic               wi_bvalid; logic wi_bready;
    logic [ID_W-1:0]    wi_bid;
    logic [1:0]         wi_bresp;
    logic               wi_buser;

    logic               wi_arvalid = 0; logic wi_arready;
    logic               wi_rvalid;      logic wi_rready = 0;
    logic [DATA_W-1:0]  wi_rdata; logic [1:0] wi_rresp; logic wi_rlast;

    // ------------------------------------------------------------------
    // Read-serve slave wires (TB drives)
    // ------------------------------------------------------------------
    logic               rs_arvalid; logic rs_arready;
    logic [ID_W-1:0]    rs_arid    = 0;
    logic [ADDR_W-1:0]  rs_araddr  = 0;
    logic [LEN_W-1:0]   rs_arlen   = 0;
    logic [2:0]         rs_arsize  = 3'b110;
    logic [1:0]         rs_arburst = 2'b01;

    logic               rs_rvalid; logic rs_rready;
    logic [ID_W-1:0]    rs_rid;
    logic [DATA_W-1:0]  rs_rdata;
    logic [1:0]         rs_rresp;
    logic               rs_rlast;

    logic               rs_awvalid = 0; logic rs_awready;
    logic               rs_wvalid  = 0; logic rs_wready;
    logic               rs_bvalid;      logic rs_bready = 0;
    logic [1:0]         rs_bresp;

    // ------------------------------------------------------------------
    // Spill master wires (TB models a behavioural DDR)
    // ------------------------------------------------------------------
    logic               sp_awvalid; logic sp_awready;
    logic [ID_W-1:0]    sp_awid;
    logic [ADDR_W-1:0]  sp_awaddr;
    logic [LEN_W-1:0]   sp_awlen;
    logic [2:0]         sp_awsize;
    logic [1:0]         sp_awburst;
    logic [3:0]         sp_awcache;
    logic [2:0]         sp_awprot;

    logic               sp_wvalid; logic sp_wready;
    logic [DATA_W-1:0]  sp_wdata;
    logic [DATA_W/8-1:0] sp_wstrb;
    logic               sp_wlast;

    logic               sp_bvalid; logic sp_bready;
    logic [ID_W-1:0]    sp_bid;
    logic [1:0]         sp_bresp;

    logic               sp_arvalid; logic sp_arready;
    logic [ID_W-1:0]    sp_arid;
    logic [ADDR_W-1:0]  sp_araddr;
    logic [LEN_W-1:0]   sp_arlen;
    logic [2:0]         sp_arsize;
    logic [1:0]         sp_arburst;
    logic [3:0]         sp_arcache;
    logic [2:0]         sp_arprot;

    logic               sp_rvalid; logic sp_rready;
    logic [ID_W-1:0]    sp_rid;
    logic [DATA_W-1:0]  sp_rdata;
    logic [1:0]         sp_rresp;
    logic               sp_rlast;

    // Status outputs
    logic [7:0]         spill_in_use_pct;
    logic [7:0]         error_status;

    // Behavioural DDR model: always-ready, sparse storage by addr>>6
    logic [DATA_W-1:0]  ddr_mem [logic [ADDR_W-1:0]];
    int                 spill_writes = 0;
    int                 spill_reads  = 0;

    assign sp_awready = 1;
    assign sp_wready  = 1;
    assign sp_arready = 1;

    always_ff @(posedge clk) begin
        if (sp_wvalid) begin
            ddr_mem[sp_awaddr] <= sp_wdata;
            spill_writes++;
        end
    end

    // Reply to spill writes with bvalid
    logic sp_b_pending = 0;
    always_ff @(posedge clk) begin
        if (sp_wvalid && sp_wready) sp_b_pending <= 1;
        else if (sp_bvalid && sp_bready) sp_b_pending <= 0;
    end
    assign sp_bvalid = sp_b_pending;
    assign sp_bid    = 0;
    assign sp_bresp  = 2'b00;

    // Reply to spill reads with rvalid+rdata
    logic sp_r_pending = 0;
    logic [ADDR_W-1:0] sp_r_addr_lat;
    logic [ID_W-1:0]   sp_r_id_lat;
    always_ff @(posedge clk) begin
        if (sp_arvalid && sp_arready && !sp_r_pending) begin
            sp_r_pending  <= 1;
            sp_r_addr_lat <= sp_araddr;
            sp_r_id_lat   <= sp_arid;
            spill_reads++;
        end else if (sp_rvalid && sp_rready) begin
            sp_r_pending <= 0;
        end
    end
    assign sp_rvalid = sp_r_pending;
    assign sp_rid    = sp_r_id_lat;
    assign sp_rdata  = ddr_mem.exists(sp_r_addr_lat) ? ddr_mem[sp_r_addr_lat] : '0;
    assign sp_rresp  = 2'b00;
    assign sp_rlast  = 1;

    // ------------------------------------------------------------------
    // DUT
    // ------------------------------------------------------------------
    stream_router #(
        .ADDR_W(ADDR_W), .DATA_W(DATA_W), .ID_W(ID_W), .LEN_W(LEN_W),
        .FIFO_DEPTH(FIFO_DEPTH),
        .FIFO_HI(FIFO_DEPTH-2),
        .FIFO_LO(2),
        .SPILL_BYTES_LOG2(SPILL_LOG2),
        .SPILL_BASE_ADDR('h2000_0000)
    ) dut (.*);

    // ------------------------------------------------------------------
    // Tasks
    // ------------------------------------------------------------------
    int errors = 0;
    int test_num = 0;

    task automatic check(string name, logic cond);
        if (!cond) begin
            $display("FAIL test %0d: %s", test_num, name);
            errors++;
        end else begin
            $display("PASS test %0d: %s", test_num, name);
        end
    endtask

    task automatic write_beat(input [DATA_W-1:0] data);
        int cnt;
        @(negedge clk);
        wi_awvalid = 1'b1; wi_wvalid = 1'b1; wi_wdata = data; wi_bready = 1'b1;
        cnt = 0;
        @(posedge clk);
        while (!(wi_awready && wi_wready)) begin
            @(posedge clk);
            cnt++;
            if (cnt > 100) begin
                $display("[%0t] HANG: awvalid=%0b wvalid=%0b awready=%0b wready=%0b",
                         $time, wi_awvalid, wi_wvalid, wi_awready, wi_wready);
                $finish;
            end
        end
        @(negedge clk); wi_awvalid = 1'b0; wi_wvalid = 1'b0;
        @(posedge clk);
        while (!wi_bvalid) @(posedge clk);
        @(negedge clk); wi_bready = 1'b0;
    endtask

    task automatic read_beat(output [DATA_W-1:0] data, output [1:0] resp);
        @(negedge clk); rs_arvalid = 1'b1; rs_rready = 1'b1;
        @(posedge clk);
        while (!rs_arready) @(posedge clk);
        @(negedge clk); rs_arvalid = 1'b0;
        @(posedge clk);
        while (!rs_rvalid) @(posedge clk);
        data = rs_rdata; resp = rs_rresp;
        @(negedge clk); rs_rready = 1'b0;
    endtask

    // ------------------------------------------------------------------
    // Tests
    // ------------------------------------------------------------------
    initial begin
        wi_awvalid = 0; wi_wvalid = 0; wi_bready = 0;
        rs_arvalid = 0; rs_rready = 0;
        repeat (10) @(posedge clk); rst_n = 1; repeat (4) @(posedge clk);

        $display("==== T1: FIFO-only fast path ====");
        $display("[%0t] start of T1, rst_n=%0b clk=%0b", $time, rst_n, clk);
        test_num = 1;
        spill_writes = 0;
        for (int i = 0; i < 8; i++) begin
            logic [DATA_W-1:0] din;
            logic [DATA_W-1:0] dout;
            logic [1:0] resp;
            $display("[%0t] T1 iter %0d", $time, i);
            din = '0; din[31:0] = 32'hCAFE0000 | i;
            write_beat(din);
            read_beat(dout, resp);
            check($sformatf("FIFO beat %0d data match", i), dout[31:0] == (32'hCAFE0000 | i));
            check($sformatf("FIFO beat %0d OKAY",      i), resp == 2'b00);
        end
        check("T1 no spill", spill_writes == 0);

        $display("==== T2: spill trigger ====");
        test_num = 2;
        spill_writes = 0;
        for (int i = 0; i < 20; i++) begin
            logic [DATA_W-1:0] din;
            din = '0; din[31:0] = 32'hBEEF0000 | i;
            write_beat(din);
        end
        check("T2 spill_writes >= 4", spill_writes >= 4);
        $display("    spill_writes = %0d", spill_writes);

        $display("==== T3: drain (read all 20 beats back) ====");
        test_num = 3;
        for (int i = 0; i < 20; i++) begin
            logic [DATA_W-1:0] dout; logic [1:0] resp;
            read_beat(dout, resp);
            check($sformatf("drain beat %0d resp", i), resp == 2'b00);
            check($sformatf("drain beat %0d data", i), dout[31:0] == (32'hBEEF0000 | i));
        end

        $display("==== T4: underrun ====");
        test_num = 4;
        begin
            logic [DATA_W-1:0] dout; logic [1:0] resp;
            read_beat(dout, resp);
            check("underrun resp=SLVERR", resp == 2'b10);
            check("underrun data zero",   dout == '0);
        end

        if (errors == 0) $display("\n*** ALL TESTS PASSED ***");
        else             $display("\n*** %0d FAILURES ***", errors);
        $finish;
    end

    initial begin
        #200000;
        $display("TIMEOUT");
        $finish;
    end

endmodule
