// AES-256-GCM known-answer test from NIST CAVP CAVS 14.0,
// gcmEncryptExtIV256.rsp:
//   IVlen=96, PTlen=256, AADlen=128, Taglen=128, Count=0.
//
// The arithmetic matrix below was generated independently with Python
// cryptography's AESGCM.encrypt() using MATRIX_KEY/MATRIX_IV, the prefix of
// MATRIX_AAD_WORDS selected by aad_words, and the prefix of MATRIX_PT_BLOCKS
// selected by data_blocks.  The simulator has no Python/runtime dependency.

`timescale 1ns/1ps

module tb_aes_gcm_256_nist;

    localparam int TIMEOUT_CYCLES = 1200;
    localparam int CAPTURE_DEPTH = 128;

    localparam logic [255:0] KAT_KEY =
        256'h37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f;
    localparam logic [95:0] KAT_IV = 96'h5c1b21c8998ed6299006d3f9;
    localparam logic [127:0] KAT_AAD =
        128'h22ed235946235a85a45bc5fad7140bfa;
    localparam logic [255:0] KAT_PT =
        256'h948258e5ef20c508a81f51e96a518388ad4260e3cdc76bcc10c7b2c06b80b3be;
    localparam logic [255:0] KAT_CT =
        256'h7542a4d1e7fc1ebe3f447fe71af298163b335f8b08d33ccdcad228a74700f100;
    localparam logic [127:0] KAT_TAG =
        128'h1fbf49cc46f458bf6e88f6370975e6d4;

    localparam logic [255:0] MATRIX_KEY = KAT_KEY;
    localparam logic [95:0] MATRIX_IV = 96'h00112233445566778899aabb;
    localparam logic [127:0] MATRIX_AAD_WORDS [0:4] = '{
        128'h000102030405060708090a0b0c0d0e0f,
        128'h101112131415161718191a1b1c1d1e1f,
        128'h202122232425262728292a2b2c2d2e2f,
        128'h303132333435363738393a3b3c3d3e3f,
        128'h404142434445464748494a4b4c4d4e4f
    };
    localparam logic [127:0] MATRIX_PT_BLOCKS [0:4] = '{
        128'h808182838485868788898a8b8c8d8e8f,
        128'h909192939495969798999a9b9c9d9e9f,
        128'ha0a1a2a3a4a5a6a7a8a9aaabacadaeaf,
        128'hb0b1b2b3b4b5b6b7b8b9babbbcbdbebf,
        128'hc0c1c2c3c4c5c6c7c8c9cacbcccdcecf
    };
    localparam logic [127:0] MATRIX_CT_BLOCKS [0:4] = '{
        128'h05e970d9113e949c53831d0f89406122,
        128'hdc754836a56355ef0aa697d0d6980de0,
        128'ha80750a0d999c01fa0e997ae1b60b070,
        128'he5f93951ee956106c16ed25c764627e6,
        128'h07574842b0e79afc940c39109cb129e9
    };
    localparam logic [127:0] MATRIX_TAGS [0:5] = '{
        128'h6471fada2a7d32d2ddd6c0d4ab13f7b0,
        128'h33855d4fef62accfd50791745eeb75cc,
        128'hb7ca85785663c2cad11aa9167d8518f6,
        128'h808b3b7506655bfcd2712542f555420c,
        128'h1aa26c799b3879560a7d5f797d46eb21,
        128'h8302a9b41374444a49555d297c60eb37
    };

    logic clk = 1'b0;
    /* verilator lint_off BLKSEQ */
    always #2 clk = ~clk;
    /* verilator lint_on BLKSEQ */

    logic rst_n = 1'b0;
    logic zeroize;
    logic start;
    logic encrypt;
    logic ready;
    logic done;
    logic auth_fail;
    logic auth_valid;
    logic [255:0] key;
    logic key_valid;
    logic [95:0] iv;
    logic [511:0] data_in;
    logic data_valid;
    logic data_ready;
    logic data_last;
    logic [2:0] data_blocks;
    logic [511:0] data_out;
    logic data_out_valid;
    logic [127:0] aad;
    logic aad_valid;
    logic aad_ready;
    logic aad_last;
    logic [127:0] tag_out;
    logic [127:0] tag_in;
    logic tag_valid;

    aes_gcm_256 dut (.*);

    int errors = 0;
    int unsigned data_event_count = 0;
    int unsigned tag_event_count = 0;
    int unsigned done_event_count = 0;
    int unsigned auth_event_count = 0;
    logic [511:0] captured_data [0:CAPTURE_DEPTH-1];
    logic [127:0] captured_tags [0:CAPTURE_DEPTH-1];
    logic captured_auth_fail [0:CAPTURE_DEPTH-1];

    // Sample after nonblocking updates.  This makes zeroize-at-an-active-edge
    // visibility checks match the public synchronous contract.
    always begin
        @(posedge clk);
        #1;
        if (data_out_valid) begin
            if (data_event_count >= CAPTURE_DEPTH)
                $fatal(1, "data capture overflow");
            captured_data[data_event_count] <= data_out;
            data_event_count <= data_event_count + 1;
        end
        if (tag_valid) begin
            if (tag_event_count >= CAPTURE_DEPTH)
                $fatal(1, "tag capture overflow");
            captured_tags[tag_event_count] <= tag_out;
            tag_event_count <= tag_event_count + 1;
        end
        if (done)
            done_event_count <= done_event_count + 1;
        if (auth_valid) begin
            if (auth_event_count >= CAPTURE_DEPTH)
                $fatal(1, "authentication capture overflow");
            captured_auth_fail[auth_event_count] <= auth_fail;
            auth_event_count <= auth_event_count + 1;
        end
    end

    task automatic check(input string name, input logic condition);
        if (condition !== 1'b1) begin
            $display("FAIL: %s", name);
            errors++;
        end
    endtask

    function automatic logic round_key_bank_is_zero;
        round_key_bank_is_zero = 1'b1;
        for (int round_index = 0; round_index < 15; round_index++)
            round_key_bank_is_zero &= (dut.round_keys[round_index] == '0);
    endfunction

    task automatic report_pass(
        input string name,
        input int error_count_at_entry
    );
        if (errors == error_count_at_entry)
            $display("PASS: %s", name);
    endtask

    task automatic wait_cycles(input int count);
        repeat (count) @(posedge clk);
        @(negedge clk);
    endtask

    task automatic wait_ready(input string ctx);
        int timeout;
        timeout = 0;
        while (!ready && timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!ready)
            $fatal(1, "TIMEOUT waiting for ready: %s", ctx);
    endtask

    task automatic load_key(input logic [255:0] new_key);
        key = new_key;
        @(negedge clk);
        key_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        key_valid = 1'b0;
        wait_ready("key expansion");
    endtask

    // Timing contract for the 400 MHz implementation.  E0 accepts the key,
    // E1 produces round key 2, and the alternating even/odd schedule produces
    // exactly one 128-bit key per cycle through round key 14 at E13.
    task automatic test_key_expansion_latency(input logic [255:0] new_key);
        int error_count_at_entry;

        error_count_at_entry = errors;
        key = new_key;
        @(negedge clk);
        key_valid = 1'b1;
        @(posedge clk); // E0: key acceptance
        #1;
        check("key expansion E0 remains unusable",
              !dut.key_expanded && dut.key_expand_active && !ready);
        @(negedge clk);
        key_valid = 1'b0;

        for (int expansion_cycle = 1; expansion_cycle <= 12;
             expansion_cycle++) begin
            @(posedge clk);
            #1;
            check($sformatf("key expansion E%0d remains unusable",
                            expansion_cycle),
                  !dut.key_expanded && dut.key_expand_active && !ready);
        end

        @(posedge clk); // E13: round key 14 is committed
        #1;
        check("key expansion completes exactly at E13",
              dut.key_expanded && !dut.key_expand_active);
        wait_ready("post-E13 H preparation");
        report_pass("two-phase AES-256 key expansion latency",
                    error_count_at_entry);
    endtask

    task automatic pulse_start(
        input logic operation_encrypt,
        input logic [95:0] operation_iv,
        input logic [127:0] expected_tag
    );
        wait_ready("operation start");
        @(negedge clk);
        encrypt = operation_encrypt;
        iv = operation_iv;
        tag_in = expected_tag;
        start = 1'b1;
        @(posedge clk);
        @(negedge clk);
        start = 1'b0;
    endtask

    task automatic wait_h_load(input string ctx);
        int timeout;
        timeout = 0;
        while (!(dut.ghash_h_valid && dut.ghash_h_ready) &&
               timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!(dut.ghash_h_valid && dut.ghash_h_ready))
            $fatal(1, "TIMEOUT waiting for H load: %s", ctx);
        @(posedge clk);
        @(negedge clk);
    endtask

    task automatic wait_h_powers(input string ctx);
        int timeout;
        timeout = 0;
        while (!dut.u_ghash4.powers_valid &&
               timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!dut.u_ghash4.powers_valid)
            $fatal(1, "TIMEOUT waiting for GHASH powers: %s", ctx);
    endtask

    task automatic wait_ghash_request(input string ctx);
        int timeout;
        timeout = 0;
        while (!(dut.ghash_req_valid && dut.ghash_req_ready) &&
               timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!(dut.ghash_req_valid && dut.ghash_req_ready))
            $fatal(1, "TIMEOUT waiting for GHASH request: %s", ctx);
        @(posedge clk);
        @(negedge clk);
    endtask

    task automatic wait_final_ghash_request(input string ctx);
        int timeout;
        logic [127:0] expected_length_block;
        expected_length_block = {dut.aad_len, dut.cipher_len};
        timeout = 0;
        while (!(dut.ghash_req_valid && dut.ghash_req_ready &&
                 (dut.ghash_req_block_count == 3'd1) &&
                 (dut.ghash_req_blocks[127:0] == expected_length_block)) &&
               timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!(dut.ghash_req_valid && dut.ghash_req_ready &&
              (dut.ghash_req_block_count == 3'd1) &&
              (dut.ghash_req_blocks[127:0] == expected_length_block)))
            $fatal(1, "TIMEOUT waiting for final GHASH request: %s", ctx);
        @(posedge clk);
        @(negedge clk);
    endtask

    task automatic wait_ghash_response(input string ctx);
        int timeout;
        timeout = 0;
        while (!dut.ghash_rsp_valid && timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!dut.ghash_rsp_valid)
            $fatal(1, "TIMEOUT waiting for GHASH response: %s", ctx);
    endtask

    task automatic wait_for_done(input string ctx);
        int timeout;
        timeout = 0;
        while (!done && timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!done)
            $fatal(1, "TIMEOUT waiting for completion: %s", ctx);
        // Let the post-NBA event monitor account for this completion pulse.
        @(posedge clk);
        @(negedge clk);
    endtask

    task automatic send_one_aad(
        input logic [127:0] word,
        input logic last_word
    );
        int timeout;
        @(negedge clk);
        aad = word;
        aad_last = last_word;
        aad_valid = 1'b1;
        timeout = 0;
        while (!aad_ready && timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!aad_ready)
            $fatal(1, "TIMEOUT waiting for AAD acceptance");
        @(posedge clk);
        @(negedge clk);
        aad_valid = 1'b0;
        aad_last = 1'b0;
    endtask

    task automatic send_matrix_aad(input int word_count);
        for (int word_index = 0; word_index < word_count; word_index++)
            send_one_aad(MATRIX_AAD_WORDS[word_index],
                         word_index == (word_count - 1));
    endtask

    task automatic send_data_beat(
        input logic [511:0] payload,
        input logic [2:0] block_count,
        input logic last_beat
    );
        int timeout;
        @(negedge clk);
        data_in = payload;
        data_blocks = block_count;
        data_last = last_beat;
        data_valid = 1'b1;
        timeout = 0;
        while (!data_ready && timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!data_ready)
            $fatal(1, "TIMEOUT waiting for data acceptance");
        @(posedge clk);
        @(negedge clk);
        data_valid = 1'b0;
        data_last = 1'b0;
    endtask

    task automatic send_matrix_data_beat(
        input int first_block,
        input int block_count,
        input logic last_beat
    );
        logic [511:0] payload;
        payload = '0;
        for (int lane = 0; lane < block_count; lane++)
            payload[lane*128 +: 128] = MATRIX_PT_BLOCKS[first_block+lane];
        send_data_beat(payload, 3'(block_count), last_beat);
    endtask

    task automatic cancel_now(input string ctx);
        int unsigned data_before;
        int unsigned tag_before;
        int unsigned done_before;
        int unsigned auth_before;

        data_before = data_event_count;
        tag_before = tag_event_count;
        done_before = done_event_count;
        auth_before = auth_event_count;

        @(negedge clk);
        zeroize = 1'b1;
        #1;
        // Ready/valid input handshakes and the private GHASH visibility are
        // combinationally gated in the assertion cycle.
        check({ctx, ": zeroize closes aad_ready pre-edge"}, !aad_ready);
        check({ctx, ": zeroize closes data_ready pre-edge"}, !data_ready);
        check({ctx, ": zeroize hides GHASH request pre-edge"},
              !dut.ghash_req_valid);
        check({ctx, ": zeroize hides GHASH response pre-edge"},
              !dut.ghash_rsp_valid);

        @(posedge clk);
        #1;
        check({ctx, ": public valids clear at active edge"},
              !data_out_valid && !tag_valid && !done && !auth_valid);
        check({ctx, ": cancelled accumulator clears"},
              dut.ghash_state == '0);
        check({ctx, ": key and H table invalidate"},
              !dut.key_expanded && !dut.u_ghash4.powers_valid);
        check({ctx, ": H material and output storage erase"},
              dut.hash_subkey == '0 && data_out == '0 && tag_out == '0);
        @(negedge clk);
        zeroize = 1'b0;

        // A cancelled response must neither escape later nor update the AES
        // accumulator.  Ready must remain closed until an explicit key load.
        repeat (24) begin
            @(posedge clk);
            #1;
            check({ctx, ": no stale public event"},
                  !data_out_valid && !tag_valid && !done && !auth_valid);
            check({ctx, ": no cancelled GHASH update"},
                  dut.ghash_state == '0 && !dut.ghash_rsp_valid);
            check({ctx, ": ready remains low before rekey"}, !ready);
        end
        @(negedge clk);
        check({ctx, ": round-key bank erased within 15 cycles"},
              round_key_bank_is_zero());
        check({ctx, ": no post-cancel data pulse"},
              data_event_count == data_before);
        check({ctx, ": no post-cancel tag pulse"},
              tag_event_count == tag_before);
        check({ctx, ": no post-cancel done pulse"},
              done_event_count == done_before);
        check({ctx, ": no post-cancel auth pulse"},
              auth_event_count == auth_before);
    endtask

    task automatic run_nist_encrypt(input string ctx);
        int error_count_at_entry;
        int unsigned data_base;
        int unsigned tag_base;
        int unsigned done_base;
        int unsigned auth_base;

        error_count_at_entry = errors;
        data_base = data_event_count;
        tag_base = tag_event_count;
        done_base = done_event_count;
        auth_base = auth_event_count;
        pulse_start(1'b1, KAT_IV, '0);
        wait_h_powers({ctx, ": H powers"});
        send_one_aad(KAT_AAD, 1'b1);
        send_data_beat({256'b0, KAT_PT}, 3'd2, 1'b1);
        wait_for_done(ctx);

        check({ctx, ": one data pulse"},
              data_event_count == data_base + 1);
        check({ctx, ": exact ciphertext"},
              captured_data[data_base][255:0] == KAT_CT);
        check({ctx, ": one exact tag"},
              tag_event_count == tag_base + 1 &&
              captured_tags[tag_base] == KAT_TAG);
        check({ctx, ": one done and no auth pulse"},
              done_event_count == done_base + 1 &&
              auth_event_count == auth_base);
        check({ctx, ": exact final lengths"},
              dut.aad_len == 64'd128 && dut.cipher_len == 64'd256);
        report_pass(ctx, error_count_at_entry);
    endtask

    task automatic recover_and_rerun_nist(input string ctx);
        load_key(KAT_KEY);
        run_nist_encrypt({ctx, ": post-cancel NIST rerun"});
    endtask

    task automatic run_nist_decrypt(
        input string ctx,
        input logic [127:0] expected_tag,
        input logic expected_fail
    );
        int error_count_at_entry;
        int unsigned data_base;
        int unsigned tag_base;
        int unsigned done_base;
        int unsigned auth_base;

        error_count_at_entry = errors;
        data_base = data_event_count;
        tag_base = tag_event_count;
        done_base = done_event_count;
        auth_base = auth_event_count;
        pulse_start(1'b0, KAT_IV, expected_tag);
        wait_h_powers({ctx, ": H powers"});
        send_one_aad(KAT_AAD, 1'b1);
        send_data_beat({256'b0, KAT_CT}, 3'd2, 1'b1);
        wait_for_done(ctx);

        check({ctx, ": one data pulse"},
              data_event_count == data_base + 1);
        check({ctx, ": exact plaintext"},
              captured_data[data_base][255:0] == KAT_PT);
        check({ctx, ": one tag pulse"}, tag_event_count == tag_base + 1);
        check({ctx, ": one done pulse"}, done_event_count == done_base + 1);
        check({ctx, ": one authentication verdict"},
              auth_event_count == auth_base + 1);
        check({ctx, ": expected authentication verdict"},
              captured_auth_fail[auth_base] == expected_fail);
        report_pass(ctx, error_count_at_entry);
    endtask

    task automatic run_matrix_case(
        input logic [2:0] case_index,
        input int aad_words,
        input int total_blocks
    );
        int error_count_at_entry;
        int unsigned data_base;
        int unsigned tag_base;
        int unsigned done_base;
        int unsigned auth_base;
        int expected_beats;
        string ctx;

        error_count_at_entry = errors;
        ctx = $sformatf("matrix aad_words=%0d data_blocks=%0d",
                        aad_words, total_blocks);
        data_base = data_event_count;
        tag_base = tag_event_count;
        done_base = done_event_count;
        auth_base = auth_event_count;
        expected_beats = (total_blocks > 4) ? 2 : 1;

        pulse_start(1'b1, MATRIX_IV, '0);
        wait_h_powers({ctx, ": H powers"});
        if (aad_words != 0)
            send_matrix_aad(aad_words);
        if (total_blocks <= 4) begin
            send_matrix_data_beat(0, total_blocks, 1'b1);
        end else begin
            send_matrix_data_beat(0, 4, 1'b0);
            send_matrix_data_beat(4, total_blocks-4, 1'b1);
        end
        wait_for_done(ctx);

        check({ctx, ": exact data pulse count"},
              data_event_count == data_base + expected_beats);
        check({ctx, ": exact tag/done/auth pulse counts"},
              tag_event_count == tag_base + 1 &&
              done_event_count == done_base + 1 &&
              auth_event_count == auth_base);
        for (int block_index = 0; block_index < total_blocks;
             block_index++) begin
            int beat_index;
            int lane_index;
            beat_index = block_index / 4;
            lane_index = block_index % 4;
            check($sformatf("%s: ciphertext lane %0d", ctx,
                            block_index),
                  captured_data[data_base+beat_index]
                      [lane_index*128 +: 128] ==
                  MATRIX_CT_BLOCKS[block_index]);
        end
        check({ctx, ": exact independent tag"},
              captured_tags[tag_base] == MATRIX_TAGS[case_index]);
        check({ctx, ": exact final AAD/cipher lengths"},
              dut.aad_len == 64'(aad_words * 128) &&
              dut.cipher_len == 64'(total_blocks * 128));
        check({ctx, ": exact CTR progression"},
              dut.counter == ({MATRIX_IV, 32'h00000001} +
                              128'(total_blocks)));
        report_pass(ctx, error_count_at_entry);
    endtask

    task automatic test_zeroize_simultaneous_priority;
        int error_count_at_entry;
        int unsigned data_before;
        int unsigned tag_before;
        int unsigned done_before;
        int unsigned auth_before;
        logic expansion_clear_held;
        logic powers_invalid_held;
        logic public_quiet_held;

        error_count_at_entry = errors;
        data_before = data_event_count;
        tag_before = tag_event_count;
        done_before = done_event_count;
        auth_before = auth_event_count;
        expansion_clear_held = 1'b1;
        powers_invalid_held = 1'b1;
        public_quiet_held = 1'b1;

        // Exercise the highest-priority contract with every competing public
        // request asserted across the same active edge.  Use a non-KAT key so
        // an accidental key_valid win leaves immediately observable state.
        @(negedge clk);
        key = ~KAT_KEY;
        iv = MATRIX_IV;
        data_in = {MATRIX_PT_BLOCKS[3], MATRIX_PT_BLOCKS[2],
                   MATRIX_PT_BLOCKS[1], MATRIX_PT_BLOCKS[0]};
        data_blocks = 3'd4;
        data_last = 1'b1;
        aad = MATRIX_AAD_WORDS[0];
        aad_last = 1'b1;
        zeroize = 1'b1;
        key_valid = 1'b1;
        start = 1'b1;
        data_valid = 1'b1;
        aad_valid = 1'b1;
        #1;
        check("simultaneous zeroize closes AAD ready pre-edge", !aad_ready);
        check("simultaneous zeroize closes data ready pre-edge", !data_ready);

        @(posedge clk);
        #1;
        check("simultaneous zeroize wins immediate key priority",
              !dut.key_expanded && !dut.key_expand_active && !ready);
        check("simultaneous zeroize invalidates H powers",
              !dut.u_ghash4.powers_valid);
        check("simultaneous zeroize hides every public result",
              !data_out_valid && !tag_valid && !done && !auth_valid);

        @(negedge clk);
        zeroize = 1'b0;
        key_valid = 1'b0;
        start = 1'b0;
        data_valid = 1'b0;
        data_last = 1'b0;
        aad_valid = 1'b0;
        aad_last = 1'b0;

        // This window exceeds the seven-cycle AES-256 expansion.  If
        // key_valid ever outranks zeroize, key expansion and ready become
        // visible here without a second key_valid request.
        repeat (32) begin
            @(posedge clk);
            #1;
            expansion_clear_held &=
                !dut.key_expanded && !dut.key_expand_active && !ready;
            powers_invalid_held &= !dut.u_ghash4.powers_valid;
            public_quiet_held &=
                !data_out_valid && !tag_valid && !done && !auth_valid;
        end
        @(negedge clk);
        check("simultaneous zeroize prevents 32-cycle latent expansion",
              expansion_clear_held);
        check("simultaneous zeroize scrubs round keys within 15 cycles",
              round_key_bank_is_zero());
        check("simultaneous zeroize keeps H powers invalid for 32 cycles",
              powers_invalid_held);
        check("simultaneous zeroize keeps public results quiet for 32 cycles",
              public_quiet_held);
        check("simultaneous zeroize emits no data event",
              data_event_count == data_before);
        check("simultaneous zeroize emits no tag event",
              tag_event_count == tag_before);
        check("simultaneous zeroize emits no done event",
              done_event_count == done_before);
        check("simultaneous zeroize emits no auth event",
              auth_event_count == auth_before);
        report_pass("simultaneous zeroize priority", error_count_at_entry);

        test_key_expansion_latency(KAT_KEY);
        run_nist_encrypt("simultaneous zeroize priority: recovery NIST");
    endtask

    task automatic test_zeroize_mid_key_expansion;
        int error_count_at_entry;

        error_count_at_entry = errors;
        @(negedge clk);
        key = MATRIX_KEY;
        key_valid = 1'b1;
        @(negedge clk);
        key_valid = 1'b0;
        repeat (2) @(posedge clk);
        #1;
        check("mid-expansion fixture is active",
              dut.key_expand_active && !dut.key_expanded);

        @(negedge clk);
        zeroize = 1'b1;
        #1;
        check("mid-expansion zeroize closes public ready pre-edge", !ready);
        check("mid-expansion zeroize closes key usability pre-edge",
              !dut.key_schedule_usable);
        @(posedge clk);
        #1;
        check("mid-expansion zeroize clears expansion state on next edge",
              !dut.key_expanded && !dut.key_expand_active &&
              dut.key_round == 4'd0);
        @(negedge clk);
        zeroize = 1'b0;
        repeat (15) @(posedge clk);
        #1;
        check("mid-expansion zeroize scrubs all round keys by cycle 15",
              round_key_bank_is_zero());
        report_pass("mid-expansion synchronous key scrub",
                    error_count_at_entry);

        load_key(KAT_KEY);
        run_nist_encrypt("mid-expansion scrub: recovery NIST");
    endtask

    task automatic test_zeroize_h_powers;
        pulse_start(1'b1, KAT_IV, '0);
        wait_h_load("zeroize H-power generation");
        check("H-power cancellation targets active generation",
              !dut.u_ghash4.powers_valid);
        cancel_now("zeroize H-power generation");
        recover_and_rerun_nist("zeroize H-power generation");
    endtask

    task automatic test_zeroize_aad_hash;
        pulse_start(1'b1, KAT_IV, '0);
        wait_h_powers("zeroize AAD hashing");
        send_one_aad(KAT_AAD, 1'b1);
        wait_ghash_request("zeroize AAD hashing");
        check("AAD cancellation targets response in flight",
              !dut.ghash_rsp_valid);
        cancel_now("zeroize AAD hashing");
        recover_and_rerun_nist("zeroize AAD hashing");
    endtask

    task automatic test_zeroize_decrypt_data_hash;
        pulse_start(1'b0, KAT_IV, KAT_TAG);
        wait_h_powers("zeroize decrypt data hashing");
        send_one_aad(KAT_AAD, 1'b1);
        send_data_beat({256'b0, KAT_CT}, 3'd2, 1'b1);
        wait_ghash_request("zeroize decrypt data hashing");
        check("decrypt cancellation overlaps iterative AES",
              dut.round_cnt != '0 && dut.round_cnt < 4'd14);
        cancel_now("zeroize decrypt data hashing");
        recover_and_rerun_nist("zeroize decrypt data hashing");
    endtask

    task automatic test_zeroize_encrypt_data_hash;
        int unsigned data_at_start;
        int unsigned data_before_hash;
        data_at_start = data_event_count;
        pulse_start(1'b1, KAT_IV, '0);
        wait_h_powers("zeroize encrypt data hashing");
        send_one_aad(KAT_AAD, 1'b1);
        send_data_beat({256'b0, KAT_PT}, 3'd2, 1'b1);
        wait_ghash_request("zeroize encrypt data hashing");
        data_before_hash = data_event_count;
        check("encrypt cancellation occurs after ciphertext pulse",
              data_before_hash == data_at_start + 1);
        cancel_now("zeroize encrypt data hashing");
        recover_and_rerun_nist("zeroize encrypt data hashing");
    endtask

    task automatic test_zeroize_final_hash;
        pulse_start(1'b1, KAT_IV, '0);
        wait_h_powers("zeroize final length hashing");
        send_one_aad(KAT_AAD, 1'b1);
        send_data_beat({256'b0, KAT_PT}, 3'd2, 1'b1);
        wait_final_ghash_request("zeroize final length hashing");
        check("final cancellation targets length block",
              dut.ghash_req_block_count == 3'd1 &&
              dut.ghash_req_blocks[127:0] == {64'd128, 64'd256});
        cancel_now("zeroize final length hashing");
        recover_and_rerun_nist("zeroize final length hashing");
    endtask

    task automatic test_response_backpressure;
        int error_count_at_entry;
        int unsigned data_base;
        int unsigned tag_base;
        int unsigned done_base;
        int unsigned auth_base;
        logic [127:0] state_before;
        logic [127:0] stalled_result;

        error_count_at_entry = errors;
        data_base = data_event_count;
        tag_base = tag_event_count;
        done_base = done_event_count;
        auth_base = auth_event_count;
        pulse_start(1'b1, KAT_IV, '0);
        wait_h_powers("eight-cycle AAD response stall");
        send_one_aad(KAT_AAD, 1'b1);
        wait_ghash_request("eight-cycle AAD response stall");
        force dut.ghash_rsp_ready = 1'b0;
        wait_ghash_response("eight-cycle AAD response stall");
        state_before = dut.ghash_state;
        stalled_result = dut.u_ghash4.y_out;
        check("stalled AAD result differs from old accumulator",
              stalled_result != state_before);

        repeat (8) begin
            @(posedge clk);
            #1;
            check("AAD rsp_valid remains high for eight-cycle stall",
                  dut.ghash_rsp_valid);
            check("AAD stalled y_out remains bit-stable",
                  dut.u_ghash4.y_out == stalled_result);
            check("AES accumulator does not update while response stalls",
                  dut.ghash_state == state_before);
        end
        @(negedge clk);
        release dut.ghash_rsp_ready;
        @(posedge clk);
        #1;
        check("release consumes exactly one AAD response",
              dut.ghash_state == stalled_result && !dut.ghash_rsp_valid);
        repeat (3) begin
            @(posedge clk);
            #1;
            check("released AAD response is not consumed twice",
                  dut.ghash_state == stalled_result);
        end
        @(negedge clk);
        send_data_beat({256'b0, KAT_PT}, 3'd2, 1'b1);
        wait_for_done("eight-cycle AAD response stall");
        check("stalled operation emits no duplicate public events",
              data_event_count == data_base + 1 &&
              tag_event_count == tag_base + 1 &&
              done_event_count == done_base + 1 &&
              auth_event_count == auth_base);
        check("stalled operation preserves exact NIST output/tag",
              captured_data[data_base][255:0] == KAT_CT &&
              captured_tags[tag_base] == KAT_TAG);
        report_pass("eight-cycle AAD response stall", error_count_at_entry);
    endtask

    task automatic test_zeroize_stalled_response;
        pulse_start(1'b1, KAT_IV, '0);
        wait_h_powers("zeroize stalled AAD response");
        send_one_aad(KAT_AAD, 1'b1);
        wait_ghash_request("zeroize stalled AAD response");
        force dut.ghash_rsp_ready = 1'b0;
        wait_ghash_response("zeroize stalled AAD response");
        repeat (3) begin
            @(posedge clk);
            #1;
            check("pre-cancel stalled response remains visible/stable",
                  dut.ghash_rsp_valid);
        end
        cancel_now("zeroize stalled AAD response");
        release dut.ghash_rsp_ready;
        recover_and_rerun_nist("zeroize stalled AAD response");
    endtask

    initial begin
        start = 1'b0;
        encrypt = 1'b1;
        key = KAT_KEY;
        key_valid = 1'b0;
        iv = KAT_IV;
        data_in = '0;
        data_valid = 1'b0;
        data_last = 1'b0;
        data_blocks = 3'd0;
        aad = '0;
        aad_valid = 1'b0;
        aad_last = 1'b0;
        tag_in = '0;
        zeroize = 1'b0;

        wait_cycles(5);
        rst_n = 1'b1;
        wait_cycles(32);
        check("reset does not expand an unrequested key",
              !dut.key_expanded && !ready && !dut.key_expand_active);
        load_key(KAT_KEY);

        test_zeroize_simultaneous_priority();
        test_zeroize_mid_key_expansion();
        test_zeroize_h_powers();
        test_zeroize_aad_hash();
        test_zeroize_decrypt_data_hash();
        test_zeroize_encrypt_data_hash();
        test_zeroize_final_hash();
        test_response_backpressure();
        test_zeroize_stalled_response();

        // Official NIST authenticated decryption and negative tag verdict.
        run_nist_decrypt("NIST authenticated decryption", KAT_TAG, 1'b0);
        run_nist_decrypt("NIST corrupted-tag rejection", KAT_TAG ^ 128'h1,
                         1'b1);

        // Durable independent arithmetic/accounting matrix.  The final case
        // uses a full four-block beat followed by one block.
        load_key(MATRIX_KEY);
        run_matrix_case(0, 0, 1);
        run_matrix_case(1, 1, 1);
        run_matrix_case(2, 2, 2);
        run_matrix_case(3, 3, 3);
        run_matrix_case(4, 4, 4);
        run_matrix_case(5, 5, 5);

        if (errors == 0) begin
            $display("ALL aes_gcm_256 NIST TESTS PASSED");
            $finish;
        end else begin
            $fatal(1, "%0d aes_gcm_256 NIST TESTS FAILED", errors);
        end
    end

    initial begin
        #1000000;
        $fatal(1, "TIMEOUT: aes_gcm_256 comprehensive testbench");
    end

endmodule
