// Complete K1-to-K2 secure record translation pipeline with explicit session
// lifecycle control. A session update aborts and scrubs any old record before
// loading the new atomic CDC snapshot; revoke leaves the datapath fail-closed.

`timescale 1ns/1ps

module hdm_secure_record_translator #(
    parameter int MAX_RECORD_BYTES = 4096,
    parameter bit GPU_NATIVE_OUTPUT = 1'b0
) (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         clear_error,
    input  logic         keys_valid,
    input  logic [255:0] k1_key,
    input  logic [255:0] k2_key,
    input  logic         session_valid,
    input  logic         session_update,
    input  logic         session_revoke,
    output logic         session_ready,
    output logic         lifecycle_cleanup_done,
    input  logic [63:0]  session_id,
    input  logic [31:0]  epoch,
    input  logic         direction,
    input  logic [15:0]  stream_id,
    input  logic [63:0]  initial_sequence,
    // Trusted control-plane reservation. Nonce uniqueness across sessions and
    // resets belongs to the owner; storage epoch/sequence is never a GPU nonce.
    input  logic         native_context_valid,
    output logic         native_context_ready,
    input  logic [95:0]  native_nonce,
    input  logic [31:0]  native_context_generation,
    input  logic [31:0]  native_key_generation,
    input  logic [63:0]  native_reservation_id,
    input  logic [15:0]  native_context_length,
    input  logic         in_valid,
    output logic         in_ready,
    input  logic [63:0]  in_data,
    output logic         out_valid,
    input  logic         out_ready,
    output logic [63:0]  out_data,
    output logic         record_done,
    output logic         record_rejected,
    output logic         fatal_error,
    output logic [23:0]  error_status
);
    logic rst_n_local;

    reset_sync u_rst_sync_local (
        .clk        (clk),
        .rst_n_async(rst_n),
        .rst_n_sync (rst_n_local)
    );


    typedef enum logic [2:0] {
        LC_REVOKED,
        LC_ZEROIZE,
        LC_REKEY,
        LC_CONFIGURE,
        LC_ACTIVE
    } lifecycle_state_t;

    lifecycle_state_t lifecycle_state;

    logic [255:0] active_k1_key, active_k2_key;
    logic [63:0]  active_session_id;
    logic [31:0]  active_epoch;
    logic         active_direction;
    logic [15:0]  active_stream_id;
    logic [63:0]  active_initial_sequence;

    logic engine_zeroize;
    logic engine_keys_valid;
    logic session_config_valid;
    logic decrypt_session_ready;
    logic decrypt_zeroize_done;
    logic encrypt_zeroize_done;

    logic plain_valid, plain_ready, plain_last;
    logic [63:0] plain_data;
    logic plain_stage_valid, plain_stage_last;
    logic [63:0] plain_stage_data;
    logic plain_spill_valid, plain_spill_last;
    logic [63:0] plain_spill_data;
    logic record_accepted;
    logic record_rejected_raw;
    logic fatal_error_raw;
    logic [511:0] verified_aad;
    logic [95:0] verified_nonce;
    logic [15:0] verified_length;
    logic [15:0] decrypt_errors;
    logic decrypt_in_ready;
    logic encrypt_record_ready;
    logic encrypt_record_pending;
    logic encrypt_data_ready;
    logic encrypt_out_valid;
    logic [63:0] encrypt_out_data;
    logic encrypt_record_done;
    logic [7:0] encrypt_errors;
    logic record_in_flight;
    logic lifecycle_abort_error;
    logic revoke_cleanup_observed;

    logic native_context_held, native_reservation_seen, native_input_authenticated;
    logic native_source_complete;
    logic [15:0] native_source_words, native_source_total_words;
    // A context admits exactly one complete K1 v1 frame. Close immediately
    // after its final tag input handshake, before the delayed K1 verdict can
    // leave the parser ready to prefetch another header. Header W4 supplies
    // the byte length; authenticated short frames still reach native rejection.
    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            native_source_complete <= 1'b0;
            native_source_words <= '0;
            native_source_total_words <= 16'd522;
        end else if (lifecycle_event_raw ||
                     (native_context_valid && native_context_ready)) begin
            native_source_complete <= 1'b0;
            native_source_words <= '0;
            native_source_total_words <= 16'd522;
        end else if (GPU_NATIVE_OUTPUT && in_valid && in_ready) begin
            native_source_words <= native_source_words + 16'd1;
            if (native_source_words == 16'd4)
                native_source_total_words <= (in_data[15:0] >> 3) + 16'd10;
            if (native_source_words + 16'd1 == native_source_total_words)
                native_source_complete <= 1'b1;
        end
    end
    logic [95:0] native_nonce_latched;
    logic [31:0] active_native_generation;
    logic [63:0] native_last_reservation;
    logic native_context_rejected, native_context_error;
    wire native_length_fault = GPU_NATIVE_OUTPUT && record_accepted && verified_length != 16'd4096;
    wire native_ingress_open = !GPU_NATIVE_OUTPUT || (native_context_held && !native_source_complete && !native_input_authenticated);
    wire native_context_legal = native_context_length == 16'd4096 &&
        native_context_generation == active_native_generation &&
        (!native_reservation_seen || native_reservation_id > native_last_reservation);
    assign native_context_ready = GPU_NATIVE_OUTPUT && session_ready &&
        !native_context_held && !record_in_flight && !encrypt_record_pending &&
        encrypt_record_ready && !encrypt_out_valid && !fatal_error_raw;

    // Every presented reservation ID is burned, including bad length or
    // generation. A stale/replayed ID is rejected without lowering the floor.
    // Invalid contexts pulse record_rejected, set error_status[22], and leave
    // ingress closed; a subsequent valid, greater reservation can recover.
    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            native_context_held <= 1'b0;
            native_input_authenticated <= 1'b0;
            native_nonce_latched <= '0;
            active_native_generation <= '0;
            native_last_reservation <= '0;
            native_reservation_seen <= 1'b0;
            native_context_rejected <= 1'b0;
            native_context_error <= 1'b0;
        end else begin
            native_context_rejected <= 1'b0;
            if (clear_error) native_context_error <= 1'b0;
            if (native_length_fault) native_context_error <= 1'b1;
            if (lifecycle_event_raw) begin
                native_context_held <= 1'b0;
                native_input_authenticated <= 1'b0;
                native_nonce_latched <= '0;
                native_last_reservation <= '0;
                native_reservation_seen <= 1'b0;
                active_native_generation <= snapshot_usable && session_update ? native_key_generation : '0;
            end else if (native_context_valid && native_context_ready) begin
                if (!native_reservation_seen || native_reservation_id > native_last_reservation)
                    native_last_reservation <= native_reservation_id;
                native_reservation_seen <= 1'b1;
                if (native_context_legal) begin
                    native_context_held <= 1'b1;
                    native_input_authenticated <= 1'b0;
                    native_nonce_latched <= native_nonce;
                end else begin
                    native_context_rejected <= 1'b1;
                    native_context_error <= 1'b1;
                end
            end else if (record_rejected_raw || encrypt_record_done || fatal_error_raw) begin
                native_context_held <= 1'b0;
                native_input_authenticated <= 1'b0;
                native_nonce_latched <= '0;
            end else if (record_accepted) begin
                native_input_authenticated <= 1'b1;
            end
        end
    end

    wire lifecycle_event_raw = session_update || session_revoke || native_length_fault ||
                               !session_valid || !keys_valid;
    wire snapshot_usable = session_valid && keys_valid;

    // Event signals gate the external stream in the same cycle. The child
    // zeroize inputs then synchronously erase all buffered and expanded state.
    assign engine_zeroize = lifecycle_state == LC_REVOKED ||
                            lifecycle_state == LC_ZEROIZE;
    assign engine_keys_valid = snapshot_usable &&
                               (lifecycle_state == LC_REKEY ||
                                lifecycle_state == LC_CONFIGURE ||
                                lifecycle_state == LC_ACTIVE);
    assign session_config_valid = lifecycle_state == LC_CONFIGURE &&
                                  decrypt_session_ready;

    // LC_ACTIVE is reached only after both key schedules are ready and the
    // authenticated-record gate has consumed the session configuration.
    // Keep this lifecycle status asserted while a record is busy; per-record
    // flow control belongs exclusively to in_ready/out_valid.
    assign session_ready = lifecycle_state == LC_ACTIVE && snapshot_usable &&
                           !lifecycle_event_raw;
    // A revoked session never advertises session_ready.  Export a separate
    // completion only after both children have observed zeroize busy and then
    // completed, so an upstream lifecycle owner can retire the revoke without
    // confusing cleanup completion with session activation.
    assign lifecycle_cleanup_done = lifecycle_state == LC_REVOKED &&
                                    revoke_cleanup_observed &&
                                    decrypt_zeroize_done &&
                                    encrypt_zeroize_done && !plain_stage_valid &&
                                    !plain_spill_valid;
    assign in_ready = session_ready && native_ingress_open && decrypt_in_ready;
    assign out_valid = session_ready && encrypt_out_valid;
    assign out_data = out_valid ? encrypt_out_data : 64'h0;
    assign record_done = session_ready && encrypt_record_done;
    assign record_rejected = native_length_fault ||
        (session_ready && (record_rejected_raw || native_context_rejected));
    assign fatal_error = fatal_error_raw || native_length_fault;
    assign plain_ready = session_ready && !plain_spill_valid;
    assign error_status = {
        encrypt_errors | {lifecycle_abort_error, native_context_error, 6'h00}, decrypt_errors
    };

    // Isolate authenticated release (including its last-word check) from
    // the encrypt engine. The spill slot absorbs downstream backpressure
    // without a combinational ready path, retaining one-word/cycle streaming.
    // Both slots contain private plaintext and are erased on revoke/reset.
    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            plain_stage_valid <= 1'b0;
            plain_stage_last <= 1'b0;
            plain_stage_data <= '0;
            plain_spill_valid <= 1'b0;
            plain_spill_last <= 1'b0;
            plain_spill_data <= '0;
        end else if (!session_ready || engine_zeroize) begin
            plain_stage_valid <= 1'b0;
            plain_stage_last <= 1'b0;
            plain_stage_data <= '0;
            plain_spill_valid <= 1'b0;
            plain_spill_last <= 1'b0;
            plain_spill_data <= '0;
        end else if (plain_valid && plain_ready) begin
            if (!plain_stage_valid || encrypt_data_ready) begin
                plain_stage_valid <= 1'b1;
                plain_stage_last <= plain_last;
                plain_stage_data <= plain_data;
            end else begin
                plain_spill_valid <= 1'b1;
                plain_spill_last <= plain_last;
                plain_spill_data <= plain_data;
            end
        end else if (plain_stage_valid && encrypt_data_ready) begin
            plain_stage_valid <= plain_spill_valid;
            plain_stage_last <= plain_spill_last;
            plain_stage_data <= plain_spill_data;
            plain_spill_valid <= 1'b0;
            plain_spill_last <= 1'b0;
            plain_spill_data <= '0;
        end
    end

    // record_accepted is a pulse, while the K2 engine uses ready/valid. Hold
    // the event and stall plaintext release until the metadata handshake has
    // completed, so relative key-expansion latency cannot lose a record.
    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            encrypt_record_pending <= 1'b0;
        end else if (engine_zeroize) begin
            encrypt_record_pending <= 1'b0;
        end else begin
            if (record_accepted)
                encrypt_record_pending <= 1'b1;
            if (encrypt_record_pending && encrypt_record_ready)
                encrypt_record_pending <= 1'b0;
        end
    end

    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            lifecycle_state <= LC_REVOKED;
            revoke_cleanup_observed <= 1'b0;
            active_session_id <= '0;
            active_epoch <= '0;
            active_direction <= 1'b0;
            active_stream_id <= '0;
            active_initial_sequence <= '0;
            record_in_flight <= 1'b0;
            lifecycle_abort_error <= 1'b0;
        end else begin
            // A revoke may upgrade an update whose child zeroize is already
            // in flight.  Preserve the observed-busy evidence across the
            // LC_ZEROIZE -> LC_REVOKED transition so completion belongs to
            // the same continuous cleanup operation.
            if (lifecycle_state != LC_REVOKED &&
                lifecycle_state != LC_ZEROIZE)
                revoke_cleanup_observed <= 1'b0;
            else if (!decrypt_zeroize_done || !encrypt_zeroize_done)
                revoke_cleanup_observed <= 1'b1;

            if (clear_error)
                lifecycle_abort_error <= 1'b0;

            // Revoke wins if the CDC ever presents both lifecycle pulses.
            if (session_revoke || native_length_fault || !snapshot_usable) begin
                lifecycle_state <= LC_REVOKED;
                active_k1_key <= '0;
                active_k2_key <= '0;
                active_session_id <= '0;
                active_epoch <= '0;
                active_direction <= 1'b0;
                active_stream_id <= '0;
                active_initial_sequence <= '0;
                record_in_flight <= 1'b0;
            end else if (session_update) begin
                if (lifecycle_state == LC_ACTIVE &&
                    (record_in_flight || encrypt_record_pending ||
                     encrypt_out_valid))
                    lifecycle_abort_error <= 1'b1;
                active_k1_key <= k1_key;
                active_k2_key <= k2_key;
                active_session_id <= session_id;
                active_epoch <= epoch;
                active_direction <= direction;
                active_stream_id <= stream_id;
                active_initial_sequence <= initial_sequence;
                record_in_flight <= 1'b0;
                lifecycle_state <= LC_ZEROIZE;
            end else begin
                case (lifecycle_state)
                    LC_REVOKED: lifecycle_state <= LC_REVOKED;
                    LC_ZEROIZE: begin
                        if (decrypt_zeroize_done && encrypt_zeroize_done)
                            lifecycle_state <= LC_REKEY;
                    end
                    LC_REKEY: begin
                        if (decrypt_session_ready && encrypt_record_ready)
                            lifecycle_state <= LC_CONFIGURE;
                    end
                    LC_CONFIGURE: begin
                        if (decrypt_session_ready)
                            lifecycle_state <= LC_ACTIVE;
                    end
                    LC_ACTIVE: begin
                        if (in_valid && in_ready)
                            record_in_flight <= 1'b1;
                        if (encrypt_record_done || record_rejected_raw)
                            record_in_flight <= 1'b0;
                    end
                    default: lifecycle_state <= LC_REVOKED;
                endcase
            end
        end
    end

    hdm_authenticated_decrypt #(
        .MAX_RECORD_BYTES(MAX_RECORD_BYTES)
    ) u_decrypt (
        .clk(clk), .rst_n(rst_n_local), .zeroize(engine_zeroize),
        .zeroize_done(decrypt_zeroize_done),
        .clear_error(clear_error),
        .keys_valid(engine_keys_valid), .k1_key(active_k1_key),
        .session_valid(session_config_valid),
        .session_ready(decrypt_session_ready),
        .session_id(active_session_id), .epoch(active_epoch),
        .direction(active_direction), .stream_id(active_stream_id),
        .initial_sequence(active_initial_sequence),
        .in_valid(in_valid && session_ready && native_ingress_open), .in_ready(decrypt_in_ready),
        .in_data(in_data),
        .out_valid(plain_valid), .out_ready(plain_ready),
        .out_data(plain_data), .out_last(plain_last),
        .record_accepted(record_accepted),
        .record_rejected(record_rejected_raw),
        .verified_record_aad(verified_aad),
        .verified_record_nonce(verified_nonce),
        .verified_record_length(verified_length),
        .fatal_error(fatal_error_raw), .error_status(decrypt_errors)
    );

    hdm_record_encrypt #(
        .GPU_NATIVE_OUTPUT(GPU_NATIVE_OUTPUT),
        .MAX_RECORD_BYTES(MAX_RECORD_BYTES)
    ) u_encrypt (
        .clk(clk), .rst_n(rst_n_local), .zeroize(engine_zeroize),
        .zeroize_done(encrypt_zeroize_done),
        .clear_error(clear_error),
        .keys_valid(engine_keys_valid), .k2_key(active_k2_key),
        .record_valid(encrypt_record_pending),
        .record_ready(encrypt_record_ready),
        .record_aad(verified_aad),
        .record_nonce(GPU_NATIVE_OUTPUT ? native_nonce_latched : verified_nonce),
        .record_length(verified_length),
        .data_valid(plain_stage_valid && session_ready),
        .data_ready(encrypt_data_ready),
        .data(plain_stage_data), .data_last(plain_stage_last),
        .out_valid(encrypt_out_valid),
        .out_ready(out_ready && session_ready),
        .out_data(encrypt_out_data),
        .record_done(encrypt_record_done), .error_status(encrypt_errors)
    );

`ifndef SYNTHESIS
    assert property (@(posedge clk) !session_ready |-> !in_ready && !out_valid);
    assert property (@(posedge clk) (session_update || session_revoke) |=>
        !session_ready && !in_ready && !out_valid);
`endif

endmodule
