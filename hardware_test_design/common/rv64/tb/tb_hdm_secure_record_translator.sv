`timescale 1ns/1ps

module tb_hdm_secure_record_translator;
    localparam int MAX_RECORD_BYTES = 4096;
    localparam int MAX_WORDS = MAX_RECORD_BYTES / 8;
    localparam int MAX_CHUNKS = MAX_RECORD_BYTES / 64;
    localparam int WORD_INDEX_W = $clog2(MAX_WORDS);
    localparam int CHUNK_INDEX_W = $clog2(MAX_CHUNKS);
    typedef logic [WORD_INDEX_W-1:0] word_index_t;
    typedef logic [CHUNK_INDEX_W-1:0] chunk_index_t;
    localparam logic [511:0] DECRYPT_CHUNK_FIRST = {
        64'hdec0_0000_0000_0008, 64'hdec0_0000_0000_0007,
        64'hdec0_0000_0000_0006, 64'hdec0_0000_0000_0005,
        64'hdec0_0000_0000_0004, 64'hdec0_0000_0000_0003,
        64'hdec0_0000_0000_0002, 64'hdec0_0000_0000_0001
    };
    localparam logic [511:0] DECRYPT_CHUNK_MIDDLE = {
        64'hdec0_0000_0000_00f8, 64'hdec0_0000_0000_00f7,
        64'hdec0_0000_0000_00f6, 64'hdec0_0000_0000_00f5,
        64'hdec0_0000_0000_00f4, 64'hdec0_0000_0000_00f3,
        64'hdec0_0000_0000_00f2, 64'hdec0_0000_0000_00f1
    };
    localparam logic [511:0] DECRYPT_CHUNK_LAST = {
        64'hdec0_0000_0000_01ff, 64'hdec0_0000_0000_01fe,
        64'hdec0_0000_0000_01fd, 64'hdec0_0000_0000_01fc,
        64'hdec0_0000_0000_01fb, 64'hdec0_0000_0000_01fa,
        64'hdec0_0000_0000_01f9, 64'hdec0_0000_0000_01f8
    };
    localparam logic [511:0] ENCRYPT_PLAIN_CHUNK_FIRST =
        512'h1a10_0000_0000_0008_1a10_0000_0000_0007_1a10_0000_0000_0006_1a10_0000_0000_0005_1a10_0000_0000_0004_1a10_0000_0000_0003_1a10_0000_0000_0002_1a10_0000_0000_0001;
    localparam logic [511:0] ENCRYPT_PLAIN_CHUNK_MIDDLE =
        512'h1a10_0000_0000_0100_1a10_0000_0000_00ff_1a10_0000_0000_00fe_1a10_0000_0000_00fd_1a10_0000_0000_00fc_1a10_0000_0000_00fb_1a10_0000_0000_00fa_1a10_0000_0000_00f9;
    localparam logic [511:0] ENCRYPT_PLAIN_CHUNK_LAST =
        512'h1a10_0000_0000_0200_1a10_0000_0000_01ff_1a10_0000_0000_01fe_1a10_0000_0000_01fd_1a10_0000_0000_01fc_1a10_0000_0000_01fb_1a10_0000_0000_01fa_1a10_0000_0000_01f9;
    localparam logic [511:0] ENCRYPT_CIPHER_CHUNK_FIRST =
        512'hc1a0_0000_0000_0008_c1a0_0000_0000_0007_c1a0_0000_0000_0006_c1a0_0000_0000_0005_c1a0_0000_0000_0004_c1a0_0000_0000_0003_c1a0_0000_0000_0002_c1a0_0000_0000_0001;
    localparam logic [511:0] ENCRYPT_CIPHER_CHUNK_MIDDLE =
        512'hc1a0_0000_0000_0100_c1a0_0000_0000_00ff_c1a0_0000_0000_00fe_c1a0_0000_0000_00fd_c1a0_0000_0000_00fc_c1a0_0000_0000_00fb_c1a0_0000_0000_00fa_c1a0_0000_0000_00f9;
    localparam logic [511:0] ENCRYPT_CIPHER_CHUNK_LAST =
        512'hc1a0_0000_0000_0200_c1a0_0000_0000_01ff_c1a0_0000_0000_01fe_c1a0_0000_0000_01fd_c1a0_0000_0000_01fc_c1a0_0000_0000_01fb_c1a0_0000_0000_01fa_c1a0_0000_0000_01f9;
    localparam logic [255:0] K1 =
        256'h37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f;
    localparam logic [255:0] K2 =
        256'h000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f;
    localparam logic [255:0] K1_ROTATED =
        256'h202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f;
    localparam logic [255:0] K2_ROTATED =
        256'hd1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0;

    logic clk = 0;
    always #2 clk = ~clk;
    logic rst_n, clear_error, keys_valid, session_valid, session_ready;
    logic lifecycle_cleanup_done;
    logic session_update, session_revoke;
    logic [255:0] k1_key, k2_key;
    logic [63:0] session_id, initial_sequence, in_data, out_data;
    logic [31:0] epoch;
    logic direction;
    logic [15:0] stream_id;
    logic in_valid, in_ready, out_valid, out_ready;
    logic record_done, record_rejected, fatal_error;
    logic [23:0] error_status;

    // The historical regression exercises the default legacy profile.
    wire native_context_valid = 1'b0;
    wire [95:0] native_nonce = 96'h0;
    wire [31:0] native_context_generation = 32'h0;
    wire [31:0] native_key_generation = 32'h0;
    wire [63:0] native_reservation_id = 64'h0;
    wire [15:0] native_context_length = 16'h0;
    wire native_context_ready;

    hdm_secure_record_translator #(
        .MAX_RECORD_BYTES(MAX_RECORD_BYTES)
    ) dut (.*);

    logic [63:0] input_record [0:17];
    logic [63:0] expected_record [0:17];
    logic [63:0] rotated_input_record [0:17];
    logic [63:0] rotated_expected_record [0:17];
    logic [63:0] old_key_record [0:17];
    logic [63:0] received [0:35];
    int received_count, done_count, rejected_count, errors;

    always_ff @(posedge clk) begin
        if (!rst_n) begin
            received_count <= 0;
            done_count <= 0;
            rejected_count <= 0;
        end else begin
            if (out_valid && out_ready) begin
                if (received_count < 36) received[received_count] <= out_data;
                received_count <= received_count + 1;
            end
            if (record_done) done_count <= done_count + 1;
            if (record_rejected) rejected_count <= rejected_count + 1;
        end
    end

    task automatic check(input string name, input logic condition);
        if (condition) $display("PASS: %s", name);
        else begin $display("FAIL: %s", name); errors++; end
    endtask

    function automatic logic k1_round_keys_erased;
        k1_round_keys_erased = 1'b1;
        for (int round_index = 0; round_index < 15; round_index++)
            k1_round_keys_erased &=
                (dut.u_decrypt.u_k1_decrypt.round_keys[round_index] == '0);
    endfunction

    function automatic logic k2_round_keys_erased;
        k2_round_keys_erased = 1'b1;
        for (int round_index = 0; round_index < 15; round_index++)
            k2_round_keys_erased &=
                (dut.u_encrypt.u_k2_encrypt.round_keys[round_index] == '0);
    endfunction

    task automatic seed_release_gate_word(
        input word_index_t word_index,
        input logic [63:0] word_data,
        input logic [7:0] word_keep
    );
        dut.u_decrypt.u_release_gate.u_record_word_ram.mem[word_index] =
            {word_keep, word_data};
    endtask

    function automatic logic [71:0] read_release_gate_word(
        input word_index_t word_index
    );
        read_release_gate_word =
            dut.u_decrypt.u_release_gate.u_record_word_ram.mem[word_index];
    endfunction

    task automatic seed_decrypt_chunk(
        input chunk_index_t chunk_index,
        input logic [511:0] chunk_data
    );
        dut.u_decrypt.u_ciphertext_chunk_ram.mem[chunk_index] = chunk_data;
    endtask

    function automatic logic [511:0] read_decrypt_chunk(
        input chunk_index_t chunk_index
    );
        read_decrypt_chunk =
            dut.u_decrypt.u_ciphertext_chunk_ram.mem[chunk_index];
    endfunction

    task automatic seed_encrypt_plain_chunk(
        input chunk_index_t chunk_index,
        input logic [511:0] chunk_data
    );
        dut.u_encrypt.u_plaintext_chunk_ram.mem[chunk_index] = chunk_data;
    endtask

    task automatic seed_encrypt_cipher_chunk(
        input chunk_index_t chunk_index,
        input logic [511:0] chunk_data
    );
        dut.u_encrypt.u_ciphertext_chunk_ram.mem[chunk_index] = chunk_data;
    endtask

    function automatic logic [511:0] read_encrypt_plain_chunk(
        input chunk_index_t chunk_index
    );
        read_encrypt_plain_chunk =
            dut.u_encrypt.u_plaintext_chunk_ram.mem[chunk_index];
    endfunction

    function automatic logic [511:0] read_encrypt_cipher_chunk(
        input chunk_index_t chunk_index
    );
        read_encrypt_cipher_chunk =
            dut.u_encrypt.u_ciphertext_chunk_ram.mem[chunk_index];
    endfunction

    task automatic send_word(input logic [63:0] word);
        int timeout;
        @(negedge clk); in_data = word; in_valid = 1'b1;
        timeout = 0;
        while (!in_ready && timeout < 200) begin
            @(negedge clk);
            timeout++;
        end
        if (!in_ready) begin
            $display("INGRESS STALL word=%016h lc=%0d dec=%0d parser=%0d gate=%0d session_ready=%0b decrypt_ready=%0b",
                     word, dut.lifecycle_state, dut.u_decrypt.state,
                     dut.u_decrypt.u_parser.state,
                     dut.u_decrypt.u_release_gate.state,
                     session_ready, dut.decrypt_in_ready);
            errors++;
            in_valid = 1'b0;
            return;
        end
        @(posedge clk); @(negedge clk); in_valid = 1'b0;
    endtask

    task automatic configure;
        int timeout;
        @(negedge clk);
        session_valid = 1'b1;
        session_update = 1'b1;
        @(posedge clk); @(negedge clk);
        session_update = 1'b0;
        timeout = 0;
        while (!session_ready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!session_ready) begin
            $display("LIFECYCLE STALL lc=%0d dec=%0d enc=%0d k1_ready=%0b k2_ready=%0b dec_session_ready=%0b enc_record_ready=%0b",
                     dut.lifecycle_state, dut.u_decrypt.state,
                     dut.u_encrypt.state, dut.u_decrypt.aes_ready,
                     dut.u_encrypt.aes_ready, dut.decrypt_session_ready,
                     dut.encrypt_record_ready);
            errors++;
        end
    endtask

    task automatic check_lifecycle_level(
        input int event_kind,
        input string ctx
    );
        int hold_cycle;
        int decrypt_done_edges;
        int encrypt_done_edges;
        int gate_done_edges;
        logic previous_decrypt_done;
        logic previous_encrypt_done;
        logic previous_gate_done;
        logic saw_decrypt_done_low;
        logic saw_encrypt_done_low;
        logic saw_gate_done_low;
        logic saw_decrypt_scrub;
        chunk_index_t previous_decrypt_scrub_index;
        begin
            while (!session_ready)
                @(negedge clk);
            // Leave one complete ciphertext chunk occupied so the decrypt
            // scrub counter has observable progress under every event kind.
            for (int word = 0; word < 16; word++)
                send_word(input_record[word]);
            @(negedge clk);
            case (event_kind)
                0: ;
                1: session_revoke = 1'b1;
                2: session_valid = 1'b0;
                3: keys_valid = 1'b0;
                default: $fatal(1, "unsupported lifecycle event kind");
            endcase
            // Continuously attempt replacement-session admission while the
            // selected lifecycle cause is held. Revoke/invalid inputs win.
            session_update = 1'b1;
            in_valid = 1'b1;
            #1;
            check({ctx, ": raw event immediately closes session_ready"},
                  !session_ready);
            check({ctx, ": raw event immediately closes in_ready"},
                  !in_ready);
            check({ctx, ": raw event immediately suppresses out_valid"},
                  !out_valid);
            check({ctx, ": raw event has no combinational child-zeroize path"},
                  !dut.engine_zeroize);

            @(posedge clk);
            @(negedge clk);
            check({ctx, ": registered lifecycle state drives zeroize"},
                  dut.engine_zeroize);
            decrypt_done_edges = 0;
            encrypt_done_edges = 0;
            gate_done_edges = 0;
            previous_decrypt_done = dut.decrypt_zeroize_done;
            previous_encrypt_done = dut.encrypt_zeroize_done;
            previous_gate_done = dut.u_decrypt.gate_zeroize_done;
            saw_decrypt_done_low = !dut.decrypt_zeroize_done;
            saw_encrypt_done_low = !dut.encrypt_zeroize_done;
            saw_gate_done_low = !dut.u_decrypt.gate_zeroize_done;
            saw_decrypt_scrub = 1'b0;
            previous_decrypt_scrub_index = '0;
            for (hold_cycle = 1; hold_cycle < 32; hold_cycle++) begin
                check({ctx, ": held lifecycle remains fail closed"},
                      !session_ready && !in_ready && !out_valid &&
                      dut.engine_zeroize && session_update);
                if (dut.u_decrypt.cipher_scrub_active) begin
                    if (saw_decrypt_scrub)
                        check({ctx, ": decrypt scrub index is monotonic"},
                              dut.u_decrypt.cipher_scrub_index ==
                                  previous_decrypt_scrub_index + 1'b1);
                    else
                        check({ctx, ": decrypt scrub starts at zero"},
                              dut.u_decrypt.cipher_scrub_index == '0);
                    previous_decrypt_scrub_index =
                        dut.u_decrypt.cipher_scrub_index;
                    saw_decrypt_scrub = 1'b1;
                end
                @(posedge clk);
                @(negedge clk);
                if (!dut.decrypt_zeroize_done)
                    saw_decrypt_done_low = 1'b1;
                if (!dut.encrypt_zeroize_done)
                    saw_encrypt_done_low = 1'b1;
                if (!dut.u_decrypt.gate_zeroize_done)
                    saw_gate_done_low = 1'b1;
                if (saw_decrypt_done_low && !previous_decrypt_done &&
                    dut.decrypt_zeroize_done)
                    decrypt_done_edges++;
                if (saw_encrypt_done_low && !previous_encrypt_done &&
                    dut.encrypt_zeroize_done)
                    encrypt_done_edges++;
                if (saw_gate_done_low && !previous_gate_done &&
                    dut.u_decrypt.gate_zeroize_done)
                    gate_done_edges++;
                previous_decrypt_done = dut.decrypt_zeroize_done;
                previous_encrypt_done = dut.encrypt_zeroize_done;
                previous_gate_done = dut.u_decrypt.gate_zeroize_done;
            end
            check({ctx, ": decrypt scrub completes exactly once"},
                  saw_decrypt_scrub && decrypt_done_edges == 1);
            check({ctx, ": encrypt cleanup acknowledges exactly once"},
                  encrypt_done_edges == 1);
            check({ctx, ": release cleanup acknowledges exactly once"},
                  gate_done_edges == 1);
            check({ctx, ": completed held event does not reload child counters"},
                  !dut.u_decrypt.cipher_scrub_active &&
                  dut.u_decrypt.cipher_scrub_index == '0 &&
                  !dut.u_encrypt.scrub_active &&
                  dut.u_encrypt.scrub_index == '0);
            if (event_kind != 0)
                check({ctx, ": revoked cleanup exports a stable completion"},
                      lifecycle_cleanup_done);

            session_update = 1'b0;
            session_revoke = 1'b0;
            session_valid = 1'b1;
            keys_valid = 1'b1;
            in_valid = 1'b0;
            if (event_kind != 0)
                configure();
            else begin
                while (!session_ready)
                    @(negedge clk);
            end
        end
    endtask

    task automatic reset_configure;
        int reset_wait_cycles;
        rst_n = 0;
        keys_valid = 1'b1;
        k1_key = K1;
        k2_key = K2;
        session_id = 64'h1122334455667788;
        epoch = 32'h01020304;
        direction = 1'b0;
        stream_id = 16'h1234;
        initial_sequence = 64'd5;
        session_valid = 1'b0;
        session_update = 1'b0;
        session_revoke = 1'b0;
        repeat (5) @(posedge clk); rst_n = 1;
        reset_wait_cycles = 0;
        while (!dut.rst_n_local && reset_wait_cycles < 8) begin
            @(negedge clk);
            reset_wait_cycles++;
        end
        if (!dut.rst_n_local)
            $fatal(1, "translator local reset release timeout");
        repeat (2) @(posedge clk); configure();
    endtask

    task automatic test_reset_full_depth_scrub;
        int scrub_wait_cycles;
        int ready_wait_cycles;
        int reset_wait_cycles;
        logic ready_early;
        begin
            // These memories deliberately have no asynchronous array reset.
            // Seed the edges and midpoint while reset is asserted, then issue
            // the first session update as reset is released. The translator
            // holds engine_zeroize throughout LC_REVOKED/LC_ZEROIZE, and that
            // held request must not cancel the stronger full-depth reset scrub.
            repeat (2) @(posedge clk);
            @(negedge clk);
            seed_decrypt_chunk(chunk_index_t'(0), DECRYPT_CHUNK_FIRST);
            seed_decrypt_chunk(chunk_index_t'(31), DECRYPT_CHUNK_MIDDLE);
            seed_decrypt_chunk(chunk_index_t'(63), DECRYPT_CHUNK_LAST);
            seed_encrypt_plain_chunk(chunk_index_t'(0),
                                     ENCRYPT_PLAIN_CHUNK_FIRST);
            seed_encrypt_plain_chunk(chunk_index_t'(31),
                                     ENCRYPT_PLAIN_CHUNK_MIDDLE);
            seed_encrypt_plain_chunk(chunk_index_t'(63),
                                     ENCRYPT_PLAIN_CHUNK_LAST);
            seed_encrypt_cipher_chunk(chunk_index_t'(0),
                                      ENCRYPT_CIPHER_CHUNK_FIRST);
            seed_encrypt_cipher_chunk(chunk_index_t'(31),
                                      ENCRYPT_CIPHER_CHUNK_MIDDLE);
            seed_encrypt_cipher_chunk(chunk_index_t'(63),
                                      ENCRYPT_CIPHER_CHUNK_LAST);
            seed_release_gate_word(word_index_t'(0),
                                   64'h6a7e_0000_0000_0001, 8'hff);
            seed_release_gate_word(word_index_t'(MAX_WORDS/2),
                                   64'h6a7e_0000_0000_0100, 8'hff);
            seed_release_gate_word(word_index_t'(MAX_WORDS-1),
                                   64'h6a7e_0000_0000_01ff, 8'hff);

            rst_n = 1'b1;
            reset_wait_cycles = 0;
            while (!dut.rst_n_local && reset_wait_cycles < 8) begin
                @(negedge clk);
                reset_wait_cycles++;
            end
            if (!dut.rst_n_local)
                $fatal(1, "reset-scrub local reset release timeout");
            @(negedge clk);
            session_valid = 1'b1;
            session_update = 1'b1;
            @(posedge clk);
            @(negedge clk);
            session_update = 1'b0;

            scrub_wait_cycles = 0;
            ready_early = 1'b0;
            while (!(dut.decrypt_zeroize_done && dut.encrypt_zeroize_done) &&
                   scrub_wait_cycles < MAX_WORDS + 32) begin
                if (session_ready)
                    ready_early = 1'b1;
                @(negedge clk);
                scrub_wait_cycles++;
            end
            check("reset scrub keeps session readiness closed", !ready_early);
            check("reset scrub traverses the complete secure memory depth",
                  scrub_wait_cycles >= MAX_WORDS - 1);
            check("reset scrub completion arrives within bounded overhead",
                  dut.decrypt_zeroize_done && dut.encrypt_zeroize_done &&
                  scrub_wait_cycles < MAX_WORDS + 32);

            check("reset scrub clears decrypt first/middle/last chunks",
                  read_decrypt_chunk(chunk_index_t'(0)) == '0 &&
                  read_decrypt_chunk(chunk_index_t'(31)) == '0 &&
                  read_decrypt_chunk(chunk_index_t'(63)) == '0);
            check("reset scrub clears encrypt plaintext first/middle/last chunks",
                  read_encrypt_plain_chunk(chunk_index_t'(0)) == '0 &&
                  read_encrypt_plain_chunk(chunk_index_t'(31)) == '0 &&
                  read_encrypt_plain_chunk(chunk_index_t'(63)) == '0);
            check("reset scrub clears encrypt ciphertext first/middle/last chunks",
                  read_encrypt_cipher_chunk(chunk_index_t'(0)) == '0 &&
                  read_encrypt_cipher_chunk(chunk_index_t'(31)) == '0 &&
                  read_encrypt_cipher_chunk(chunk_index_t'(63)) == '0);
            check("reset scrub clears release-gate first/middle/last beats",
                  read_release_gate_word(word_index_t'(0)) == 72'h0 &&
                  read_release_gate_word(word_index_t'(MAX_WORDS/2)) ==
                      72'h0 &&
                  read_release_gate_word(word_index_t'(MAX_WORDS-1)) ==
                      72'h0);

            ready_wait_cycles = 0;
            while (!session_ready && ready_wait_cycles < 200) begin
                @(negedge clk);
                ready_wait_cycles++;
            end
            if (!session_ready)
                $fatal(1, "post-reset full scrub session readiness timeout");
        end
    endtask

    task automatic send_input(input logic corrupt_tag);
        for (int i = 0; i < 17; i++)
            send_word(input_record[i] ^ ((i == 16 && corrupt_tag) ? 64'h1 : 64'h0));
        send_word(input_record[17]);
    endtask

    initial begin
        input_record[0]=64'h0000080143584c54; input_record[1]=64'h1122334455667788;
        input_record[2]=64'h0000246801020304; input_record[3]=64'h0000000000000005;
        input_record[4]=64'h0000000000000040; input_record[5]=64'h0000000000000005;
        input_record[6]=64'h0000000001020304; input_record[7]=64'h0;
        input_record[8]=64'hfde7ec841fab6ca5; input_record[9]=64'hc97d54707cd3614a;
        input_record[10]=64'h563cdfe278defe2b; input_record[11]=64'h92b7f0fb006ef254;
        input_record[12]=64'hdda69515c9fd568a; input_record[13]=64'h2cb511f593d68247;
        input_record[14]=64'h6c0b14b01049605f; input_record[15]=64'h22504bf4ed4626c7;
        input_record[16]=64'h18a6fd6f47530a68; input_record[17]=64'hf0ee51f83b7bd1c1;

        for (int i = 0; i < 8; i++) expected_record[i] = input_record[i];
        expected_record[8]=64'hd36b1cc007f0e23c; expected_record[9]=64'hfd7c9a662ff71fd6;
        expected_record[10]=64'h6ec790ac0785f797; expected_record[11]=64'h09afce7db1dbe30b;
        expected_record[12]=64'h2a4d7199e2307892; expected_record[13]=64'h9c2737a3099e3858;
        expected_record[14]=64'h5693855134422ab9; expected_record[15]=64'h19fdd7908cf726f2;
        expected_record[16]=64'h4635955209a5d9d4; expected_record[17]=64'h6da86213b85256b4;

        rotated_input_record[0]=64'h0000080143584c54;
        rotated_input_record[1]=64'h8877665544332211;
        rotated_input_record[2]=64'h000086430a0b0c0d;
        rotated_input_record[3]=64'h0000000000000009;
        rotated_input_record[4]=64'h0000000000000040;
        rotated_input_record[5]=64'h0000000000000009;
        rotated_input_record[6]=64'h000000000a0b0c0d;
        rotated_input_record[7]=64'h0;
        rotated_input_record[8]=64'ha6197e07a5d2ff4b;
        rotated_input_record[9]=64'h951134490d3b4ffe;
        rotated_input_record[10]=64'hc18412e70d21ea05;
        rotated_input_record[11]=64'h8529a108c4eca626;
        rotated_input_record[12]=64'h09efd9ab5bb4ee26;
        rotated_input_record[13]=64'h2c9e2762681e4ed5;
        rotated_input_record[14]=64'h7b3b2ab13cb99290;
        rotated_input_record[15]=64'h59aa08af0dd03771;
        rotated_input_record[16]=64'h30d33d94814c5fa5;
        rotated_input_record[17]=64'h962dcb2a6e62c30e;

        for (int i = 0; i < 8; i++)
            rotated_expected_record[i] = rotated_input_record[i];
        rotated_expected_record[8]=64'hcca611b2ae2e9576;
        rotated_expected_record[9]=64'h56157e0bd7a30f72;
        rotated_expected_record[10]=64'hf2fa11a14decea34;
        rotated_expected_record[11]=64'h2ecf3fb07a834170;
        rotated_expected_record[12]=64'hd2c41110e07d0961;
        rotated_expected_record[13]=64'h44e60ca6f6f0683c;
        rotated_expected_record[14]=64'h3b85ed02c94de71b;
        rotated_expected_record[15]=64'h26230acf8485b48f;
        rotated_expected_record[16]=64'hafaae7f4394069ce;
        rotated_expected_record[17]=64'hb4a3c6cb85eb1020;

        old_key_record[0]=64'h0000080143584c54;
        old_key_record[1]=64'h8877665544332211;
        old_key_record[2]=64'h000086430a0b0c0d;
        old_key_record[3]=64'h000000000000000a;
        old_key_record[4]=64'h0000000000000040;
        old_key_record[5]=64'h000000000000000a;
        old_key_record[6]=64'h000000000a0b0c0d;
        old_key_record[7]=64'h0;
        old_key_record[8]=64'hacf1ef7f6a53f1a2;
        old_key_record[9]=64'h5a56c716788b4a29;
        old_key_record[10]=64'hbd234539b6db0a79;
        old_key_record[11]=64'h1e21e2077f818bc7;
        old_key_record[12]=64'h94b7fcd1dd667f06;
        old_key_record[13]=64'h6b243bb4a03a584e;
        old_key_record[14]=64'h818f5bef52cc44a2;
        old_key_record[15]=64'hec37adbfeb04643c;
        old_key_record[16]=64'h6db36fb98326ddc3;
        old_key_record[17]=64'hc51b5cb0077eba57;

        rst_n=0; clear_error=0; keys_valid=1; k1_key=K1; k2_key=K2;
        session_valid=0; session_update=0; session_revoke=0;
        session_id=64'h1122334455667788; epoch=32'h01020304;
        direction=0; stream_id=16'h1234; initial_sequence=5;
        in_valid=0; in_data=0; out_ready=1; errors=0;

        test_reset_full_depth_scrub();

        reset_configure();
        check_lifecycle_level(0, "held session_update");
        check_lifecycle_level(1, "held session_revoke");
        check_lifecycle_level(2, "held !session_valid");
        check_lifecycle_level(3, "held !keys_valid");

        // The lifecycle cases deliberately abort partial records and leave
        // their sticky audit bit set. Start the functional vector from a
        // clean owner state so its legacy no-error expectation stays local.
        reset_configure();
        send_input(0);
        wait (done_count == 1);
        repeat (3) @(posedge clk);
        check("translated record has 18 words", received_count == 18);
        for (int i = 0; i < 18; i++)
            check($sformatf("translated word %0d matches K2 vector", i),
                  received[i] == expected_record[i]);
        check("valid translation has no errors", error_status == 0);

        // Rotate in place: no module reset is permitted between the old and
        // new atomic session snapshots.
        @(negedge clk);
        k1_key = K1_ROTATED;
        k2_key = K2_ROTATED;
        session_id = 64'h8877665544332211;
        epoch = 32'h0a0b0c0d;
        direction = 1'b1;
        stream_id = 16'h4321;
        initial_sequence = 64'd9;
        session_update = 1'b1;
        @(posedge clk); @(negedge clk); session_update = 1'b0;
        check("rotation immediately withdraws session readiness", !session_ready);
        while (!session_ready) @(negedge clk);
        for (int i = 0; i < 18; i++) send_word(rotated_input_record[i]);
        wait (done_count == 2);
        repeat (3) @(posedge clk);
        check("rotation emits one complete new-session record",
              received_count == 36);
        for (int i = 0; i < 18; i++)
            check($sformatf("rotated word %0d matches independent K2 vector", i),
                  received[18+i] == rotated_expected_record[i]);

        // Metadata and sequence are current, but this record is protected by
        // the erased old K1. It must fail authentication and emit no output.
        for (int i = 0; i < 18; i++) send_word(old_key_record[i]);
        wait (rejected_count == 1);
        repeat (5) @(posedge clk);
        check("old K1 is rejected after rotation", error_status[8]);
        check("old K1 emits no post-rotation GPU words", received_count == 36);
        check("old K1 does not complete a translated record", done_count == 2);

        // A key-valid withdrawal is the fail-closed lifecycle event delivered
        // by the session CDC on revoke.  It must synchronously make the
        // translator unavailable immediately and erase expanded AES key
        // material within the fixed 15-cycle scrub bound; reset is not an
        // acceptable prerequisite for session revocation.
        @(negedge clk);
        session_valid = 1'b0;
        session_revoke = 1'b1;
        @(posedge clk);
        @(negedge clk);
        session_revoke = 1'b0;
        repeat (3) @(posedge clk);
        check("session revoke withdraws translator readiness", !session_ready);
        check("session revoke blocks new record ingress", !in_ready);
        check("session revoke invalidates K1 expanded state immediately",
              !dut.u_decrypt.u_k1_decrypt.key_expanded);
        check("session revoke invalidates K2 expanded state immediately",
              !dut.u_encrypt.u_k2_encrypt.key_expanded);
        // The translator registers the raw lifecycle event before each child
        // presents its local zeroize_request to AES.  The AES-local contract
        // is 15 cycles; allow the already-checked integration latency here.
        repeat (15) @(posedge clk);
        #1;
        check("session revoke erases K1 schedule by cycle 15",
              k1_round_keys_erased());
        check("session revoke erases K2 schedule by cycle 15",
              k2_round_keys_erased());

        reset_configure();
        send_input(1);
        wait (rejected_count == 1);
        repeat (150) @(posedge clk);
        check("bad K1 tag emits no GPU record", received_count == 0);
        check("bad K1 tag never reports translation done", done_count == 0);
        check("bad K1 tag sets authentication error", error_status[8]);

        // An update during ingress must abort and scrub the old record, report
        // the lifecycle interruption, and recover under the new atomic key
        // snapshot without a module reset.
        reset_configure();
        for (int i = 0; i < 4; i++) send_word(input_record[i]);
        @(negedge clk);
        k1_key = K1_ROTATED;
        k2_key = K2_ROTATED;
        session_id = 64'h8877665544332211;
        epoch = 32'h0a0b0c0d;
        direction = 1'b1;
        stream_id = 16'h4321;
        initial_sequence = 64'd9;
        session_update = 1'b1;
        #1 check("mid-record update gates ingress immediately", !in_ready);
        @(posedge clk); @(negedge clk); session_update = 1'b0;
        check("mid-record update records a sticky lifecycle abort",
              error_status[23]);
        while (!session_ready) @(negedge clk);
        for (int i = 0; i < 18; i++) send_word(rotated_input_record[i]);
        wait (done_count == 1);
        repeat (3) @(posedge clk);
        check("aborted old record emits no prefix", received_count == 18);
        for (int i = 0; i < 18; i++)
            check($sformatf("post-abort rotated word %0d matches", i),
                  received[i] == rotated_expected_record[i]);

        // Revoke while K2 output is backpressured. No output handshake is
        // allowed after the event, and both expanded schedules must be erased.
        reset_configure();
        out_ready = 1'b0;
        send_input(0);
        wait (out_valid);
        @(negedge clk);
        session_valid = 1'b0;
        session_revoke = 1'b1;
        #1 check("revoke suppresses a pending output before handshake",
                 !out_valid);
        @(posedge clk); @(negedge clk); session_revoke = 1'b0;
        repeat (3) @(posedge clk);
        check("output-phase revoke leaves session closed", !session_ready);
        check("output-phase revoke invalidates K1 immediately",
              !dut.u_decrypt.u_k1_decrypt.key_expanded);
        check("output-phase revoke invalidates K2 immediately",
              !dut.u_encrypt.u_k2_encrypt.key_expanded);
        repeat (15) @(posedge clk);
        #1;
        check("output-phase revoke erases K1 schedule by cycle 15",
              k1_round_keys_erased());
        check("output-phase revoke erases K2 schedule by cycle 15",
              k2_round_keys_erased());
        out_ready = 1'b1;

        if (errors == 0) begin
            $display("ALL hdm_secure_record_translator TESTS PASSED");
        end else begin
            $display("%0d hdm_secure_record_translator TESTS FAILED", errors);
            $fatal(1, "hdm_secure_record_translator regression failed");
        end
        $finish;
    end

    initial begin #600000; $fatal(1, "TIMEOUT"); end
endmodule
