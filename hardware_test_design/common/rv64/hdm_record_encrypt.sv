// Re-encrypt an already authenticated plaintext record for the GPU session.
// Output is a complete v1 record: 8 header words, ciphertext, then tag low/high.

`timescale 1ns/1ps

module hdm_record_encrypt #(
    parameter int MAX_RECORD_BYTES = 4096,
    parameter bit GPU_NATIVE_OUTPUT = 1'b0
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
    logic rst_n_local;

    reset_sync u_rst_sync_local (
        .clk        (clk),
        .rst_n_async(rst_n),
        .rst_n_sync (rst_n_local)
    );


    localparam int MAX_CHUNKS = MAX_RECORD_BYTES / 64;
    localparam int MAX_WORDS = MAX_RECORD_BYTES / 8;
    localparam int CHUNK_W = MAX_CHUNKS <= 1 ? 1 : $clog2(MAX_CHUNKS);
    localparam int CHUNK_COUNT_W = $clog2(MAX_CHUNKS + 1);

    function automatic logic [CHUNK_COUNT_W-1:0] clamp_chunk_count(
        input logic [CHUNK_COUNT_W-1:0] count
    );
        if (count > CHUNK_COUNT_W'(MAX_CHUNKS))
            clamp_chunk_count = CHUNK_COUNT_W'(MAX_CHUNKS);
        else
            clamp_chunk_count = count;
    endfunction

    initial begin
        if (MAX_RECORD_BYTES < 64 || MAX_RECORD_BYTES > 65535)
            $error("MAX_RECORD_BYTES must be in [64, 65535]");
        if ((MAX_RECORD_BYTES % 64) != 0)
            $error("MAX_RECORD_BYTES must be 64-byte aligned");
    end

    typedef enum logic [4:0] {
        ST_WAIT_KEY,
        ST_KEY_EXPAND,
        ST_READY,
        ST_COLLECT,
        ST_START,
        ST_AAD,
        ST_READ_PLAIN,
        ST_LATCH_PLAIN,
        ST_DATA,
        ST_WAIT_DATA,
        ST_WAIT_TAG,
        ST_OUT_HEADER,
        ST_READ_CIPHER,
        ST_LATCH_CIPHER,
        ST_OUT_CIPHER_WORDS,
        ST_OUT_TAG_LOW,
        ST_OUT_TAG_HIGH,
        ST_SCRUB
    } state_t;

    state_t state;

    logic [511:0] plaintext_assemble;
    logic [511:0] plaintext_chunk_reg;
    (* altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [511:0] ciphertext_output_chunk;
    logic [511:0] aad_latched;
    logic [95:0] nonce_latched;
    logic [127:0] tag_latched;
    logic [15:0] chunks;
    logic [15:0] input_word_count;
    logic [2:0] input_word_in_chunk;
    logic [CHUNK_COUNT_W-1:0] plaintext_occupied_count;
    logic [CHUNK_COUNT_W-1:0] ciphertext_occupied_count;
    logic [CHUNK_W-1:0] crypto_chunk_index;
    logic [CHUNK_W-1:0] output_chunk_index;
    logic [2:0] aad_index;
    logic [2:0] output_word_index;
    logic [CHUNK_W-1:0] scrub_index;
    logic [CHUNK_COUNT_W-1:0] scrub_limit;
    logic scrub_active;
    logic scrub_return_ready;
    logic zeroize_seen;
    (* preserve, dont_merge,
       altera_attribute = "-name MAX_FANOUT 64" *)
    logic zeroize_request;
    logic zeroize_armed;
    // Localize lifecycle/key admission before it reaches the AES/GHASH
    // launch logic.  The raw zeroize level still closes the public interface;
    // this register only removes the long policy-control timing path.
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 8" *)
    logic keys_valid_local_q;

    always_ff @(posedge clk or negedge rst_n_local) begin : register_keys_valid_local
        if (!rst_n_local || zeroize || zeroize_request)
            keys_valid_local_q <= 1'b0;
        else
            keys_valid_local_q <= keys_valid;
    end

    logic plain_ram_wr_en;
    logic [CHUNK_W-1:0] plain_ram_wr_addr;
    logic [511:0] plain_ram_wr_data;
    logic plain_ram_rd_en;
    logic [CHUNK_W-1:0] plain_ram_rd_addr;
    logic [511:0] plain_ram_rd_data;

    logic cipher_ram_wr_en;
    logic [CHUNK_W-1:0] cipher_ram_wr_addr;
    logic [511:0] cipher_ram_wr_data;
    logic cipher_ram_rd_en;
    logic [CHUNK_W-1:0] cipher_ram_rd_addr;
    logic [511:0] cipher_ram_rd_data;

    logic aes_ready;
    logic aes_auth_fail_unused;
    logic aes_auth_valid_unused;
    logic aes_done_unused;
    logic aes_data_ready;
    logic aes_data_out_valid;
    logic aes_aad_ready;
    logic [511:0] aes_data_out;
    logic [127:0] aes_tag_out;
    logic aes_tag_valid;
    logic aes_key_valid;

    wire record_fire = record_valid && record_ready;
    wire data_fire = data_valid && data_ready;
    wire aes_data_fire = state == ST_DATA && aes_data_ready;
    wire aes_aad_fire = state == ST_AAD && aes_aad_ready;
    wire out_fire = out_valid && out_ready;
    wire interface_open = rst_n_local && !zeroize && !scrub_active && zeroize_done;
    wire [15:0] expected_word_count = chunks << 3;
    wire accepting_expected_word =
        input_word_count < expected_word_count &&
        input_word_count < 16'(MAX_WORDS);

    assign aes_key_valid = !zeroize_request && zeroize_done && !scrub_active &&
                           state == ST_WAIT_KEY && keys_valid_local_q;
    assign record_ready = interface_open && state == ST_READY;
    assign data_ready = interface_open && state == ST_COLLECT &&
                        accepting_expected_word;
    assign out_valid = interface_open &&
                       (state == ST_OUT_HEADER ||
                        state == ST_OUT_CIPHER_WORDS ||
                        state == ST_OUT_TAG_LOW ||
                        state == ST_OUT_TAG_HIGH);

    always_comb begin
        out_data = 64'h0;
        if (out_valid) begin
            case (state)
                ST_OUT_HEADER:
                    out_data = aad_latched[output_word_index*64 +: 64];
                ST_OUT_CIPHER_WORDS:
                    out_data = ciphertext_output_chunk[
                        output_word_index*64 +: 64];
                ST_OUT_TAG_LOW:
                    out_data = tag_latched[63:0];
                ST_OUT_TAG_HIGH:
                    out_data = tag_latched[127:64];
                default:
                    out_data = 64'h0;
            endcase
        end
    end

    always_comb begin
        plain_ram_wr_en = 1'b0;
        plain_ram_wr_addr = '0;
        // The write enable owns handshake qualification. Keep ready/valid
        // feedback out of the 512-bit RAM data mux; scrub/consume states
        // always select zero regardless of the external payload.
        plain_ram_wr_data = state == ST_COLLECT ?
            {data, plaintext_assemble[447:0]} : '0;
        plain_ram_rd_en = 1'b0;
        plain_ram_rd_addr = '0;
        cipher_ram_wr_en = 1'b0;
        cipher_ram_wr_addr = '0;
        cipher_ram_wr_data = state == ST_WAIT_DATA ? aes_data_out : '0;
        cipher_ram_rd_en = 1'b0;
        cipher_ram_rd_addr = '0;

        // A scrub erases one complete plaintext chunk and one complete
        // ciphertext chunk every cycle. It owns both write ports exclusively.
        if (scrub_active && state == ST_SCRUB) begin
            plain_ram_wr_en = 1'b1;
            plain_ram_wr_addr = scrub_index;
            cipher_ram_wr_en = 1'b1;
            cipher_ram_wr_addr = scrub_index;
        end else if (!zeroize_request) begin
            if (state == ST_COLLECT && data_fire &&
                input_word_in_chunk == 3'd7) begin
                plain_ram_wr_en = 1'b1;
                plain_ram_wr_addr = CHUNK_W'(plaintext_occupied_count);
            end else if (state == ST_LATCH_PLAIN) begin
                plain_ram_wr_en = 1'b1;
                plain_ram_wr_addr = crypto_chunk_index;
            end

            if (state == ST_READ_PLAIN) begin
                plain_ram_rd_en = 1'b1;
                plain_ram_rd_addr = crypto_chunk_index;
            end

            // The AES result is already one complete storage line. Never
            // serialize it through a 64-bit register bank.
            if (state == ST_WAIT_DATA && aes_data_out_valid) begin
                cipher_ram_wr_en = 1'b1;
                cipher_ram_wr_addr = crypto_chunk_index;
            end else if (state == ST_LATCH_CIPHER) begin
                cipher_ram_wr_en = 1'b1;
                cipher_ram_wr_addr = output_chunk_index;
            end

            if (state == ST_READ_CIPHER) begin
                cipher_ram_rd_en = 1'b1;
                cipher_ram_rd_addr = output_chunk_index;
            end
        end
    end

    cxltee_secure_sync_ram #(
        .WIDTH(512),
        .DEPTH(MAX_CHUNKS)
    ) u_plaintext_chunk_ram (
        .clk                    (clk),
        .wr_en                  (plain_ram_wr_en),
        .wr_addr                (plain_ram_wr_addr),
        .wr_data                (plain_ram_wr_data),
        .rd_en                  (plain_ram_rd_en),
        .rd_addr                (plain_ram_rd_addr),
        .rd_data                (plain_ram_rd_data)
    );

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

    aes_gcm_256 u_k2_encrypt (
        .clk             (clk),
        .rst_n           (rst_n_local),
        .zeroize         (zeroize_request),
        .start           (state == ST_START),
        .encrypt         (1'b1),
        .ready           (aes_ready),
        .done            (aes_done_unused),
        .auth_fail       (aes_auth_fail_unused),
        .auth_valid      (aes_auth_valid_unused),
        .key             (k2_key),
        .key_valid       (aes_key_valid),
        .iv              (nonce_latched),
        .data_in         (plaintext_chunk_reg),
        .data_valid      (state == ST_DATA),
        .data_ready      (aes_data_ready),
        .data_last       (crypto_chunk_index ==
                          CHUNK_W'(chunks - 16'd1)),
        .data_blocks     (3'd4),
        .data_out        (aes_data_out),
        .data_out_valid  (aes_data_out_valid),
        .aad             (aad_latched[aad_index*128 +: 128]),
        .aad_valid       (!GPU_NATIVE_OUTPUT && state == ST_AAD),
        .aad_ready       (aes_aad_ready),
        .aad_last        (aad_index == 3'd3),
        .tag_out         (aes_tag_out),
        .tag_in          (128'h0),
        .tag_valid       (aes_tag_valid)
    );

    // The output buffer is observed only in ST_OUT_CIPHER_WORDS.
    // Load before entering that phase, hold through every stalled word,
    // then clear in an existing non-cipher phase. Raw close still masks
    // the public interface on its original edge; zeroize priority is exact.
    always_ff @(posedge clk or negedge rst_n_local) begin : phase_local_cipher_output
        if (!rst_n_local)
            ciphertext_output_chunk <= '0;
        else if (zeroize_request && !zeroize_seen)
            ciphertext_output_chunk <= '0;
        else if (!scrub_active && !zeroize_request) begin
            if (state == ST_LATCH_CIPHER)
                ciphertext_output_chunk <= cipher_ram_rd_data;
            else if (state != ST_OUT_CIPHER_WORDS)
                ciphertext_output_chunk <= '0;
        end
    end

    always_ff @(posedge clk or negedge rst_n_local) begin
        if (!rst_n_local) begin
            state <= ST_SCRUB;
            plaintext_assemble <= '0;
            plaintext_chunk_reg <= '0;
            aad_latched <= '0;
            nonce_latched <= '0;
            tag_latched <= '0;
            chunks <= '0;
            input_word_count <= '0;
            input_word_in_chunk <= '0;
            plaintext_occupied_count <= '0;
            ciphertext_occupied_count <= '0;
            crypto_chunk_index <= '0;
            output_chunk_index <= '0;
            aad_index <= '0;
            output_word_index <= '0;
            scrub_index <= '0;
            scrub_limit <= CHUNK_COUNT_W'(MAX_CHUNKS);
            scrub_active <= 1'b1;
            scrub_return_ready <= 1'b0;
            zeroize_seen <= 1'b0;
            zeroize_request <= 1'b0;
            zeroize_armed <= 1'b1;
            zeroize_done <= 1'b0;
            record_done <= 1'b0;
            error_status <= '0;
        end else begin
            record_done <= 1'b0;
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
            if (clear_error)
                error_status <= '0;

            if (zeroize_request && !zeroize_seen) begin
                zeroize_seen <= 1'b1;
                scrub_return_ready <= 1'b0;
                plaintext_assemble <= '0;
                plaintext_chunk_reg <= '0;
                aad_latched <= '0;
                nonce_latched <= '0;
                tag_latched <= '0;
                chunks <= '0;
                input_word_count <= '0;
                input_word_in_chunk <= '0;
                crypto_chunk_index <= '0;
                output_chunk_index <= '0;
                aad_index <= '0;
                output_word_index <= '0;
                error_status <= '0;

                // Reset's full-depth scrub has priority over the first held
                // translator zeroize. Never narrow or restart that scrub.
                if (!scrub_active) begin
                    scrub_index <= '0;
                    if (clamp_chunk_count(plaintext_occupied_count) >=
                        clamp_chunk_count(ciphertext_occupied_count))
                        scrub_limit <=
                            clamp_chunk_count(plaintext_occupied_count);
                    else
                        scrub_limit <=
                            clamp_chunk_count(ciphertext_occupied_count);
                    if (plaintext_occupied_count == '0 &&
                        ciphertext_occupied_count == '0) begin
                        scrub_active <= 1'b0;
                        zeroize_done <= 1'b1;
                        state <= ST_WAIT_KEY;
                    end else begin
                        scrub_active <= 1'b1;
                        zeroize_done <= 1'b0;
                        state <= ST_SCRUB;
                    end
                end
                plaintext_occupied_count <= '0;
                ciphertext_occupied_count <= '0;
            end

            if (scrub_active) begin
                if (CHUNK_COUNT_W'(scrub_index) +
                    CHUNK_COUNT_W'(1) >= scrub_limit) begin
                    scrub_index <= '0;
                    scrub_limit <= '0;
                    scrub_active <= 1'b0;
                    zeroize_done <= 1'b1;
                    plaintext_occupied_count <= '0;
                    ciphertext_occupied_count <= '0;
                    if (scrub_return_ready && !zeroize_request)
                        state <= ST_READY;
                    else
                        state <= ST_WAIT_KEY;
                    scrub_return_ready <= 1'b0;
                end else begin
                    scrub_index <= scrub_index + 1'b1;
                end
            end else if (!zeroize_request) begin
                case (state)
                    ST_WAIT_KEY: begin
                        if (keys_valid_local_q)
                            state <= ST_KEY_EXPAND;
                    end

                    ST_KEY_EXPAND: begin
                        if (aes_ready)
                            state <= ST_READY;
                    end

                    ST_READY: begin
                        input_word_count <= '0;
                        input_word_in_chunk <= '0;
                        plaintext_assemble <= '0;
                        plaintext_occupied_count <= '0;
                        ciphertext_occupied_count <= '0;
                        if (record_fire) begin
                            if (record_length == 16'd0 ||
                                record_length > 16'(MAX_RECORD_BYTES) ||
                                record_length[5:0] != 6'h00 ||
                                (GPU_NATIVE_OUTPUT && record_length != 16'd4096)) begin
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
                            // The only legal terminal is the declared final
                            // word. Early data_last and a missing data_last at
                            // that boundary both cancel before AES can start.
                            if (data_last !=
                                (input_word_count + 16'd1 ==
                                 expected_word_count)) begin
                                error_status[1] <= 1'b1;
                                plaintext_assemble <= '0;
                                plaintext_chunk_reg <= '0;
                                aad_latched <= '0;
                                nonce_latched <= '0;
                                tag_latched <= '0;
                                chunks <= '0;
                                input_word_count <= '0;
                                input_word_in_chunk <= '0;
                                crypto_chunk_index <= '0;
                                output_chunk_index <= '0;
                                aad_index <= '0;
                                output_word_index <= '0;
                                ciphertext_occupied_count <= '0;

                                // A lane-7 transfer commits this cycle in the
                                // RAM write process, so include it in the
                                // scrub high-water. A partial local chunk has
                                // no RAM footprint and only needs register
                                // clearing.
                                if (plaintext_occupied_count != '0 ||
                                    input_word_in_chunk == 3'd7) begin
                                    scrub_index <= '0;
                                    if (input_word_in_chunk == 3'd7)
                                        scrub_limit <= clamp_chunk_count(
                                            plaintext_occupied_count + 1'b1);
                                    else
                                        scrub_limit <= clamp_chunk_count(
                                            plaintext_occupied_count);
                                    scrub_active <= 1'b1;
                                    scrub_return_ready <= 1'b1;
                                    zeroize_done <= 1'b0;
                                    state <= ST_SCRUB;
                                end else begin
                                    scrub_index <= '0;
                                    scrub_limit <= '0;
                                    scrub_active <= 1'b0;
                                    scrub_return_ready <= 1'b0;
                                    zeroize_done <= 1'b1;
                                    state <= ST_READY;
                                end
                                plaintext_occupied_count <= '0;
                            end else begin
                                plaintext_assemble[
                                    input_word_in_chunk*64 +: 64] <= data;
                                input_word_count <=
                                    input_word_count + 16'd1;
                                if (input_word_in_chunk == 3'd7) begin
                                    input_word_in_chunk <= '0;
                                    plaintext_assemble <= '0;
                                    plaintext_occupied_count <=
                                        clamp_chunk_count(
                                            plaintext_occupied_count + 1'b1);
                                end else begin
                                    input_word_in_chunk <=
                                        input_word_in_chunk + 3'd1;
                                end
                                if (data_last) begin
                                    crypto_chunk_index <= '0;
                                    state <= ST_START;
                                end
                            end
                        end
                    end

                    ST_START: begin
                        if (aes_ready) begin
                            aad_index <= '0;
                            state <= GPU_NATIVE_OUTPUT ? ST_READ_PLAIN : ST_AAD;
                        end
                    end

                    ST_AAD: begin
                        if (aes_aad_fire) begin
                            if (aad_index == 3'd3) begin
                                crypto_chunk_index <= '0;
                                state <= ST_READ_PLAIN;
                            end else begin
                                aad_index <= aad_index + 3'd1;
                            end
                        end
                    end

                    ST_READ_PLAIN: begin
                        state <= ST_LATCH_PLAIN;
                    end

                    ST_LATCH_PLAIN: begin
                        plaintext_chunk_reg <= plain_ram_rd_data;
                        state <= ST_DATA;
                    end

                    ST_DATA: begin
                        if (aes_data_fire)
                            state <= ST_WAIT_DATA;
                    end

                    ST_WAIT_DATA: begin
                        if (aes_data_out_valid) begin
                            ciphertext_occupied_count <=
                                clamp_chunk_count(
                                    ciphertext_occupied_count + 1'b1);
                            plaintext_chunk_reg <= '0;
                            if (crypto_chunk_index ==
                                CHUNK_W'(chunks - 16'd1)) begin
                                state <= ST_WAIT_TAG;
                            end else begin
                                crypto_chunk_index <=
                                    crypto_chunk_index + 1'b1;
                                state <= ST_READ_PLAIN;
                            end
                        end
                    end

                    ST_WAIT_TAG: begin
                        if (aes_tag_valid) begin
                            tag_latched <= aes_tag_out;
                            output_word_index <= '0;
                            output_chunk_index <= '0;
                            state <= GPU_NATIVE_OUTPUT ? ST_READ_CIPHER : ST_OUT_HEADER;
                        end
                    end

                    ST_OUT_HEADER: begin
                        if (out_fire) begin
                            if (output_word_index == 3'd7) begin
                                output_word_index <= '0;
                                output_chunk_index <= '0;
                                state <= ST_READ_CIPHER;
                            end else begin
                                output_word_index <=
                                    output_word_index + 3'd1;
                            end
                        end
                    end

                    ST_READ_CIPHER: begin
                        state <= ST_LATCH_CIPHER;
                    end

                    ST_LATCH_CIPHER: begin
                        state <= ST_OUT_CIPHER_WORDS;
                    end

                    ST_OUT_CIPHER_WORDS: begin
                        if (out_fire) begin
                            if (output_word_index == 3'd7) begin
                                output_word_index <= '0;
                                if (output_chunk_index ==
                                    CHUNK_W'(chunks - 16'd1)) begin
                                    state <= ST_OUT_TAG_LOW;
                                end else begin
                                    output_chunk_index <=
                                        output_chunk_index + 1'b1;
                                    state <= ST_READ_CIPHER;
                                end
                            end else begin
                                output_word_index <=
                                    output_word_index + 3'd1;
                            end
                        end
                    end

                    ST_OUT_TAG_LOW: begin
                        if (out_fire)
                            state <= ST_OUT_TAG_HIGH;
                    end

                    ST_OUT_TAG_HIGH: begin
                        if (out_fire) begin
                            aad_latched <= '0;
                            nonce_latched <= '0;
                            tag_latched <= '0;
                            chunks <= '0;
                            input_word_count <= '0;
                            plaintext_occupied_count <= '0;
                            ciphertext_occupied_count <= '0;
                            record_done <= 1'b1;
                            state <= ST_READY;
                        end
                    end

                    ST_SCRUB: begin
                        state <= ST_SCRUB;
                    end

                    default: begin
                        state <= ST_WAIT_KEY;
                    end
                endcase
            end
        end
    end

endmodule
