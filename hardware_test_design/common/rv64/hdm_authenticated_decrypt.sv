// Secure CXL.mem record receiver: parse, AES-256-GCM decrypt, and release only
// after authentication and replay/session checks have succeeded.
//
// The 64-bit ingress is the serialized v1 record format.  Ciphertext is packed
// into the AES engine's 512-bit datapath. Candidate plaintext is never exposed
// directly: it is serialized into hdm_authenticated_record, which buffers and
// scrubs a complete record before producing any downstream beat.

`timescale 1ns/1ps

module hdm_authenticated_decrypt #(
    parameter int MAX_RECORD_BYTES = 4096
) (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         zeroize,
    output logic         zeroize_done,
    input  logic         clear_error,

    input  logic         keys_valid,
    input  logic [255:0] k1_key,

    input  logic         session_valid,
    output logic         session_ready,
    input  logic [63:0]  session_id,
    input  logic [31:0]  epoch,
    input  logic         direction,
    input  logic [15:0]  stream_id,
    input  logic [63:0]  initial_sequence,

    input  logic         in_valid,
    output logic         in_ready,
    input  logic [63:0]  in_data,

    output logic         out_valid,
    input  logic         out_ready,
    output logic [63:0]  out_data,
    output logic         out_last,

    output logic         record_accepted,
    output logic         record_rejected,
    output logic [511:0] verified_record_aad,
    output logic [95:0]  verified_record_nonce,
    output logic [15:0]  verified_record_length,
    output logic         fatal_error,
    output logic [15:0]  error_status
);
    logic rst_n_local;

    reset_sync u_rst_sync_local (
        .clk        (clk),
        .rst_n_async(rst_n),
        .rst_n_sync (rst_n_local)
    );


    localparam int MAX_CHUNKS = (MAX_RECORD_BYTES + 63) / 64;
    localparam int CHUNK_W = MAX_CHUNKS <= 1 ? 1 : $clog2(MAX_CHUNKS);
    localparam int CHUNK_COUNT_W = $clog2(MAX_CHUNKS + 1);

    initial begin
        if (MAX_RECORD_BYTES < 64 || MAX_RECORD_BYTES > 65535)
            $error("MAX_RECORD_BYTES must be in [64, 65535]");
        if ((MAX_RECORD_BYTES % 64) != 0)
            $error("MAX_RECORD_BYTES must be 64-byte aligned");
    end

    typedef enum logic [3:0] {
        ST_WAIT_KEY,
        ST_KEY_EXPAND,
        ST_READY,
        ST_COLLECT,
        ST_START_DECRYPT,
        ST_SEND_AAD,
        ST_READ_CIPHER,
        ST_LATCH_CIPHER,
        ST_SEND_CIPHER,
        ST_WAIT_PLAINTEXT,
        ST_SERIALIZE,
        ST_WAIT_AUTH,
        ST_SCRUB_CIPHER
    } state_t;

    state_t state;

    // Seven words are assembled locally; the eighth is written directly into
    // the RAM write-data upper lane.
    logic [447:0] ciphertext_assemble;
    logic [511:0] cipher_chunk_reg;
    logic [511:0] plaintext_chunk;
    logic [511:0] record_aad_latched;
    logic [127:0] record_tag_latched;
    logic [95:0]  record_nonce_latched;
    logic [2:0] cipher_word_in_chunk;
    logic [CHUNK_COUNT_W-1:0] occupied_chunk_count;
    logic [15:0]  record_chunks;
    logic [CHUNK_W-1:0] decrypt_chunk_index;
    logic [2:0] aad_index;
    logic [2:0] plaintext_word_index;
    logic [CHUNK_W-1:0] cipher_scrub_index;
    logic [CHUNK_COUNT_W-1:0] cipher_scrub_limit;
    logic cipher_scrub_active;
    logic cipher_scrub_done;
    logic zeroize_seen;
    (* preserve, dont_merge,
       altera_attribute = "-name MAX_FANOUT 64" *)
    logic zeroize_request;
    logic zeroize_armed;
    logic zeroize_work_pending;
    // Keep lifecycle/key admission local to this crypto consumer.  The
    // translator's policy state is physically distant from the AES/GHASH
    // launch logic; using the raw level here recreates a long control path.
    // The raw zeroize capture clears this local admission copy.  The
    // registered zeroize_request separately gates the public launch and
    // prevents a held internal request from reopening the engine.
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 8" *)
    logic keys_valid_local_q;

    always_ff @(posedge clk or negedge rst_n_local) begin : register_keys_valid_local
        if (!rst_n_local || zeroize)
            keys_valid_local_q <= 1'b0;
        else
            keys_valid_local_q <= keys_valid;
    end

    logic cipher_ram_wr_en;
    logic [CHUNK_W-1:0] cipher_ram_wr_addr;
    logic [511:0] cipher_ram_wr_data;
    logic cipher_ram_rd_en;
    logic [CHUNK_W-1:0] cipher_ram_rd_addr;
    logic [511:0] cipher_ram_rd_data;

    // Parser interface.
    logic parser_in_valid;
    logic parser_in_ready;
    logic parser_record_valid;
    logic parser_record_ready;
    logic [63:0] parser_session_id;
    logic [31:0] parser_epoch;
    logic parser_direction;
    logic [15:0] parser_stream_id;
    logic [63:0] parser_sequence;
    logic [15:0] parser_length;
    logic [95:0] parser_nonce;
    logic [511:0] parser_aad;
    logic parser_cipher_valid;
    logic parser_cipher_ready;
    logic [63:0] parser_cipher_data;
    logic parser_tag_valid;
    logic parser_tag_ready;
    logic [127:0] parser_tag;
    logic [7:0] parser_errors;

    // AES engine interface.
    logic aes_start;
    logic aes_ready;
    logic aes_auth_fail;
    logic aes_auth_valid;
    logic aes_key_valid;
    logic [511:0] aes_data_in;
    logic aes_data_valid;
    logic aes_data_ready;
    logic aes_data_last;
    logic [2:0] aes_data_blocks;
    logic [511:0] aes_data_out;
    logic aes_data_out_valid;
    logic [127:0] aes_aad;
    logic aes_aad_valid;
    logic aes_aad_ready;
    logic aes_aad_last;

    // Auth-before-release gate interface.
    logic gate_session_ready;
    logic gate_record_ready;
    logic gate_record_rejected;
    logic rejection_pending;
    logic gate_data_valid;
    logic gate_data_ready;
    logic [63:0] gate_data;
    logic gate_data_last;
    logic gate_auth_ready;
    logic [7:0] gate_errors;
    logic [63:0] expected_sequence_unused;
    logic [7:0] out_keep_unused;
    logic gate_zeroize_done;
    logic gate_out_valid;
    logic [63:0] gate_out_data;
    logic gate_out_last;
    logic gate_record_accepted;
    logic record_rejected_raw;

    wire key_ready = state != ST_WAIT_KEY && state != ST_KEY_EXPAND;
    wire parser_record_fire = parser_record_valid && parser_record_ready;
    wire parser_cipher_fire = parser_cipher_valid && parser_cipher_ready;
    wire parser_tag_fire = parser_tag_valid && parser_tag_ready;
    wire aes_data_fire = aes_data_valid && aes_data_ready;
    wire aes_aad_fire = aes_aad_valid && aes_aad_ready;
    wire gate_data_fire = gate_data_valid && gate_data_ready;

    // Once a complete input record has arrived, hold the untrusted ingress at
    // a record boundary until authentication and release complete.  In
    // particular, do not allow a following header to overwrite live metadata.
    wire interface_open = rst_n_local && !zeroize && !cipher_scrub_active &&
                          cipher_scrub_done && gate_zeroize_done;
    // Raw zeroize is intentionally confined to the public interface.  The
    // parser, crypto engine, release gate, and storage controls change only
    // after the request has been captured into zeroize_request.
    wire engine_open = rst_n_local && !zeroize_request && !cipher_scrub_active &&
                       cipher_scrub_done && gate_zeroize_done;

    assign zeroize_done = cipher_scrub_done && gate_zeroize_done &&
                           !zeroize_work_pending;
    assign in_ready = interface_open && key_ready &&
                      (state == ST_READY || state == ST_COLLECT) &&
                      parser_in_ready;
    // The parser sees only an ingress transfer already accepted at the public
    // boundary.  A raw lifecycle level can close that boundary immediately,
    // without becoming an asynchronous internal engine control.
    assign parser_in_valid = in_valid && in_ready;

    assign parser_record_ready = engine_open && state == ST_READY &&
                                 gate_record_ready;
    assign parser_cipher_ready = engine_open && state == ST_COLLECT;
    assign parser_tag_ready = engine_open && state == ST_COLLECT;

    assign session_ready = interface_open && key_ready && state == ST_READY &&
                           gate_session_ready;

    assign aes_key_valid = !zeroize_request && state == ST_WAIT_KEY &&
                           keys_valid_local_q;
    assign aes_start = state == ST_START_DECRYPT;
    assign aes_aad_valid = state == ST_SEND_AAD;
    assign aes_aad = record_aad_latched[aad_index*128 +: 128];
    assign aes_aad_last = aad_index == 3'd3;
    assign aes_data_valid = state == ST_SEND_CIPHER;
    assign aes_data_in = cipher_chunk_reg;
    assign aes_data_last = decrypt_chunk_index == CHUNK_W'(record_chunks - 16'd1);
    assign aes_data_blocks = 3'd4;

    assign gate_data_valid = engine_open && state == ST_SERIALIZE;
    assign gate_data = plaintext_chunk[plaintext_word_index*64 +: 64];
    assign gate_data_last =
        decrypt_chunk_index == CHUNK_W'(record_chunks - 16'd1) &&
        plaintext_word_index == 3'd7;

    assign error_status = {gate_errors, parser_errors};
    assign verified_record_aad = record_aad_latched;
    assign verified_record_nonce = record_nonce_latched;
    assign verified_record_length = record_chunks << 6;
    assign out_valid = interface_open && gate_out_valid;
    assign out_data = out_valid ? gate_out_data : 64'h0;
    assign out_last = out_valid && gate_out_last;
    assign record_accepted = interface_open && gate_record_accepted;
    assign record_rejected = interface_open && record_rejected_raw;

    always_comb begin
        cipher_ram_wr_en = 1'b0;
        cipher_ram_wr_addr = '0;
        // wr_en already qualifies storage. Select data using only the local
        // collection state, so parser/lifecycle ready logic does not also
        // gate every data bit. All consume/scrub writes still select zero.
        cipher_ram_wr_data = state == ST_COLLECT ?
            {parser_cipher_data, ciphertext_assemble} : '0;
        cipher_ram_rd_en = 1'b0;
        cipher_ram_rd_addr = '0;

        // The scrub write is the only memory activity allowed while a scrub
        // is active. The registered local request, rather than the raw port,
        // cancels normal storage operations after the capture edge.
        if (cipher_scrub_active && state == ST_SCRUB_CIPHER) begin
            cipher_ram_wr_en = 1'b1;
            cipher_ram_wr_addr = cipher_scrub_index;
        end else if (!zeroize_request) begin
            if (state == ST_COLLECT && parser_cipher_fire &&
                cipher_word_in_chunk == 3'd7) begin
                cipher_ram_wr_en = 1'b1;
                cipher_ram_wr_addr = CHUNK_W'(occupied_chunk_count);
            end else if (state == ST_LATCH_CIPHER) begin
                // Once the registered read data is captured locally, erase
                // its backing chunk. Read and write are never requested on
                // the same cycle or address.
                cipher_ram_wr_en = 1'b1;
                cipher_ram_wr_addr = decrypt_chunk_index;
            end

            if (state == ST_READ_CIPHER) begin
                cipher_ram_rd_en = 1'b1;
                cipher_ram_rd_addr = decrypt_chunk_index;
            end
        end
    end

    cxltee_secure_sync_ram #(
        .WIDTH(512),
        .DEPTH(MAX_CHUNKS)
    ) u_ciphertext_chunk_ram (
        .clk                    (clk),
        .wr_en                  (cipher_ram_wr_en),
        .wr_addr                (cipher_ram_wr_addr),
        .wr_data                (cipher_ram_wr_data),
        .rd_en                  (cipher_ram_rd_en),
        .rd_addr                (cipher_ram_rd_addr),
        .rd_data                (cipher_ram_rd_data)
    );

    hdm_secure_record_parser #(
        .MAX_PAYLOAD_BYTES(MAX_RECORD_BYTES)
    ) u_parser (
        .clk                    (clk),
        .rst_n                  (rst_n_local),
        .zeroize               (zeroize_request),
        .clear_error            (clear_error),
        .in_valid               (parser_in_valid),
        .in_ready               (parser_in_ready),
        .in_data                (in_data),
        .record_valid           (parser_record_valid),
        .record_ready           (parser_record_ready),
        .record_session_id      (parser_session_id),
        .record_epoch           (parser_epoch),
        .record_direction       (parser_direction),
        .record_stream_id       (parser_stream_id),
        .record_sequence        (parser_sequence),
        .record_length          (parser_length),
        .record_nonce           (parser_nonce),
        .record_aad             (parser_aad),
        .cipher_valid           (parser_cipher_valid),
        .cipher_ready           (parser_cipher_ready),
        .cipher_data            (parser_cipher_data),
        .cipher_last            (),
        .tag_valid              (parser_tag_valid),
        .tag_ready              (parser_tag_ready),
        .tag                    (parser_tag),
        .fatal_error            (fatal_error),
        .error_status           (parser_errors)
    );

    aes_gcm_256 u_k1_decrypt (
        .clk                    (clk),
        .rst_n                  (rst_n_local),
        .zeroize               (zeroize_request),
        .start                  (aes_start),
        .encrypt                (1'b0),
        .ready                  (aes_ready),
        .done                   (),
        .auth_fail              (aes_auth_fail),
        .auth_valid             (aes_auth_valid),
        .key                    (k1_key),
        .key_valid              (aes_key_valid),
        .iv                     (record_nonce_latched),
        .data_in                (aes_data_in),
        .data_valid             (aes_data_valid),
        .data_ready             (aes_data_ready),
        .data_last              (aes_data_last),
        .data_blocks            (aes_data_blocks),
        .data_out               (aes_data_out),
        .data_out_valid         (aes_data_out_valid),
        .aad                    (aes_aad),
        .aad_valid              (aes_aad_valid),
        .aad_ready              (aes_aad_ready),
        .aad_last               (aes_aad_last),
        .tag_out                (),
        .tag_in                 (record_tag_latched),
        .tag_valid              ()
    );

    hdm_authenticated_record #(
        .MAX_RECORD_BYTES(MAX_RECORD_BYTES)
    ) u_release_gate (
        .clk                    (clk),
        .rst_n                  (rst_n_local),
        .zeroize               (zeroize_request),
        .zeroize_done          (gate_zeroize_done),
        .session_valid          (session_valid && session_ready),
        .session_ready          (gate_session_ready),
        .session_id_in          (session_id),
        .epoch_in               (epoch),
        .direction_in           (direction),
        .stream_id_in           (stream_id),
        .initial_sequence_in    (initial_sequence),
        .record_valid           (parser_record_valid && state == ST_READY),
        .record_ready           (gate_record_ready),
        .record_session_id      (parser_session_id),
        .record_epoch           (parser_epoch),
        .record_direction       (parser_direction),
        .record_stream_id       (parser_stream_id),
        .record_sequence        (parser_sequence),
        .record_length          (parser_length),
        .record_nonce           (parser_nonce),
        .data_valid             (gate_data_valid),
        .data_ready             (gate_data_ready),
        .data                    (gate_data),
        .data_keep              (8'hff),
        .data_last              (gate_data_last),
        .auth_valid             (aes_auth_valid && state == ST_WAIT_AUTH),
        .auth_ready             (gate_auth_ready),
        .auth_pass              (!aes_auth_fail),
        .out_valid              (gate_out_valid),
        .out_ready              (out_ready && interface_open),
        .out_data               (gate_out_data),
        .out_keep               (out_keep_unused),
        .out_last               (gate_out_last),
        .clear_errors           (clear_error),
        .record_accepted        (gate_record_accepted),
        .record_rejected        (gate_record_rejected),
        .error_status           (gate_errors),
        .expected_sequence      (expected_sequence_unused)
    );

    // The release gate can reject metadata as soon as the header is seen, but
    // the surrounding stream still has ciphertext and a tag to drain.  Export
    // a single rejection completion only after both machines are back at a
    // clean record boundary.  This prevents an AXI/stream adapter from losing
    // an early one-cycle pulse and makes record_rejected a true completion
    // event rather than a speculative header verdict.
    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            rejection_pending <= 1'b0;
            record_rejected_raw <= 1'b0;
        end else if (zeroize_request) begin
            rejection_pending <= 1'b0;
            record_rejected_raw <= 1'b0;
        end else begin
            record_rejected_raw <= 1'b0;
            if (gate_record_rejected)
                rejection_pending <= 1'b1;
            if (rejection_pending && state == ST_READY &&
                gate_session_ready) begin
                record_rejected_raw <= 1'b1;
                rejection_pending <= 1'b0;
            end
            if (clear_error && state == ST_READY && gate_session_ready)
                rejection_pending <= 1'b0;
        end
    end

    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            state <= ST_SCRUB_CIPHER;
            ciphertext_assemble <= '0;
            cipher_chunk_reg <= '0;
            plaintext_chunk <= '0;
            record_aad_latched <= '0;
            record_tag_latched <= '0;
            record_nonce_latched <= '0;
            cipher_word_in_chunk <= '0;
            occupied_chunk_count <= '0;
            record_chunks <= '0;
            decrypt_chunk_index <= '0;
            aad_index <= '0;
            plaintext_word_index <= '0;
            cipher_scrub_index <= '0;
            cipher_scrub_limit <= CHUNK_COUNT_W'(MAX_CHUNKS);
            cipher_scrub_active <= 1'b1;
            cipher_scrub_done <= 1'b0;
            zeroize_seen <= 1'b0;
            zeroize_request <= 1'b0;
            zeroize_armed <= 1'b1;
            zeroize_work_pending <= 1'b0;
        end else begin
            if (!zeroize_request)
                zeroize_seen <= 1'b0;
            if (!zeroize && zeroize_done) begin
                zeroize_request <= 1'b0;
                zeroize_armed <= 1'b1;
            end else if (zeroize && zeroize_armed) begin
                zeroize_request <= 1'b1;
                zeroize_armed <= 1'b0;
                zeroize_work_pending <= 1'b1;
            end

            if (zeroize_request && !zeroize_seen) begin
                zeroize_seen <= 1'b1;
                zeroize_work_pending <= 1'b0;
                plaintext_chunk <= '0;
                ciphertext_assemble <= '0;
                cipher_chunk_reg <= '0;
                record_aad_latched <= '0;
                record_tag_latched <= '0;
                record_nonce_latched <= '0;
                record_chunks <= '0;
                decrypt_chunk_index <= '0;
                aad_index <= '0;
                plaintext_word_index <= '0;
                cipher_word_in_chunk <= '0;
                // Preserve an in-progress full-depth reset scrub. The held
                // translator zeroize is acknowledged without replacing its
                // limit or restarting its index.
                if (!cipher_scrub_active) begin
                    cipher_scrub_done <= 1'b0;
                    cipher_scrub_index <= '0;
                    cipher_scrub_limit <= occupied_chunk_count;
                    if (occupied_chunk_count == '0) begin
                        cipher_scrub_active <= 1'b0;
                        cipher_scrub_done <= 1'b1;
                        state <= ST_WAIT_KEY;
                    end else begin
                        cipher_scrub_active <= 1'b1;
                        state <= ST_SCRUB_CIPHER;
                    end
                end
                occupied_chunk_count <= '0;
            end

            if (!(zeroize_request && !zeroize_seen &&
                  !cipher_scrub_active)) case (state)
                ST_SCRUB_CIPHER: begin
                    if (CHUNK_COUNT_W'(cipher_scrub_index) +
                        CHUNK_COUNT_W'(1) >=
                        cipher_scrub_limit) begin
                        cipher_scrub_active <= 1'b0;
                        cipher_scrub_done <= 1'b1;
                        cipher_scrub_index <= '0;
                        cipher_scrub_limit <= '0;
                        state <= ST_WAIT_KEY;
                    end else begin
                        cipher_scrub_index <= cipher_scrub_index + 1'b1;
                    end
                end

                ST_WAIT_KEY: begin
                    if (!zeroize_request && keys_valid_local_q)
                        state <= ST_KEY_EXPAND;
                end

                ST_KEY_EXPAND: begin
                    if (aes_ready)
                        state <= ST_READY;
                end

                ST_READY: begin
                    ciphertext_assemble <= '0;
                    cipher_word_in_chunk <= '0;
                    occupied_chunk_count <= '0;
                    decrypt_chunk_index <= '0;
                    aad_index <= 3'd0;
                    plaintext_word_index <= 3'd0;
                    if (parser_record_fire) begin
                        record_aad_latched <= parser_aad;
                        record_nonce_latched <= parser_nonce;
                        record_chunks <= parser_length >> 6;
                        state <= ST_COLLECT;
                    end
                end

                ST_COLLECT: begin
                    if (parser_cipher_fire) begin
                        if (cipher_word_in_chunk == 3'd7) begin
                            ciphertext_assemble <= '0;
                            cipher_word_in_chunk <= '0;
                            occupied_chunk_count <=
                                occupied_chunk_count + CHUNK_COUNT_W'(1);
                        end else begin
                            ciphertext_assemble[
                                cipher_word_in_chunk*64 +: 64
                            ] <= parser_cipher_data;
                            cipher_word_in_chunk <=
                                cipher_word_in_chunk + 3'd1;
                        end
                    end
                    if (parser_tag_fire) begin
                        record_tag_latched <= parser_tag;
                        state <= ST_START_DECRYPT;
                    end
                end

                ST_START_DECRYPT: begin
                    if (aes_ready) begin
                        aad_index <= 3'd0;
                        state <= ST_SEND_AAD;
                    end
                end

                ST_SEND_AAD: begin
                    if (aes_aad_fire) begin
                        if (aad_index == 3'd3) begin
                            decrypt_chunk_index <= '0;
                            state <= ST_READ_CIPHER;
                        end else begin
                            aad_index <= aad_index + 3'd1;
                        end
                    end
                end

                ST_READ_CIPHER: begin
                    state <= ST_LATCH_CIPHER;
                end

                ST_LATCH_CIPHER: begin
                    cipher_chunk_reg <= cipher_ram_rd_data;
                    state <= ST_SEND_CIPHER;
                end

                ST_SEND_CIPHER: begin
                    if (aes_data_fire)
                        state <= ST_WAIT_PLAINTEXT;
                end

                ST_WAIT_PLAINTEXT: begin
                    if (aes_data_out_valid) begin
                        plaintext_chunk <= aes_data_out;
                        plaintext_word_index <= 3'd0;
                        state <= ST_SERIALIZE;
                    end
                end

                ST_SERIALIZE: begin
                    if (gate_data_fire) begin
                        if (plaintext_word_index == 3'd7) begin
                            plaintext_chunk <= '0;
                            plaintext_word_index <= 3'd0;
                            if (decrypt_chunk_index ==
                                CHUNK_W'(record_chunks - 16'd1)) begin
                                state <= ST_WAIT_AUTH;
                            end else begin
                                decrypt_chunk_index <= decrypt_chunk_index + 1'b1;
                                state <= ST_READ_CIPHER;
                            end
                        end else begin
                            plaintext_word_index <= plaintext_word_index + 3'd1;
                        end
                    end
                end

                ST_WAIT_AUTH: begin
                    if (aes_auth_valid && gate_auth_ready) begin
                        record_tag_latched <= '0;
                        state <= ST_READY;
                    end
                end

                default: state <= ST_WAIT_KEY;
            endcase
        end
    end

endmodule
