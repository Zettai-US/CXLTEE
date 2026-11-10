`timescale 1ns/1ps

module tb_rv64_secure_local_ram;
    localparam logic [34:0] RUNTIME_BASE = 35'h0_8004_0000;
    localparam logic [34:0] RUNTIME_END  = 35'h0_8008_0000;
    localparam logic [34:0] WORK_BASE    = 35'h0_8008_0000;
    localparam logic [34:0] WORK_END     = 35'h0_8009_0000;

    logic clk = 1'b0;
    logic rst_n = 1'b0;
    logic runtime_exec_enable = 1'b0;

    logic        awvalid, awready;
    logic [3:0]  awid;
    logic [34:0] awaddr;
    logic [7:0]  awlen;
    logic [2:0]  awsize;
    logic [1:0]  awburst;
    logic        wvalid, wready;
    logic [63:0] wdata;
    logic [7:0]  wstrb;
    logic        wlast;
    logic        bvalid, bready;
    logic [3:0]  bid;
    logic [1:0]  bresp;
    logic        arvalid, arready;
    logic [3:0]  arid;
    logic [34:0] araddr;
    logic [7:0]  arlen;
    logic [2:0]  arsize;
    logic [1:0]  arburst;
    logic [2:0]  arprot;
    logic        rvalid, rready;
    logic [3:0]  rid;
    logic [63:0] rdata;
    logic [1:0]  rresp;
    logic        rlast;
    logic        write_selected, read_selected;

    logic        ws_awvalid, ws_awready;
    logic [3:0]  ws_awid;
    logic [34:0] ws_awaddr;
    logic [7:0]  ws_awlen;
    logic [2:0]  ws_awsize;
    logic [1:0]  ws_awburst;
    logic        ws_wvalid, ws_wready;
    logic [63:0] ws_wdata;
    logic [7:0]  ws_wstrb;
    logic        ws_wlast;
    logic        ws_bvalid, ws_bready;
    logic [3:0]  ws_bid;
    logic [1:0]  ws_bresp;
    logic        ws_arvalid, ws_arready;
    logic [3:0]  ws_arid;
    logic [34:0] ws_araddr;
    logic [7:0]  ws_arlen;
    logic [2:0]  ws_arsize;
    logic [1:0]  ws_arburst;
    logic [2:0]  ws_arprot;
    logic        ws_rvalid, ws_rready;
    logic [3:0]  ws_rid;
    logic [63:0] ws_rdata;
    logic [1:0]  ws_rresp;
    logic        ws_rlast;
    logic        ws_write_selected, ws_read_selected;
    logic        scrub_request = 1'b0;
    logic        scrub_epoch = 1'b0;
    logic        firmware_quiesced = 1'b0;
    logic        local_reset_active = 1'b0;
    logic        workspace_scrub_busy, workspace_scrub_done;
    logic        workspace_scrub_done_epoch;
    logic        reload_unlock_request = 1'b0;
    logic        reload_unlock_epoch = 1'b0;
    logic        current_reset_epoch = 1'b0;
    logic        runtime_reload_unlocked;
    logic        runtime_write_locked;

    always #5 clk <= ~clk;

    rv64_secure_local_ram #(
        .BASE_ADDR(RUNTIME_BASE),
        .END_ADDR(RUNTIME_END),
        .EXECUTABLE(1'b1),
        .LOCK_WRITES_ON_EXEC(1'b1)
    ) runtime_dut (
        .clk, .rst_n, .exec_enable(runtime_exec_enable),
        .s_axi_awvalid(awvalid), .s_axi_awready(awready),
        .s_axi_awid(awid), .s_axi_awaddr(awaddr),
        .s_axi_awlen(awlen), .s_axi_awsize(awsize),
        .s_axi_awburst(awburst),
        .s_axi_wvalid(wvalid), .s_axi_wready(wready),
        .s_axi_wdata(wdata), .s_axi_wstrb(wstrb), .s_axi_wlast(wlast),
        .s_axi_bvalid(bvalid), .s_axi_bready(bready),
        .s_axi_bid(bid), .s_axi_bresp(bresp),
        .s_axi_arvalid(arvalid), .s_axi_arready(arready),
        .s_axi_arid(arid), .s_axi_araddr(araddr),
        .s_axi_arlen(arlen), .s_axi_arsize(arsize),
        .s_axi_arburst(arburst), .s_axi_arprot(arprot),
        .s_axi_rvalid(rvalid), .s_axi_rready(rready),
        .s_axi_rid(rid), .s_axi_rdata(rdata),
        .s_axi_rresp(rresp), .s_axi_rlast(rlast),
        .write_selected, .read_selected,
        .scrub_request(1'b0), .scrub_epoch,
        .firmware_quiesced, .local_reset_active,
        .scrub_busy(), .scrub_done(), .scrub_done_epoch(),
        .reload_unlock_request, .reload_unlock_epoch, .current_reset_epoch,
        .reload_unlocked(runtime_reload_unlocked),
        .write_lock_active(runtime_write_locked)
    );

    rv64_secure_local_ram #(
        .BASE_ADDR(WORK_BASE),
        .END_ADDR(WORK_END),
        .EXECUTABLE(1'b0),
        .LOCK_WRITES_ON_EXEC(1'b0)
    ) workspace_dut (
        .clk, .rst_n, .exec_enable(runtime_exec_enable),
        .s_axi_awvalid(ws_awvalid), .s_axi_awready(ws_awready),
        .s_axi_awid(ws_awid), .s_axi_awaddr(ws_awaddr),
        .s_axi_awlen(ws_awlen), .s_axi_awsize(ws_awsize),
        .s_axi_awburst(ws_awburst),
        .s_axi_wvalid(ws_wvalid), .s_axi_wready(ws_wready),
        .s_axi_wdata(ws_wdata), .s_axi_wstrb(ws_wstrb),
        .s_axi_wlast(ws_wlast),
        .s_axi_bvalid(ws_bvalid), .s_axi_bready(ws_bready),
        .s_axi_bid(ws_bid), .s_axi_bresp(ws_bresp),
        .s_axi_arvalid(ws_arvalid), .s_axi_arready(ws_arready),
        .s_axi_arid(ws_arid), .s_axi_araddr(ws_araddr),
        .s_axi_arlen(ws_arlen), .s_axi_arsize(ws_arsize),
        .s_axi_arburst(ws_arburst), .s_axi_arprot(ws_arprot),
        .s_axi_rvalid(ws_rvalid), .s_axi_rready(ws_rready),
        .s_axi_rid(ws_rid), .s_axi_rdata(ws_rdata),
        .s_axi_rresp(ws_rresp), .s_axi_rlast(ws_rlast),
        .write_selected(ws_write_selected),
        .read_selected(ws_read_selected),
        .scrub_request, .scrub_epoch, .firmware_quiesced,
        .local_reset_active, .scrub_busy(workspace_scrub_busy),
        .scrub_done(workspace_scrub_done),
        .scrub_done_epoch(workspace_scrub_done_epoch),
        .reload_unlock_request(1'b0), .reload_unlock_epoch(1'b0),
        .current_reset_epoch, .reload_unlocked(), .write_lock_active()
    );

    task automatic test_workspace_scrub_and_reload_lock;
        int i;
        begin
            for (i = 0; i < 8192; i++)
                workspace_dut.u_memory.memory[i] =
                    64'hcafe_0000_0000_0000 | i;

            scrub_epoch = 1'b1;
            current_reset_epoch = 1'b1;
            scrub_request = 1'b1;
            repeat (2) @(posedge clk);
            if (workspace_scrub_busy || workspace_scrub_done)
                $fatal(1, "workspace scrub began before firmware/reset proof");

            // A wrong epoch alone must deny reload even when every other
            // authorization gate is satisfied.
            reload_unlock_request = 1'b1;
            reload_unlock_epoch = 1'b0;
            runtime_exec_enable = 1'b0;
            firmware_quiesced = 1'b1;
            local_reset_active = 1'b1;
            repeat (2) @(posedge clk);
            if (runtime_reload_unlocked || !runtime_write_locked)
                $fatal(1, "wrong epoch unlocked an otherwise authorized reload");
            $display("PASS: wrong epoch denies an otherwise authorized Runtime reload");

            reload_unlock_epoch = 1'b1;
            repeat (2) @(posedge clk);
            if (!runtime_reload_unlocked || runtime_write_locked)
                $fatal(1, "current reset epoch did not unlock Runtime reload");

            while (!workspace_scrub_done) @(posedge clk);
            if (workspace_scrub_done_epoch !== 1'b1)
                $fatal(1, "workspace scrub done carried wrong epoch");
            for (i = 0; i < 8192; i++)
                if (workspace_dut.u_memory.memory[i] !== 64'b0)
                    $fatal(1, "workspace word %0d not zero", i);
            if (workspace_dut.write_active || workspace_dut.s_axi_bvalid ||
                workspace_dut.s_axi_rvalid ||
                workspace_dut.ram_read_data !== 64'b0)
                $fatal(1, "workspace pipeline/hold survived scrub");
            if (ws_awready || ws_arready)
                $fatal(1, "CPU access was accepted during workspace scrub");

            // Re-lock must happen before executable admission.
            reload_unlock_request = 1'b0;
            repeat (2) @(posedge clk);
            if (!runtime_write_locked || runtime_reload_unlocked)
                $fatal(1, "Runtime RX did not relock before exec enable");
            runtime_exec_enable = 1'b1;
            repeat (2) @(posedge clk);
            if (!runtime_write_locked)
                $fatal(1, "Runtime executable enable bypassed write lock");
            scrub_request = 1'b0;
        end
    endtask

    task automatic runtime_write(
        input logic [34:0] addr,
        input logic [63:0] data,
        input logic [1:0] expected_resp
    );
        begin
            @(negedge clk);
            awid = 4'h3; awaddr = addr; awlen = 0; awsize = 3; awburst = 1;
            awvalid = 1;
            while (!awready) @(negedge clk);
            @(posedge clk); @(negedge clk); awvalid = 0;
            if (!write_selected) $fatal(1, "runtime write route not held");
            wdata = data; wstrb = 8'hff; wlast = 1; wvalid = 1;
            while (!wready) @(negedge clk);
            @(posedge clk); @(negedge clk); wvalid = 0;
            while (!bvalid) @(negedge clk);
            if (bid !== 4'h3 || bresp !== expected_resp)
                $fatal(1, "runtime B id=%h resp=%h", bid, bresp);
            bready = 1; @(posedge clk); @(negedge clk); bready = 0;
        end
    endtask

    task automatic runtime_read(
        input logic [34:0] addr,
        input logic instruction,
        input logic [63:0] expected_data,
        input logic [1:0] expected_resp
    );
        begin
            @(negedge clk);
            arid = 4'h7; araddr = addr; arlen = 0; arsize = 3; arburst = 1;
            arprot = {instruction, 2'b00}; arvalid = 1;
            while (!arready) @(negedge clk);
            @(posedge clk); @(negedge clk); arvalid = 0;
            if (!read_selected) $fatal(1, "runtime read route not held");
            while (!rvalid) @(negedge clk);
            if (rid !== 4'h7 || rdata !== expected_data ||
                rresp !== expected_resp || rlast !== 1'b1)
                $fatal(1, "runtime R data=%h resp=%h", rdata, rresp);
            rready = 1; @(posedge clk); @(negedge clk); rready = 0;
        end
    endtask

    task automatic workspace_write(
        input logic [63:0] data,
        input logic [1:0] expected_resp
    );
        begin
            @(negedge clk);
            ws_awid = 4'h9; ws_awaddr = WORK_BASE + 35'h18;
            ws_awlen = 0; ws_awsize = 3; ws_awburst = 1; ws_awvalid = 1;
            while (!ws_awready) @(negedge clk);
            @(posedge clk); @(negedge clk); ws_awvalid = 0;
            if (!ws_write_selected)
                $fatal(1, "workspace write route not held");
            ws_wdata = data; ws_wstrb = 8'hff; ws_wlast = 1; ws_wvalid = 1;
            while (!ws_wready) @(negedge clk);
            @(posedge clk); @(negedge clk); ws_wvalid = 0;
            while (!ws_bvalid) @(negedge clk);
            if (ws_bid !== 4'h9 || ws_bresp !== expected_resp)
                $fatal(1, "workspace B id=%h resp=%h", ws_bid, ws_bresp);
            ws_bready = 1; @(posedge clk); @(negedge clk); ws_bready = 0;
        end
    endtask

    task automatic workspace_read(
        input logic instruction,
        input logic [63:0] expected_data,
        input logic [1:0] expected_resp
    );
        begin
            @(negedge clk);
            ws_arid = 4'hb; ws_araddr = WORK_BASE + 35'h18;
            ws_arlen = 0; ws_arsize = 3; ws_arburst = 1;
            ws_arprot = {instruction, 2'b00}; ws_arvalid = 1;
            while (!ws_arready) @(negedge clk);
            @(posedge clk); @(negedge clk); ws_arvalid = 0;
            if (!ws_read_selected)
                $fatal(1, "workspace read route not held");
            while (!ws_rvalid) @(negedge clk);
            if (ws_rid !== 4'hb || ws_rdata !== expected_data ||
                ws_rresp !== expected_resp || ws_rlast !== 1'b1)
                $fatal(1, "workspace R data=%h resp=%h", ws_rdata, ws_rresp);
            ws_rready = 1; @(posedge clk); @(negedge clk); ws_rready = 0;
        end
    endtask

    initial begin
        awvalid = 0; wvalid = 0; bready = 0; arvalid = 0; rready = 0;
        awid = 0; awaddr = 0; awlen = 0; awsize = 3; awburst = 1;
        wdata = 0; wstrb = 0; wlast = 0;
        arid = 0; araddr = 0; arlen = 0; arsize = 3; arburst = 1; arprot = 0;
        ws_awvalid = 0; ws_wvalid = 0; ws_bready = 0;
        ws_arvalid = 0; ws_rready = 0;
        ws_awid = 0; ws_awaddr = 0; ws_awlen = 0; ws_awsize = 3; ws_awburst = 1;
        ws_wdata = 0; ws_wstrb = 0; ws_wlast = 0;
        ws_arid = 0; ws_araddr = 0; ws_arlen = 0;
        ws_arsize = 3; ws_arburst = 1; ws_arprot = 0;

        repeat (3) @(posedge clk);
        rst_n = 1;
        repeat (2) @(posedge clk);

        // Runtime image can be loaded and inspected as data before admission.
        runtime_write(RUNTIME_BASE + 35'h20, 64'h1122_3344_5566_7788, 2'b00);
        runtime_read(RUNTIME_BASE + 35'h20, 1'b0,
                     64'h1122_3344_5566_7788, 2'b00);
        // But instruction fetch before verification is denied locally.
        runtime_read(RUNTIME_BASE + 35'h20, 1'b1, 64'h0, 2'b10);

        runtime_exec_enable = 1;
        @(posedge clk); @(negedge clk);
        runtime_read(RUNTIME_BASE + 35'h20, 1'b1,
                     64'h1122_3344_5566_7788, 2'b00);
        runtime_write(RUNTIME_BASE + 35'h20, 64'hdead_beef_dead_beef, 2'b10);
        runtime_read(RUNTIME_BASE + 35'h20, 1'b0,
                     64'h1122_3344_5566_7788, 2'b00);

        // Dropping RUN cannot reopen a verified executable region for writes.
        runtime_exec_enable = 0;
        @(posedge clk); @(negedge clk);
        runtime_write(RUNTIME_BASE + 35'h20, 64'hfeed_face_feed_face, 2'b10);
        runtime_read(RUNTIME_BASE + 35'h20, 1'b1, 64'h0, 2'b10);
        runtime_read(RUNTIME_END, 1'b0, 64'h0, 2'b10);

        // Workspace remains data-RW after RUN, but is permanently NX.
        runtime_exec_enable = 1;
        @(posedge clk); @(negedge clk);
        workspace_write(64'ha5a5_5a5a_c3c3_3c3c, 2'b00);
        workspace_read(1'b0, 64'ha5a5_5a5a_c3c3_3c3c, 2'b00);
        workspace_read(1'b1, 64'h0, 2'b10);

        test_workspace_scrub_and_reload_lock();

        $display("tb_rv64_secure_local_ram: PASS");
        $finish;
    end
endmodule
