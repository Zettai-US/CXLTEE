// Ordered transfer of Stage-1 IOPMP configuration events into the CXL/HDM
// clock domain.  The source payload is held stable until the destination
// acknowledges it.  Any event presented while the single-entry mailbox is
// occupied raises a sticky overflow; the destination mirrors that error and
// remains fail-closed even if the sys-domain policy later locks.

`timescale 1ns/1ps

module cxltee_iopmp_policy_cdc #(
    parameter int INDEX_WIDTH = 2,
    parameter int SOURCE_COUNT = 16
) (
    input  logic                    src_clk,
    input  logic                    src_rst_n,
    input  logic                    src_cfg_write,
    input  logic [INDEX_WIDTH-1:0]  src_cfg_index,
    input  logic                    src_entry_enable,
    input  logic                    src_allow_read,
    input  logic                    src_allow_write,
    input  logic [63:0]             src_base,
    input  logic [63:0]             src_limit,
    input  logic [SOURCE_COUNT-1:0] src_source_mask,
    input  logic                    src_lock,
    output logic                    src_ready,
    output logic                    src_overflow,

    input  logic                    dst_clk,
    input  logic                    dst_rst_n,
    output logic                    dst_cfg_write,
    output logic [INDEX_WIDTH-1:0]  dst_cfg_index,
    output logic                    dst_entry_enable,
    output logic                    dst_allow_read,
    output logic                    dst_allow_write,
    output logic [63:0]             dst_base,
    output logic [63:0]             dst_limit,
    output logic [SOURCE_COUNT-1:0] dst_source_mask,
    output logic                    dst_lock,
    output logic                    dst_overflow
);
    logic req_toggle_src;
    logic event_lock_hold;
    logic [INDEX_WIDTH-1:0] index_hold;
    logic entry_enable_hold, allow_read_hold, allow_write_hold;
    logic [63:0] base_hold, limit_hold;
    logic [SOURCE_COUNT-1:0] source_mask_hold;

    logic ack_toggle_dst;
    (* ASYNC_REG = "TRUE" *) logic ack_meta_src, ack_sync_src;
    (* ASYNC_REG = "TRUE" *) logic req_meta_dst, req_sync_dst;
    (* ASYNC_REG = "TRUE" *) logic overflow_meta_dst, overflow_sync_dst;
    logic req_seen_dst;

    assign src_ready = req_toggle_src == ack_sync_src;

    always_ff @(posedge src_clk or negedge src_rst_n) begin
        if (!src_rst_n) begin
            ack_meta_src <= 1'b0;
            ack_sync_src <= 1'b0;
        end else begin
            ack_meta_src <= ack_toggle_dst;
            ack_sync_src <= ack_meta_src;
        end
    end

    always_ff @(posedge src_clk or negedge src_rst_n) begin
        if (!src_rst_n) begin
            req_toggle_src <= 1'b0;
            event_lock_hold <= 1'b0;
            index_hold <= '0;
            entry_enable_hold <= 1'b0;
            allow_read_hold <= 1'b0;
            allow_write_hold <= 1'b0;
            base_hold <= '0;
            limit_hold <= '0;
            source_mask_hold <= '0;
            src_overflow <= 1'b0;
        end else begin
            if ((src_cfg_write || src_lock) && !src_ready)
                src_overflow <= 1'b1;
            if ((src_cfg_write || src_lock) && src_ready) begin
                // Lock wins if both are accidentally asserted.
                event_lock_hold <= src_lock;
                index_hold <= src_cfg_index;
                entry_enable_hold <= src_entry_enable;
                allow_read_hold <= src_allow_read;
                allow_write_hold <= src_allow_write;
                base_hold <= src_base;
                limit_hold <= src_limit;
                source_mask_hold <= src_source_mask;
                req_toggle_src <= ~req_toggle_src;
            end
        end
    end

    always_ff @(posedge dst_clk or negedge dst_rst_n) begin
        if (!dst_rst_n) begin
            req_meta_dst <= 1'b0;
            req_sync_dst <= 1'b0;
            overflow_meta_dst <= 1'b0;
            overflow_sync_dst <= 1'b0;
        end else begin
            req_meta_dst <= req_toggle_src;
            req_sync_dst <= req_meta_dst;
            overflow_meta_dst <= src_overflow;
            overflow_sync_dst <= overflow_meta_dst;
        end
    end

    always_ff @(posedge dst_clk or negedge dst_rst_n) begin
        if (!dst_rst_n) begin
            req_seen_dst <= 1'b0;
            ack_toggle_dst <= 1'b0;
            dst_cfg_write <= 1'b0;
            dst_cfg_index <= '0;
            dst_entry_enable <= 1'b0;
            dst_allow_read <= 1'b0;
            dst_allow_write <= 1'b0;
            dst_base <= '0;
            dst_limit <= '0;
            dst_source_mask <= '0;
            dst_lock <= 1'b0;
            dst_overflow <= 1'b0;
        end else begin
            dst_cfg_write <= 1'b0;
            dst_lock <= 1'b0;
            dst_overflow <= overflow_sync_dst;
            if (req_sync_dst != req_seen_dst) begin
                req_seen_dst <= req_sync_dst;
                ack_toggle_dst <= req_sync_dst;
                dst_cfg_index <= index_hold;
                dst_entry_enable <= entry_enable_hold;
                dst_allow_read <= allow_read_hold;
                dst_allow_write <= allow_write_hold;
                dst_base <= base_hold;
                dst_limit <= limit_hold;
                dst_source_mask <= source_mask_hold;
                if (event_lock_hold)
                    dst_lock <= 1'b1;
                else
                    dst_cfg_write <= 1'b1;
            end
        end
    end

`ifndef SYNTHESIS
    assert property (@(posedge src_clk) !src_ready &&
        (src_cfg_write || src_lock) |=> src_overflow);
    assert property (@(posedge dst_clk) dst_cfg_write |-> !dst_lock);
`endif

endmodule
