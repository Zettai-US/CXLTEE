// Observational CXL teardown status crossing into the PF1 register clock.
// The complete status bundle is held until acknowledgement and is published
// atomically. Updates arriving while a transfer is blocked coalesce to the
// newest snapshot; this module has no teardown-control or scrub-ack outputs.

`timescale 1ns/1ps

module cxltee_teardown_status_cdc (
    input  logic        src_clk,
    input  logic        src_rst_n,
    input  logic        src_status_update,
    input  logic        src_active,
    input  logic        src_clean,
    input  logic        src_fault,
    input  logic [1:0]  src_fault_phase,
    input  logic        src_epoch,
    input  logic [5:0]  src_cause,
    input  logic [63:0] src_count,
    input  logic [63:0] src_last_cycles,
    output logic        src_busy,

    input  logic        dst_clk,
    input  logic        dst_rst_n,
    input  logic        dst_ready,
    output logic        dst_status_update,
    output logic        dst_active,
    output logic        dst_clean,
    output logic        dst_fault,
    output logic [1:0]  dst_fault_phase,
    output logic        dst_epoch,
    output logic [5:0]  dst_cause,
    output logic [63:0] dst_count,
    output logic [63:0] dst_last_cycles
);
    localparam int STATUS_W = 140;
    localparam logic [STATUS_W-1:0] CLEAN_STATUS = {
        1'b0, 1'b1, 1'b0, 2'b00, 1'b0, 6'b0, 64'b0, 64'b0
    };

    wire [STATUS_W-1:0] src_bundle = {
        src_active, src_clean, src_fault, src_fault_phase, src_epoch,
        src_cause, src_count, src_last_cycles
    };

    logic [STATUS_W-1:0] status_hold_src;
    logic [STATUS_W-1:0] status_pending_src;
    logic pending_valid_src;
    logic req_toggle_src;
    logic ack_toggle_dst;

    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
    logic ack_meta_src, ack_sync_src;
    // The mailbox transport belongs to the PF1 reset epoch. A CXL/source
    // reset cancels queued source updates, but cannot erase or retoggle a
    // payload that the still-running destination might be about to sample.
    // PF1 reset initializes both sides of the transport; release into the
    // source clock is synchronized. Visible PF1 reset behavior is unchanged.
    wire src_transport_rst_n;
    reset_sync u_src_transport_reset (
        .clk(src_clk), .rst_n_async(dst_rst_n),
        .rst_n_sync(src_transport_rst_n)
    );
    wire src_inflight = (req_toggle_src != ack_sync_src);
    assign src_busy = !src_transport_rst_n || src_inflight || pending_valid_src;

    always_ff @(posedge src_clk or negedge src_transport_rst_n) begin
        if (!src_transport_rst_n) begin
            ack_meta_src <= 1'b0;
            ack_sync_src <= 1'b0;
        end else begin
            ack_meta_src <= ack_toggle_dst;
            ack_sync_src <= ack_meta_src;
        end
    end

    // Only the destination reset may reset the toggle/held transport state.
    // During source reset the payload stays stable until its acknowledgement.
    always_ff @(posedge src_clk or negedge src_transport_rst_n) begin
        if (!src_transport_rst_n) begin
            status_hold_src <= CLEAN_STATUS;
            req_toggle_src <= 1'b0;
        end else if (src_rst_n && !src_inflight) begin
            if (pending_valid_src || src_status_update) begin
                status_hold_src <= src_status_update ? src_bundle : status_pending_src;
                req_toggle_src <= ~req_toggle_src;
            end else begin
                status_hold_src <= CLEAN_STATUS;
            end
        end
    end

    // Queued updates retain the original source-reset lifetime. While the
    // PF1 transport is reset or busy, source events coalesce to the newest
    // snapshot and are delivered after the transport can launch again.
    always_ff @(posedge src_clk or negedge src_rst_n) begin
        if (!src_rst_n) begin
            status_pending_src <= CLEAN_STATUS;
            pending_valid_src <= 1'b0;
        end else if (!src_transport_rst_n || src_inflight) begin
            if (src_status_update) begin
                status_pending_src <= src_bundle;
                pending_valid_src <= 1'b1;
            end
        end else if (pending_valid_src) begin
            status_pending_src <= CLEAN_STATUS;
            pending_valid_src <= 1'b0;
        end
    end

    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
    logic req_meta_dst, req_sync_dst;
    logic req_seen_dst;
    logic [STATUS_W-1:0] status_published_dst;

    always_ff @(posedge dst_clk or negedge dst_rst_n) begin
        if (!dst_rst_n) begin
            req_meta_dst <= 1'b0;
            req_sync_dst <= 1'b0;
        end else begin
            req_meta_dst <= req_toggle_src;
            req_sync_dst <= req_meta_dst;
        end
    end

    always_ff @(posedge dst_clk or negedge dst_rst_n) begin
        if (!dst_rst_n) begin
            req_seen_dst <= 1'b0;
            ack_toggle_dst <= 1'b0;
            status_published_dst <= CLEAN_STATUS;
            dst_status_update <= 1'b0;
        end else begin
            dst_status_update <= 1'b0;
            if ((req_sync_dst != req_seen_dst) && dst_ready) begin
                status_published_dst <= status_hold_src;
                req_seen_dst <= req_sync_dst;
                ack_toggle_dst <= req_sync_dst;
                dst_status_update <= 1'b1;
            end
        end
    end

    always_comb begin
        {dst_active, dst_clean, dst_fault, dst_fault_phase, dst_epoch,
         dst_cause, dst_count, dst_last_cycles} = status_published_dst;
    end
endmodule
