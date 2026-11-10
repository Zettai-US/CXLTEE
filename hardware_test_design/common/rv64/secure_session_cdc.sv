// Atomic secure-session transfer from the RISC-V/sys clock domain into the
// CXL HDM clock domain.
//
// This is a multi-cycle-path (MCP) CDC: the source latches the complete
// session snapshot before toggling req_toggle_src, then keeps that snapshot
// stable until a destination acknowledgment returns.  The destination sees
// the toggle only after two synchronizer stages, captures all payload fields
// together, and acknowledges that capture. Revoke uses the same ordered
// handshake and zeroizes every destination field.

`timescale 1ns/1ps

module secure_session_cdc (
    input  logic         src_clk,
    input  logic         src_rst_n,
    input  logic         src_commit,
    input  logic         src_revoke,
    output logic         src_ready,
    output logic         src_accepted,
    input  logic [63:0]  session_id_src,
    input  logic [31:0]  epoch_src,
    input  logic         direction_src,
    input  logic [15:0]  stream_id_src,
    input  logic [63:0]  initial_sequence_src,
    input  logic [255:0] k1_key_src,
    input  logic [255:0] k2_key_src,
    input  logic         src_flush_active,
    input  logic         src_flush_epoch,
    output logic         src_flush_done,
    output logic         src_flush_ack_epoch,

    input  logic         dst_clk,
    input  logic         dst_rst_n,
    input  logic         dst_flush_active,
    input  logic         dst_flush_epoch,
    output logic         dst_flush_done,
    output logic         dst_flush_ack_epoch,
    output logic         session_valid_dst,
    output logic         session_update_dst,
    output logic         session_revoke_dst,
    output logic [63:0]  session_id_dst,
    output logic [31:0]  epoch_dst,
    output logic         direction_dst,
    output logic [15:0]  stream_id_dst,
    output logic [63:0]  initial_sequence_dst,
    output logic [255:0] k1_key_dst,
    output logic [255:0] k2_key_dst
);

    logic req_toggle_src;
    logic revoke_hold;
    logic [63:0] session_id_hold;
    logic [31:0] epoch_hold;
    logic direction_hold;
    logic [15:0] stream_id_hold;
    logic [63:0] initial_sequence_hold;
    logic [255:0] k1_key_hold;
    logic [255:0] k2_key_hold;

    logic ack_toggle_dst;
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
    logic ack_meta_src, ack_sync_src;

    wire src_flush_needed = src_flush_active ||
                            (src_flush_epoch != src_flush_ack_epoch);
    wire dst_flush_needed = dst_flush_active ||
                            (dst_flush_epoch != dst_flush_ack_epoch);

    assign src_flush_done = (src_flush_ack_epoch == src_flush_epoch);
    assign dst_flush_done = (dst_flush_ack_epoch == dst_flush_epoch);
    assign src_ready = (req_toggle_src == ack_sync_src) &&
                       !src_flush_needed;

    always_ff @(posedge src_clk or negedge src_rst_n) begin
        if (!src_rst_n) begin
            ack_meta_src <= 1'b0;
            ack_sync_src <= 1'b0;
        end else if (src_flush_needed) begin
            ack_meta_src <= src_flush_epoch;
            ack_sync_src <= src_flush_epoch;
        end else begin
            ack_meta_src <= ack_toggle_dst;
            ack_sync_src <= ack_meta_src;
        end
    end

    always_ff @(posedge src_clk or negedge src_rst_n) begin
        if (!src_rst_n) begin
            req_toggle_src <= 1'b0;
            revoke_hold <= 1'b0;
            session_id_hold <= '0;
            epoch_hold <= '0;
            direction_hold <= 1'b0;
            stream_id_hold <= '0;
            initial_sequence_hold <= '0;
            k1_key_hold <= '0;
            k2_key_hold <= '0;
            src_accepted <= 1'b0;
            src_flush_ack_epoch <= 1'b0;
        end else begin
            src_accepted <= 1'b0;

            if (src_flush_needed) begin
                req_toggle_src <= src_flush_epoch;
                revoke_hold <= 1'b0;
                session_id_hold <= '0;
                epoch_hold <= '0;
                direction_hold <= 1'b0;
                stream_id_hold <= '0;
                initial_sequence_hold <= '0;
                k1_key_hold <= '0;
                k2_key_hold <= '0;
                src_flush_ack_epoch <= src_flush_epoch;
            end else begin
                // Once the acknowledgment is visible, retained source-side
                // key copies are no longer needed and are scrubbed while idle.
                if (src_ready && !src_commit && !src_revoke) begin
                    revoke_hold <= 1'b0;
                    session_id_hold <= '0;
                    epoch_hold <= '0;
                    direction_hold <= 1'b0;
                    stream_id_hold <= '0;
                    initial_sequence_hold <= '0;
                    k1_key_hold <= '0;
                    k2_key_hold <= '0;
                end

                if (src_ready && (src_commit || src_revoke)) begin
                    // Revoke wins if software accidentally presents both.
                    revoke_hold <= src_revoke;
                    if (!src_revoke) begin
                        session_id_hold <= session_id_src;
                        epoch_hold <= epoch_src;
                        direction_hold <= direction_src;
                        stream_id_hold <= stream_id_src;
                        initial_sequence_hold <= initial_sequence_src;
                        k1_key_hold <= k1_key_src;
                        k2_key_hold <= k2_key_src;
                    end else begin
                        session_id_hold <= '0;
                        epoch_hold <= '0;
                        direction_hold <= 1'b0;
                        stream_id_hold <= '0;
                        initial_sequence_hold <= '0;
                        k1_key_hold <= '0;
                        k2_key_hold <= '0;
                    end
                    req_toggle_src <= ~req_toggle_src;
                    src_accepted <= 1'b1;
                end
            end
        end
    end

    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
    logic req_meta_dst, req_sync_dst;
    logic req_seen_dst;

    always_ff @(posedge dst_clk or negedge dst_rst_n) begin
        if (!dst_rst_n) begin
            req_meta_dst <= 1'b0;
            req_sync_dst <= 1'b0;
        end else if (dst_flush_needed) begin
            req_meta_dst <= dst_flush_epoch;
            req_sync_dst <= dst_flush_epoch;
        end else begin
            req_meta_dst <= req_toggle_src;
            req_sync_dst <= req_meta_dst;
        end
    end

    always_ff @(posedge dst_clk or negedge dst_rst_n) begin
        if (!dst_rst_n) begin
            req_seen_dst <= 1'b0;
            ack_toggle_dst <= 1'b0;
            session_valid_dst <= 1'b0;
            session_update_dst <= 1'b0;
            session_revoke_dst <= 1'b0;
            session_id_dst <= '0;
            epoch_dst <= '0;
            direction_dst <= 1'b0;
            stream_id_dst <= '0;
            initial_sequence_dst <= '0;
            k1_key_dst <= '0;
            k2_key_dst <= '0;
            dst_flush_ack_epoch <= 1'b0;
        end else begin
            session_update_dst <= 1'b0;
            session_revoke_dst <= 1'b0;

            if (dst_flush_needed) begin
                req_seen_dst <= dst_flush_epoch;
                ack_toggle_dst <= dst_flush_epoch;
                session_valid_dst <= 1'b0;
                session_id_dst <= '0;
                epoch_dst <= '0;
                direction_dst <= 1'b0;
                stream_id_dst <= '0;
                initial_sequence_dst <= '0;
                k1_key_dst <= '0;
                k2_key_dst <= '0;
                dst_flush_ack_epoch <= dst_flush_epoch;
            end else if (req_sync_dst != req_seen_dst) begin
                req_seen_dst <= req_sync_dst;
                ack_toggle_dst <= req_sync_dst;
                if (revoke_hold) begin
                    session_valid_dst <= 1'b0;
                    session_revoke_dst <= 1'b1;
                    session_id_dst <= '0;
                    epoch_dst <= '0;
                    direction_dst <= 1'b0;
                    stream_id_dst <= '0;
                    initial_sequence_dst <= '0;
                    k1_key_dst <= '0;
                    k2_key_dst <= '0;
                end else begin
                    session_valid_dst <= 1'b1;
                    session_update_dst <= 1'b1;
                    session_id_dst <= session_id_hold;
                    epoch_dst <= epoch_hold;
                    direction_dst <= direction_hold;
                    stream_id_dst <= stream_id_hold;
                    initial_sequence_dst <= initial_sequence_hold;
                    k1_key_dst <= k1_key_hold;
                    k2_key_dst <= k2_key_hold;
                end
            end
        end
    end

endmodule
