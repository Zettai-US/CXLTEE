`timescale 1ns/1ps

// Private Rocket-side RAM used for the verified runtime image and its mutable
// workspace.  The parent decoder must intercept the complete address window,
// so no transaction for this RAM can reach CXL/HDM.
//
// For executable instances, instruction reads are denied until exec_enable and
// writes become irreversibly locked (until reset) once execution is enabled.
// Non-executable instances remain data-RW and reject every instruction fetch.
module rv64_secure_local_ram #(
    parameter logic [34:0] BASE_ADDR = 35'h0_8004_0000,
    parameter logic [34:0] END_ADDR  = 35'h0_8008_0000,
    parameter logic        EXECUTABLE = 1'b1,
    parameter logic        LOCK_WRITES_ON_EXEC = 1'b1,
    parameter logic        READ_ONLY = 1'b0,
    parameter string       INIT_FILE = "UNUSED"
) (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        exec_enable,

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
    /* verilator lint_off UNUSEDSIGNAL */
    input  logic [2:0]  s_axi_arprot,
    /* verilator lint_on UNUSEDSIGNAL */

    output logic        s_axi_rvalid,
    input  logic        s_axi_rready,
    output logic [3:0]  s_axi_rid,
    output logic [63:0] s_axi_rdata,
    output logic [1:0]  s_axi_rresp,
    output logic        s_axi_rlast,

    output logic        write_selected,
    output logic        read_selected,

    input  logic        scrub_request,
    input  logic        scrub_epoch,
    input  logic        firmware_quiesced,
    input  logic        local_reset_active,
    output logic        scrub_busy,
    output logic        scrub_done,
    output logic        scrub_done_epoch,
    input  logic        reload_unlock_request,
    input  logic        reload_unlock_epoch,
    input  logic        current_reset_epoch,
    output logic        reload_unlocked,
    output logic        write_lock_active
);
    localparam int unsigned WORD_COUNT = int'((END_ADDR - BASE_ADDR) >> 3);
    localparam int unsigned INDEX_WIDTH = $clog2(WORD_COUNT);

    logic        ram_write_enable;
    logic        ram_read_enable;
    logic [INDEX_WIDTH-1:0] ram_read_address;
    logic [63:0] ram_read_data;
    logic [INDEX_WIDTH-1:0] ram_write_address;
    logic [63:0] ram_write_data;
    logic [7:0] ram_write_strobe;
    logic [INDEX_WIDTH-1:0] scrub_index;
    logic scrub_flush_pending;

    logic        write_active;
    logic [3:0]  write_id;
    logic [34:0] write_addr;
    logic [7:0]  write_remaining;
    logic [1:0]  write_burst;
    logic        write_error;
    logic        write_locked;

    logic [34:0] read_addr;
    logic [7:0]  read_remaining;
    logic [1:0]  read_burst;
    logic        read_error;
    logic        read_instruction;

    wire writes_permitted = !READ_ONLY && (!LOCK_WRITES_ON_EXEC ||
                            (!exec_enable &&
                             (!write_locked || reload_unlocked)));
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

    function automatic logic read_permission(
        input logic instruction,
        input logic exec_allowed
    );
        begin
            read_permission = !instruction || (EXECUTABLE && exec_allowed);
        end
    endfunction

    wire [INDEX_WIDTH-1:0] write_index = word_index(write_addr);

    wire ar_beat_valid = (s_axi_arsize == 3'd3) &&
                         (s_axi_arburst != 2'b10) &&
                         (s_axi_arburst != 2'b11) &&
                         (s_axi_araddr >= BASE_ADDR) &&
                         (s_axi_araddr < END_ADDR) &&
                         (s_axi_araddr[2:0] == 3'b000) &&
                         read_permission(s_axi_arprot[2], exec_enable);
    wire [34:0] next_read_address = (read_burst == 2'b01) ?
                                    read_addr + 35'd8 : read_addr;
    wire next_read_valid = !read_error &&
                           (next_read_address >= BASE_ADDR) &&
                           (next_read_address < END_ADDR) &&
                           read_permission(read_instruction, exec_enable);

    assign ram_write_enable = !READ_ONLY && (scrub_busy ||
                              (s_axi_wvalid && s_axi_wready &&
                               !write_error && writes_permitted &&
                               write_addr_valid));
    assign ram_write_address = scrub_busy ? scrub_index : write_index;
    assign ram_write_data = scrub_busy ? 64'b0 : s_axi_wdata;
    assign ram_write_strobe = scrub_busy ? 8'hff : s_axi_wstrb;
    assign ram_read_enable = scrub_flush_pending ||
                             (s_axi_arvalid && s_axi_arready &&
                              ar_beat_valid) ||
                             (s_axi_rvalid && s_axi_rready &&
                              (read_remaining != 0) && next_read_valid);
    assign ram_read_address = scrub_flush_pending ? '0 :
                              (s_axi_arvalid && s_axi_arready) ?
                              word_index(s_axi_araddr) :
                              word_index(next_read_address);

    rv64_m20k_ram #(
        .WORD_COUNT(WORD_COUNT),
        .ADDR_WIDTH(INDEX_WIDTH),
        .INIT_FILE(INIT_FILE)
    ) u_memory (
        .clk(clk),
        .write_enable(ram_write_enable),
        .write_address(ram_write_address),
        .write_data(ram_write_data),
        .write_strobe(ram_write_strobe),
        .read_enable(ram_read_enable),
        .read_address(ram_read_address),
        .read_data(ram_read_data)
    );

    initial begin
        if (END_ADDR <= BASE_ADDR)
            $error("secure local RAM has an empty or reversed address range");
        if ((END_ADDR - BASE_ADDR) % 8 != 0)
            $error("secure local RAM size must be a multiple of 8 bytes");
        if ((WORD_COUNT & (WORD_COUNT - 1)) != 0)
            $error("secure local RAM word count must be a power of two");
        if (READ_ONLY && (EXECUTABLE || LOCK_WRITES_ON_EXEC || INIT_FILE == "UNUSED"))
            $error("boot ROM must be initialized, permanently read-only and NX");
        if (LOCK_WRITES_ON_EXEC && !EXECUTABLE)
            $error("a permanently NX RAM must not use execution write-locking");
    end


    assign s_axi_awready = rst_n && !scrub_request && !scrub_busy &&
                           !write_active && !s_axi_bvalid;
    assign s_axi_wready = rst_n && !scrub_request && !scrub_busy &&
                          write_active;
    assign write_selected = write_active || s_axi_bvalid;

    assign s_axi_arready = rst_n && !scrub_request && !scrub_busy &&
                           !s_axi_rvalid;
    assign read_selected = s_axi_rvalid;
    always_comb s_axi_rdata = read_error ? 64'h0 : ram_read_data;
    assign write_lock_active = LOCK_WRITES_ON_EXEC && write_locked;

    always_ff @(posedge clk or negedge rst_n) begin
        logic [34:0] next_read_addr;
        logic        write_beat_error;
        logic        read_beat_valid;

        if (!rst_n) begin
            write_active <= 1'b0;
            write_id <= '0;
            write_addr <= BASE_ADDR;
            write_remaining <= '0;
            write_burst <= 2'b01;
            write_error <= 1'b0;
            write_locked <= 1'b0;
            s_axi_bvalid <= 1'b0;
            s_axi_bid <= '0;
            s_axi_bresp <= 2'b00;

            read_addr <= BASE_ADDR;
            read_remaining <= '0;
            read_burst <= 2'b01;
            read_error <= 1'b0;
            read_instruction <= 1'b0;
            s_axi_rvalid <= 1'b0;
            s_axi_rid <= '0;
            s_axi_rresp <= 2'b00;
            s_axi_rlast <= 1'b0;
            scrub_busy <= 1'b0;
            scrub_done <= 1'b0;
            scrub_done_epoch <= 1'b0;
            scrub_index <= '0;
            scrub_flush_pending <= 1'b0;
            reload_unlocked <= 1'b0;
        end else begin
            if (LOCK_WRITES_ON_EXEC && exec_enable) begin
                write_locked <= 1'b1;
                reload_unlocked <= 1'b0;
            end else if (LOCK_WRITES_ON_EXEC && reload_unlock_request &&
                         local_reset_active &&
                         (reload_unlock_epoch == current_reset_epoch)) begin
                write_locked <= 1'b0;
                reload_unlocked <= 1'b1;
            end else if (LOCK_WRITES_ON_EXEC && !reload_unlock_request &&
                         reload_unlocked) begin
                write_locked <= 1'b1;
                reload_unlocked <= 1'b0;
            end

            if (!scrub_request)
                scrub_done <= 1'b0;

            if (!READ_ONLY && !scrub_busy && !scrub_flush_pending && !scrub_done &&
                scrub_request && firmware_quiesced && local_reset_active) begin
                scrub_busy <= 1'b1;
                scrub_index <= '0;
                scrub_done_epoch <= scrub_epoch;
            end else if (scrub_busy) begin
                if (scrub_index == INDEX_WIDTH'(WORD_COUNT - 1)) begin
                    scrub_busy <= 1'b0;
                    scrub_flush_pending <= 1'b1;
                end else begin
                    scrub_index <= scrub_index + 1'b1;
                end
            end else if (scrub_flush_pending) begin
                scrub_flush_pending <= 1'b0;
                scrub_done <= 1'b1;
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
                read_instruction <= 1'b0;
                s_axi_rvalid <= 1'b0;
                s_axi_rid <= '0;
                s_axi_rresp <= 2'b00;
                s_axi_rlast <= 1'b0;
            end

            if (scrub_busy || scrub_flush_pending) begin
                write_active <= 1'b0;
                s_axi_bvalid <= 1'b0;
                s_axi_rvalid <= 1'b0;
            end else begin

            if (s_axi_bvalid && s_axi_bready)
                s_axi_bvalid <= 1'b0;

            if (s_axi_awvalid && s_axi_awready) begin
                write_active <= 1'b1;
                write_id <= s_axi_awid;
                write_addr <= s_axi_awaddr;
                write_remaining <= s_axi_awlen;
                write_burst <= s_axi_awburst;
                write_error <= !writes_permitted ||
                               (s_axi_awsize != 3'd3) ||
                               (s_axi_awburst == 2'b10) ||
                               (s_axi_awburst == 2'b11) ||
                               (s_axi_awaddr < BASE_ADDR) ||
                               (s_axi_awaddr >= END_ADDR) ||
                               (s_axi_awaddr[2:0] != 3'b000);
            end

            if (s_axi_wvalid && s_axi_wready) begin
                write_beat_error = write_error || !writes_permitted ||
                                   !write_addr_valid ||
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
                read_beat_valid = (s_axi_arsize == 3'd3) &&
                                  (s_axi_arburst != 2'b10) &&
                                  (s_axi_arburst != 2'b11) &&
                                  (s_axi_araddr >= BASE_ADDR) &&
                                  (s_axi_araddr < END_ADDR) &&
                                  (s_axi_araddr[2:0] == 3'b000) &&
                                  read_permission(s_axi_arprot[2], exec_enable);
                read_addr <= s_axi_araddr;
                read_remaining <= s_axi_arlen;
                read_burst <= s_axi_arburst;
                read_error <= !read_beat_valid;
                read_instruction <= s_axi_arprot[2];
                s_axi_rvalid <= 1'b1;
                s_axi_rid <= s_axi_arid;
                s_axi_rresp <= read_beat_valid ? 2'b00 : 2'b10;
                s_axi_rlast <= (s_axi_arlen == 0);
            end else if (s_axi_rvalid && s_axi_rready) begin
                if (read_remaining == 0) begin
                    s_axi_rvalid <= 1'b0;
                    s_axi_rlast <= 1'b0;
                end else begin
                    next_read_addr = next_read_address;
                    read_beat_valid = !read_error &&
                                      (next_read_addr >= BASE_ADDR) &&
                                      (next_read_addr < END_ADDR) &&
                                      read_permission(read_instruction,
                                                      exec_enable);
                    read_addr <= next_read_addr;
                    read_remaining <= read_remaining - 1'b1;
                    s_axi_rresp <= read_beat_valid ? 2'b00 : 2'b10;
                    s_axi_rlast <= (read_remaining == 1);
                    if (!read_beat_valid)
                        read_error <= 1'b1;
                end
            end
            end
        end
    end
endmodule
