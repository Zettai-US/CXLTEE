// AES-GCM-256 Encryption Engine for CXL TEE
// Iterative AES with a pipelined four-block GHASH datapath
// Supports both encryption and decryption with authentication
//
// Standards: NIST SP 800-38D (GCM), FIPS 197 (AES)

module aes_gcm_256 #(
    parameter DATA_WIDTH = 512,    // CXL data width (4 x 128-bit AES blocks)
    parameter KEY_WIDTH  = 256,    // AES-256
    parameter IV_WIDTH   = 96,     // Standard GCM IV
    parameter TAG_WIDTH  = 128     // Authentication tag
)(
    input  logic                    clk,
    input  logic                    rst_n,
    input  logic                    zeroize,       // Synchronous, highest priority

    // Control interface
    input  logic                    start,          // Start operation
    input  logic                    encrypt,        // 1=encrypt, 0=decrypt
    output logic                    ready,          // Ready for new operation
    output logic                    done,           // Operation complete
    output logic                    auth_fail,      // Authentication failed (decrypt only)
    output logic                    auth_valid,     // Final decrypt authentication verdict

    // Key and IV
    input  logic [KEY_WIDTH-1:0]    key,
    input  logic                    key_valid,      // Load new key (triggers key expansion)
    input  logic [IV_WIDTH-1:0]     iv,

    // Data interface (512-bit = 4 AES blocks)
    input  logic [DATA_WIDTH-1:0]   data_in,
    input  logic                    data_valid,
    output logic                    data_ready,
    input  logic                    data_last,      // Last data block
    input  logic [2:0]              data_blocks,    // Valid 128-bit blocks: 1..4
    output logic [DATA_WIDTH-1:0]   data_out,
    output logic                    data_out_valid,

    // Additional Authenticated Data (AAD) - not encrypted, but authenticated
    input  logic [127:0]            aad,
    input  logic                    aad_valid,
    output logic                    aad_ready,
    input  logic                    aad_last,

    // Authentication tag
    output logic [TAG_WIDTH-1:0]    tag_out,        // Generated tag (encrypt)
    input  logic [TAG_WIDTH-1:0]    tag_in,         // Expected tag (decrypt)
    output logic                    tag_valid
);

    // =========================================================================
    // AES S-Box (SubBytes lookup table)
    // =========================================================================
    logic [7:0] sbox [0:255];
    initial begin
        sbox[8'h00]=8'h63; sbox[8'h01]=8'h7c; sbox[8'h02]=8'h77; sbox[8'h03]=8'h7b;
        sbox[8'h04]=8'hf2; sbox[8'h05]=8'h6b; sbox[8'h06]=8'h6f; sbox[8'h07]=8'hc5;
        sbox[8'h08]=8'h30; sbox[8'h09]=8'h01; sbox[8'h0a]=8'h67; sbox[8'h0b]=8'h2b;
        sbox[8'h0c]=8'hfe; sbox[8'h0d]=8'hd7; sbox[8'h0e]=8'hab; sbox[8'h0f]=8'h76;
        sbox[8'h10]=8'hca; sbox[8'h11]=8'h82; sbox[8'h12]=8'hc9; sbox[8'h13]=8'h7d;
        sbox[8'h14]=8'hfa; sbox[8'h15]=8'h59; sbox[8'h16]=8'h47; sbox[8'h17]=8'hf0;
        sbox[8'h18]=8'had; sbox[8'h19]=8'hd4; sbox[8'h1a]=8'ha2; sbox[8'h1b]=8'haf;
        sbox[8'h1c]=8'h9c; sbox[8'h1d]=8'ha4; sbox[8'h1e]=8'h72; sbox[8'h1f]=8'hc0;
        sbox[8'h20]=8'hb7; sbox[8'h21]=8'hfd; sbox[8'h22]=8'h93; sbox[8'h23]=8'h26;
        sbox[8'h24]=8'h36; sbox[8'h25]=8'h3f; sbox[8'h26]=8'hf7; sbox[8'h27]=8'hcc;
        sbox[8'h28]=8'h34; sbox[8'h29]=8'ha5; sbox[8'h2a]=8'he5; sbox[8'h2b]=8'hf1;
        sbox[8'h2c]=8'h71; sbox[8'h2d]=8'hd8; sbox[8'h2e]=8'h31; sbox[8'h2f]=8'h15;
        sbox[8'h30]=8'h04; sbox[8'h31]=8'hc7; sbox[8'h32]=8'h23; sbox[8'h33]=8'hc3;
        sbox[8'h34]=8'h18; sbox[8'h35]=8'h96; sbox[8'h36]=8'h05; sbox[8'h37]=8'h9a;
        sbox[8'h38]=8'h07; sbox[8'h39]=8'h12; sbox[8'h3a]=8'h80; sbox[8'h3b]=8'he2;
        sbox[8'h3c]=8'heb; sbox[8'h3d]=8'h27; sbox[8'h3e]=8'hb2; sbox[8'h3f]=8'h75;
        sbox[8'h40]=8'h09; sbox[8'h41]=8'h83; sbox[8'h42]=8'h2c; sbox[8'h43]=8'h1a;
        sbox[8'h44]=8'h1b; sbox[8'h45]=8'h6e; sbox[8'h46]=8'h5a; sbox[8'h47]=8'ha0;
        sbox[8'h48]=8'h52; sbox[8'h49]=8'h3b; sbox[8'h4a]=8'hd6; sbox[8'h4b]=8'hb3;
        sbox[8'h4c]=8'h29; sbox[8'h4d]=8'he3; sbox[8'h4e]=8'h2f; sbox[8'h4f]=8'h84;
        sbox[8'h50]=8'h53; sbox[8'h51]=8'hd1; sbox[8'h52]=8'h00; sbox[8'h53]=8'hed;
        sbox[8'h54]=8'h20; sbox[8'h55]=8'hfc; sbox[8'h56]=8'hb1; sbox[8'h57]=8'h5b;
        sbox[8'h58]=8'h6a; sbox[8'h59]=8'hcb; sbox[8'h5a]=8'hbe; sbox[8'h5b]=8'h39;
        sbox[8'h5c]=8'h4a; sbox[8'h5d]=8'h4c; sbox[8'h5e]=8'h58; sbox[8'h5f]=8'hcf;
        sbox[8'h60]=8'hd0; sbox[8'h61]=8'hef; sbox[8'h62]=8'haa; sbox[8'h63]=8'hfb;
        sbox[8'h64]=8'h43; sbox[8'h65]=8'h4d; sbox[8'h66]=8'h33; sbox[8'h67]=8'h85;
        sbox[8'h68]=8'h45; sbox[8'h69]=8'hf9; sbox[8'h6a]=8'h02; sbox[8'h6b]=8'h7f;
        sbox[8'h6c]=8'h50; sbox[8'h6d]=8'h3c; sbox[8'h6e]=8'h9f; sbox[8'h6f]=8'ha8;
        sbox[8'h70]=8'h51; sbox[8'h71]=8'ha3; sbox[8'h72]=8'h40; sbox[8'h73]=8'h8f;
        sbox[8'h74]=8'h92; sbox[8'h75]=8'h9d; sbox[8'h76]=8'h38; sbox[8'h77]=8'hf5;
        sbox[8'h78]=8'hbc; sbox[8'h79]=8'hb6; sbox[8'h7a]=8'hda; sbox[8'h7b]=8'h21;
        sbox[8'h7c]=8'h10; sbox[8'h7d]=8'hff; sbox[8'h7e]=8'hf3; sbox[8'h7f]=8'hd2;
        sbox[8'h80]=8'hcd; sbox[8'h81]=8'h0c; sbox[8'h82]=8'h13; sbox[8'h83]=8'hec;
        sbox[8'h84]=8'h5f; sbox[8'h85]=8'h97; sbox[8'h86]=8'h44; sbox[8'h87]=8'h17;
        sbox[8'h88]=8'hc4; sbox[8'h89]=8'ha7; sbox[8'h8a]=8'h7e; sbox[8'h8b]=8'h3d;
        sbox[8'h8c]=8'h64; sbox[8'h8d]=8'h5d; sbox[8'h8e]=8'h19; sbox[8'h8f]=8'h73;
        sbox[8'h90]=8'h60; sbox[8'h91]=8'h81; sbox[8'h92]=8'h4f; sbox[8'h93]=8'hdc;
        sbox[8'h94]=8'h22; sbox[8'h95]=8'h2a; sbox[8'h96]=8'h90; sbox[8'h97]=8'h88;
        sbox[8'h98]=8'h46; sbox[8'h99]=8'hee; sbox[8'h9a]=8'hb8; sbox[8'h9b]=8'h14;
        sbox[8'h9c]=8'hde; sbox[8'h9d]=8'h5e; sbox[8'h9e]=8'h0b; sbox[8'h9f]=8'hdb;
        sbox[8'ha0]=8'he0; sbox[8'ha1]=8'h32; sbox[8'ha2]=8'h3a; sbox[8'ha3]=8'h0a;
        sbox[8'ha4]=8'h49; sbox[8'ha5]=8'h06; sbox[8'ha6]=8'h24; sbox[8'ha7]=8'h5c;
        sbox[8'ha8]=8'hc2; sbox[8'ha9]=8'hd3; sbox[8'haa]=8'hac; sbox[8'hab]=8'h62;
        sbox[8'hac]=8'h91; sbox[8'had]=8'h95; sbox[8'hae]=8'he4; sbox[8'haf]=8'h79;
        sbox[8'hb0]=8'he7; sbox[8'hb1]=8'hc8; sbox[8'hb2]=8'h37; sbox[8'hb3]=8'h6d;
        sbox[8'hb4]=8'h8d; sbox[8'hb5]=8'hd5; sbox[8'hb6]=8'h4e; sbox[8'hb7]=8'ha9;
        sbox[8'hb8]=8'h6c; sbox[8'hb9]=8'h56; sbox[8'hba]=8'hf4; sbox[8'hbb]=8'hea;
        sbox[8'hbc]=8'h65; sbox[8'hbd]=8'h7a; sbox[8'hbe]=8'hae; sbox[8'hbf]=8'h08;
        sbox[8'hc0]=8'hba; sbox[8'hc1]=8'h78; sbox[8'hc2]=8'h25; sbox[8'hc3]=8'h2e;
        sbox[8'hc4]=8'h1c; sbox[8'hc5]=8'ha6; sbox[8'hc6]=8'hb4; sbox[8'hc7]=8'hc6;
        sbox[8'hc8]=8'he8; sbox[8'hc9]=8'hdd; sbox[8'hca]=8'h74; sbox[8'hcb]=8'h1f;
        sbox[8'hcc]=8'h4b; sbox[8'hcd]=8'hbd; sbox[8'hce]=8'h8b; sbox[8'hcf]=8'h8a;
        sbox[8'hd0]=8'h70; sbox[8'hd1]=8'h3e; sbox[8'hd2]=8'hb5; sbox[8'hd3]=8'h66;
        sbox[8'hd4]=8'h48; sbox[8'hd5]=8'h03; sbox[8'hd6]=8'hf6; sbox[8'hd7]=8'h0e;
        sbox[8'hd8]=8'h61; sbox[8'hd9]=8'h35; sbox[8'hda]=8'h57; sbox[8'hdb]=8'hb9;
        sbox[8'hdc]=8'h86; sbox[8'hdd]=8'hc1; sbox[8'hde]=8'h1d; sbox[8'hdf]=8'h9e;
        sbox[8'he0]=8'he1; sbox[8'he1]=8'hf8; sbox[8'he2]=8'h98; sbox[8'he3]=8'h11;
        sbox[8'he4]=8'h69; sbox[8'he5]=8'hd9; sbox[8'he6]=8'h8e; sbox[8'he7]=8'h94;
        sbox[8'he8]=8'h9b; sbox[8'he9]=8'h1e; sbox[8'hea]=8'h87; sbox[8'heb]=8'he9;
        sbox[8'hec]=8'hce; sbox[8'hed]=8'h55; sbox[8'hee]=8'h28; sbox[8'hef]=8'hdf;
        sbox[8'hf0]=8'h8c; sbox[8'hf1]=8'ha1; sbox[8'hf2]=8'h89; sbox[8'hf3]=8'h0d;
        sbox[8'hf4]=8'hbf; sbox[8'hf5]=8'he6; sbox[8'hf6]=8'h42; sbox[8'hf7]=8'h68;
        sbox[8'hf8]=8'h41; sbox[8'hf9]=8'h99; sbox[8'hfa]=8'h2d; sbox[8'hfb]=8'h0f;
        sbox[8'hfc]=8'hb0; sbox[8'hfd]=8'h54; sbox[8'hfe]=8'hbb; sbox[8'hff]=8'h16;
    end

    // =========================================================================
    // Round Constants (Rcon) for Key Expansion
    // =========================================================================
    logic [7:0] rcon [0:14];
    initial begin
        rcon[0]  = 8'h01; rcon[1]  = 8'h02; rcon[2]  = 8'h04; rcon[3]  = 8'h08;
        rcon[4]  = 8'h10; rcon[5]  = 8'h20; rcon[6]  = 8'h40; rcon[7]  = 8'h80;
        rcon[8]  = 8'h1b; rcon[9]  = 8'h36; rcon[10] = 8'h6c; rcon[11] = 8'hd8;
        rcon[12] = 8'hab; rcon[13] = 8'h4d; rcon[14] = 8'h9a;
    end

    // =========================================================================
    // Internal State
    // =========================================================================
    typedef enum logic [4:0] {
        IDLE,
        KEY_EXPAND,
        LOAD_H,
        WAIT_H_POWERS,
        INIT_CTR,
        PROC_AAD,
        ISSUE_AAD_HASH,
        WAIT_AAD_HASH,
        WAIT_DATA,
        ENCRYPT_DATA,
        DECRYPT_DATA,
        ISSUE_DATA_HASH,
        WAIT_DATA_HASH,
        FINAL_BLOCK,
        ISSUE_FINAL_HASH,
        WAIT_FINAL_HASH,
        CALC_TAG,
        VERIFY_TAG,
        DONE_STATE,
        FAULT_LOCKED
    } state_t;

    state_t state;

    // Key schedule storage (15 round keys for AES-256)
    logic [127:0] round_keys [0:14];
    logic [3:0]   key_round;
    logic         key_expanded;
    logic         key_expand_active;
    logic         key_schedule_usable;
    logic         ready_q;
    typedef enum logic [1:0] {
        KEY_EXPAND_IDLE,
        KEY_EXPAND_EVEN,
        KEY_EXPAND_ODD,
        KEY_SCRUB
    } key_expand_phase_t;
    key_expand_phase_t key_expand_phase;
    logic [127:0] key_prev_even;
    logic [127:0] key_prev_odd;
    logic [127:0] key_pending_even;
    logic [3:0]   key_scrub_index;

    // Counter for CTR mode
    logic [127:0] counter;

    // GHASH state for authentication
    logic [127:0] ghash_state;
    logic [127:0] hash_subkey;  // H = AES_K(0^128)

    // Data lengths for final tag calculation
    logic [63:0]  aad_len;
    logic [63:0]  cipher_len;

    // Round processing
    logic [3:0]   round_cnt;
    typedef enum logic {
        AES_ROUND_SUBSHIFT,
        AES_ROUND_MIXKEY
    } aes_round_phase_t;
    aes_round_phase_t aes_round_phase;
    logic [127:0] sub_shift_state [0:3];
    logic [127:0] round_key_q;
    logic         round_is_last_q;

    // Predict the existing output-publication cycle on the final MIXKEY edge.
    // Each 128-bit output lane owns a separate control register, so the live
    // round counter does not drive the wide output register's update mux.
    // These copies consume the same D expression, never another copy's Q.
    (* preserve, dont_merge,
       altera_attribute = "-name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON" *)
    logic [3:0] data_publish_q;
    logic       data_publish_next;
    logic [511:0] data_publication_value_512;
    logic [DATA_WIDTH-1:0] data_publication_value;

    // Latched control signals
    logic         mode_encrypt;
    logic [127:0] aes_state [0:3];
    logic [127:0] aes_out [0:3];

    // Pipeline registers
    logic [DATA_WIDTH-1:0] data_reg;
    logic                  is_last_block;

    // AAD packing and private GHASH request/response state.
    logic [511:0] aad_buffer;
    logic [2:0]   aad_count;
    logic [2:0]   aad_batch_count;
    logic         aad_batch_last;
    logic [511:0] hash_blocks_reg;
    logic [2:0]   hash_block_count_reg;
    logic         data_hash_req_issued;
    logic         data_hash_done;

    logic         ghash_h_valid;
    logic         ghash_h_ready;
    logic         ghash_powers_valid;
    logic         ghash_req_valid;
    logic         ghash_req_ready;
    logic [127:0] ghash_req_y_in;
    logic [511:0] ghash_req_blocks;
    logic [2:0]   ghash_req_block_count;
    logic         ghash_rsp_valid;
    logic         ghash_rsp_ready;
    logic [127:0] ghash_rsp_y_out;
    logic         ghash_fault;
    logic         ghash_zeroize;

    // The parent cancellation request is captured into physically independent
    // local branches.  Raw zeroize gates public handshakes immediately, while
    // these preserved registers erase only their nearby private state cluster.
    // The input is already a registered request in each encrypt/decrypt owner.
    // Materialize independent branches here.  Zeroize is captured on the
    // clock; raw zeroize still gates public visibility immediately, and the
    // public interface stays closed until the registered scrub request drains.
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 64" *)
    logic       zeroize_control_q;
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 64" *)
    logic       zeroize_secret_q;
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 64" *)
    logic       zeroize_buffer_q;
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 64" *)
    logic [3:0] zeroize_lane_q;
    (* preserve, dont_merge,
       altera_attribute = "-name ADV_NETLIST_OPT_ALLOWED NEVER_ALLOW; -name DONT_MERGE_REGISTER ON; -name PRESERVE_REGISTER ON; -name MAX_FANOUT 64" *)
    logic       zeroize_ghash_q;

    always_ff @(posedge clk) begin : register_zeroize_branches
        if (!rst_n || zeroize) begin
            zeroize_control_q <= 1'b1;
            zeroize_secret_q  <= 1'b1;
            zeroize_buffer_q  <= 1'b1;
            zeroize_lane_q    <= '1;
            zeroize_ghash_q   <= 1'b1;
        end else begin
            zeroize_control_q <= 1'b0;
            zeroize_secret_q  <= 1'b0;
            zeroize_buffer_q  <= 1'b0;
            zeroize_lane_q    <= '0;
            zeroize_ghash_q   <= 1'b0;
        end
    end

    assign aad_ready = rst_n && !zeroize && (state == PROC_AAD) &&
                       (aad_count < 3'd4) && !ghash_fault;
    assign data_ready = rst_n && !zeroize && (state == WAIT_DATA) &&
                        !ghash_fault;
    assign key_schedule_usable = rst_n && !zeroize && key_expanded;
    assign ready = rst_n && !zeroize && ready_q;

    // A key replacement scrubs GHASH synchronously, while raw zeroize remains
    // the only combinational handshake gate.  Keeping key_valid out of the
    // ready path avoids coupling the AES state decode to every GHASH lane.
    assign ghash_zeroize = zeroize || zeroize_ghash_q;
    assign ghash_h_valid = rst_n && !ghash_zeroize &&
                           (state == LOAD_H);

    always_comb begin
        ghash_req_valid = 1'b0;
        ghash_req_y_in = ghash_state;
        ghash_req_blocks = hash_blocks_reg;
        ghash_req_block_count = hash_block_count_reg;

        unique case (state)
            ISSUE_AAD_HASH: begin
                ghash_req_valid = 1'b1;
                ghash_req_blocks = aad_buffer;
                ghash_req_block_count = aad_batch_count;
            end
            DECRYPT_DATA: begin
                ghash_req_valid = !data_hash_req_issued;
            end
            ISSUE_DATA_HASH: begin
                ghash_req_valid = !data_hash_req_issued;
            end
            ISSUE_FINAL_HASH: begin
                ghash_req_valid = 1'b1;
            end
            default: begin
            end
        endcase

        if (!rst_n || zeroize || ghash_fault)
            ghash_req_valid = 1'b0;
    end

    assign ghash_rsp_ready = rst_n && !zeroize && !ghash_fault &&
        ((state == WAIT_AAD_HASH) ||
         ((state == DECRYPT_DATA) && data_hash_req_issued) ||
         (state == WAIT_DATA_HASH) ||
         (state == WAIT_FINAL_HASH));

    ghash4_lookahead u_ghash4 (
        .clk         (clk),
        .rst_n       (rst_n),
        .zeroize     (ghash_zeroize),
        .key_replace (key_valid),
        .h_valid     (ghash_h_valid),
        .h_ready     (ghash_h_ready),
        .h           (hash_subkey),
        .powers_valid(ghash_powers_valid),
        .req_valid   (ghash_req_valid),
        .req_ready   (ghash_req_ready),
        .y_in        (ghash_req_y_in),
        .blocks      (ghash_req_blocks),
        .block_count (ghash_req_block_count),
        .rsp_valid   (ghash_rsp_valid),
        .rsp_ready   (ghash_rsp_ready),
        .y_out       (ghash_rsp_y_out),
        .fault       (ghash_fault)
    );

    // =========================================================================
    // AES Core Functions
    //
    // AES vectors are represented in the same order used by FIPS 197: byte 0
    // is state_in[127:120], and the state is column-major (byte index 4*c+r).
    // Keep that convention explicit here because mixing MSB-first key words with
    // LSB-first state transforms silently produces a non-AES permutation.
    // =========================================================================
    function automatic [127:0] sub_bytes(input [127:0] state_in);
        logic [127:0] result;
        for (int i = 0; i < 16; i++)
            result[127-i*8 -: 8] = sbox[state_in[127-i*8 -: 8]];
        return result;
    endfunction

    function automatic [127:0] shift_rows(input [127:0] state_in);
        logic [7:0] s [0:15];
        logic [7:0] r [0:15];
        for (int i = 0; i < 16; i++) s[i] = state_in[127-i*8 -: 8];
        r[0] = s[0]; r[4] = s[4]; r[8]  = s[8];  r[12] = s[12];
        r[1] = s[5]; r[5] = s[9]; r[9]  = s[13]; r[13] = s[1];
        r[2] = s[10]; r[6] = s[14]; r[10] = s[2]; r[14] = s[6];
        r[3] = s[15]; r[7] = s[3]; r[11] = s[7]; r[15] = s[11];
        for (int i = 0; i < 16; i++)
            shift_rows[127-i*8 -: 8] = r[i];
    endfunction

    function automatic [7:0] xtime(input [7:0] b);
        return (b[7]) ? ((b << 1) ^ 8'h1b) : (b << 1);
    endfunction

    function automatic [127:0] mix_columns(input [127:0] state_in);
        logic [7:0] s [0:15];
        logic [7:0] r [0:15];
        for (int i = 0; i < 16; i++) s[i] = state_in[127-i*8 -: 8];
        for (int c = 0; c < 4; c++) begin
            logic [7:0] a0, a1, a2, a3;
            a0 = s[c*4+0]; a1 = s[c*4+1]; a2 = s[c*4+2]; a3 = s[c*4+3];
            r[c*4+0] = xtime(a0) ^ xtime(a1) ^ a1 ^ a2 ^ a3;
            r[c*4+1] = a0 ^ xtime(a1) ^ xtime(a2) ^ a2 ^ a3;
            r[c*4+2] = a0 ^ a1 ^ xtime(a2) ^ xtime(a3) ^ a3;
            r[c*4+3] = xtime(a0) ^ a0 ^ a1 ^ a2 ^ xtime(a3);
        end
        for (int i = 0; i < 16; i++)
            mix_columns[127-i*8 -: 8] = r[i];
    endfunction

    function automatic [127:0] aes_mix_key(
        input [127:0] shifted_state,
        input [127:0] rkey,
        input logic is_last
    );
        if (is_last)
            return shifted_state ^ rkey;
        return mix_columns(shifted_state) ^ rkey;
    endfunction

    function automatic [127:0] expand_even_key(
        input [127:0] previous_even,
        input [31:0] previous_odd_last_word,
        input [7:0] round_constant
    );
        logic [31:0] w0, w1, w2, w3, temp_word;
        logic [31:0] n0, n1, n2, n3;
        w0 = previous_even[127:96];
        w1 = previous_even[95:64];
        w2 = previous_even[63:32];
        w3 = previous_even[31:0];
        temp_word = {sbox[previous_odd_last_word[23:16]],
                     sbox[previous_odd_last_word[15:8]],
                     sbox[previous_odd_last_word[7:0]],
                     sbox[previous_odd_last_word[31:24]]};
        n0 = w0 ^ temp_word ^ {round_constant, 24'h0};
        n1 = w1 ^ n0;
        n2 = w2 ^ n1;
        n3 = w3 ^ n2;
        return {n0, n1, n2, n3};
    endfunction

    function automatic [127:0] expand_odd_key(
        input [127:0] previous_odd,
        input [31:0] current_even_last_word
    );
        logic [31:0] w4, w5, w6, w7, sub_w3;
        logic [31:0] n4, n5, n6, n7;
        w4 = previous_odd[127:96];
        w5 = previous_odd[95:64];
        w6 = previous_odd[63:32];
        w7 = previous_odd[31:0];
        sub_w3 = {sbox[current_even_last_word[31:24]],
                  sbox[current_even_last_word[23:16]],
                  sbox[current_even_last_word[15:8]],
                  sbox[current_even_last_word[7:0]]};
        n4 = w4 ^ sub_w3;
        n5 = w5 ^ n4;
        n6 = w6 ^ n5;
        n7 = w7 ^ n6;
        return {n4, n5, n6, n7};
    endfunction

    // =========================================================================
    // Key Expansion Logic
    //
    // AES-256 alternates an even-key transform and an odd-key transform.  The
    // old implementation performed both in one cycle and dynamically read a
    // 15x128-bit register bank.  This rolling schedule registers that natural
    // boundary: one S-box layer and one fixed bank write per cycle.
    // =========================================================================
    always_ff @(posedge clk) begin
        if (!rst_n) begin
            key_expanded <= 1'b0;
            key_expand_active <= 1'b0;
            key_round <= 4'd0;
            key_expand_phase <= KEY_EXPAND_IDLE;
            key_prev_even <= '0;
            key_prev_odd <= '0;
            key_pending_even <= '0;
            key_scrub_index <= '0;
            for (int i = 0; i < 15; i++) round_keys[i] <= '0;
        end else if (zeroize && key_expand_phase != KEY_SCRUB) begin
            // Invalidate the complete schedule immediately.  Physical erasure
            // is deliberately serialized to avoid a 1920-bit zeroize mux and
            // completes in a fixed 15-cycle bound.
            key_expanded <= 1'b0;
            key_expand_active <= 1'b0;
            key_round <= 4'd0;
            key_expand_phase <= KEY_SCRUB;
            key_prev_even <= '0;
            key_prev_odd <= '0;
            key_pending_even <= '0;
            round_keys[0] <= '0;
            key_scrub_index <= 4'd1;
        end else if (key_valid && !zeroize) begin
            round_keys[0] <= key[255:128];
            round_keys[1] <= key[127:0];
            key_prev_even <= key[255:128];
            key_prev_odd <= key[127:0];
            key_pending_even <= '0;
            key_round <= 4'd2;
            key_expanded <= 1'b0;
            key_expand_active <= 1'b1;
            key_expand_phase <= KEY_EXPAND_EVEN;
        end else case (key_expand_phase)
            KEY_EXPAND_EVEN: begin : expand_even_phase
                logic [127:0] next_even;
                next_even = expand_even_key(key_prev_even,
                                            key_prev_odd[31:0],
                                            rcon[key_round/2 - 1]);
                unique case (key_round)
                    4'd2:  round_keys[2]  <= next_even;
                    4'd4:  round_keys[4]  <= next_even;
                    4'd6:  round_keys[6]  <= next_even;
                    4'd8:  round_keys[8]  <= next_even;
                    4'd10: round_keys[10] <= next_even;
                    4'd12: round_keys[12] <= next_even;
                    4'd14: round_keys[14] <= next_even;
                    default: begin end
                endcase
                key_pending_even <= next_even;
                if (key_round == 4'd14) begin
                    key_prev_even <= next_even;
                    key_round <= 4'd15;
                    key_expanded <= 1'b1;
                    key_expand_active <= 1'b0;
                    key_expand_phase <= KEY_EXPAND_IDLE;
                end else begin
                    key_expand_phase <= KEY_EXPAND_ODD;
                end
            end

            KEY_EXPAND_ODD: begin : expand_odd_phase
                logic [127:0] next_odd;
                next_odd = expand_odd_key(key_prev_odd,
                                          key_pending_even[31:0]);
                unique case (key_round)
                    4'd2:  round_keys[3]  <= next_odd;
                    4'd4:  round_keys[5]  <= next_odd;
                    4'd6:  round_keys[7]  <= next_odd;
                    4'd8:  round_keys[9]  <= next_odd;
                    4'd10: round_keys[11] <= next_odd;
                    4'd12: round_keys[13] <= next_odd;
                    default: begin end
                endcase
                key_prev_even <= key_pending_even;
                key_prev_odd <= next_odd;
                key_round <= key_round + 4'd2;
                key_expand_phase <= KEY_EXPAND_EVEN;
            end

            KEY_SCRUB: begin
                unique case (key_scrub_index)
                    4'd0:  round_keys[0]  <= '0;
                    4'd1:  round_keys[1]  <= '0;
                    4'd2:  round_keys[2]  <= '0;
                    4'd3:  round_keys[3]  <= '0;
                    4'd4:  round_keys[4]  <= '0;
                    4'd5:  round_keys[5]  <= '0;
                    4'd6:  round_keys[6]  <= '0;
                    4'd7:  round_keys[7]  <= '0;
                    4'd8:  round_keys[8]  <= '0;
                    4'd9:  round_keys[9]  <= '0;
                    4'd10: round_keys[10] <= '0;
                    4'd11: round_keys[11] <= '0;
                    4'd12: round_keys[12] <= '0;
                    4'd13: round_keys[13] <= '0;
                    4'd14: round_keys[14] <= '0;
                    default: begin end
                endcase
                if (key_scrub_index == 4'd14) begin
                    key_scrub_index <= '0;
                    key_expand_phase <= KEY_EXPAND_IDLE;
                end else begin
                    key_scrub_index <= key_scrub_index + 4'd1;
                end
            end

            default: begin
            end
        endcase
    end


    assign data_publish_next = !zeroize && !zeroize_control_q &&
        !key_valid && !ghash_fault &&
        ((state == ENCRYPT_DATA) || (state == DECRYPT_DATA)) &&
        (aes_round_phase == AES_ROUND_MIXKEY) && (round_cnt == 4'd14);

    always_ff @(posedge clk) begin : local_publication_control
        if (!rst_n)
            data_publish_q <= '0;
        else
            data_publish_q <= {4{data_publish_next}};
    end

    // Preserve the original 512-bit temporary and its assignment conversion
    // to DATA_WIDTH, including zero extension for wider parameterizations.
    assign data_publication_value_512 = data_reg ^
        {aes_out[3], aes_out[2], aes_out[1], aes_out[0]};
    assign data_publication_value = data_publication_value_512;

    always_ff @(posedge clk) begin : local_output_registers
        if (!rst_n) begin
            data_out <= '0;
        end else begin
            if (zeroize || zeroize_control_q) begin
                // The control-only branch holds data; the secret branch
                // below retains its original final override priority.
            end else begin
                if (data_out_valid)
                    data_out <= '0;
                if (key_valid)
                    data_out <= '0;
                else if (ghash_fault)
                    data_out <= '0;
                else begin
                    for (int bit_index = 0; bit_index < DATA_WIDTH; bit_index++)
                        if (data_publish_q[(bit_index < 512) ? bit_index/128 : 3])
                            data_out[bit_index] <= data_publication_value[bit_index];
                    if (((state == WAIT_DATA) && data_valid && data_ready &&
                         ((data_blocks < 3'd1) || (data_blocks > 3'd4))) ||
                        (state == FAULT_LOCKED))
                        data_out <= '0;
                end
            end
            if (zeroize || zeroize_secret_q)
                data_out <= '0;
        end
    end

    // =========================================================================
    // Main State Machine
    // =========================================================================
    always_ff @(posedge clk) begin
        if (!rst_n) begin
            state <= IDLE;
            ready_q <= 1'b0;
            done <= 1'b0;
            auth_fail <= 1'b0;
            auth_valid <= 1'b0;
            data_out_valid <= 1'b0;
            tag_out <= '0;
            tag_valid <= 1'b0;
            counter <= '0;
            ghash_state <= '0;
            hash_subkey <= '0;
            aad_len <= '0;
            cipher_len <= '0;
            round_cnt <= '0;
            aes_round_phase <= AES_ROUND_SUBSHIFT;
            round_key_q <= '0;
            round_is_last_q <= 1'b0;
            is_last_block <= 1'b0;
            data_reg <= '0;
            mode_encrypt <= 1'b1;
            aad_buffer <= '0;
            aad_count <= '0;
            aad_batch_count <= '0;
            aad_batch_last <= 1'b0;
            hash_blocks_reg <= '0;
            hash_block_count_reg <= '0;
            data_hash_req_issued <= 1'b0;
            data_hash_done <= 1'b0;
            for (int i = 0; i < 4; i++) begin
                aes_state[i] <= '0;
                aes_out[i] <= '0;
                sub_shift_state[i] <= '0;
            end
        end else begin
          if (zeroize || zeroize_control_q) begin
            state <= IDLE;
            ready_q <= 1'b0;
            done <= 1'b0;
            auth_fail <= 1'b0;
            auth_valid <= 1'b0;
            data_out_valid <= 1'b0;
            tag_valid <= 1'b0;
            aad_len <= '0;
            cipher_len <= '0;
            round_cnt <= '0;
            aes_round_phase <= AES_ROUND_SUBSHIFT;
            round_is_last_q <= 1'b0;
            is_last_block <= 1'b0;
            mode_encrypt <= 1'b1;
            aad_count <= '0;
            aad_batch_count <= '0;
            aad_batch_last <= 1'b0;
            hash_block_count_reg <= '0;
            data_hash_req_issued <= 1'b0;
            data_hash_done <= 1'b0;
          end else begin
            // Default outputs
            data_out_valid <= 1'b0;
            tag_valid <= 1'b0;
            done <= 1'b0;
            auth_valid <= 1'b0;

            // A rekey is also an operation cancellation point.  It clears all
            // state that could otherwise be paired with the replacement key;
            // ghash_zeroize cancels the private H table in the same cycle.
            if (key_valid) begin
                state <= IDLE;
                ready_q <= 1'b0;
                auth_fail <= 1'b0;
                tag_out <= '0;
                counter <= '0;
                ghash_state <= '0;
                hash_subkey <= '0;
                aad_len <= '0;
                cipher_len <= '0;
                round_cnt <= '0;
                aes_round_phase <= AES_ROUND_SUBSHIFT;
                round_key_q <= '0;
                round_is_last_q <= 1'b0;
                is_last_block <= 1'b0;
                data_reg <= '0;
                aad_buffer <= '0;
                aad_count <= '0;
                aad_batch_count <= '0;
                aad_batch_last <= 1'b0;
                hash_blocks_reg <= '0;
                hash_block_count_reg <= '0;
                data_hash_req_issued <= 1'b0;
                data_hash_done <= 1'b0;
                for (int i = 0; i < 4; i++) begin
                    aes_state[i] <= '0;
                    aes_out[i] <= '0;
                    sub_shift_state[i] <= '0;
                end
            end else if (ghash_fault) begin
                // A GHASH protocol fault is sticky inside u_ghash4.  Suppress
                // all externally observable completion and data state and
                // remain locked until zeroize or a replacement key clears it.
                state <= FAULT_LOCKED;
                ready_q <= 1'b0;
                auth_fail <= 1'b0;
                tag_out <= '0;
                ghash_state <= '0;
                data_hash_req_issued <= 1'b0;
                data_hash_done <= 1'b0;
            end else case (state)
                IDLE: begin
                    ready_q <= key_schedule_usable;
                    auth_fail <= 1'b0;
                    if (start && key_schedule_usable) begin
                        ready_q <= 1'b0;
                        mode_encrypt <= encrypt;
                        counter <= {iv, 32'h00000001};
                        ghash_state <= '0;
                        aad_len <= '0;
                        cipher_len <= '0;
                        round_cnt <= '0;
                        aes_round_phase <= AES_ROUND_SUBSHIFT;
                        aes_state[0] <= round_keys[0];
                        aad_buffer <= '0;
                        aad_count <= '0;
                        aad_batch_count <= '0;
                        aad_batch_last <= 1'b0;
                        hash_blocks_reg <= '0;
                        hash_block_count_reg <= '0;
                        data_hash_req_issued <= 1'b0;
                        data_hash_done <= 1'b0;
                        state <= KEY_EXPAND;
                    end
                end

                KEY_EXPAND: begin
                    // Compute H = AES_K(0^128)
                    if (aes_round_phase == AES_ROUND_SUBSHIFT) begin
                        sub_shift_state[0] <=
                            shift_rows(sub_bytes(aes_state[0]));
                        round_key_q <= round_keys[round_cnt+1];
                        round_is_last_q <= (round_cnt == 4'd13);
                        aes_round_phase <= AES_ROUND_MIXKEY;
                    end else begin
                        logic [127:0] next_state;
                        next_state = aes_mix_key(sub_shift_state[0],
                                                 round_key_q,
                                                 round_is_last_q);
                        if (round_is_last_q) begin
                            hash_subkey <= next_state;
                            round_cnt <= '0;
                            aes_round_phase <= AES_ROUND_SUBSHIFT;
                            state <= LOAD_H;
                        end else begin
                            aes_state[0] <= next_state;
                            round_cnt <= round_cnt + 4'd1;
                            aes_round_phase <= AES_ROUND_SUBSHIFT;
                        end
                    end
                end

                LOAD_H: begin
                    if (ghash_h_ready)
                        state <= WAIT_H_POWERS;
                end

                WAIT_H_POWERS: begin
                    if (ghash_powers_valid)
                        state <= INIT_CTR;
                end

                INIT_CTR: begin
                    aad_buffer <= '0;
                    aad_count <= '0;
                    if (aad_valid)
                        state <= PROC_AAD;
                    else
                        state <= WAIT_DATA;
                end

                PROC_AAD: begin
                    if (aad_valid && aad_ready) begin
                        aad_buffer[aad_count*128 +: 128] <= aad;
                        aad_len <= aad_len + 64'd128;
                        if (aad_last || (aad_count == 3'd3)) begin
                            aad_batch_count <= aad_count + 3'd1;
                            aad_batch_last <= aad_last;
                            state <= ISSUE_AAD_HASH;
                        end else begin
                            aad_count <= aad_count + 3'd1;
                        end
                    end
                end

                ISSUE_AAD_HASH: begin
                    if (ghash_req_valid && ghash_req_ready)
                        state <= WAIT_AAD_HASH;
                end

                WAIT_AAD_HASH: begin
                    if (ghash_rsp_valid && ghash_rsp_ready) begin
                        ghash_state <= ghash_rsp_y_out;
                        aad_buffer <= '0;
                        aad_count <= '0;
                        aad_batch_count <= '0;
                        if (aad_batch_last) begin
                            aad_batch_last <= 1'b0;
                            state <= WAIT_DATA;
                        end else begin
                            state <= PROC_AAD;
                        end
                    end
                end

                WAIT_DATA: begin
                    ready_q <= 1'b0;
                    if (data_valid && data_ready) begin
                        if ((data_blocks < 3'd1) ||
                            (data_blocks > 3'd4)) begin
                            // Metadata was accepted at the external boundary,
                            // but no partial GHASH request is allowed to launch.
                            state <= FAULT_LOCKED;
                            tag_out <= '0;
                        end else begin
                        data_reg <= data_in;
                        is_last_block <= data_last;
                        hash_blocks_reg <= data_in;
                        hash_block_count_reg <= data_blocks;
                        cipher_len <= cipher_len +
                                      (64'(data_blocks) << 7);
                        data_hash_req_issued <= 1'b0;
                        data_hash_done <= 1'b0;
                        for (int i = 0; i < 4; i++) begin
                            aes_state[i] <= (counter + 128'(i) + 128'd1) ^ round_keys[0];
                        end
                        counter <= counter + 128'(data_blocks);
                        round_cnt <= 4'd1;
                        aes_round_phase <= AES_ROUND_SUBSHIFT;
                        state <= mode_encrypt ? ENCRYPT_DATA : DECRYPT_DATA;
                        end
                    end
                end

                ENCRYPT_DATA: begin
                    if (round_cnt <= 4'd14) begin
                        if (aes_round_phase == AES_ROUND_SUBSHIFT) begin
                            for (int i = 0; i < 4; i++)
                                sub_shift_state[i] <=
                                    shift_rows(sub_bytes(aes_state[i]));
                            round_key_q <= round_keys[round_cnt];
                            round_is_last_q <= (round_cnt == 4'd14);
                            aes_round_phase <= AES_ROUND_MIXKEY;
                        end else begin
                            for (int i = 0; i < 4; i++) begin
                                if (round_is_last_q)
                                    aes_out[i] <= aes_mix_key(
                                        sub_shift_state[i], round_key_q, 1'b1);
                                else
                                    aes_state[i] <= aes_mix_key(
                                        sub_shift_state[i], round_key_q, 1'b0);
                            end
                            round_cnt <= round_cnt + 4'd1;
                            aes_round_phase <= AES_ROUND_SUBSHIFT;
                        end
                    end else begin
                        logic [511:0] keystream;
                        logic [511:0] ciphertext;
                        keystream = {aes_out[3], aes_out[2],
                                     aes_out[1], aes_out[0]};
                        ciphertext = data_reg ^ keystream;
                        data_out_valid <= 1'b1;
                        hash_blocks_reg <= ciphertext;
                        data_hash_req_issued <= 1'b0;
                        round_cnt <= '0;
                        aes_round_phase <= AES_ROUND_SUBSHIFT;
                        state <= ISSUE_DATA_HASH;
                    end
                end

                DECRYPT_DATA: begin
                    // Ciphertext authentication begins as soon as the beat is
                    // latched, in parallel with the iterative CTR AES rounds.
                    if (ghash_req_valid && ghash_req_ready)
                        data_hash_req_issued <= 1'b1;
                    if (ghash_rsp_valid && ghash_rsp_ready) begin
                        ghash_state <= ghash_rsp_y_out;
                        data_hash_done <= 1'b1;
                    end

                    if (round_cnt <= 4'd14) begin
                        if (aes_round_phase == AES_ROUND_SUBSHIFT) begin
                            for (int i = 0; i < 4; i++)
                                sub_shift_state[i] <=
                                    shift_rows(sub_bytes(aes_state[i]));
                            round_key_q <= round_keys[round_cnt];
                            round_is_last_q <= (round_cnt == 4'd14);
                            aes_round_phase <= AES_ROUND_MIXKEY;
                        end else begin
                            for (int i = 0; i < 4; i++) begin
                                if (round_is_last_q)
                                    aes_out[i] <= aes_mix_key(
                                        sub_shift_state[i], round_key_q, 1'b1);
                                else
                                    aes_state[i] <= aes_mix_key(
                                        sub_shift_state[i], round_key_q, 1'b0);
                            end
                            round_cnt <= round_cnt + 4'd1;
                            aes_round_phase <= AES_ROUND_SUBSHIFT;
                        end
                    end else begin
                        logic [511:0] keystream;
                        logic [511:0] plaintext;
                        keystream = {aes_out[3], aes_out[2],
                                     aes_out[1], aes_out[0]};
                        plaintext = data_reg ^ keystream;
                        data_out_valid <= 1'b1;
                        round_cnt <= '0;
                        aes_round_phase <= AES_ROUND_SUBSHIFT;

                        if (data_hash_done ||
                            (ghash_rsp_valid && ghash_rsp_ready)) begin
                            data_hash_req_issued <= 1'b0;
                            data_hash_done <= 1'b0;
                            state <= is_last_block ? FINAL_BLOCK : WAIT_DATA;
                        end else if (!data_hash_req_issued &&
                                     !(ghash_req_valid && ghash_req_ready)) begin
                            state <= ISSUE_DATA_HASH;
                        end else begin
                            state <= WAIT_DATA_HASH;
                        end
                    end
                end

                ISSUE_DATA_HASH: begin
                    if (ghash_req_valid && ghash_req_ready) begin
                        data_hash_req_issued <= 1'b1;
                        state <= WAIT_DATA_HASH;
                    end
                end

                WAIT_DATA_HASH: begin
                    if (ghash_rsp_valid && ghash_rsp_ready) begin
                        ghash_state <= ghash_rsp_y_out;
                        data_hash_req_issued <= 1'b0;
                        data_hash_done <= 1'b0;
                        state <= is_last_block ? FINAL_BLOCK : WAIT_DATA;
                    end
                end

                FINAL_BLOCK: begin
                    hash_blocks_reg <= {384'b0, aad_len, cipher_len};
                    hash_block_count_reg <= 3'd1;
                    state <= ISSUE_FINAL_HASH;
                end

                ISSUE_FINAL_HASH: begin
                    if (ghash_req_valid && ghash_req_ready)
                        state <= WAIT_FINAL_HASH;
                end

                WAIT_FINAL_HASH: begin
                    if (ghash_rsp_valid && ghash_rsp_ready) begin
                        ghash_state <= ghash_rsp_y_out;
                        aes_state[0] <= {iv, 32'h00000001} ^ round_keys[0];
                        round_cnt <= 4'd1;
                        aes_round_phase <= AES_ROUND_SUBSHIFT;
                        state <= CALC_TAG;
                    end
                end

                CALC_TAG: begin
                    if (round_cnt <= 4'd14) begin
                        if (aes_round_phase == AES_ROUND_SUBSHIFT) begin
                            sub_shift_state[0] <=
                                shift_rows(sub_bytes(aes_state[0]));
                            round_key_q <= round_keys[round_cnt];
                            round_is_last_q <= (round_cnt == 4'd14);
                            aes_round_phase <= AES_ROUND_MIXKEY;
                        end else begin
                            if (round_is_last_q)
                                aes_out[0] <= aes_mix_key(
                                    sub_shift_state[0], round_key_q, 1'b1);
                            else
                                aes_state[0] <= aes_mix_key(
                                    sub_shift_state[0], round_key_q, 1'b0);
                            round_cnt <= round_cnt + 4'd1;
                            aes_round_phase <= AES_ROUND_SUBSHIFT;
                        end
                    end else begin
                        tag_out <= ghash_state ^ aes_out[0];
                        tag_valid <= 1'b1;
                        if (mode_encrypt)
                            state <= DONE_STATE;
                        else
                            state <= VERIFY_TAG;
                    end
                end

                VERIFY_TAG: begin
                    auth_fail <= (tag_out != tag_in);
                    state <= DONE_STATE;
                end

                DONE_STATE: begin
                    done <= 1'b1;
                    auth_valid <= !mode_encrypt;
                    ready_q <= 1'b1;
                    state <= IDLE;
                end

                FAULT_LOCKED: begin
                    ready_q <= 1'b0;
                    auth_fail <= 1'b0;
                    tag_out <= '0;
                end

                default: state <= IDLE;
            endcase
          end

          // The raw request suppresses externally visible completion in the
          // assertion cycle.  Wide secret state is erased one cycle later by
          // the local low-fanout branches below.
          if (zeroize) begin
              ready_q <= 1'b0;
              done <= 1'b0;
              auth_valid <= 1'b0;
              data_out_valid <= 1'b0;
              tag_valid <= 1'b0;
          end

           if (zeroize || zeroize_secret_q) begin
              tag_out <= '0;
              counter <= '0;
              ghash_state <= '0;
              hash_subkey <= '0;
              round_key_q <= '0;
              data_reg <= '0;
          end

           if (zeroize || zeroize_buffer_q) begin
              aad_buffer <= '0;
              hash_blocks_reg <= '0;
          end

          for (int i = 0; i < 4; i++) begin
               if (zeroize || zeroize_lane_q[i]) begin
                  aes_state[i] <= '0;
                  aes_out[i] <= '0;
                  sub_shift_state[i] <= '0;
              end
          end
        end
    end

`ifndef SYNTHESIS
    assert property (@(posedge clk) zeroize |=>
        !key_expanded && !key_expand_active && !ready &&
        data_out == '0 && tag_out == '0);
`endif

endmodule
