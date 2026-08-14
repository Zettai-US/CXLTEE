// Re-encrypt an already authenticated plaintext record for the GPU session.
// Output is a complete v1 record: 8 header words, ciphertext, then tag low/high.

`timescale 1ns/1ps

module hdm_record_encrypt #(
    parameter int MAX_RECORD_BYTES = 4096
) (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         zeroize,
    output logic         zeroize_done,
    input  logic         clear_error,
    input  logic         keys_valid,
    input  logic [255:0] k2_key,

    input  logic         record_valid,
    output logic         record_ready,
    input  logic [511:0] record_aad,
    input  logic [95:0]  record_nonce,
    input  logic [15:0]  record_length,

    input  logic         data_valid,
    output logic         data_ready,
    input  logic [63:0]  data,
    input  logic         data_last,

    output logic         out_valid,
    input  logic         out_ready,
    output logic [63:0]  out_data,
    output logic         record_done,
    output logic [7:0]   error_status
);

    localparam int MAX_CHUNKS = MAX_RECORD_BYTES / 64;
    localparam int MAX_WORDS = MAX_RECORD_BYTES / 8;
    localparam int CHUNK_W = MAX_CHUNKS <= 1 ? 1 : $clog2(MAX_CHUNKS);
    localparam int WORD_W = MAX_WORDS <= 1 ? 1 : $clog2(MAX_WORDS);

    typedef enum logic [3:0] {
        ST_WAIT_KEY, ST_KEY_EXPAND, ST_READY, ST_COLLECT,
        ST_START, ST_AAD, ST_LOAD_PLAIN, ST_DATA, ST_WAIT_DATA,
        ST_STORE_CIPHER, ST_WAIT_TAG, ST_OUT_HEADER, ST_OUT_CIPHER,
        ST_OUT_TAG_LOW, ST_OUT_TAG_HIGH, ST_SCRUB
    } state_t;

    state_t state;
    (* ramstyle = "M20K" *) logic [63:0] plaintext_words [0:MAX_WORDS-1];
    (* ramstyle = "M20K" *) logic [63:0] ciphertext_words [0:MAX_WORDS-1];
    logic [511:0] plaintext_chunk_reg;
    logic [511:0] ciphertext_chunk_reg;
    logic [511:0] aad_latched;
    logic [95:0] nonce_latched;
    logic [127:0] tag_latched;
    logic [15:0] chunks;
    logic [15:0] input_word_index;
    logic [CHUNK_W-1:0] crypto_chunk_index;
    logic [CHUNK_W-1:0] output_chunk_index;
    logic [2:0] aad_index;
    logic [2:0] output_word_index;
    logic [2:0] load_word_index;
    logic [2:0] store_word_index;
    logic [WORD_W-1:0] scrub_index;
    logic [15:0] scrub_limit;
    logic scrub_active;
    logic zeroize_seen;

    logic aes_ready, aes_auth_fail, aes_auth_valid;
    logic aes_data_ready, aes_data_out_valid, aes_aad_ready;
    logic [511:0] aes_data_out;
    logic [127:0] aes_tag_out;
    logic aes_tag_valid;

    wire key_ready = state != ST_WAIT_KEY && state != ST_KEY_EXPAND;
    wire record_fire = record_valid && record_ready;
    wire data_fire = data_valid && data_ready;
    wire aes_data_fire = state == ST_DATA && aes_data_ready;
    wire aes_aad_fire = state == ST_AAD && aes_aad_ready;
    wire out_fire = out_valid && out_ready;

    wire interface_open = rst_n && !zeroize && !scrub_active && zeroize_done;

    assign record_ready = interface_open && state == ST_READY && key_ready;
    assign data_ready = interface_open && state == ST_COLLECT;
    assign out_valid = interface_open &&
                       (state == ST_OUT_HEADER || state == ST_OUT_CIPHER ||
                        state == ST_OUT_TAG_LOW || state == ST_OUT_TAG_HIGH);

    always_comb begin
        out_data = 64'h0;
        if (out_valid) case (state)
            ST_OUT_HEADER:
                out_data = aad_latched[output_word_index*64 +: 64];
            ST_OUT_CIPHER:
                out_data = ciphertext_words[
                    WORD_W'((16'(output_chunk_index) << 3) +
                            16'(output_word_index))];
            ST_OUT_TAG_LOW: out_data = tag_latched[63:0];
            ST_OUT_TAG_HIGH: out_data = tag_latched[127:64];
            default: out_data = 64'h0;
        endcase
    end

    aes_gcm_256 u_k2_encrypt (
        .clk             (clk),
        .rst_n           (rst_n),
        .zeroize         (zeroize),
        .start           (state == ST_START),
        .encrypt         (1'b1),
        .ready           (aes_ready),
        .done            (),
        .auth_fail       (aes_auth_fail),
        .auth_valid      (aes_auth_valid),
        .key             (k2_key),
        .key_valid       (state == ST_WAIT_KEY && keys_valid),
        .iv              (nonce_latched),
        .data_in         (plaintext_chunk_reg),
        .data_valid      (state == ST_DATA),
        .data_ready      (aes_data_ready),
        .data_last       (crypto_chunk_index == CHUNK_W'(chunks - 16'd1)),
        .data_blocks     (3'd4),
        .data_out        (aes_data_out),
        .data_out_valid  (aes_data_out_valid),
        .aad             (aad_latched[aad_index*128 +: 128]),
        .aad_valid       (state == ST_AAD),
        .aad_ready       (aes_aad_ready),
        .aad_last        (aad_index == 3'd3),
        .tag_out         (aes_tag_out),
        .tag_in          (128'h0),
        .tag_valid       (aes_tag_valid)
    );

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= ST_SCRUB;
            chunks <= '0;
            input_word_index <= '0;
            crypto_chunk_index <= '0;
            output_chunk_index <= '0;
            aad_index <= '0;
            output_word_index <= '0;
            load_word_index <= '0;
            store_word_index <= '0;
            scrub_index <= '0;
            scrub_limit <= 16'(MAX_WORDS);
            scrub_active <= 1'b1;
            zeroize_seen <= 1'b0;
            zeroize_done <= 1'b0;
            record_done <= 1'b0;
            error_status <= '0;
        end else begin
            record_done <= 1'b0;
            if (!zeroize)
                zeroize_seen <= 1'b0;
            if (clear_error)
                error_status <= '0;

            if (zeroize && !zeroize_seen) begin
                zeroize_seen <= 1'b1;
                aad_latched <= '0;
                nonce_latched <= '0;
                tag_latched <= '0;
                plaintext_chunk_reg <= '0;
                ciphertext_chunk_reg <= '0;
                chunks <= '0;
                crypto_chunk_index <= '0;
                output_chunk_index <= '0;
                aad_index <= '0;
                output_word_index <= '0;
                load_word_index <= '0;
                store_word_index <= '0;
                error_status <= '0;
                // Reset's full-depth scrub has priority over the first held
                // translator zeroize. Do not narrow its limit or restart it.
                if (!scrub_active) begin
                    zeroize_done <= 1'b0;
                    scrub_index <= '0;
                    scrub_limit <= input_word_index;
                    if (input_word_index == 16'h0) begin
                        scrub_active <= 1'b0;
                        zeroize_done <= 1'b1;
                        state <= ST_WAIT_KEY;
                    end else begin
                        scrub_active <= 1'b1;
                        state <= ST_SCRUB;
                    end
                end
                input_word_index <= '0;
            end

            if (!(zeroize && !zeroize_seen && !scrub_active)) case (state)
                ST_SCRUB: begin
                    plaintext_words[scrub_index] <= '0;
                    ciphertext_words[scrub_index] <= '0;
                    if (16'(scrub_index) + 16'd1 >= scrub_limit) begin
                        scrub_active <= 1'b0;
                        zeroize_done <= 1'b1;
                        scrub_index <= '0;
                        scrub_limit <= '0;
                        state <= ST_WAIT_KEY;
                    end else begin
                        scrub_index <= scrub_index + 1'b1;
                    end
                end

                ST_WAIT_KEY: if (keys_valid) state <= ST_KEY_EXPAND;
                ST_KEY_EXPAND: if (aes_ready) state <= ST_READY;

                ST_READY: begin
                    input_word_index <= '0;
                    if (record_fire) begin
                        if (record_length == 0 ||
                            int'(record_length) > MAX_RECORD_BYTES ||
                            record_length[5:0] != 0) begin
                            error_status[0] <= 1'b1;
                        end else begin
                            aad_latched <= record_aad;
                            nonce_latched <= record_nonce;
                            chunks <= record_length >> 6;
                            state <= ST_COLLECT;
                        end
                    end
                end

                ST_COLLECT: begin
                    if (data_fire) begin
                        plaintext_words[WORD_W'(input_word_index)] <= data;
                        input_word_index <= input_word_index + 16'd1;
                        if (data_last) begin
                            if (input_word_index + 16'd1 != (chunks << 3))
                                error_status[1] <= 1'b1;
                            crypto_chunk_index <= '0;
                            state <= ST_START;
                        end
                    end
                end

                ST_START: if (aes_ready) begin
                    aad_index <= '0;
                    state <= ST_AAD;
                end

                ST_AAD: if (aes_aad_fire) begin
                    if (aad_index == 3'd3) begin
                        crypto_chunk_index <= '0;
                        load_word_index <= '0;
                        state <= ST_LOAD_PLAIN;
                    end else aad_index <= aad_index + 3'd1;
                end

                ST_LOAD_PLAIN: begin
                    plaintext_chunk_reg[load_word_index*64 +: 64] <=
                        plaintext_words[
                            WORD_W'((16'(crypto_chunk_index) << 3) +
                                    16'(load_word_index))];
                    plaintext_words[
                        WORD_W'((16'(crypto_chunk_index) << 3) +
                                16'(load_word_index))] <= '0;
                    if (load_word_index == 3'd7) begin
                        load_word_index <= '0;
                        state <= ST_DATA;
                    end else begin
                        load_word_index <= load_word_index + 3'd1;
                    end
                end

                ST_DATA: if (aes_data_fire) state <= ST_WAIT_DATA;

                ST_WAIT_DATA: if (aes_data_out_valid) begin
                    ciphertext_chunk_reg <= aes_data_out;
                    store_word_index <= '0;
                    state <= ST_STORE_CIPHER;
                end

                ST_STORE_CIPHER: begin
                    ciphertext_words[
                        WORD_W'((16'(crypto_chunk_index) << 3) +
                                16'(store_word_index))] <=
                        ciphertext_chunk_reg[store_word_index*64 +: 64];
                    if (store_word_index == 3'd7) begin
                        store_word_index <= '0;
                        ciphertext_chunk_reg <= '0;
                        if (crypto_chunk_index == CHUNK_W'(chunks - 16'd1))
                            state <= ST_WAIT_TAG;
                        else begin
                            crypto_chunk_index <= crypto_chunk_index + 1'b1;
                            load_word_index <= '0;
                            state <= ST_LOAD_PLAIN;
                        end
                    end else begin
                        store_word_index <= store_word_index + 3'd1;
                    end
                end

                ST_WAIT_TAG: if (aes_tag_valid) begin
                    tag_latched <= aes_tag_out;
                    output_word_index <= '0;
                    state <= ST_OUT_HEADER;
                end

                ST_OUT_HEADER: if (out_fire) begin
                    if (output_word_index == 3'd7) begin
                        output_word_index <= '0;
                        output_chunk_index <= '0;
                        state <= ST_OUT_CIPHER;
                    end else output_word_index <= output_word_index + 3'd1;
                end

                ST_OUT_CIPHER: if (out_fire) begin
                    ciphertext_words[
                        WORD_W'((16'(output_chunk_index) << 3) +
                                16'(output_word_index))] <= '0;
                    if (output_word_index == 3'd7) begin
                        output_word_index <= '0;
                        if (output_chunk_index == CHUNK_W'(chunks - 16'd1))
                            state <= ST_OUT_TAG_LOW;
                        else output_chunk_index <= output_chunk_index + 1'b1;
                    end else output_word_index <= output_word_index + 3'd1;
                end

                ST_OUT_TAG_LOW: if (out_fire) state <= ST_OUT_TAG_HIGH;

                ST_OUT_TAG_HIGH: if (out_fire) begin
                    aad_latched <= '0;
                    nonce_latched <= '0;
                    tag_latched <= '0;
                    input_word_index <= '0;
                    record_done <= 1'b1;
                    state <= ST_READY;
                end

                default: state <= ST_WAIT_KEY;
            endcase
        end
    end

endmodule
