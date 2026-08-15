// Authenticated-record release gate for the CXL secure stream.
//
// This block sits after a streaming AEAD decryptor.  It accepts the plaintext
// candidate while the decryptor computes the record tag, buffers the complete
// record, and exposes the record downstream only after auth_pass is asserted.
// Failed or malformed records are scrubbed and never produce an output beat.
//
// The v1 nonce contract is deterministic:
//
//     nonce = epoch || sequence
//
// Together with strictly increasing sequence numbers, this prevents nonce
// reuse within a configured session.  The AEAD engine must include the
// session, epoch, direction, stream, sequence, and length fields in its AAD.

`timescale 1ns/1ps

module hdm_authenticated_record #(
    parameter int DATA_W = 64,
    parameter int MAX_RECORD_BYTES = 4096
) (
    input  logic              clk,
    input  logic              rst_n,
    input  logic              zeroize,
    output logic              zeroize_done,

    // Session configuration. Reconfiguration is accepted only while idle.
    input  logic              session_valid,
    output logic              session_ready,
    input  logic [63:0]       session_id_in,
    input  logic [31:0]       epoch_in,
    input  logic              direction_in,
    input  logic [15:0]       stream_id_in,
    input  logic [63:0]       initial_sequence_in,

    // Record metadata. A successful handshake starts one record.
    input  logic              record_valid,
    output logic              record_ready,
    input  logic [63:0]       record_session_id,
    input  logic [31:0]       record_epoch,
    input  logic              record_direction,
    input  logic [15:0]       record_stream_id,
    input  logic [63:0]       record_sequence,
    input  logic [15:0]       record_length,
    input  logic [95:0]       record_nonce,

    // Candidate plaintext from the decryptor.
    input  logic              data_valid,
    output logic              data_ready,
    input  logic [DATA_W-1:0] data,
    input  logic [DATA_W/8-1:0] data_keep,
    input  logic              data_last,

    // Final AEAD verdict, presented after the final data beat.
    input  logic              auth_valid,
    output logic              auth_ready,
    input  logic              auth_pass,

    // Authenticated output stream.
    output logic              out_valid,
    input  logic              out_ready,
    output logic [DATA_W-1:0] out_data,
    output logic [DATA_W/8-1:0] out_keep,
    output logic              out_last,

    input  logic              clear_errors,
    output logic              record_accepted,
    output logic              record_rejected,
    output logic [7:0]        error_status,
    output logic [63:0]       expected_sequence
);
    logic rst_n_local;

    reset_sync u_rst_sync_local (
        .clk        (clk),
        .rst_n_async(rst_n),
        .rst_n_sync (rst_n_local)
    );


    localparam int BYTES_PER_BEAT = DATA_W / 8;
    localparam int MAX_RECORD_BEATS =
        (MAX_RECORD_BYTES + BYTES_PER_BEAT - 1) / BYTES_PER_BEAT;
    localparam int INDEX_W = MAX_RECORD_BEATS <= 1 ? 1 : $clog2(MAX_RECORD_BEATS);

    // This implementation deliberately uses an 8-byte beat. The surrounding
    // HDM serializer and GPU-pull aperture already use the same width.
    initial begin
        if (DATA_W != 64)
            $error("hdm_authenticated_record currently requires DATA_W=64");
        if (MAX_RECORD_BYTES < BYTES_PER_BEAT || MAX_RECORD_BYTES > 65535)
            $error("MAX_RECORD_BYTES must be in [8, 65535]");
    end

    typedef enum logic [2:0] {
        ST_IDLE,
        ST_CAPTURE,
        ST_WAIT_AUTH,
        ST_PREFETCH,
        ST_RELEASE,
        ST_DROP_DATA,
        ST_DROP_AUTH,
        ST_SCRUB
    } state_t;

    state_t state;

    logic session_active;
    logic [63:0] active_session_id;
    logic [31:0] active_epoch;
    logic        active_direction;
    logic [15:0] active_stream_id;

    logic                 record_ram_wr_en;
    logic [INDEX_W-1:0]   record_ram_wr_addr;
    logic [71:0]          record_ram_wr_data;
    logic                 record_ram_rd_en;
    logic [INDEX_W-1:0]   record_ram_rd_addr;
    logic [71:0]          record_ram_rd_data;

    logic [71:0] output_word;
    logic [15:0] output_word_index;
    logic output_word_valid;
    logic prefetch_pending;

    logic [15:0] expected_beats;
    logic [15:0] captured_beats;
    logic [15:0] release_index;
    logic [15:0] scrub_index;
    logic [15:0] scrub_count;
    logic zeroize_active;
    logic zeroize_seen;
    logic zeroize_request;
    logic zeroize_armed;
    logic scrub_is_zeroize;
    logic [BYTES_PER_BEAT-1:0] expected_final_keep;

    cxltee_secure_sync_ram #(
        .WIDTH(72), .DEPTH(MAX_RECORD_BEATS)
    ) u_record_word_ram (
        .clk(clk),
        .wr_en(record_ram_wr_en), .wr_addr(record_ram_wr_addr),
        .wr_data(record_ram_wr_data),
        .rd_en(record_ram_rd_en), .rd_addr(record_ram_rd_addr),
        .rd_data(record_ram_rd_data)
    );

    wire session_fire = session_valid && session_ready;
    wire record_fire  = record_valid && record_ready;
    wire data_fire    = data_valid && data_ready;
    wire auth_fire    = auth_valid && auth_ready;
    wire out_fire     = out_valid && out_ready;

    wire metadata_session_ok =
        record_session_id == active_session_id &&
        record_epoch == active_epoch &&
        record_direction == active_direction &&
        record_stream_id == active_stream_id;
    wire metadata_sequence_ok = record_sequence == expected_sequence;
    wire metadata_length_ok =
        record_length != 16'd0 && int'(record_length) <= MAX_RECORD_BYTES;
    wire metadata_nonce_ok = record_nonce == {active_epoch, record_sequence};
    wire metadata_ok = metadata_session_ok && metadata_sequence_ok &&
                       metadata_length_ok && metadata_nonce_ok;

    function automatic logic [7:0] keep_for_length(input logic [15:0] length);
        case (length[2:0])
            3'd0: keep_for_length = 8'hff;
            3'd1: keep_for_length = 8'h01;
            3'd2: keep_for_length = 8'h03;
            3'd3: keep_for_length = 8'h07;
            3'd4: keep_for_length = 8'h0f;
            3'd5: keep_for_length = 8'h1f;
            3'd6: keep_for_length = 8'h3f;
            default: keep_for_length = 8'h7f;
        endcase
    endfunction

    function automatic logic [15:0] beats_for_length(input logic [15:0] length);
        logic [16:0] extended_length;
        begin
            extended_length = {1'b0, length} + 17'd7;
            beats_for_length = 16'(extended_length >> 3);
        end
    endfunction

    wire interface_open = rst_n_local && !zeroize && !zeroize_active;
    wire storage_open = rst_n_local && !zeroize_request && !zeroize_active;

    assign session_ready = interface_open && state == ST_IDLE;
    assign record_ready = interface_open && state == ST_IDLE &&
                          session_active && !session_valid;
    assign data_ready = interface_open &&
                        (state == ST_CAPTURE || state == ST_DROP_DATA);
    assign auth_ready = interface_open &&
                        (state == ST_WAIT_AUTH || state == ST_DROP_AUTH);

    assign out_valid = interface_open && state == ST_RELEASE &&
                       output_word_valid;
    assign out_data = out_valid ? output_word[63:0] : '0;
    assign out_keep = out_valid ? output_word[71:64] : '0;
    assign out_last = out_valid &&
                      output_word_index == captured_beats - 16'd1;

    always_comb begin
        record_ram_wr_en = 1'b0;
        record_ram_wr_addr = '0;
        record_ram_wr_data = 72'h0;
        record_ram_rd_en = 1'b0;
        record_ram_rd_addr = INDEX_W'(release_index);

        if (storage_open && state == ST_CAPTURE && data_fire &&
            data_last == (captured_beats == expected_beats - 16'd1) &&
            data_keep == ((captured_beats == expected_beats - 16'd1) ?
                          expected_final_keep : 8'hff)) begin
            record_ram_wr_en = 1'b1;
            record_ram_wr_addr = INDEX_W'(captured_beats);
            record_ram_wr_data = {data_keep, data};
        end else if (storage_open && state == ST_PREFETCH &&
                     !prefetch_pending) begin
            record_ram_rd_en = 1'b1;
            record_ram_rd_addr = INDEX_W'(release_index);
        end else if (storage_open && state == ST_RELEASE && out_fire) begin
            record_ram_wr_en = 1'b1;
            record_ram_wr_addr = INDEX_W'(output_word_index);
            record_ram_wr_data = 72'h0;
        end else if (rst_n_local && state == ST_SCRUB && scrub_count != 16'h0) begin
            record_ram_wr_en = 1'b1;
            record_ram_wr_addr = INDEX_W'(scrub_index);
            record_ram_wr_data = 72'h0;
        end
    end

    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            state <= ST_SCRUB;
            session_active <= 1'b0;
            active_session_id <= 64'h0;
            active_epoch <= 32'h0;
            active_direction <= 1'b0;
            active_stream_id <= 16'h0;
            expected_sequence <= 64'h0;
            expected_beats <= 16'h0;
            captured_beats <= 16'h0;
            release_index <= 16'h0;
            output_word <= 72'h0;
            output_word_index <= 16'h0;
            output_word_valid <= 1'b0;
            prefetch_pending <= 1'b0;
            scrub_index <= 16'h0;
            scrub_count <= 16'(MAX_RECORD_BEATS);
            zeroize_active <= 1'b1;
            zeroize_seen <= 1'b0;
            zeroize_request <= 1'b0;
            zeroize_armed <= 1'b1;
            scrub_is_zeroize <= 1'b1;
            zeroize_done <= 1'b0;
            expected_final_keep <= '0;
            error_status <= 8'h0;
            record_accepted <= 1'b0;
            record_rejected <= 1'b0;
        end else begin
            record_accepted <= 1'b0;
            record_rejected <= 1'b0;

            if (!zeroize_request)
                zeroize_seen <= 1'b0;
            if (!zeroize && zeroize_done) begin
                zeroize_request <= 1'b0;
                zeroize_armed <= 1'b1;
            end else if (zeroize && zeroize_armed) begin
                zeroize_request <= 1'b1;
                zeroize_armed <= 1'b0;
                zeroize_done <= 1'b0;
            end

            if (clear_errors)
                error_status <= 8'h0;

            if (zeroize_request && !zeroize_seen) begin
                zeroize_seen <= 1'b1;
                session_active <= 1'b0;
                active_session_id <= 64'h0;
                active_epoch <= 32'h0;
                active_direction <= 1'b0;
                active_stream_id <= 16'h0;
                expected_sequence <= 64'h0;
                expected_beats <= 16'h0;
                release_index <= 16'h0;
                output_word <= 72'h0;
                output_word_index <= 16'h0;
                output_word_valid <= 1'b0;
                prefetch_pending <= 1'b0;
                expected_final_keep <= '0;
                error_status <= 8'h0;
                // Reset installs a stronger full-depth scrub before zeroize
                // can be observed. A held translator zeroize acknowledges
                // that request here but must not replace the reset limit or
                // restart its index with the occupied-record count.
                if (!zeroize_active) begin
                    zeroize_done <= 1'b0;
                    zeroize_active <= 1'b1;
                    scrub_is_zeroize <= 1'b1;
                    scrub_index <= 16'h0;
                    scrub_count <= captured_beats;
                    if (captured_beats == 16'h0) begin
                        zeroize_active <= 1'b0;
                        zeroize_done <= 1'b1;
                        state <= ST_IDLE;
                    end else begin
                        state <= ST_SCRUB;
                    end
                end
            end else if (session_fire) begin
                session_active <= 1'b1;
                active_session_id <= session_id_in;
                active_epoch <= epoch_in;
                active_direction <= direction_in;
                active_stream_id <= stream_id_in;
                expected_sequence <= initial_sequence_in;
            end

            if (!(zeroize_request && !zeroize_seen && !zeroize_active))
            case (state)
                ST_IDLE: begin
                    captured_beats <= 16'h0;
                    release_index <= 16'h0;
                    output_word_valid <= 1'b0;
                    prefetch_pending <= 1'b0;
                    scrub_index <= 16'h0;
                    scrub_count <= 16'h0;

                    if (record_fire) begin
                        if (!metadata_ok) begin
                            if (!metadata_session_ok)
                                error_status[3] <= 1'b1;
                            if (!metadata_sequence_ok)
                                error_status[1] <= 1'b1;
                            if (!metadata_length_ok)
                                error_status[2] <= 1'b1;
                            if (!metadata_nonce_ok)
                                error_status[4] <= 1'b1;
                            record_rejected <= 1'b1;
                            state <= ST_DROP_DATA;
                        end else begin
                            expected_beats <= beats_for_length(record_length);
                            expected_final_keep <= keep_for_length(record_length);
                            state <= ST_CAPTURE;
                        end
                    end
                end

                ST_CAPTURE: begin
                    if (data_fire) begin
                        if (data_last != (captured_beats == expected_beats - 16'd1) ||
                            data_keep != ((captured_beats == expected_beats - 16'd1) ?
                                          expected_final_keep : 8'hff)) begin
                            error_status[2] <= 1'b1;
                            record_rejected <= 1'b1;
                            scrub_count <= captured_beats;
                            if (data_last)
                                state <= ST_DROP_AUTH;
                            else
                                state <= ST_DROP_DATA;
                        end else begin
                            captured_beats <= captured_beats + 16'd1;
                            if (data_last)
                                state <= ST_WAIT_AUTH;
                        end
                    end
                end

                ST_WAIT_AUTH: begin
                    if (auth_fire) begin
                        if (auth_pass) begin
                            release_index <= 16'h0;
                            record_accepted <= 1'b1;
                            output_word_valid <= 1'b0;
                            prefetch_pending <= 1'b0;
                            state <= ST_PREFETCH;
                        end else begin
                            error_status[0] <= 1'b1;
                            record_rejected <= 1'b1;
                            scrub_index <= 16'h0;
                            scrub_count <= captured_beats;
                            scrub_is_zeroize <= 1'b0;
                            state <= ST_SCRUB;
                        end
                    end
                end

                ST_PREFETCH: begin
                    output_word_valid <= 1'b0;
                    if (!prefetch_pending) begin
                        prefetch_pending <= 1'b1;
                    end else begin
                        output_word <= record_ram_rd_data;
                        output_word_index <= release_index;
                        output_word_valid <= 1'b1;
                        prefetch_pending <= 1'b0;
                        state <= ST_RELEASE;
                    end
                end

                ST_RELEASE: begin
                    if (out_fire) begin
                        output_word_valid <= 1'b0;
                        if (output_word_index == captured_beats - 16'd1) begin
                            expected_sequence <= expected_sequence + 64'd1;
                            state <= ST_IDLE;
                        end else begin
                            release_index <= release_index + 16'd1;
                            prefetch_pending <= 1'b0;
                            state <= ST_PREFETCH;
                        end
                    end
                end

                ST_DROP_DATA: begin
                    if (data_fire && data_last)
                        state <= ST_DROP_AUTH;
                end

                ST_DROP_AUTH: begin
                    if (auth_fire) begin
                        if (scrub_count == 16'h0) begin
                            state <= ST_IDLE;
                        end else begin
                            scrub_index <= 16'h0;
                            scrub_is_zeroize <= 1'b0;
                            state <= ST_SCRUB;
                        end
                    end
                end

                ST_SCRUB: begin
                    if (scrub_index + 16'd1 >= scrub_count) begin
                        state <= ST_IDLE;
                        captured_beats <= 16'h0;
                        output_word_valid <= 1'b0;
                        prefetch_pending <= 1'b0;
                        scrub_index <= 16'h0;
                        scrub_count <= 16'h0;
                        if (scrub_is_zeroize) begin
                            zeroize_active <= 1'b0;
                            zeroize_done <= 1'b1;
                        end
                    end else begin
                        scrub_index <= scrub_index + 16'd1;
                    end
                end

                default: state <= ST_IDLE;
            endcase
        end
    end

endmodule
