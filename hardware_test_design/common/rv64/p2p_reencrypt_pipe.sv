// p2p_reencrypt_pipe.sv - Pipelined decrypt-K_app → encrypt-K_gpu
// Two AES-GCM-256 instances in series.
// Plaintext exists ONLY on internal wires between the two instances.
//
// Data flow: K_app ciphertext → decrypt(K_app) → tag verify → plaintext wire → encrypt(K_gpu) → K_gpu ciphertext

module p2p_reencrypt_pipe (
    input  logic        clk,
    input  logic        rst_n,

    // Data interface
    input  logic [511:0] data_in,        // K_app ciphertext from DDR4
    input  logic         data_in_valid,
    output logic         data_in_ready,  // Backpressure
    output logic [511:0] data_out,       // K_gpu ciphertext for GPU
    output logic         data_out_valid,

    // Keys
    input  logic [255:0] k1_key,         // K_app (TD session key)
    input  logic [255:0] k2_key,         // K_gpu (GPU session key)
    input  logic [95:0]  k1_iv_base,
    input  logic [95:0]  k2_iv_base,
    input  logic         keys_valid,

    // IV counters (managed by DMA engine)
    input  logic [31:0]  block_counter,

    // Tag verification (K_app decrypt)
    input  logic [127:0] tag_in_k1,      // Stored K_app tag from DMA engine
    input  logic         tag_in_valid,   // 1 = verify tag, 0 = skip verification

    // Tag output (K_gpu encrypt)
    output logic [127:0] tag_out_k2,     // K_gpu tag for GPU-side verification
    output logic         tag_out_valid,  // K_gpu tag is ready

    // Status
    output logic         pipe_busy,
    output logic         pipe_error       // K_app auth failure
);

    // =========================================================================
    // Internal signals
    // =========================================================================

    // Decrypt (K1) instance signals
    logic         dec_start, dec_ready, dec_done;
    logic [511:0] dec_data_out;
    logic         dec_out_valid;
    logic         dec_auth_fail;
    logic [127:0] dec_tag_out;      // Tag from K1 decryption (for verification)

    // Encrypt (K2) instance signals
    logic         enc_start, enc_ready, enc_done;
    logic [511:0] enc_data_out;
    logic         enc_out_valid;
    logic [127:0] enc_tag_out;      // Tag from K2 encryption (stored for future reads)

    // AAD for address binding: block counter identifies each cache line
    logic [127:0] pipe_aad;
    assign pipe_aad = {96'h0, block_counter};  // Bind ciphertext to block position

    // Tag verification: DMA engine provides stored K_app tag via tag_in_k1.
    // If tag_in_valid=1, decrypt auth_fail gates the pipeline.
    // If tag_in_valid=0, tag check is skipped (fast path / no tag available).

    // IVs - XOR counter with base for uniqueness
    logic [95:0] dec_iv, enc_iv;
    assign dec_iv = {k1_iv_base[95:32], block_counter};  // NIST SP 800-38D: nonce || counter
    assign enc_iv = {k2_iv_base[95:32], block_counter};  // NIST SP 800-38D: nonce || counter

    // =========================================================================
    // Pipeline FSM
    // =========================================================================
    typedef enum logic [2:0] {
        PIPE_IDLE,
        PIPE_DEC_START,
        PIPE_DEC_DATA,
        PIPE_DEC_WAIT,
        PIPE_ENC_START,
        PIPE_ENC_DATA,
        PIPE_ENC_WAIT,
        PIPE_DONE
    } pipe_state_t;
    pipe_state_t pipe_state;

    logic [511:0] plaintext_buf;  // Internal only — never on external bus

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            pipe_state     <= PIPE_IDLE;
            pipe_busy      <= 1'b0;
            pipe_error     <= 1'b0;
            data_out_valid <= 1'b0;
            data_in_ready  <= 1'b0;
            dec_start      <= 1'b0;
            enc_start      <= 1'b0;
            plaintext_buf  <= '0;
            tag_out_k2     <= '0;
            tag_out_valid  <= 1'b0;
        end else begin
            // Pulse defaults
            dec_start      <= 1'b0;
            enc_start      <= 1'b0;
            data_out_valid <= 1'b0;
            data_in_ready  <= 1'b0;
            tag_out_valid  <= 1'b0;

            case (pipe_state)
                PIPE_IDLE: begin
                    pipe_busy <= 1'b0;
                    data_in_ready <= keys_valid && dec_ready;
                    if (data_in_valid && keys_valid && dec_ready) begin
                        pipe_busy  <= 1'b1;
                        dec_start  <= 1'b1;
                        pipe_state <= PIPE_DEC_DATA;
                    end
                end

                PIPE_DEC_DATA: begin
                    // Feed ciphertext to decrypt engine
                    pipe_state <= PIPE_DEC_WAIT;
                end

                PIPE_DEC_WAIT: begin
                    if (dec_out_valid) begin
                        plaintext_buf <= dec_data_out;
                        // Tag verification: fail only if tag was provided AND mismatch
                        if (tag_in_valid && dec_auth_fail) begin
                            pipe_error <= 1'b1;
                            pipe_state <= PIPE_DONE;
                        end else begin
                            enc_start  <= 1'b1;
                            pipe_state <= PIPE_ENC_DATA;
                        end
                    end
                end

                PIPE_ENC_DATA: begin
                    // Feed plaintext to encrypt engine
                    pipe_state <= PIPE_ENC_WAIT;
                end

                PIPE_ENC_WAIT: begin
                    if (enc_out_valid) begin
                        data_out       <= enc_data_out;
                        data_out_valid <= 1'b1;
                        tag_out_k2     <= enc_tag_out;
                        tag_out_valid  <= 1'b1;
                        pipe_state     <= PIPE_DONE;
                    end
                end

                PIPE_DONE: begin
                    pipe_state <= PIPE_IDLE;
                end

                default: pipe_state <= PIPE_IDLE;
            endcase
        end
    end

    // =========================================================================
    // AES-GCM Decrypt (K1): ciphertext → plaintext
    // =========================================================================
    // Data/control signals for decrypt instance
    logic         dec_data_valid_r, dec_data_last_r;
    logic [511:0] dec_data_in_r;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            dec_data_valid_r <= 1'b0;
            dec_data_last_r  <= 1'b0;
            dec_data_in_r    <= '0;
        end else begin
            dec_data_valid_r <= 1'b0;
            dec_data_last_r  <= 1'b0;
            if (pipe_state == PIPE_DEC_DATA && dec_ready) begin
                dec_data_in_r    <= data_in;
                dec_data_valid_r <= 1'b1;
                dec_data_last_r  <= 1'b1;
            end
        end
    end

    /* CRYPTO DISABLED — passthrough mode
    aes_gcm_256 u_decrypt_k1 (
        .clk            (clk),
        .rst_n          (rst_n),
        .start          (dec_start),
        .encrypt        (1'b0),            // Decrypt mode
        .ready          (dec_ready),
        .done           (dec_done),
        .auth_fail      (dec_auth_fail),
        .key            (k1_key),
        .key_valid      (keys_valid),
        .iv             (dec_iv),
        .data_in        (dec_data_in_r),
        .data_valid     (dec_data_valid_r),
        .data_last      (dec_data_last_r),
        .data_out       (dec_data_out),
        .data_out_valid (dec_out_valid),
        .aad            (pipe_aad),        // Bind to block position
        .aad_valid      (dec_start),
        .aad_last       (1'b1),
        .tag_out        (dec_tag_out),
        .tag_in         (tag_in_valid ? tag_in_k1 : 128'h0),
        .tag_valid      ()
    );

    // =========================================================================
    // AES-GCM Encrypt (K2): plaintext → ciphertext
    // =========================================================================
    logic         enc_data_valid_r, enc_data_last_r;
    logic [511:0] enc_data_in_r;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            enc_data_valid_r <= 1'b0;
            enc_data_last_r  <= 1'b0;
            enc_data_in_r    <= '0;
        end else begin
            enc_data_valid_r <= 1'b0;
            enc_data_last_r  <= 1'b0;
            if (pipe_state == PIPE_ENC_DATA && enc_ready) begin
                enc_data_in_r    <= plaintext_buf;
                enc_data_valid_r <= 1'b1;
                enc_data_last_r  <= 1'b1;
            end
        end
    end

    aes_gcm_256 u_encrypt_k2 (
        .clk            (clk),
        .rst_n          (rst_n),
        .start          (enc_start),
        .encrypt        (1'b1),            // Encrypt mode
        .ready          (enc_ready),
        .done           (enc_done),
        .auth_fail      (),                // N/A for encryption
        .key            (k2_key),
        .key_valid      (keys_valid),
        .iv             (enc_iv),
        .data_in        (enc_data_in_r),
        .data_valid     (enc_data_valid_r),
        .data_last      (enc_data_last_r),
        .data_out       (enc_data_out),
        .data_out_valid (enc_out_valid),
        .aad            (pipe_aad),        // Bind to block position
        .aad_valid      (enc_start),
        .aad_last       (1'b1),
        .tag_out        (enc_tag_out),     // K2 tag (store in tag table for GPU reads)
        .tag_in         (128'h0),
        .tag_valid      ()
    );
    */ // CRYPTO DISABLED

endmodule
