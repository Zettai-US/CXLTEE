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

        avmm_write64(22'h020, 64'h1);
        @(posedge clk);
        check("reset restores stream_ready", stream_ready == 1'b1);
        check("reset clears fill", fifo_fill == 32'd0);
        check("reset restores credits", fifo_credits == FIFO_DEPTH);

        if (errors == 0) begin
            $display("ALL cxl_gpu_pull_window TESTS PASSED");
        end else begin
            $display("%0d cxl_gpu_pull_window TESTS FAILED", errors);
        end
        $finish;
    end

    initial begin
        #200000;
        $display("TIMEOUT");
        $finish;
    end
endmodule
