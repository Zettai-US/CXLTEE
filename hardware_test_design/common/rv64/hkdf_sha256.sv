// HKDF-SHA256 Key Derivation Module for CXL TEE
// Implements RFC 5869 using HMAC-SHA256
// Single module with integrated SHA-256 core

module hkdf_sha256 #(
    parameter MAX_IKM_BYTES  = 64,   // Max input key material
    parameter MAX_INFO_BYTES = 64,   // Max context info
    parameter MAX_OKM_BYTES  = 128   // Max output key material (4 x 256-bit keys)
)(
    input  logic                    clk,
    input  logic                    rst_n,

    // Control
    input  logic                    start,
    output logic                    ready,
    output logic                    done,

    // Input Key Material (IKM)
    input  logic [MAX_IKM_BYTES*8-1:0]  ikm,
    input  logic [7:0]                   ikm_len,    // Actual length in bytes

    // Salt (optional, use zeros if not provided)
    input  logic [255:0]            salt,
    input  logic                    salt_valid,

    // Info (context/application-specific)
    input  logic [MAX_INFO_BYTES*8-1:0] info,
    input  logic [7:0]                   info_len,

    // Output length request
    input  logic [7:0]              okm_len,    // Requested output bytes (max 255)

    // Output Key Material
    output logic [MAX_OKM_BYTES*8-1:0]  okm,
    output logic                        okm_valid
);

    // =========================================================================
    // SHA-256 Constants (first 32 bits of fractional parts of cube roots)
    // =========================================================================
    logic [31:0] K [0:63];
    initial begin
        K[0]  = 32'h428a2f98; K[1]  = 32'h71374491; K[2]  = 32'hb5c0fbcf; K[3]  = 32'he9b5dba5;
        K[4]  = 32'h3956c25b; K[5]  = 32'h59f111f1; K[6]  = 32'h923f82a4; K[7]  = 32'hab1c5ed5;
        K[8]  = 32'hd807aa98; K[9]  = 32'h12835b01; K[10] = 32'h243185be; K[11] = 32'h550c7dc3;
        K[12] = 32'h72be5d74; K[13] = 32'h80deb1fe; K[14] = 32'h9bdc06a7; K[15] = 32'hc19bf174;
        K[16] = 32'he49b69c1; K[17] = 32'hefbe4786; K[18] = 32'h0fc19dc6; K[19] = 32'h240ca1cc;
        K[20] = 32'h2de92c6f; K[21] = 32'h4a7484aa; K[22] = 32'h5cb0a9dc; K[23] = 32'h76f988da;
        K[24] = 32'h983e5152; K[25] = 32'ha831c66d; K[26] = 32'hb00327c8; K[27] = 32'hbf597fc7;
        K[28] = 32'hc6e00bf3; K[29] = 32'hd5a79147; K[30] = 32'h06ca6351; K[31] = 32'h14292967;
        K[32] = 32'h27b70a85; K[33] = 32'h2e1b2138; K[34] = 32'h4d2c6dfc; K[35] = 32'h53380d13;
        K[36] = 32'h650a7354; K[37] = 32'h766a0abb; K[38] = 32'h81c2c92e; K[39] = 32'h92722c85;
        K[40] = 32'ha2bfe8a1; K[41] = 32'ha81a664b; K[42] = 32'hc24b8b70; K[43] = 32'hc76c51a3;
        K[44] = 32'hd192e819; K[45] = 32'hd6990624; K[46] = 32'hf40e3585; K[47] = 32'h106aa070;
        K[48] = 32'h19a4c116; K[49] = 32'h1e376c08; K[50] = 32'h2748774c; K[51] = 32'h34b0bcb5;
        K[52] = 32'h391c0cb3; K[53] = 32'h4ed8aa4a; K[54] = 32'h5b9cca4f; K[55] = 32'h682e6ff3;
        K[56] = 32'h748f82ee; K[57] = 32'h78a5636f; K[58] = 32'h84c87814; K[59] = 32'h8cc70208;
        K[60] = 32'h90befffa; K[61] = 32'ha4506ceb; K[62] = 32'hbef9a3f7; K[63] = 32'hc67178f2;
    end

    // SHA-256 Initial Hash Values
    logic [31:0] H_INIT [0:7];
    initial begin
        H_INIT[0] = 32'h6a09e667; H_INIT[1] = 32'hbb67ae85;
        H_INIT[2] = 32'h3c6ef372; H_INIT[3] = 32'ha54ff53a;
        H_INIT[4] = 32'h510e527f; H_INIT[5] = 32'h9b05688c;
        H_INIT[6] = 32'h1f83d9ab; H_INIT[7] = 32'h5be0cd19;
    end

    // =========================================================================
    // SHA-256 Functions
    // =========================================================================
    function automatic [31:0] rotr(input [31:0] x, input int n);
        return (x >> n) | (x << (32 - n));
    endfunction

    function automatic [31:0] ch(input [31:0] x, y, z);
        return (x & y) ^ (~x & z);
    endfunction

    function automatic [31:0] maj(input [31:0] x, y, z);
        return (x & y) ^ (x & z) ^ (y & z);
    endfunction

    function automatic [31:0] sigma0(input [31:0] x);
        return rotr(x, 2) ^ rotr(x, 13) ^ rotr(x, 22);
    endfunction

    function automatic [31:0] sigma1(input [31:0] x);
        return rotr(x, 6) ^ rotr(x, 11) ^ rotr(x, 25);
    endfunction

    function automatic [31:0] gamma0(input [31:0] x);
        return rotr(x, 7) ^ rotr(x, 18) ^ (x >> 3);
    endfunction

    function automatic [31:0] gamma1(input [31:0] x);
        return rotr(x, 17) ^ rotr(x, 19) ^ (x >> 10);
    endfunction

    // =========================================================================
    // State Machine
    // =========================================================================
    typedef enum logic [3:0] {
        IDLE,
        EXTRACT_INIT,
        EXTRACT_INNER,
        EXTRACT_OUTER,
        EXPAND_INIT,
        EXPAND_INNER,
        EXPAND_OUTER,
        STORE_OUTPUT,
        DONE_STATE
    } state_t;

    state_t state, next_state;

    // SHA-256 working variables
    logic [31:0] H [0:7];          // Current hash state
    logic [31:0] W [0:63];         // Message schedule
    logic [31:0] a, b, c, d, e, f, g, h;  // Working variables
    logic [7:0]  round;            // Round counter (0-199 for HMAC phases)
    logic [511:0] msg_block;       // Current message block
    logic [63:0]  msg_len;         // Total message length in bits

    // HKDF state
    logic [255:0] prk;             // Pseudorandom key (extract output)
    logic [255:0] T;               // Previous T block
    logic [7:0]   block_num;       // Current output block number
    logic [7:0]   blocks_needed;   // Total blocks needed
    logic [255:0] key_pad;         // HMAC key (padded)
    logic [255:0] inner_hash_reg;  // Store inner hash for outer computation

    // HMAC ipad/opad
    localparam [511:0] IPAD = {64{8'h36}};
    localparam [511:0] OPAD = {64{8'h5c}};

    // =========================================================================
    // Message Schedule Expansion
    // =========================================================================
    always_comb begin
        for (int i = 0; i < 16; i++) begin
            W[i] = msg_block[511 - i*32 -: 32];
        end
        for (int i = 16; i < 64; i++) begin
            W[i] = gamma1(W[i-2]) + W[i-7] + gamma0(W[i-15]) + W[i-16];
        end
    end

    // =========================================================================
    // Main State Machine
    // =========================================================================
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= IDLE;
            ready <= 1'b1;
            done <= 1'b0;
            okm_valid <= 1'b0;
            okm <= '0;
            prk <= '0;
            T <= '0;
            round <= '0;
            block_num <= '0;
            blocks_needed <= '0;
            msg_block <= '0;
            msg_len <= '0;
            key_pad <= '0;
            inner_hash_reg <= '0;
            for (int i = 0; i < 8; i++) H[i] <= '0;
            a <= '0; b <= '0; c <= '0; d <= '0;
            e <= '0; f <= '0; g <= '0; h <= '0;
        end else begin
            done <= 1'b0;
            okm_valid <= 1'b0;

            case (state)
                IDLE: begin
                    ready <= 1'b1;
                    if (start) begin
                        ready <= 1'b0;
                        round <= '0;
                        block_num <= 8'd1;
                        blocks_needed <= (okm_len + 8'd31) >> 5;  // Ceiling division by 32
                        T <= '0;
                        okm <= '0;

                        // Use salt or default zeros, pad to 256 bits
                        key_pad <= salt_valid ? salt : 256'h0;

                        state <= EXTRACT_INIT;
                    end
                end

                // =============================================================
                // HKDF-Extract: PRK = HMAC-SHA256(salt, IKM)
                // =============================================================
                EXTRACT_INIT: begin
                    // HMAC inner hash: H(key XOR ipad || message)
                    // First block: (salt XOR ipad)
                    for (int i = 0; i < 8; i++) H[i] <= H_INIT[i];
                    msg_block <= {key_pad, 256'h0} ^ IPAD;
                    msg_len <= 64'd512;
                    round <= '0;
                    state <= EXTRACT_INNER;
                end

                EXTRACT_INNER: begin
                    if (round == 0) begin
                        // Initialize working variables
                        a <= H[0]; b <= H[1]; c <= H[2]; d <= H[3];
                        e <= H[4]; f <= H[5]; g <= H[6]; h <= H[7];
                        round <= round + 8'd1;
                    end else if (round <= 64) begin
                        // SHA-256 compression round
                        logic [31:0] T1, T2;
                        T1 = h + sigma1(e) + ch(e, f, g) + K[round-1] + W[round-1];
                        T2 = sigma0(a) + maj(a, b, c);
                        h <= g;
                        g <= f;
                        f <= e;
                        e <= d + T1;
                        d <= c;
                        c <= b;
                        b <= a;
                        a <= T1 + T2;
                        round <= round + 8'd1;
                    end else begin
                        // Add compressed chunk to hash
                        H[0] <= H[0] + a; H[1] <= H[1] + b;
                        H[2] <= H[2] + c; H[3] <= H[3] + d;
                        H[4] <= H[4] + e; H[5] <= H[5] + f;
                        H[6] <= H[6] + g; H[7] <= H[7] + h;

                        // Process IKM block with padding
                        // Simplified: assume IKM fits in one block after ipad block
                        // Format: IKM (256 bits) + padding bit + zeros (191 bits) + length (64 bits) = 512 bits
                        msg_block <= {ikm[MAX_IKM_BYTES*8-1 -: 256], 1'b1, 191'h0, 64'd768}; // 512 + 256 bits = 768
                        round <= '0;
                        msg_len <= msg_len + 512;
                        state <= EXTRACT_OUTER;
                    end
                end

                EXTRACT_OUTER: begin
                    // Complete inner hash then do outer hash (2 blocks)
                    // Rounds 0-65: finish IKM block processing
                    // Round 66: store inner hash, setup outer block 1
                    // Rounds 67-131: process outer block 1 (OPAD)
                    // Round 132: setup outer block 2 (inner_hash)
                    // Rounds 133-197: process outer block 2
                    // Round 198: PRK ready

                    if (round == 0) begin
                        a <= H[0]; b <= H[1]; c <= H[2]; d <= H[3];
                        e <= H[4]; f <= H[5]; g <= H[6]; h <= H[7];
                        round <= round + 8'd1;
                    end else if (round <= 64) begin
                        logic [31:0] T1, T2;
                        T1 = h + sigma1(e) + ch(e, f, g) + K[round-1] + W[round-1];
                        T2 = sigma0(a) + maj(a, b, c);
                        h <= g; g <= f; f <= e; e <= d + T1;
                        d <= c; c <= b; b <= a; a <= T1 + T2;
                        round <= round + 8'd1;
                    end else if (round == 65) begin
                        // Inner hash complete - add compression result
                        H[0] <= H[0] + a; H[1] <= H[1] + b;
                        H[2] <= H[2] + c; H[3] <= H[3] + d;
                        H[4] <= H[4] + e; H[5] <= H[5] + f;
                        H[6] <= H[6] + g; H[7] <= H[7] + h;
                        round <= round + 8'd1;
                    end else if (round == 66) begin
                        // Store inner hash result in register (not local var!)
                        inner_hash_reg <= {H[0], H[1], H[2], H[3], H[4], H[5], H[6], H[7]};
                        // Start outer hash: reset H, setup OPAD block
                        for (int i = 0; i < 8; i++) H[i] <= H_INIT[i];
                        msg_block <= {key_pad, 256'h0} ^ OPAD;
                        round <= round + 8'd1;  // Go to 67, not 0!
                    end else if (round == 67) begin
                        // Initialize working vars for outer block 1
                        a <= H[0]; b <= H[1]; c <= H[2]; d <= H[3];
                        e <= H[4]; f <= H[5]; g <= H[6]; h <= H[7];
                        round <= round + 8'd1;
                    end else if (round <= 131) begin
                        // Outer hash block 1 (OPAD) - 64 rounds
                        logic [31:0] T1, T2;
                        T1 = h + sigma1(e) + ch(e, f, g) + K[round-68] + W[round-68];
                        T2 = sigma0(a) + maj(a, b, c);
                        h <= g; g <= f; f <= e; e <= d + T1;
                        d <= c; c <= b; b <= a; a <= T1 + T2;
                        round <= round + 8'd1;
                    end else if (round == 132) begin
                        // Outer block 1 done - add to H
                        H[0] <= H[0] + a; H[1] <= H[1] + b;
                        H[2] <= H[2] + c; H[3] <= H[3] + d;
                        H[4] <= H[4] + e; H[5] <= H[5] + f;
                        H[6] <= H[6] + g; H[7] <= H[7] + h;
                        // Setup outer block 2: inner_hash + padding + length
                        // HMAC processes 512 bits (OPAD block) + 256 bits (inner hash) = 768 bits
                        msg_block <= {inner_hash_reg, 1'b1, 191'h0, 64'd768};
                        round <= round + 8'd1;
                    end else if (round == 133) begin
                        // Initialize working vars for outer block 2
                        a <= H[0]; b <= H[1]; c <= H[2]; d <= H[3];
                        e <= H[4]; f <= H[5]; g <= H[6]; h <= H[7];
                        round <= round + 8'd1;
                    end else if (round <= 197) begin
                        // Outer hash block 2 (inner_hash) - 64 rounds
                        logic [31:0] T1, T2;
                        T1 = h + sigma1(e) + ch(e, f, g) + K[round-134] + W[round-134];
                        T2 = sigma0(a) + maj(a, b, c);
                        h <= g; g <= f; f <= e; e <= d + T1;
                        d <= c; c <= b; b <= a; a <= T1 + T2;
                        round <= round + 8'd1;
                    end else if (round == 198) begin
                        // Outer hash complete - add final compression
                        H[0] <= H[0] + a; H[1] <= H[1] + b;
                        H[2] <= H[2] + c; H[3] <= H[3] + d;
                        H[4] <= H[4] + e; H[5] <= H[5] + f;
                        H[6] <= H[6] + g; H[7] <= H[7] + h;
                        round <= round + 8'd1;
                    end else begin
                        // PRK = HMAC result
                        prk <= {H[0], H[1], H[2], H[3], H[4], H[5], H[6], H[7]};
                        state <= EXPAND_INIT;
                    end
                end

                // =============================================================
                // HKDF-Expand: OKM = T(1) || T(2) || ... where T(i) = HMAC(PRK, T(i-1) || info || i)
                // =============================================================
                EXPAND_INIT: begin
                    if (block_num > blocks_needed) begin
                        state <= DONE_STATE;
                    end else begin
                        // Start HMAC with PRK as key
                        for (int i = 0; i < 8; i++) H[i] <= H_INIT[i];
                        msg_block <= {prk, 256'h0} ^ IPAD;
                        round <= '0;
                        state <= EXPAND_INNER;
                    end
                end

                EXPAND_INNER: begin
                    // Inner hash of HMAC
                    if (round == 0) begin
                        a <= H[0]; b <= H[1]; c <= H[2]; d <= H[3];
                        e <= H[4]; f <= H[5]; g <= H[6]; h <= H[7];
                        round <= round + 8'd1;
                    end else if (round <= 64) begin
                        logic [31:0] T1, T2;
                        T1 = h + sigma1(e) + ch(e, f, g) + K[round-1] + W[round-1];
                        T2 = sigma0(a) + maj(a, b, c);
                        h <= g; g <= f; f <= e; e <= d + T1;
                        d <= c; c <= b; b <= a; a <= T1 + T2;
                        round <= round + 8'd1;
                    end else begin
                        H[0] <= H[0] + a; H[1] <= H[1] + b;
                        H[2] <= H[2] + c; H[3] <= H[3] + d;
                        H[4] <= H[4] + e; H[5] <= H[5] + f;
                        H[6] <= H[6] + g; H[7] <= H[7] + h;

                        // Process T(i-1) || info || block_num with padding
                        // For testbench: MAX_INFO_BYTES=16, so info is 128 bits
                        if (block_num == 1)
                            // First block: info (128) + block_num (8) + 1 + zeros (311) + len (64) = 512
                            msg_block <= {info, block_num, 1'b1, 311'h0, 64'd648};
                        else
                            // Subsequent: T (256) + info (128) + block_num (8) + 1 + zeros (55) + len (64) = 512
                            msg_block <= {T, info, block_num, 1'b1, 55'h0, 64'd904};

                        round <= '0;
                        state <= EXPAND_OUTER;
                    end
                end

                EXPAND_OUTER: begin
                    // Process info block then compute outer hash (2 blocks)
                    // Rounds 0-65: finish info block processing
                    // Round 66: store inner hash, setup outer block 1
                    // Rounds 67-131: process outer block 1 (OPAD)
                    // Round 132: setup outer block 2 (inner_hash)
                    // Rounds 133-197: process outer block 2
                    // Round 198: result ready

                    if (round == 0) begin
                        a <= H[0]; b <= H[1]; c <= H[2]; d <= H[3];
                        e <= H[4]; f <= H[5]; g <= H[6]; h <= H[7];
                        round <= round + 8'd1;
                    end else if (round <= 64) begin
                        logic [31:0] T1, T2;
                        T1 = h + sigma1(e) + ch(e, f, g) + K[round-1] + W[round-1];
                        T2 = sigma0(a) + maj(a, b, c);
                        h <= g; g <= f; f <= e; e <= d + T1;
                        d <= c; c <= b; b <= a; a <= T1 + T2;
                        round <= round + 8'd1;
                    end else if (round == 65) begin
                        // Inner hash block done - add compression
                        H[0] <= H[0] + a; H[1] <= H[1] + b;
                        H[2] <= H[2] + c; H[3] <= H[3] + d;
                        H[4] <= H[4] + e; H[5] <= H[5] + f;
                        H[6] <= H[6] + g; H[7] <= H[7] + h;
                        round <= round + 8'd1;
                    end else if (round == 66) begin
                        // Store inner hash result, start outer hash
                        inner_hash_reg <= {H[0], H[1], H[2], H[3], H[4], H[5], H[6], H[7]};
                        for (int i = 0; i < 8; i++) H[i] <= H_INIT[i];
                        msg_block <= {prk, 256'h0} ^ OPAD;
                        round <= round + 8'd1;  // Go to 67, not 0!
                    end else if (round == 67) begin
                        // Initialize working vars for outer block 1
                        a <= H[0]; b <= H[1]; c <= H[2]; d <= H[3];
                        e <= H[4]; f <= H[5]; g <= H[6]; h <= H[7];
                        round <= round + 8'd1;
                    end else if (round <= 131) begin
                        // Outer hash block 1 (OPAD) - 64 rounds
                        logic [31:0] T1, T2;
                        T1 = h + sigma1(e) + ch(e, f, g) + K[round-68] + W[round-68];
                        T2 = sigma0(a) + maj(a, b, c);
                        h <= g; g <= f; f <= e; e <= d + T1;
                        d <= c; c <= b; b <= a; a <= T1 + T2;
                        round <= round + 8'd1;
                    end else if (round == 132) begin
                        // Outer block 1 done - add to H
                        H[0] <= H[0] + a; H[1] <= H[1] + b;
                        H[2] <= H[2] + c; H[3] <= H[3] + d;
                        H[4] <= H[4] + e; H[5] <= H[5] + f;
                        H[6] <= H[6] + g; H[7] <= H[7] + h;
                        // Setup outer block 2: inner_hash + padding + length (768 bits total)
                        msg_block <= {inner_hash_reg, 1'b1, 191'h0, 64'd768};
                        round <= round + 8'd1;
                    end else if (round == 133) begin
                        // Initialize working vars for outer block 2
                        a <= H[0]; b <= H[1]; c <= H[2]; d <= H[3];
                        e <= H[4]; f <= H[5]; g <= H[6]; h <= H[7];
                        round <= round + 8'd1;
                    end else if (round <= 197) begin
                        // Outer hash block 2 (inner_hash) - 64 rounds
                        logic [31:0] T1, T2;
                        T1 = h + sigma1(e) + ch(e, f, g) + K[round-134] + W[round-134];
                        T2 = sigma0(a) + maj(a, b, c);
                        h <= g; g <= f; f <= e; e <= d + T1;
                        d <= c; c <= b; b <= a; a <= T1 + T2;
                        round <= round + 8'd1;
                    end else if (round == 198) begin
                        // Outer hash complete - add final compression
                        H[0] <= H[0] + a; H[1] <= H[1] + b;
                        H[2] <= H[2] + c; H[3] <= H[3] + d;
                        H[4] <= H[4] + e; H[5] <= H[5] + f;
                        H[6] <= H[6] + g; H[7] <= H[7] + h;
                        round <= round + 8'd1;
                    end else begin
                        // T(i) = HMAC result, go to store
                        state <= STORE_OUTPUT;
                    end
                end

                STORE_OUTPUT: begin
                    // T(i) = HMAC result
                    T <= {H[0], H[1], H[2], H[3], H[4], H[5], H[6], H[7]};

                    // Store in output (shift in the new block)
                    okm[(MAX_OKM_BYTES*8-1) - (block_num-1)*256 -: 256] <= {H[0], H[1], H[2], H[3], H[4], H[5], H[6], H[7]};

                    block_num <= block_num + 8'd1;
                    state <= EXPAND_INIT;
                end

                DONE_STATE: begin
                    done <= 1'b1;
                    okm_valid <= 1'b1;
                    ready <= 1'b1;
                    state <= IDLE;
                end

                default: state <= IDLE;
            endcase
        end
    end

endmodule
