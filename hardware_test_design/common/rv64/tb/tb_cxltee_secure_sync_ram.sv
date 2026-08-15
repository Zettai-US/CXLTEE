`timescale 1ns/1ps

module tb_cxltee_secure_sync_ram;
    localparam int WIDTH = 72;
    localparam int DEPTH = 16;
    localparam int ADDR_W = $clog2(DEPTH);

    logic clk = 1'b0;
    logic wr_en = 1'b0;
    logic [ADDR_W-1:0] wr_addr = '0;
    logic [WIDTH-1:0] wr_data = '0;
    logic rd_en = 1'b0;
    logic [ADDR_W-1:0] rd_addr = '0;
    logic [WIDTH-1:0] rd_data;

    always #5 clk <= ~clk;

    cxltee_secure_sync_ram #(
        .WIDTH(WIDTH),
        .DEPTH(DEPTH)
    ) dut (
        .clk,
        .wr_en,
        .wr_addr,
        .wr_data,
        .rd_en,
        .rd_addr,
        .rd_data
    );

    function automatic logic [WIDTH-1:0] pattern(
        input logic [ADDR_W-1:0] addr
    );
        pattern = {8'hA5, 60'b0, addr};
    endfunction

    task automatic write_word(
        input logic [ADDR_W-1:0] addr,
        input logic [WIDTH-1:0] data
    );
        begin
            @(negedge clk);
            wr_en = 1'b1;
            wr_addr = addr;
            wr_data = data;
            @(posedge clk);
            @(negedge clk);
            wr_en = 1'b0;
        end
    endtask

    task automatic read_and_expect(
        input logic [ADDR_W-1:0] addr,
        input logic [WIDTH-1:0] expected
    );
        logic [WIDTH-1:0] held_data;
        begin
            @(negedge clk);
            held_data = rd_data;
            rd_en = 1'b1;
            rd_addr = addr;
            #1;
            if (rd_data !== held_data)
                $fatal(1, "read data changed before rising edge");
            @(posedge clk);
            #1;
            if (rd_data !== expected)
                $fatal(1, "address %0d read %018h expected %018h",
                       addr, rd_data, expected);
            @(negedge clk);
            rd_en = 1'b0;
        end
    endtask

    initial begin
        logic [WIDTH-1:0] held_data;

        // Give the clock a stable starting edge before driving transactions.
        repeat (2) @(posedge clk);

        // Distinct contents at all addresses prove that entries are independent.
        for (int unsigned addr = 0; addr < DEPTH; addr++)
            write_word(addr[ADDR_W-1:0], pattern(addr[ADDR_W-1:0]));

        // Seed rd_data, then prove a new request cannot change it early.
        read_and_expect(4'd0, pattern(0));
        @(negedge clk);
        held_data = rd_data;
        rd_en = 1'b1;
        rd_addr = 4'd1;
        #1;
        if (rd_data !== held_data)
            $fatal(1, "synchronous read changed before rising edge");
        @(posedge clk);
        #1;
        if (rd_data !== pattern(1))
            $fatal(1, "synchronous read did not update after rising edge");
        @(negedge clk);
        rd_en = 1'b0;

        // With rd_en low, changing rd_addr must not update the held output.
        held_data = rd_data;
        for (int unsigned addr = 2; addr < 5; addr++) begin
            @(negedge clk);
            rd_addr = addr[ADDR_W-1:0];
            @(posedge clk);
            #1;
            if (rd_data !== held_data)
                $fatal(1,
                       "read data changed while rd_en was low at address %0d",
                       addr);
        end

        for (int unsigned addr = 0; addr < DEPTH; addr++)
            read_and_expect(addr[ADDR_W-1:0],
                            pattern(addr[ADDR_W-1:0]));

        // Read and write may proceed together when their addresses differ.
        @(negedge clk);
        held_data = rd_data;
        wr_en = 1'b1;
        wr_addr = 4'd12;
        wr_data = 72'h3C_FEDC_BA98_7654_3210;
        rd_en = 1'b1;
        rd_addr = 4'd3;
        #1;
        if (rd_data !== held_data)
            $fatal(1, "simultaneous read changed before rising edge");
        @(posedge clk);
        #1;
        if (rd_data !== pattern(3))
            $fatal(1, "simultaneous read returned wrong address");
        @(negedge clk);
        wr_en = 1'b0;
        rd_en = 1'b0;
        read_and_expect(4'd12, 72'h3C_FEDC_BA98_7654_3210);

        $display("ALL secure synchronous RAM TESTS PASSED");
        $finish;
    end
endmodule
