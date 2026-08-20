`timescale 1ns/1ps

// Authenticated Stage-1 local memory for the near-CXL Rocket security manager.
//
// The contents are embedded in the FPGA configuration image.  Stage 0 enters
// at BASE_ADDR; instruction-cache fills, .data/.bss, and the Stage-1 stack all
// remain on this private Rocket-side AXI slave rather than the CXL/HDM path.
module rv64_stage1_tcm #(
    parameter logic [34:0] BASE_ADDR = 35'h0_8000_1000,
    parameter logic [34:0] END_ADDR  = 35'h0_8002_1000,
    parameter string INIT_FILE = "rv64/stage1.hex"
) (
    input  logic        clk,
    input  logic        rst_n,

    input  logic        s_axi_awvalid,
    output logic        s_axi_awready,
    input  logic [3:0]  s_axi_awid,
    input  logic [34:0] s_axi_awaddr,
    input  logic [7:0]  s_axi_awlen,
    input  logic [2:0]  s_axi_awsize,
    input  logic [1:0]  s_axi_awburst,

    input  logic        s_axi_wvalid,
    output logic        s_axi_wready,
    input  logic [63:0] s_axi_wdata,
    input  logic [7:0]  s_axi_wstrb,
    input  logic        s_axi_wlast,

    output logic        s_axi_bvalid,
    input  logic        s_axi_bready,
    output logic [3:0]  s_axi_bid,
    output logic [1:0]  s_axi_bresp,

    input  logic        s_axi_arvalid,
    output logic        s_axi_arready,
    input  logic [3:0]  s_axi_arid,
    input  logic [34:0] s_axi_araddr,
    input  logic [7:0]  s_axi_arlen,
    input  logic [2:0]  s_axi_arsize,
    input  logic [1:0]  s_axi_arburst,

    output logic        s_axi_rvalid,
    input  logic        s_axi_rready,
    output logic [3:0]  s_axi_rid,
    output logic [63:0] s_axi_rdata,
    output logic [1:0]  s_axi_rresp,
    output logic        s_axi_rlast,

    // The parent decoder uses these to hold W/B and R routing after the
    // address-channel handshake has completed.
    output logic        write_selected,
    output logic        read_selected
);
    localparam int unsigned WORD_COUNT = 16384;
    localparam int unsigned INDEX_WIDTH = $clog2(WORD_COUNT);

    logic        ram_write_enable;
    logic        ram_read_enable;
    logic [INDEX_WIDTH-1:0] ram_read_address;
    logic [63:0] ram_read_data;

    logic        write_active;
    logic [3:0]  write_id;
    logic [34:0] write_addr;
    logic [7:0]  write_remaining;
    logic [1:0]  write_burst;
    logic        write_error;

    logic [34:0] read_addr;
    logic [7:0]  read_remaining;
    logic [1:0]  read_burst;
    logic        read_error;

    wire write_addr_valid = (write_addr >= BASE_ADDR) &&
                            (write_addr < END_ADDR);
    /* verilator lint_off UNUSEDSIGNAL */
    function automatic logic [INDEX_WIDTH-1:0] word_index(
        input logic [34:0] address
    );
        logic [34:0] offset;
        begin
            offset = address - BASE_ADDR;
            word_index = offset[INDEX_WIDTH+2:3];
        end
    endfunction
    /* verilator lint_on UNUSEDSIGNAL */

    wire [INDEX_WIDTH-1:0] write_index = word_index(write_addr);

    wire ar_beat_valid = (s_axi_arsize == 3'd3) &&
                         (s_axi_arburst != 2'b10) &&
                         (s_axi_arburst != 2'b11) &&
                         (s_axi_araddr >= BASE_ADDR) &&
                         (s_axi_araddr < END_ADDR) &&
                         (s_axi_araddr[2:0] == 3'b000);
    wire [34:0] next_read_address = (read_burst == 2'b01) ?
                                    read_addr + 35'd8 : read_addr;
    wire next_read_valid = !read_error &&
                           (next_read_address >= BASE_ADDR) &&
                           (next_read_address < END_ADDR);

    assign ram_write_enable = s_axi_wvalid && s_axi_wready &&
                              !write_error && write_addr_valid;
    assign ram_read_enable = (s_axi_arvalid && s_axi_arready &&
                              ar_beat_valid) ||
                             (s_axi_rvalid && s_axi_rready &&
                              (read_remaining != 0) && next_read_valid);
    assign ram_read_address = (s_axi_arvalid && s_axi_arready) ?
                              word_index(s_axi_araddr) :
                              word_index(next_read_address);

    rv64_m20k_ram #(
        .WORD_COUNT(WORD_COUNT),
        .ADDR_WIDTH(INDEX_WIDTH),
        .INIT_FILE(INIT_FILE)
    ) u_memory (
        .clk(clk),
        .write_enable(ram_write_enable),
        .write_address(write_index),
        .write_data(s_axi_wdata),
        .write_strobe(s_axi_wstrb),
        .read_enable(ram_read_enable),
        .read_address(ram_read_address),
        .read_data(ram_read_data)
    );

    initial begin
        if ((END_ADDR - BASE_ADDR) != 35'd131072)
            $error("Stage-1 TCM must remain exactly 128 KiB");
    end

    assign s_axi_awready = rst_n && !write_active && !s_axi_bvalid;
    assign s_axi_wready = rst_n && write_active;
    assign write_selected = write_active || s_axi_bvalid;

    assign s_axi_arready = rst_n && !s_axi_rvalid;
    assign read_selected = s_axi_rvalid;
    always_comb s_axi_rdata = read_error ? 64'h0 : ram_read_data;

    always_ff @(posedge clk or negedge rst_n) begin
        logic [34:0] next_read_addr;
        logic        write_beat_error;

        if (!rst_n) begin
            write_active <= 1'b0;
            write_id <= '0;
            write_addr <= BASE_ADDR;
            write_remaining <= '0;
            write_burst <= 2'b01;
            write_error <= 1'b0;
            s_axi_bvalid <= 1'b0;
            s_axi_bid <= '0;
            s_axi_bresp <= 2'b00;

            read_addr <= BASE_ADDR;
            read_remaining <= '0;
            read_burst <= 2'b01;
            read_error <= 1'b0;
            s_axi_rvalid <= 1'b0;
            s_axi_rid <= '0;
            s_axi_rresp <= 2'b00;
            s_axi_rlast <= 1'b0;
        end else begin
            if (s_axi_bvalid && s_axi_bready)
                s_axi_bvalid <= 1'b0;

            if (s_axi_awvalid && s_axi_awready) begin
                write_active <= 1'b1;
                write_id <= s_axi_awid;
                write_addr <= s_axi_awaddr;
                write_remaining <= s_axi_awlen;
                write_burst <= s_axi_awburst;
                write_error <= (s_axi_awsize != 3'd3) ||
                               (s_axi_awburst == 2'b10) ||
                               (s_axi_awburst == 2'b11) ||
                               (s_axi_awaddr < BASE_ADDR) ||
                               (s_axi_awaddr >= END_ADDR) ||
                               (s_axi_awaddr[2:0] != 3'b000);
            end

            if (s_axi_wvalid && s_axi_wready) begin
                write_beat_error = write_error || !write_addr_valid ||
                                   ((write_remaining == 0) != s_axi_wlast);

                if (s_axi_wlast || (write_remaining == 0)) begin
                    write_active <= 1'b0;
                    s_axi_bvalid <= 1'b1;
                    s_axi_bid <= write_id;
                    s_axi_bresp <= write_beat_error ? 2'b10 : 2'b00;
                end else begin
                    write_remaining <= write_remaining - 1'b1;
                    if (write_burst == 2'b01)
                        write_addr <= write_addr + 35'd8;
                    write_error <= write_beat_error;
                end
            end

            if (s_axi_arvalid && s_axi_arready) begin
                read_addr <= s_axi_araddr;
                read_remaining <= s_axi_arlen;
                read_burst <= s_axi_arburst;
                read_error <= (s_axi_arsize != 3'd3) ||
                              (s_axi_arburst == 2'b10) ||
                              (s_axi_arburst == 2'b11) ||
                              (s_axi_araddr < BASE_ADDR) ||
                              (s_axi_araddr >= END_ADDR) ||
                              (s_axi_araddr[2:0] != 3'b000);
                s_axi_rvalid <= 1'b1;
                s_axi_rid <= s_axi_arid;
                s_axi_rresp <= ar_beat_valid ? 2'b00 : 2'b10;
                s_axi_rlast <= (s_axi_arlen == 0);
            end else if (s_axi_rvalid && s_axi_rready) begin
                if (read_remaining == 0) begin
                    s_axi_rvalid <= 1'b0;
                    s_axi_rlast <= 1'b0;
                end else begin
                    next_read_addr = next_read_address;
                    read_addr <= next_read_addr;
                    read_remaining <= read_remaining - 1'b1;
                    s_axi_rresp <= next_read_valid ? 2'b00 : 2'b10;
                    s_axi_rlast <= (read_remaining == 1);
                end
            end
        end
    end
endmodule
