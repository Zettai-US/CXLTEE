// cxl_gpu_pull_window.sv — CXL.io BAR read aperture for GPU-pull smoke tests
// and the no-DDR post-crypto stream.
//
// The module is intentionally Avalon-MM width local: the R-Tile CXL.io path is
// 64-bit AVMM. It is not the high-bandwidth final datapath by itself; it is the
// first verifiable read aperture and the control/status shell around the
// no-spill stream.

`timescale 1ns/1ps

module cxl_gpu_pull_window #(
    parameter int ADDR_W = 22,
    parameter int FIFO_DEPTH = 64,
    parameter logic [63:0] PATTERN_BASE = 64'hC0DE_7801_0000_0000,
    parameter logic RESET_PATTERN_MODE = 1'b1
) (
    input  logic              clk,
    input  logic              rst_n,

    input  logic [ADDR_W-1:0] avmm_address,
    input  logic              avmm_write,
    input  logic              avmm_read,
    input  logic [63:0]       avmm_writedata,
    input  logic [7:0]        avmm_byteenable,
    output logic              avmm_waitrequest,
    output logic [63:0]       avmm_readdata,
    output logic              avmm_readdatavalid,

    input  logic              stream_valid,
    output logic              stream_ready,
    input  logic [63:0]       stream_data,

    output logic [31:0]       fifo_credits,
    output logic [31:0]       fifo_fill,
    output logic [7:0]        error_status,

    output logic              session_reset_request,
    input  logic              session_reset_accepted,

    input  logic              scrub_request,
    input  logic              scrub_epoch,
    output logic              scrub_done,
    output logic              scrub_ack_epoch
);
    localparam int PTR_W = (FIFO_DEPTH <= 1) ? 1 : $clog2(FIFO_DEPTH);
    localparam int COUNT_W = $clog2(FIFO_DEPTH + 1);

    localparam logic [ADDR_W-1:0] REG_CREDITS = {{(ADDR_W-1){1'b0}}, 1'b0};
    localparam logic [ADDR_W-1:0] REG_FILL    = {{(ADDR_W-4){1'b0}}, 4'h8};
    localparam logic [ADDR_W-1:0] REG_CONTROL = {{(ADDR_W-5){1'b0}}, 5'h10};
    localparam logic [ADDR_W-1:0] REG_ERROR   = {{(ADDR_W-5){1'b0}}, 5'h18};
    localparam logic [ADDR_W-1:0] REG_RESET   = {{(ADDR_W-6){1'b0}}, 6'h20};
    localparam logic [ADDR_W-1:0] PULL_BASE   = {{(ADDR_W-9){1'b0}}, 9'h100};

    logic [63:0] fifo_mem [0:FIFO_DEPTH-1];
    logic [PTR_W-1:0] fifo_wptr;
    logic [PTR_W-1:0] fifo_rptr;
    logic [COUNT_W-1:0] fifo_count;
    logic pattern_mode;
    logic avmm_write_in_progress;
    logic fifo_scrub_active;
    logic [PTR_W-1:0] fifo_scrub_index;
    wire scrub_pending = scrub_epoch != scrub_ack_epoch;

    wire fifo_empty = (fifo_count == '0);
    wire fifo_full  = (fifo_count == FIFO_DEPTH[COUNT_W-1:0]);
    wire stream_push = stream_valid && stream_ready;
    wire pull_read = avmm_read && (avmm_address >= PULL_BASE);
    wire fifo_pull = pull_read && !pattern_mode && !fifo_empty;
    wire reset_write_selected = avmm_write && (avmm_address == REG_RESET);
    wire avmm_write_accept = avmm_write && !avmm_waitrequest;
    wire soft_reset = avmm_write_accept && (avmm_address == REG_RESET) &&
                      avmm_byteenable[0] && avmm_writedata[0];

    assign avmm_waitrequest = avmm_write &&
                              (avmm_write_in_progress ||
                               (reset_write_selected && session_reset_request) ||
                               (scrub_pending && !reset_write_selected));
    assign stream_ready = !fifo_full && !scrub_pending &&
                          !scrub_request && !fifo_scrub_active;
    assign fifo_fill = {{(32-COUNT_W){1'b0}}, fifo_count};
    assign fifo_credits = FIFO_DEPTH[31:0] - fifo_fill;

    function automatic logic [PTR_W-1:0] ptr_inc(input logic [PTR_W-1:0] ptr);
        if (ptr == FIFO_DEPTH[PTR_W-1:0] - {{(PTR_W-1){1'b0}}, 1'b1})
            return '0;
        return ptr + {{(PTR_W-1){1'b0}}, 1'b1};
    endfunction

    function automatic logic [63:0] pattern_data(input logic [ADDR_W-1:0] addr);
        return PATTERN_BASE ^ {{(64-ADDR_W){1'b0}}, addr};
    endfunction

    function automatic logic [63:0] status_read(input logic [ADDR_W-1:0] addr);
        if (addr == REG_CREDITS) return {32'h0, fifo_credits};
        if (addr == REG_FILL)    return {32'h0, fifo_fill};
        if (addr == REG_CONTROL) return {63'h0, pattern_mode};
        if (addr == REG_ERROR)   return {56'h0, error_status};
        if (addr == REG_RESET)   return 64'h0;
        return 64'h0;
    endfunction

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            fifo_wptr <= '0;
            fifo_rptr <= '0;
            fifo_count <= '0;
            pattern_mode <= RESET_PATTERN_MODE;
            error_status <= 8'h0;
            avmm_readdata <= 64'h0;
            avmm_readdatavalid <= 1'b0;
            avmm_write_in_progress <= 1'b0;
            session_reset_request <= 1'b0;
            fifo_scrub_active <= 1'b0;
            fifo_scrub_index <= '0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else begin
            avmm_readdatavalid <= avmm_read;

            if (!avmm_write)
                avmm_write_in_progress <= 1'b0;
            else if (avmm_write_accept)
                avmm_write_in_progress <= 1'b1;

            if (session_reset_accepted)
                session_reset_request <= 1'b0;
            if (soft_reset)
                session_reset_request <= 1'b1;

            if (scrub_pending) begin
                scrub_done <= 1'b0;
                avmm_readdata <= 64'h0;
                fifo_wptr <= '0;
                fifo_rptr <= '0;
                fifo_count <= '0;
                pattern_mode <= 1'b0;
                error_status <= 8'h0;
                if (scrub_request && !fifo_scrub_active) begin
                    fifo_scrub_active <= 1'b1;
                    fifo_scrub_index <= '0;
                end
                if (fifo_scrub_active) begin
                    fifo_mem[fifo_scrub_index] <= 64'h0;
                    if (fifo_scrub_index == FIFO_DEPTH[PTR_W-1:0] - 1'b1) begin
                        fifo_scrub_active <= 1'b0;
                        fifo_scrub_index <= '0;
                        scrub_ack_epoch <= scrub_epoch;
                        scrub_done <= 1'b1;
                    end else begin
                        fifo_scrub_index <= ptr_inc(fifo_scrub_index);
                    end
                end
            end else if (scrub_request) begin
                // Hold the already acknowledged epoch in an exact clean state.
                fifo_wptr <= '0;
                fifo_rptr <= '0;
                fifo_count <= '0;
                pattern_mode <= 1'b0;
                error_status <= 8'h0;
                avmm_readdata <= 64'h0;
            end else begin
            if (avmm_read) begin
                if (avmm_address >= PULL_BASE) begin
                    if (pattern_mode) begin
                        avmm_readdata <= pattern_data(avmm_address);
                    end else if (!fifo_empty) begin
                        avmm_readdata <= fifo_mem[fifo_rptr];
                    end else begin
                        avmm_readdata <= 64'h0;
                        error_status[0] <= 1'b1;
                    end
                end else begin
                    avmm_readdata <= status_read(avmm_address);
                end
            end

            if (avmm_write_accept) begin
                if (avmm_address == REG_CONTROL && avmm_byteenable[0]) begin
                    pattern_mode <= avmm_writedata[0];
                end

                if (avmm_address == REG_ERROR) begin
                    error_status <= error_status & ~avmm_writedata[7:0];
                end

                if (soft_reset) begin
                    fifo_wptr <= '0;
                    fifo_rptr <= '0;
                    fifo_count <= '0;
                    error_status <= 8'h0;
                end
            end

            if (!soft_reset) begin
                if (stream_push) begin
                    fifo_mem[fifo_wptr] <= stream_data;
                    fifo_wptr <= ptr_inc(fifo_wptr);
                end

                if (fifo_pull) begin
                    fifo_rptr <= ptr_inc(fifo_rptr);
                end

                unique case ({stream_push, fifo_pull})
                    2'b10: fifo_count <= fifo_count + {{(COUNT_W-1){1'b0}}, 1'b1};
                    2'b01: fifo_count <= fifo_count - {{(COUNT_W-1){1'b0}}, 1'b1};
                    default: fifo_count <= fifo_count;
                endcase
            end
            end
        end
    end

`ifndef SYNTHESIS
    // Reset selects RESET_PATTERN_MODE. A held request clears that mode on
    // the first active edge. Async reset also invalidates sampled history.
    logic scrub_checker_active;
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) scrub_checker_active <= 1'b0;
        else scrub_checker_active <= 1'b1;
    end
    assert property (@(posedge clk) disable iff (!rst_n)
        scrub_checker_active && scrub_done &&
        scrub_ack_epoch == scrub_epoch && scrub_request |->
        fifo_wptr == 0 && fifo_rptr == 0 && fifo_count == 0 &&
        !pattern_mode && error_status == 0 && !fifo_scrub_active);
`endif
endmodule
