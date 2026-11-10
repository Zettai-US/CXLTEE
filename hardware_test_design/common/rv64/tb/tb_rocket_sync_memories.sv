`timescale 1ns/1ps

// The scoreboard models the original generated memory contract, including
// output changes on a write to the last-read address and masked writes.
module rocket_memory_case #(
    parameter integer KIND = 0, WIDTH = 64, ADDR_WIDTH = 13,
    parameter integer DEPTH = 1 << ADDR_WIDTH
) (output reg done = 0);
    reg clk = 0, en = 0, wmode = 0, wmask = 0;
    reg [ADDR_WIDTH-1:0] addr = 0;
    reg [WIDTH-1:0] wdata = 0;
    wire [WIDTH-1:0] rdata;
    reg [WIDTH-1:0] model [0:DEPTH-1];
    integer held_address = 0;
    reg valid = 0;
    reg [63:0] rng = 64'hcafe_2345_1234_6789 + KIND;
    integer checks = 0;

    generate
        if (KIND == 0) begin
            split_cc_banks_0_ext dut (.RW0_clk(clk), .RW0_addr(addr),
                .RW0_en(en), .RW0_wmode(wmode), .RW0_wdata(wdata), .RW0_rdata(rdata));
        end else if (KIND == 1) begin
            split_cc_dir_ext dut (.RW0_clk(clk), .RW0_addr(addr), .RW0_en(en),
                .RW0_wmode(wmode), .RW0_wmask(wmask), .RW0_wdata(wdata), .RW0_rdata(rdata));
        end else if (KIND == 2) begin
            split_mem_ext dut (.RW0_clk(clk), .RW0_addr(addr), .RW0_en(en),
                .RW0_wmode(wmode), .RW0_wmask(wmask), .RW0_wdata(wdata), .RW0_rdata(rdata));
        end else if (KIND == 3) begin
            split_rockettile_dcache_data_arrays_0_ext dut (.RW0_clk(clk), .RW0_addr(addr),
                .RW0_en(en), .RW0_wmode(wmode), .RW0_wmask(wmask), .RW0_wdata(wdata), .RW0_rdata(rdata));
        end else if (KIND == 4) begin
            split_rockettile_dcache_tag_array_ext dut (.RW0_clk(clk), .RW0_addr(addr),
                .RW0_en(en), .RW0_wmode(wmode), .RW0_wmask(wmask), .RW0_wdata(wdata), .RW0_rdata(rdata));
        end else if (KIND == 5) begin
            split_rockettile_icache_data_arrays_0_ext dut (.RW0_clk(clk), .RW0_addr(addr),
                .RW0_en(en), .RW0_wmode(wmode), .RW0_wmask(wmask), .RW0_wdata(wdata), .RW0_rdata(rdata));
        end else begin
            split_rockettile_icache_tag_array_ext dut (.RW0_clk(clk), .RW0_addr(addr),
                .RW0_en(en), .RW0_wmode(wmode), .RW0_wmask(wmask), .RW0_wdata(wdata), .RW0_rdata(rdata));
        end
    endgenerate

    task check_output;
        if (valid) begin
            if (rdata !== model[held_address])
                $fatal(1, "memory kind=%0d check=%0d address=%0d got=%h expected=%h",
                    KIND, checks, held_address, rdata, model[held_address]);
            checks = checks + 1;
        end
    endtask

    task cycle(input bit e, input bit w, input bit mask,
               input integer address, input reg [63:0] data);
        en = e; wmode = w; wmask = mask;
        addr = ADDR_WIDTH'(address); wdata = WIDTH'(data);
        #4;
        check_output(); // Changing inputs must not create a combinational read.
        if (e && w && (KIND == 0 || mask)) model[addr] = wdata;
        if (e && !w) begin held_address = int'(addr); valid = 1; end
        clk = 1;
        #1;
        check_output(); // The response must be present after this edge.
        #5; clk = 0;
    endtask

    initial begin
        // Initialize through the public write port, never by reaching into RAM.
        for (integer i = 0; i < DEPTH; i = i + 1)
            cycle(1, 1, 1, i, 64'(i) ^ 64'h1234_89ab_dead_beef);
        cycle(1, 0, 0, 0, 0);
        cycle(1, 0, 0, DEPTH-1, 0);
        cycle(0, 0, 0, 1, 0);
        cycle(0, 1, 1, DEPTH-1, '1);
        cycle(1, 1, 1, DEPTH-1, 64'hba98_7654_3210_abcd);
        cycle(1, 1, 0, DEPTH-1, '1);
        cycle(1, 1, 1, 1, 64'hba98_7654_3210_abcd);
        cycle(0, 0, 0, 1, 0);
        cycle(1, 0, 0, 1, 0);
        for (integer i = 0; i < 4096; i = i + 1) begin
            rng = rng ^ (rng << 13);
            rng = rng ^ (rng >> 7);
            rng = rng ^ (rng << 17);
            cycle(rng[0], rng[1], rng[2],
                (i % 4 == 0) ? held_address : int'(rng[31:16] % DEPTH), rng);
        end
        // Full readback catches corrupted masked lanes and unrelated addresses.
        for (integer i = 0; i < DEPTH; i = i + 1) cycle(1, 0, 0, i, 0);
        $display("PASS: memory kind=%0d width=%0d depth=%0d checks=%0d", KIND, WIDTH, DEPTH, checks);
        done = 1;
    end
endmodule

module tb_rocket_sync_memories;
    wire [6:0] done;
    rocket_memory_case #(0, 64, 13) banks(done[0]);
    rocket_memory_case #(1, 23, 10) directory(done[1]);
    rocket_memory_case #(2, 8, 13) scratchpad(done[2]);
    rocket_memory_case #(3, 8, 8) dcache_data(done[3]);
    rocket_memory_case #(4, 25, 6) dcache_tags(done[4]);
    rocket_memory_case #(5, 32, 8) icache_data(done[5]);
    rocket_memory_case #(6, 24, 6) icache_tags(done[6]);
    initial begin
        wait (&done);
        $display("PASS: all seven Rocket memory shapes preserve cycle behavior");
        $finish;
    end
    initial begin #1000000; $fatal(1, "memory regression timed out"); end
endmodule
