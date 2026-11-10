// tb_cxl_gpu_pull_window.sv — Verilator-compatible tests for the CXL.io
// GPU pull aperture primitive.

`timescale 1ns/1ps

module tb_cxl_gpu_pull_window;
    localparam int ADDR_W = 22;
    localparam int FIFO_DEPTH = 4;
    localparam logic [63:0] PATTERN_BASE = 64'hC0DE_7801_0000_0000;

    logic clk = 1'b0;
    always #2 clk = ~clk;

    logic rst_n = 1'b0;

    logic [ADDR_W-1:0] avmm_address;
    logic              avmm_write;
    logic              avmm_read;
    logic [63:0]       avmm_writedata;
    logic [7:0]        avmm_byteenable;
    logic              avmm_waitrequest;
    logic [63:0]       avmm_readdata;
    logic              avmm_readdatavalid;

    logic              stream_valid;
    logic              stream_ready;
    logic [63:0]       stream_data;

    logic [31:0]       fifo_credits;
    logic [31:0]       fifo_fill;
    logic [7:0]        error_status;
    logic              session_reset_request;
    logic              session_reset_accepted;
    logic              scrub_request;
    logic              scrub_epoch;
    logic              scrub_done;
    logic              scrub_ack_epoch;

    logic              teardown_active;
    logic              controller_epoch;
    logic              reset_request_consumed;
    int                reset_accept_count;

    cxl_gpu_pull_window #(
        .ADDR_W(ADDR_W),
        .FIFO_DEPTH(FIFO_DEPTH),
        .PATTERN_BASE(PATTERN_BASE)
    ) dut (
        .clk(clk),
        .rst_n(rst_n),
        .avmm_address(avmm_address),
        .avmm_write(avmm_write),
        .avmm_read(avmm_read),
        .avmm_writedata(avmm_writedata),
        .avmm_byteenable(avmm_byteenable),
        .avmm_waitrequest(avmm_waitrequest),
        .avmm_readdata(avmm_readdata),
        .avmm_readdatavalid(avmm_readdatavalid),
        .stream_valid(stream_valid),
        .stream_ready(stream_ready),
        .stream_data(stream_data),
        .fifo_credits(fifo_credits),
        .fifo_fill(fifo_fill),
        .error_status(error_status),
        .session_reset_request(session_reset_request),
        .session_reset_accepted(session_reset_accepted),
        .scrub_request(scrub_request),
        .scrub_epoch(scrub_epoch),
        .scrub_done(scrub_done),
        .scrub_ack_epoch(scrub_ack_epoch)
    );

    int errors = 0;

    // Boundary model: capture each request promptly. The first request starts
    // teardown and allocates an epoch; later requests coalesce into it.
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            session_reset_accepted <= 1'b0;
            teardown_active <= 1'b0;
            controller_epoch <= 1'b0;
            reset_request_consumed <= 1'b0;
            reset_accept_count <= 0;
        end else begin
            session_reset_accepted <= 1'b0;
            if (!session_reset_request)
                reset_request_consumed <= 1'b0;
            if (session_reset_request && !reset_request_consumed) begin
                session_reset_accepted <= 1'b1;
                reset_request_consumed <= 1'b1;
                reset_accept_count <= reset_accept_count + 1;
                if (!teardown_active) begin
                    teardown_active <= 1'b1;
                    controller_epoch <= ~controller_epoch;
                end
            end
        end
    end

    task automatic check(input string name, input logic cond);
        if (!cond) begin
            $display("FAIL: %s", name);
            errors++;
        end else begin
            $display("PASS: %s", name);
        end
    endtask

    task automatic avmm_read64(input logic [ADDR_W-1:0] addr, output logic [63:0] data);
        int cycles;
        @(negedge clk);
        avmm_address = addr;
        avmm_read = 1'b1;
        avmm_write = 1'b0;
        avmm_writedata = 64'h0;
        avmm_byteenable = 8'hff;
        cycles = 0;
        @(posedge clk);
        while (avmm_waitrequest) begin
            @(posedge clk);
            cycles++;
            if (cycles > 20) begin
                $display("FAIL: read waitrequest timeout at 0x%0h", addr);
                errors++;
                break;
            end
        end
        @(negedge clk);
        avmm_read = 1'b0;
        cycles = 0;
        @(posedge clk);
        while (!avmm_readdatavalid) begin
            @(posedge clk);
            cycles++;
            if (cycles > 20) begin
                $display("FAIL: readdatavalid timeout at 0x%0h", addr);
                errors++;
                break;
            end
        end
        data = avmm_readdata;
    endtask

    task automatic avmm_write64(input logic [ADDR_W-1:0] addr, input logic [63:0] data);
        int cycles;
        @(negedge clk);
        avmm_address = addr;
        avmm_write = 1'b1;
        avmm_read = 1'b0;
        avmm_writedata = data;
        avmm_byteenable = 8'hff;
        cycles = 0;
        @(posedge clk);
        while (avmm_waitrequest) begin
            @(posedge clk);
            cycles++;
            if (cycles > 20) begin
                $display("FAIL: write waitrequest timeout at 0x%0h", addr);
                errors++;
                break;
            end
        end
        @(negedge clk);
        avmm_write = 1'b0;
    endtask

    task automatic push_stream(input logic [63:0] data);
        int cycles;
        @(negedge clk);
        stream_data = data;
        stream_valid = 1'b1;
        cycles = 0;
        @(posedge clk);
        while (!stream_ready) begin
            @(posedge clk);
            cycles++;
            if (cycles > 20) begin
                $display("FAIL: stream_ready timeout");
                errors++;
                break;
            end
        end
        @(negedge clk);
        stream_valid = 1'b0;
    endtask

    initial begin
        avmm_address = '0;
        avmm_write = 1'b0;
        avmm_read = 1'b0;
        avmm_writedata = '0;
        avmm_byteenable = 8'hff;
        stream_valid = 1'b0;
        stream_data = '0;
        scrub_request = 1'b0;
        scrub_epoch = 1'b0;

        repeat (8) @(posedge clk);
        rst_n = 1'b1;
        repeat (2) @(posedge clk);

        begin
            logic [63:0] rd0;
            logic [63:0] rd1;

            avmm_read64(22'h000, rd0);
            check("reset credits equal FIFO_DEPTH", rd0[31:0] == FIFO_DEPTH);

            avmm_read64(22'h008, rd0);
            check("reset fill is zero", rd0[31:0] == 32'd0);

            avmm_read64(22'h100, rd0);
            avmm_read64(22'h108, rd1);
            check("pattern read at 0x100", rd0 == (PATTERN_BASE ^ 64'h100));
            check("pattern read at 0x108", rd1 == (PATTERN_BASE ^ 64'h108));
        end

        avmm_write64(22'h010, 64'h0);
        push_stream(64'h1111_2222_3333_4444);
        push_stream(64'hAAAA_BBBB_CCCC_DDDD);

        begin
            logic [63:0] rd0;
            logic [63:0] rd1;
            avmm_read64(22'h008, rd0);
            check("fill is two after two pushes", rd0[31:0] == 32'd2);
            avmm_read64(22'h100, rd0);
            avmm_read64(22'h108, rd1);
            check("first FIFO pull", rd0 == 64'h1111_2222_3333_4444);
            check("second FIFO pull", rd1 == 64'hAAAA_BBBB_CCCC_DDDD);
            avmm_read64(22'h008, rd0);
            check("fill returns to zero", rd0[31:0] == 32'd0);
        end

        begin
            logic [63:0] rd0;
            avmm_read64(22'h100, rd0);
            check("empty FIFO read returns zero", rd0 == 64'h0);
            avmm_read64(22'h018, rd0);
            check("empty FIFO read sets underrun", rd0[0] == 1'b1);
            avmm_write64(22'h018, 64'h1);
            avmm_read64(22'h018, rd0);
            check("write-1-clear clears underrun", rd0[0] == 1'b0);
        end

        push_stream(64'h1);
        push_stream(64'h2);
        push_stream(64'h3);
        push_stream(64'h4);
        @(posedge clk);
        check("stream_ready deasserts when full", stream_ready == 1'b0);

        // A held Avalon write is one accepted transaction, not eight reset
        // requests. It also retains the legacy local FIFO-reset behavior.
        // The frontend holds that one request until capture.
        begin
            logic first_epoch;
            int accepts_before;
            accepts_before = reset_accept_count;
            first_epoch = controller_epoch;
            @(negedge clk);
            avmm_address = 22'h020;
            avmm_writedata = 64'h1;
            avmm_byteenable = 8'hff;
            avmm_write = 1'b1;
            repeat (8) @(posedge clk);
            @(negedge clk);
            avmm_write = 1'b0;
            repeat (3) @(posedge clk);
            check("reset restores stream_ready", stream_ready == 1'b1);
            check("reset clears fill", fifo_fill == 32'd0);
            check("reset restores credits", fifo_credits == FIFO_DEPTH);
            check("held SESSION_RESET write accepted once",
                  reset_accept_count == accepts_before + 1);
            check("first SESSION_RESET allocates one controller epoch",
                  controller_epoch != first_epoch);
            check("captured held SESSION_RESET leaves no outstanding request",
                  !session_reset_request);
        end

        // Three distinct transactions while teardown is active are each
        // acknowledged and coalesce into the existing epoch.
        begin
            logic active_epoch;
            int accepts_before;
            active_epoch = controller_epoch;
            accepts_before = reset_accept_count;
            repeat (3) begin
                avmm_write64(22'h020, 64'h1);
                repeat (3) @(posedge clk);
                check("repeated SESSION_RESET request clears after capture",
                      !session_reset_request);
            end
            check("three repeated SESSION_RESET transactions acknowledged",
                  reset_accept_count == accepts_before + 3);
            check("repeated SESSION_RESET transactions do not retoggle epoch",
                  controller_epoch == active_epoch);
        end

        // A second distinct reset at the minimum legal spacing collides with
        // the prior acknowledgement/rearm cycle. It must be backpressured,
        // then accepted after the request is observed low by the boundary.
        begin
            int accepts_before;
            int wait_cycles;
            logic saw_reset_backpressure;
            accepts_before = reset_accept_count;
            saw_reset_backpressure = 1'b0;

            @(negedge clk);
            avmm_address = 22'h020;
            avmm_writedata = 64'h1;
            avmm_byteenable = 8'hff;
            avmm_write = 1'b1;
            @(posedge clk);
            @(negedge clk);
            avmm_write = 1'b0;
            @(posedge clk);

            @(negedge clk);
            avmm_write = 1'b1;
            wait_cycles = 0;
            @(posedge clk);
            while (avmm_waitrequest && wait_cycles < 20) begin
                saw_reset_backpressure = 1'b1;
                @(posedge clk);
                wait_cycles++;
            end
            @(negedge clk);
            avmm_write = 1'b0;
            repeat (5) @(posedge clk);

            check("minimum-spacing SESSION_RESET is backpressured through rearm",
                  saw_reset_backpressure);
            check("minimum-spacing SESSION_RESET transactions both accepted",
                  reset_accept_count == accepts_before + 2);
            check("minimum-spacing SESSION_RESET leaves request clear",
                  !session_reset_request);
        end

        // Preload FIFO RAM plus every pointer/control/error holder.  The
        // scrub acknowledgement must wait for the complete RAM walk.
        avmm_write64(22'h010, 64'h0);
        begin
            logic [63:0] ignored;
            avmm_read64(22'h100, ignored);
        end
        push_stream(64'h1111_1111_1111_1111);
        push_stream(64'h2222_2222_2222_2222);
        push_stream(64'h3333_3333_3333_3333);
        begin
            logic [63:0] ignored;
            avmm_read64(22'h100, ignored);
        end
        @(negedge clk);
        for (int i = 0; i < FIFO_DEPTH; i++)
            dut.fifo_mem[i] = 64'hcafe_0000_0000_0000 ^ 64'(i);
        check("pull-window RAM and metadata are nonzero before scrub",
              dut.fifo_mem[0] != 0 && dut.fifo_mem[1] != 0 &&
              dut.fifo_mem[2] != 0 && dut.fifo_mem[3] != 0 &&
              dut.fifo_wptr != 0 && dut.fifo_rptr != 0 &&
              dut.fifo_count != 0 && !dut.pattern_mode &&
              error_status != 0);

        scrub_epoch = 1'b1;
        repeat (2) @(posedge clk);
        check("withheld pull-window client blocks epoch acknowledgement",
              !scrub_done && scrub_ack_epoch == 0);
        scrub_request = 1'b1;
        begin
            int cycles = 0;
            while (!scrub_done && cycles < FIFO_DEPTH + 8) begin
                @(posedge clk);
                cycles++;
            end
        end
        @(negedge clk);
        check("pull-window acknowledges matching epoch after RAM walk",
              scrub_done && scrub_ack_epoch == 1);
        begin
            logic exact_zero;
            exact_zero = dut.fifo_wptr == 0 && dut.fifo_rptr == 0 &&
                dut.fifo_count == 0 && !dut.pattern_mode &&
                error_status == 0;
            for (int i = 0; i < FIFO_DEPTH; i++)
                exact_zero &= dut.fifo_mem[i] == 0;
            check("pull-window ack follows exact RAM and metadata erasure",
                  exact_zero);
        end
        repeat (3) @(posedge clk);
        check("held pull-window scrub request is idempotent",
              scrub_done && scrub_ack_epoch == 1);

        if (errors == 0) begin
            $display("ALL cxl_gpu_pull_window TESTS PASSED");
            $finish;
        end else begin
            $fatal(1, "%0d cxl_gpu_pull_window TESTS FAILED", errors);
        end
    end

    initial begin
        #200000;
        $fatal(1, "TIMEOUT");
    end
endmodule
