`timescale 1ns/1ps

// One-write/one-read-port 64-bit memory used by the private Rocket firmware
// regions.  Keeping the synchronous memory in this leaf, together with the
// M20K ramstyle constraint, prevents large firmware images from silently
// degrading into flip-flops when byte writes are combined with AXI control.
module rv64_m20k_ram #(
    parameter int unsigned WORD_COUNT = 8192,
    parameter int unsigned ADDR_WIDTH = $clog2(WORD_COUNT),
    parameter string INIT_FILE = "UNUSED"
) (
    input  logic                  clk,
    input  logic                  write_enable,
    input  logic [ADDR_WIDTH-1:0] write_address,
    input  logic [63:0]           write_data,
    input  logic [7:0]            write_strobe,
    input  logic                  read_enable,
    input  logic [ADDR_WIDTH-1:0] read_address,
    output logic [63:0]           read_data
);
    initial begin
        if (WORD_COUNT < 2 || (WORD_COUNT & (WORD_COUNT - 1)) != 0)
            $error("private M20K word count must be a power of two");
        if (ADDR_WIDTH != $clog2(WORD_COUNT))
            $error("private M20K address width does not match word count");
    end

    (* ramstyle = "M20K" *) logic [63:0] memory [0:WORD_COUNT-1];

    initial begin
        if (INIT_FILE != "" && INIT_FILE != "UNUSED")
            $readmemh(INIT_FILE, memory);
    end

    always_ff @(posedge clk) begin
        if (write_enable) begin
            for (int unsigned byte_index = 0; byte_index < 8;
                 byte_index++) begin
                if (write_strobe[byte_index])
                    memory[write_address][byte_index * 8 +: 8] <=
                        write_data[byte_index * 8 +: 8];
            end
        end
        if (read_enable)
            read_data <= memory[read_address];
    end
endmodule
