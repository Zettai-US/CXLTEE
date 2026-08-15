`timescale 1ns/1ps

// Direct storage-owner test. The ciphertext/tag constants were generated
// independently with Python cryptography AESGCM and are embedded so this test
// never derives its expected values from the RTL under test.
module tb_hdm_record_encrypt;
    localparam int MAX_RECORD_BYTES = 4096;
    localparam int MAX_WORDS = MAX_RECORD_BYTES / 8;
    localparam int MAX_CHUNKS = MAX_RECORD_BYTES / 64;
    localparam int MAX_OUTPUT_WORDS = 8 + MAX_WORDS + 2;
    localparam int TIMEOUT_CYCLES = 600000;

    localparam logic [4:0] ST_WAIT_KEY = 5'd0;
    localparam logic [4:0] ST_COLLECT = 5'd3;
    localparam logic [4:0] ST_START = 5'd4;
    localparam logic [4:0] ST_READ_PLAIN = 5'd6;
    localparam logic [4:0] ST_LATCH_PLAIN = 5'd7;
    localparam logic [4:0] ST_READ_CIPHER = 5'd12;
    localparam logic [4:0] ST_LATCH_CIPHER = 5'd13;
    localparam logic [4:0] ST_OUT_CIPHER_WORDS = 5'd14;

    localparam logic [255:0] K2 =
        256'h000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f;
    localparam logic [95:0] NONCE = 96'h010203040000000000000005;
    localparam logic [127:0] SHORT_TAG =
        128'h6da86213b85256b44635955209a5d9d4;
    localparam logic [127:0] MAX_TAG =
        128'h2965211ef4d042ba2e6679b7eef81291;
    localparam logic [511:0] SHORT_CIPHER_CHUNK = {
        64'h19fdd7908cf726f2, 64'h5693855134422ab9,
        64'h9c2737a3099e3858, 64'h2a4d7199e2307892,
        64'h09afce7db1dbe30b, 64'h6ec790ac0785f797,
        64'hfd7c9a662ff71fd6, 64'hd36b1cc007f0e23c
    };

    logic clk = 1'b0;
    /* verilator lint_off BLKSEQ */
    always #2 clk = ~clk;
    /* verilator lint_on BLKSEQ */

    logic rst_n;
    logic zeroize;
    logic zeroize_done;
    logic clear_error;
    logic keys_valid;
    logic [255:0] k2_key;
    logic record_valid;
    logic record_ready;
    logic [511:0] record_aad;
    logic [95:0] record_nonce;
    logic [15:0] record_length;
    logic data_valid;
    logic data_ready;
    logic [63:0] data;
    logic data_last;
    logic out_valid;
    logic out_ready;
    logic [63:0] out_data;
    logic record_done;
    logic [7:0] error_status;

    hdm_record_encrypt #(
        .MAX_RECORD_BYTES(MAX_RECORD_BYTES)
    ) dut (.*);

    logic [63:0] header [0:7];
    logic [511:0] max_cipher_chunks [0:MAX_CHUNKS-1];
    logic [63:0] received [0:MAX_OUTPUT_WORDS*20-1];
    int received_count;
    int done_count;
    int aes_start_count;
    int errors;
    logic held_pending;
    logic [63:0] held_data;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            received_count <= 0;
            done_count <= 0;
            aes_start_count <= 0;
            held_pending <= 1'b0;
            held_data <= '0;
        end else begin
            assert (!(dut.plain_ram_rd_en && dut.plain_ram_wr_en))
                else $fatal(1, "plaintext RAM read/write overlap");
            assert (!(dut.cipher_ram_rd_en && dut.cipher_ram_wr_en))
                else $fatal(1, "ciphertext RAM read/write overlap");
            if (dut.scrub_active) begin
                assert (dut.plain_ram_wr_en && dut.cipher_ram_wr_en)
                    else $fatal(1, "scrub did not erase both RAMs in parallel");
                assert (dut.plain_ram_wr_addr == dut.cipher_ram_wr_addr)
                    else $fatal(1, "scrub RAM addresses diverged");
                assert (dut.plain_ram_wr_data == '0 &&
                        dut.cipher_ram_wr_data == '0)
                    else $fatal(1, "scrub wrote nonzero material");
            end
            if (held_pending && !zeroize) begin
                assert (out_valid && out_data === held_data)
                    else $fatal(1, "output changed while stalled");
            end
            held_pending <= out_valid && !out_ready && !zeroize;
            if (out_valid && !out_ready && !zeroize)
                held_data <= out_data;
            if (out_valid && out_ready) begin
                if (received_count >= MAX_OUTPUT_WORDS*20)
                    $fatal(1, "capture overflow");
                received[received_count] <= out_data;
                received_count <= received_count + 1;
            end
            if (record_done)
                done_count <= done_count + 1;
            if (dut.state == ST_START)
                aes_start_count <= aes_start_count + 1;
        end
    end

    task automatic check(input string name, input logic condition);
        if (condition !== 1'b1) begin
            $display("FAIL: %s", name);
            errors++;
        end
    endtask

    task automatic clear_encrypt_error;
        @(negedge clk);
        clear_error = 1'b1;
        @(posedge clk);
        @(negedge clk);
        clear_error = 1'b0;
        check("clear_error clears malformed-record status",
              error_status == '0);
    endtask

    task automatic check_malformed_recovery(
        input string ctx,
        input int attempted_late_words
    );
        int output_base;
        int done_base;
        int aes_start_base;
        int timeout;
        logic fail_closed;
        output_base = received_count;
        done_base = done_count;
        aes_start_base = aes_start_count;
        fail_closed = 1'b1;

        check({ctx, ": malformed record latches length error"},
              error_status[1]);
        check({ctx, ": terminal rejection closes collection"},
              dut.state != ST_COLLECT && !data_ready);
        check({ctx, ": scrub high-water is clamped"},
              dut.scrub_limit <= 7'(MAX_CHUNKS));
        check({ctx, ": partial assembler is cleared"},
              dut.plaintext_assemble == '0);

        // Keep presenting extra words after the declared terminal boundary.
        // None may handshake or cause a wrapped normal RAM write.
        @(negedge clk);
        data_valid = attempted_late_words != 0;
        data_last = 1'b1;
        data = 64'hfeed_face_dead_beef;
        repeat (attempted_late_words) begin
            #1;
            check({ctx, ": attempted late word is not accepted"},
                  !data_ready);
            check({ctx, ": no collection write after terminal failure"},
                  !(dut.state == ST_COLLECT && dut.plain_ram_wr_en));
            check({ctx, ": occupied count never exceeds RAM depth"},
                  dut.plaintext_occupied_count <= 7'(MAX_CHUNKS));
            fail_closed &= !out_valid && !record_done &&
                           done_count == done_base &&
                           received_count == output_base;
            @(posedge clk);
            @(negedge clk);
        end
        data_valid = 1'b0;
        data_last = 1'b0;

        // Automatic cancellation must finish in a depth-bounded interval.
        timeout = 0;
        while ((!zeroize_done || dut.scrub_active) &&
               timeout < MAX_CHUNKS + 8) begin
            check({ctx, ": active scrub limit remains clamped"},
                  dut.scrub_limit <= 7'(MAX_CHUNKS));
            fail_closed &= !data_ready && !out_valid && !record_done &&
                           done_count == done_base &&
                           received_count == output_base;
            @(posedge clk);
            @(negedge clk);
            timeout++;
        end
        check({ctx, ": malformed cancellation completes within bound"},
              zeroize_done && !dut.scrub_active);
        check({ctx, ": malformed record never launches AES"},
              aes_start_count == aes_start_base);
        check({ctx, ": malformed record emits no output or completion"},
              fail_closed && done_count == done_base &&
              received_count == output_base && !out_valid && !record_done);
        check_all_ram_zero({ctx, ": cancellation contents"});
        wait_record_ready({ctx, ": ready after cancellation"});
        check({ctx, ": error remains latched after cancellation"},
              error_status[1]);
        clear_encrypt_error();
    endtask

    function automatic logic [63:0] record_header_word(
        input int word_index,
        input int length_bytes
    );
        if (word_index == 4)
            record_header_word = 64'(length_bytes);
        else
            record_header_word = header[word_index];
    endfunction

    function automatic logic [511:0] record_aad_for_length(
        input int length_bytes
    );
        logic [511:0] result;
        for (int i = 0; i < 8; i++)
            result[i*64 +: 64] = record_header_word(i, length_bytes);
        return result;
    endfunction

    function automatic logic [63:0] short_plaintext_word(input int index);
        short_plaintext_word = {
            8'(index*8 + 7), 8'(index*8 + 6),
            8'(index*8 + 5), 8'(index*8 + 4),
            8'(index*8 + 3), 8'(index*8 + 2),
            8'(index*8 + 1), 8'(index*8)
        };
    endfunction

    function automatic logic [63:0] max_plaintext_word(input int index);
        max_plaintext_word = 64'hc001_0000_0000_0000 |
            ((64'(index) >> 3) << 8) | (64'(index) & 64'h7);
    endfunction

    function automatic logic [63:0] expected_cipher_word(
        input int length_bytes,
        input int word_index
    );
        if (length_bytes == 64)
            expected_cipher_word =
                SHORT_CIPHER_CHUNK[(word_index % 8)*64 +: 64];
        else
            expected_cipher_word =
                max_cipher_chunks[word_index / 8]
                    [(word_index % 8)*64 +: 64];
    endfunction

    function automatic logic [63:0] expected_output_word(
        input int length_bytes,
        input int word_index
    );
        int payload_words;
        logic [127:0] expected_tag;
        payload_words = length_bytes / 8;
        expected_tag = length_bytes == 64 ? SHORT_TAG : MAX_TAG;
        if (word_index < 8)
            expected_output_word =
                record_header_word(word_index, length_bytes);
        else if (word_index < 8 + payload_words)
            expected_output_word =
                expected_cipher_word(length_bytes, word_index - 8);
        else if (word_index == 8 + payload_words)
            expected_output_word = expected_tag[63:0];
        else
            expected_output_word = expected_tag[127:64];
    endfunction

    task automatic wait_record_ready(input string ctx);
        int timeout;
        timeout = 0;
        while (!record_ready && timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!record_ready)
            $fatal(1, "record_ready timeout: %s", ctx);
    endtask

    task automatic send_metadata(input int length_bytes);
        wait_record_ready("metadata");
        @(negedge clk);
        record_aad = record_aad_for_length(length_bytes);
        record_nonce = NONCE;
        record_length = 16'(length_bytes);
        record_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        record_valid = 1'b0;
    endtask

    task automatic send_plain_word(
        input logic [63:0] word,
        input logic last_word
    );
        int timeout;
        @(negedge clk);
        data = word;
        data_last = last_word;
        data_valid = 1'b1;
        timeout = 0;
        while (!data_ready && timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (!data_ready)
            $fatal(1, "data_ready timeout");
        @(posedge clk);
        @(negedge clk);
        data_valid = 1'b0;
        data_last = 1'b0;
    endtask

    task automatic send_payload(input int length_bytes);
        int payload_words;
        payload_words = length_bytes / 8;
        for (int i = 0; i < payload_words; i++) begin
            if (length_bytes == 64)
                send_plain_word(short_plaintext_word(i),
                                i == payload_words - 1);
            else
                send_plain_word(max_plaintext_word(i),
                                i == payload_words - 1);
        end
    endtask

    task automatic stall_current_word(input string ctx);
        logic [63:0] snapshot;
        @(negedge clk);
        snapshot = out_data;
        out_ready = 1'b0;
        repeat (8) begin
            @(negedge clk);
            check({ctx, ": out_valid held"}, out_valid);
            check({ctx, ": out_data stable"}, out_data === snapshot);
        end
        out_ready = 1'b1;
    endtask

    task automatic apply_max_output_stalls;
        wait (out_valid && dut.output_word_index == 3'd7);
        stall_current_word("header boundary stall");
        wait (out_valid && dut.state == ST_OUT_CIPHER_WORDS &&
              dut.output_chunk_index == 0 &&
              dut.output_word_index == 0);
        stall_current_word("cipher chunk 0 boundary stall");
        wait (out_valid && dut.state == ST_OUT_CIPHER_WORDS &&
              dut.output_chunk_index == 31 &&
              dut.output_word_index == 0);
        stall_current_word("cipher chunk 31 boundary stall");
        wait (out_valid && dut.state == ST_OUT_CIPHER_WORDS &&
              dut.output_chunk_index == 63 &&
              dut.output_word_index == 0);
        stall_current_word("cipher chunk 63 boundary stall");
    endtask

    task automatic run_vector(
        input string ctx,
        input int length_bytes,
        input logic add_stalls
    );
        int output_base;
        int done_base;
        int expected_words;
        int error_base;
        output_base = received_count;
        done_base = done_count;
        expected_words = 8 + length_bytes / 8 + 2;
        error_base = errors;
        fork
            begin
                if (add_stalls)
                    apply_max_output_stalls();
            end
            begin
                send_metadata(length_bytes);
                send_payload(length_bytes);
                wait (done_count == done_base + 1);
            end
        join
        wait (received_count == output_base + expected_words);
        repeat (3) @(posedge clk);
        check({ctx, ": completion pulses exactly once"},
              done_count == done_base + 1);
        check({ctx, ": emits exact record size"},
              received_count == output_base + expected_words);
        for (int i = 0; i < expected_words; i++)
            check($sformatf("%s: output word %0d matches independent vector",
                            ctx, i),
                  received[output_base+i] ==
                      expected_output_word(length_bytes, i));
        check({ctx, ": no encrypt error"}, error_status == '0);
        if (errors == error_base)
            $display("PASS: %s", ctx);
    endtask

    task automatic check_all_ram_zero(input string ctx);
        logic all_plain_zero;
        logic all_cipher_zero;
        all_plain_zero = 1'b1;
        all_cipher_zero = 1'b1;
        for (int i = 0; i < MAX_CHUNKS; i++) begin
            all_plain_zero &= dut.u_plaintext_chunk_ram.mem[i] == '0;
            all_cipher_zero &= dut.u_ciphertext_chunk_ram.mem[i] == '0;
        end
        check({ctx, ": all 64 plaintext RAM entries erased"},
              all_plain_zero);
        check({ctx, ": all 64 ciphertext RAM entries erased"},
              all_cipher_zero);
        check({ctx, ": plaintext last occupied chunks 62/63 erased"},
              dut.u_plaintext_chunk_ram.mem[62] == '0 &&
              dut.u_plaintext_chunk_ram.mem[63] == '0);
        check({ctx, ": ciphertext last occupied chunks 62/63 erased"},
              dut.u_ciphertext_chunk_ram.mem[62] == '0 &&
              dut.u_ciphertext_chunk_ram.mem[63] == '0);
    endtask

    task automatic zeroize_and_recover(
        input string ctx,
        input int expected_scrub_chunks
    );
        int output_base;
        int done_base;
        int scrub_writes;
        int timeout;
        int completion_edges;
        logic fail_closed;
        logic saw_scrub;
        logic saw_done_low;
        logic previous_done;
        logic [$clog2(MAX_CHUNKS)-1:0] previous_scrub_index;
        output_base = received_count;
        done_base = done_count;
        @(negedge clk);
        zeroize = 1'b1;
        #1;
        check({ctx, ": zeroize immediately closes metadata"}, !record_ready);
        check({ctx, ": zeroize immediately closes plaintext"}, !data_ready);
        check({ctx, ": zeroize immediately suppresses output"}, !out_valid);
        check({ctx, ": raw zeroize does not directly drive AES"},
              !dut.u_k2_encrypt.zeroize);
        check({ctx, ": capture half-cycle leaks no public activity"},
              !record_ready && !data_ready && !out_valid && !record_done);
        @(posedge clk);
        @(negedge clk);
        check({ctx, ": registered zeroize reaches AES after capture"},
              dut.u_k2_encrypt.zeroize);
        scrub_writes = 0;
        timeout = 0;
        completion_edges = 0;
        fail_closed = 1'b1;
        saw_scrub = 1'b0;
        saw_done_low = !zeroize_done;
        previous_done = zeroize_done;
        previous_scrub_index = '0;
        while (!zeroize_done && timeout < MAX_CHUNKS + 16) begin
            if (dut.scrub_active) begin
                if (saw_scrub)
                    check({ctx, ": scrub index advances monotonically"},
                          dut.scrub_index == previous_scrub_index + 1'b1);
                else
                    check({ctx, ": scrub starts at index zero"},
                          dut.scrub_index == '0);
                previous_scrub_index = dut.scrub_index;
                saw_scrub = 1'b1;
            end
            if (dut.plain_ram_wr_en && dut.cipher_ram_wr_en)
                scrub_writes++;
            fail_closed &= !record_ready && !data_ready && !out_valid &&
                           !record_done && done_count == done_base &&
                           received_count == output_base;
            @(posedge clk);
            @(negedge clk);
            if (!zeroize_done)
                saw_done_low = 1'b1;
            if (saw_done_low && !previous_done && zeroize_done)
                completion_edges++;
            previous_done = zeroize_done;
            timeout++;
        end
        check({ctx, ": scrub completes"}, zeroize_done);
        check($sformatf("%s: scrubs exactly %0d occupied chunks",
                        ctx, expected_scrub_chunks),
              scrub_writes == expected_scrub_chunks);
        check({ctx, ": cancellation remains fail closed"}, fail_closed);
        check({ctx, ": zeroize acknowledges exactly once"},
              completion_edges == 1);
        repeat (32) begin
            @(posedge clk);
            @(negedge clk);
            check({ctx, ": held zeroize remains in WAIT_KEY"},
                  dut.state == ST_WAIT_KEY);
            check({ctx, ": held zeroize blocks AES key presentation"},
                  !dut.aes_key_valid);
            check({ctx, ": held zeroize blocks key-expansion escape"},
                  !dut.u_k2_encrypt.key_expanded);
            check({ctx, ": held zeroize emits no stale completion"},
                  !out_valid && !record_done && done_count == done_base &&
                  received_count == output_base);
            check({ctx, ": held level does not restart completed scrub"},
                  !dut.scrub_active && dut.scrub_index == '0);
            check({ctx, ": held level does not repeat acknowledgement"},
                  completion_edges == 1);
        end
        check_all_ram_zero({ctx, ": scrub contents"});
        zeroize = 1'b0;
        wait_record_ready({ctx, ": release"});
    endtask

    task automatic wait_state(input logic [4:0] wanted, input string ctx);
        int timeout;
        timeout = 0;
        while (dut.state != wanted && timeout < TIMEOUT_CYCLES) begin
            @(negedge clk);
            timeout++;
        end
        if (dut.state != wanted)
            $fatal(1, "state timeout: %s", ctx);
    endtask

    initial begin
        header[0] = 64'h0000080143584c54;
        header[1] = 64'h1122334455667788;
        header[2] = 64'h0000246801020304;
        header[3] = 64'h0000000000000005;
        header[4] = 64'h0000000000000040;
        header[5] = 64'h0000000000000005;
        header[6] = 64'h0000000001020304;
        header[7] = 64'h0000000000000000;

        max_cipher_chunks[0] = 512'he6c2eaacb7cd1fcda1a4b06507701b8f73081a8f22b41175cd6a54bdc11259b6d6b0d361aac1fa10b9d085b81497e6853273976a24fd16df146c19c404f2e33c;
        max_cipher_chunks[1] = 512'hc8ab6397a9740f2bd0165cc803efc090fa50b7ab8e4fb24e2b44ae75d110d3ffda7e6cc92b116696f76f734e55335f32934fc794c3e9323138d220d1e5c23d21;
        max_cipher_chunks[2] = 512'hd9e066fb8332eb3cc230f7aabbb6a606662106584093e6a2f435f21bc95e65f43ca531f0321d9f43184a277aecc6ab5560296ff7ec0d675a4d362e7791579a6d;
        max_cipher_chunks[3] = 512'h4555f711660cac2cece6bac8ea3c64867887f72a4c0464ded8e7612fc9932bc2de80ce002a301d7df177c737f35723cd9e32bce7f51296dd7e5dc53e85f51510;
        max_cipher_chunks[4] = 512'hf6f798eba7a0f9d9637347c0df5d53a6211bd372f4fc6f46fee883653410c2bf1a85da41af2e23bbe510d664eec1b213f16ab755aa0b56d62afaf5e4aab7bdbe;
        max_cipher_chunks[5] = 512'h9e4cc8ac93ea099bcda403c94325229dba06b4ec5b5cf3fc2d105e596afce1126ba172e3f94c64e138d44a229413e1bd137576d2673f1070cd6931ff5f018fce;
        max_cipher_chunks[6] = 512'hfa2de1bdb85c0932bbbdef806eca01d35b6b6099bcbe5fd5d80fdecbb4f625b197be5f2c110f798de87342f51ea6684837a703036c47dfd5fca2d163a10a7b06;
        max_cipher_chunks[7] = 512'he9b2a6ba2f8cfd826d0d9362d321e196d7b653c7a69c4321bf7ad78eef94c7b2e92f254793e2c723491417b062ca7111fa32dc9e754aee7bc9c090fc01ef8115;
        max_cipher_chunks[8] = 512'h69d88ffa26fd45229f72b36c13bf1b1bb04c25377f24d5cefd9830a46986d816a7ccc018562fe38ad044491a8f362f2c3b1c3115e65e88c4999459dec5f07e06;
        max_cipher_chunks[9] = 512'h9a9c00855ab8637ca228184c4e5a9ca688f84eefb7fa7b2d0c3b3c2d7229a6a3d3612b7e48b3baeb246c7d47daf87e82071af5b3050995dffa126e5d8704118d;
        max_cipher_chunks[10] = 512'h2786188113600cb10f358ed687e6dd576a462220bde42945710943a700dcfce8a8407e0299f178586d1095f3201654af68265d22ea8327d18b064fdb32e3ac20;
        max_cipher_chunks[11] = 512'hd5aa18d57aee3ee38136795473f9f3fec3c95f7fd16e378272b3a9a00c99e2082dd183d0845e828bd4901e7e4cad00f9b98cc89deab4862d694180b392f60df6;
        max_cipher_chunks[12] = 512'hbb68e832a055e891c723cca0260bf2616ae52be33f6b5a65550b3e0f87cc16af23a807c8b5ce4360236c6f52d83d051f44c8991379b1e4eca6149156a359796f;
        max_cipher_chunks[13] = 512'h53e2fa3660adeaf1de67f419d747b72ba6bb861478b20f7d5ed440248fe572c9192eeecf88d8f1781cfa6ab0af658acaf87cff17af2b644af5625a5f2d621dd6;
        max_cipher_chunks[14] = 512'h532378ed2e138337da2248983eee745d2046328c0360b481f8868f824c7d82ca6a45897b66cd36d74db72b284e460a455ad4a38582683cbf6f7a2dac248d8500;
        max_cipher_chunks[15] = 512'hc0ee502187d328377192b2438df7c5877492634b7e7ea92184824fe73e98ef25c86f42be328432aa428714e833ec09a3ac98ef59c74772729b2514360a42e12e;
        max_cipher_chunks[16] = 512'h8093935e1c429f46f56f5d52784a4df235231520d0b37e06238c052004aa0a7da09c2992df72485ecf5168377f22a5f9a4c705a6102ac8f932d604d9cad57d51;
        max_cipher_chunks[17] = 512'h3acfaa511e6005e699a267f283aca5e5251dda4554c5e31940dbeec9f393116309e14b16002ab83c2aa2bdef58a7a6b13db87b8fcc0d79d607bcb69ca394792a;
        max_cipher_chunks[18] = 512'h690b80f5c4e3cc358545889df78ebfa233efda96eb6915e377b2f287f7b0bc80724100dc4588600521ce34e7fcd4806b3b0b9c30eb3ccebd3caec7b061095b49;
        max_cipher_chunks[19] = 512'h01006af673ac2b5e2b5694749203c1f528bf8c75e519d4697f05f208473db7b152ab9f98aba9c46904fe94a6cc781bdca60d06db8445a9d16f8f60b96e62988a;
        max_cipher_chunks[20] = 512'h4a84845247c74e4933324b7b62a69e3a04af4238a099abd2a530cd4a7c5bcd143b526cf8f332279fcfd762b8510802a9eb1db86cc8ef7dd787c6f90570338643;
        max_cipher_chunks[21] = 512'h086a6f23c12fe328679a4d55004ecd011adfea5e1ddb30fe4bb3f8153a7a0a6f602323d429e4d316ae10a8e01ff5bce6a1473978816ccb43bbafcd0c28509daa;
        max_cipher_chunks[22] = 512'hda3be52c5544f93aada17bd57dfcb8895469c3a45c86f23a53b23bc31d17ad470ae01dff31588dd68bef6a32d42bdccb51acbbdc1ff7ff489b50c24889b9c435;
        max_cipher_chunks[23] = 512'ha3501bc529fd8cd7fd73ad069adad63b5b411923963d92e5701b063aca97ae41c9c04475fa8e8360e3fef861a5d624eab06465d25c4d1d9c13ee16bd6ae7d1f8;
        max_cipher_chunks[24] = 512'hcd8135058fde62e18507c5b3da72328f3f1b87cee51e5a118099e2437623da3054db72f123a900e4ffd811948b4f4801b05d01e89a02f40d218019dd98334802;
        max_cipher_chunks[25] = 512'hc018202426f0d39550f3b3d15ade7b630fbcbb2cd6f17a8ae1416969c47cec9273cde18a6584792d268a80edddb39caddbb63308752283abbf3a5ae4b36d0eb1;
        max_cipher_chunks[26] = 512'hc7e2098e112dc5b316738573e9887bf1f8d118cc79cebf1fe7b5ae797d60ef397c5245164b673531386b40e6755a1e8493106f3e523e2884905dcf9974bae9d4;
        max_cipher_chunks[27] = 512'hfc7a292630be748317f46334c0789065ddcbae61af602fc0ba39d807a73ca7202518eb84c2b804445672a108147e3096d3c84d4e483b0bd922a56c07b03026c9;
        max_cipher_chunks[28] = 512'h4ff603cb0cfc1eb172ee20d204cb3aec44227e64d1f218bec9b88d4f9cfa0ffa7bc34b53f4b0eb9ad777573d87be64237e152860ca47d89a3330a0ae93a95920;
        max_cipher_chunks[29] = 512'h14d2c5658e6aa3f07b1ed7e3220fc9731933645c1a741a0ee2402d4b0e5c32ae452cc6735022f0f53aed96791fcc8e2c9b0702bf64e409c8f902453d5784ac8d;
        max_cipher_chunks[30] = 512'hbea271f2e140a4e9327963e60781405300205e6fa64f533189162b52aafd57e9eed7c66175408e6cd1998e67fadcacbc22225ecb9661e3ec266f40ceade55f9c;
        max_cipher_chunks[31] = 512'h47d458907926df19c6d72e432c512233b0bd6c908dd58e850142737872fbb2f734ea3c79e636da3d4de4ad6b795b2b7089262b8ccee79dd10d39b007aee054e3;
        max_cipher_chunks[32] = 512'h27dafcc345cc13b9a4a1d21d297c1a4a38b97796840b5f45d8e772520153a484414242f686302ff5995e124c83a5dbe11d19b450a7eb6ff091c5b546025b26e3;
        max_cipher_chunks[33] = 512'he6a7b405c03964ed0ec1970c9338c9f0427a4b7e06e6d38979ac8b4d2b79cc38e418b9405cccfd96676b5fc13c685fd91e35fe1652000f965409468f238b0858;
        max_cipher_chunks[34] = 512'h459f9a49edb5f19f6f603a2c5843147f9e0a2a32d3fcbaa166d47d7a483eed88a3f12f53b79fcb05b5782b417eb9948ddf5b03c3a0ff73c21b663aee7400d985;
        max_cipher_chunks[35] = 512'h69baba2956d007d1d37e96723956cd473218b284f3a131df7df2810630df966bf9d25754f45cd78fed84c719fd3f259a5a32a85eca73f09166b2940c8cf69c5b;
        max_cipher_chunks[36] = 512'hf65cca3304c9749f16e3bd14c3671a12916cd3d5a055e071d720f56e021870b1a606f7f85ac07b4cca67282773ef6e9d99648d1af3faab57a1dabebe36ced73a;
        max_cipher_chunks[37] = 512'h12c3cb52db72c24c9f3025749ded233828e1c130e9bf96f1a13ecb0d7c42f6128a6e6f4e28ce0875ed55a032bf41909559781d0d95af49a4e349af8b84001211;
        max_cipher_chunks[38] = 512'h22a121ff25d17d3b9866e9cfdf5255a35aa0aa1345cb6d7389f824ce480c48c0e03d1c3b8ca87febca87f1d848d73be0900158b73d47f863aa80c92855d0ffa9;
        max_cipher_chunks[39] = 512'hd27a267c8b9aea1583addc9dd271d258c752a473f10230990e9b0054c97928b02ff4246fde6f7ecb79d3ede1e27f99451f3af1f1305e9e9062c90a0ced90d3e4;
        max_cipher_chunks[40] = 512'h985adc382ef2e0be63a5e5d68d9b5ed2df6de9605a37b4a40895f0dee85bd67d326ed19dd9089c6eb37d3bcba5e0fff0ea092d0f34c7ae541a03f8e1c5dedfb0;
        max_cipher_chunks[41] = 512'h016c1a543a9e642e6e34ea9246c952ff0f6b6d7bc5f9427aae51f95b295582f6bc24bde4d5ec8f868a7d7bf3bf697b33d60af3d47ac1ab00b6a3ca952a8df86f;
        max_cipher_chunks[42] = 512'hbcac6943de39b490c11b3ba13298a52b306f241f9ab2862010ccfc3e9c74e2fe9f8f88f02ff14851c80adf24030fd7ae6882419452cfbbf4f0c84a9f887e5248;
        max_cipher_chunks[43] = 512'h74aca0fee5a1ea73a9e9eaf3274d31ace02d62d94d6dc73ce3991ad4a65f5653ae7796db70680438d8413f5d001270cf4256b4155794545480b50c5d2a17317f;
        max_cipher_chunks[44] = 512'h2356092e22b85fae5aed164bab5aee0979347005c24a6bb0e3a35e8be029e5115fce5625307bc0ea4788e3295415ba676e9d328e6378d42d4c2767fb74ef6e0f;
        max_cipher_chunks[45] = 512'h9a31cb944d65eda07de9df9c665239f2791b43a11b08828840b3ff3b804272ba1350a5849d70750044611260d46d7d66bc09441de7a453d51823b4510d1fe978;
        max_cipher_chunks[46] = 512'h4c36c2332239255e0a8fb246a6a1829f20f1b28287b4363842645894cc10e9e3cfaa4a196157be36be3cc0e8f8aa5ae47bb720ef1eadf0b52dee66f6471ed772;
        max_cipher_chunks[47] = 512'h99fbdfc0ad7f7afa2b4a27213cb9394991e4ab03aaba7c185e6b15b412fc99118544b6abcd37d5a0e28edc54ca3fea4a8c3075bfe17bda8ad47f93a64b164b99;
        max_cipher_chunks[48] = 512'h7de641d0cc0503f66fc5190a9d7d37b147e866150e27b991a9946136d2e1b9a260222d245aa2a2c089f707aa232bc5059792ba7f49b77116eaaefb7fa9c41f06;
        max_cipher_chunks[49] = 512'h5aeb66e0d4bf73da761fcc2ad02286ca404cb55b954bf541f8b03fa3c4e2a3c38daf76e6cb7dc84d4396f7ce3f4d305750c233e60bcfc95aa60b05b50768a120;
        max_cipher_chunks[50] = 512'h7caf80b865f0343cb9aea15ce9109374ac80bf6892f4bd50039e094e5d202e7adb004263358fdfcab9b849b6cc00bbb1bb13f31565819f9ff27abb9dd147a8d5;
        max_cipher_chunks[51] = 512'he1095741feb3208a1eb811ff0af174005673cec8447c0e4cf2e3475afbf07765f40fac882cb0eb3c1aa01de03e50275a354ed1acf075ca06daa80562e091a6f8;
        max_cipher_chunks[52] = 512'h5d8f6c4f19980679c38f42f420371dd7dee381bb9fc04c9f0f8a716a32f3fccc2c5bd55e564834d40efaf15e14738d55c4de09251f3851aca697bbd3b34c3d3b;
        max_cipher_chunks[53] = 512'h30837f556a9e2867ca05cbd1bafaad9072574ff86f8e6de8deb1eb9a5d6f9baaab02600ca3f885ac12cd260a33efd6552120211dd010b70b8d28cd3bc79f83cc;
        max_cipher_chunks[54] = 512'hf7a18e173ff289504946b547871662c8585dc94dcb9ea40bd205cc76b4294d22becfd8ef0a748a344d08858625a5af0790e75b64a70cf0dec5ec304af6a25d1f;
        max_cipher_chunks[55] = 512'h7383fc2f6a2a6d0f3347ea1fc2de164458474496580af5309398210b67e81773c918d821ce50b9b29ef8b96d01cd0ca4b00b4e54f9e46d6d1d9198893fb0db07;
        max_cipher_chunks[56] = 512'hbc8aa3c8856da788da8b5b3b98d9b19faf54e5b6e5ba89879abe6986a838c4d5422eab8c8e65f4a1211ef8dd0ccb9ba5b36b4fb1886f8346d2a3c0f35a1f2469;
        max_cipher_chunks[57] = 512'he74579a64bbe8982f81dd8c4a1e304d1e9ff39e2ad2be34f8347b288c48633ec2edb746ac638af65edfb4dc69a46ef169b43e4e9ea188f4f9da4be7fb3e3dde5;
        max_cipher_chunks[58] = 512'h39aa47b22e65ce90a3468a05574954425171ced266aa97d7c3ac901694cf129fc2c9dbcf53383425ebd31f659a422bce578a8c9086e731231438c63529fe3bff;
        max_cipher_chunks[59] = 512'h20fb3562f61e974c4ed5a816474815139238c66e56a3fb7f06bded2c9f51a109abe3c3ed11d063e6825c896699dc78ffe89bb7edb1236a9733a800b317ba51b3;
        max_cipher_chunks[60] = 512'hc4e5bb8b1cb587e9e45e40ccfaa99b5574dc07ffa035752731ea285974da7608a6c9b632b99a14d48f0a8eea47bfe6a81bfd395701a2d1a73788ae86d55aec89;
        max_cipher_chunks[61] = 512'h4df8511f0976f6d44badca381e999148a0dfa112feaec6c5571fafd18f3702cfdfa12f34323b6cbeee02e2098f996bb497c89a15f150ec94b4a213ed06b80f3f;
        max_cipher_chunks[62] = 512'h3d9e2ba256d997f3deaf32d88eb3212d890f7e348431688e62772d13384f40ea0ea53b7bdc3926aa817d77dcb411c8660947ffe4ad70bbaf0a460543df66fd20;
        max_cipher_chunks[63] = 512'h0fc679ed5f2deedabab02c212aab39adc65cef28ca18501e109ad020cfbac36e0d4d676aee7cb754efe3f76abe547a0b598b9b692ebd1bc052e2f423e297a164;

        rst_n = 1'b0;
        zeroize = 1'b0;
        clear_error = 1'b0;
        keys_valid = 1'b1;
        k2_key = K2;
        record_valid = 1'b0;
        record_aad = '0;
        record_nonce = '0;
        record_length = '0;
        data_valid = 1'b0;
        data = '0;
        data_last = 1'b0;
        out_ready = 1'b1;
        errors = 0;

        repeat (5) @(posedge clk);
        rst_n = 1'b1;
        wait_record_ready("initial reset scrub/key expansion");
        check_all_ram_zero("reset scrub");

        run_vector("64-byte baseline", 64, 1'b0);

        // An early terminal marker must discard the partial local assembly,
        // latch an error, and never launch AES.
        send_metadata(64);
        for (int i = 0; i < 4; i++)
            send_plain_word(short_plaintext_word(i), i == 3);
        check_malformed_recovery("early data_last", 0);
        run_vector("clean 64-byte rerun after early data_last", 64, 1'b0);

        // Missing the declared terminal marker closes data_ready on the eighth
        // word. A later ninth word with data_last must remain unaccepted.
        send_metadata(64);
        for (int i = 0; i < 8; i++)
            send_plain_word(short_plaintext_word(i), 1'b0);
        check_malformed_recovery("late data_last", 1);
        run_vector("clean 64-byte rerun after late data_last", 64, 1'b0);

        // Reproduce the original wrap hazard at maximum length: omit the
        // terminal marker on word 512 and attempt another complete chunk.
        // No attempted word 513..520 may be accepted or address chunk 64/0.
        send_metadata(MAX_RECORD_BYTES);
        for (int i = 0; i < MAX_WORDS; i++)
            send_plain_word(max_plaintext_word(i), 1'b0);
        check_malformed_recovery(
            "missing max data_last with attempted words beyond max", 8);
        run_vector("clean 4096-byte rerun after missing max data_last",
                   MAX_RECORD_BYTES, 1'b0);

        // Held zeroize with no occupied chunk must never accept keys_valid or
        // escape WAIT_KEY until zeroize is released.
        zeroize_and_recover("held zeroize with zero occupied chunks", 0);
        run_vector("clean rerun after empty cancel", 64, 1'b0);

        // Cancel while seven plaintext words are only in the local assembler.
        send_metadata(64);
        for (int i = 0; i < 7; i++)
            send_plain_word(short_plaintext_word(i), 1'b0);
        zeroize_and_recover("zeroize during plaintext packing", 0);
        run_vector("clean rerun after packing cancel", 64, 1'b0);

        send_metadata(64);
        send_payload(64);
        wait_state(ST_READ_PLAIN, "plaintext RAM read");
        check("plaintext read enable is active", dut.plain_ram_rd_en);
        zeroize_and_recover("zeroize during plaintext RAM read", 1);
        run_vector("clean rerun after plaintext read cancel", 64, 1'b0);

        send_metadata(64);
        send_payload(64);
        wait_state(ST_LATCH_PLAIN, "plaintext RAM latch");
        check("plaintext latch has no concurrent read",
              !dut.plain_ram_rd_en);
        zeroize_and_recover("zeroize during plaintext RAM latch", 1);
        run_vector("clean rerun after plaintext latch cancel", 64, 1'b0);

        send_metadata(64);
        send_payload(64);
        wait (dut.cipher_ram_wr_en);
        check("AES output writes the complete expected ciphertext chunk",
              dut.cipher_ram_wr_data == SHORT_CIPHER_CHUNK);
        zeroize_and_recover("zeroize during ciphertext RAM write", 1);
        run_vector("clean rerun after ciphertext write cancel", 64, 1'b0);

        send_metadata(64);
        send_payload(64);
        wait_state(ST_READ_CIPHER, "ciphertext RAM read");
        check("ciphertext read enable is active", dut.cipher_ram_rd_en);
        zeroize_and_recover("zeroize during ciphertext RAM read", 1);
        run_vector("clean rerun after ciphertext read cancel", 64, 1'b0);

        send_metadata(64);
        send_payload(64);
        wait_state(ST_LATCH_CIPHER, "ciphertext RAM latch");
        check("ciphertext latch has no concurrent read",
              !dut.cipher_ram_rd_en);
        zeroize_and_recover("zeroize during ciphertext RAM latch", 1);
        run_vector("clean rerun after ciphertext latch cancel", 64, 1'b0);

        out_ready = 1'b0;
        send_metadata(64);
        send_payload(64);
        wait (out_valid);
        repeat (4) @(negedge clk);
        check("held output remains valid before cancellation", out_valid);
        zeroize_and_recover("zeroize during held output", 1);
        out_ready = 1'b1;
        run_vector("clean rerun after held-output cancel", 64, 1'b0);

        // All 64 plaintext chunks are occupied, including entries 62 and 63.
        // Hold zeroize high with keys_valid through the complete maximum scrub.
        send_metadata(MAX_RECORD_BYTES);
        send_payload(MAX_RECORD_BYTES);
        wait_state(ST_READ_PLAIN, "maximum plaintext RAM read");
        check("maximum record occupies chunk 62",
              dut.u_plaintext_chunk_ram.mem[62] != '0);
        check("maximum record occupies chunk 63",
              dut.u_plaintext_chunk_ram.mem[63] != '0);
        zeroize_and_recover("held zeroize with maximum occupied chunks",
                            MAX_CHUNKS);

        // Exact maximum clean rerun: all 8 header words, 512 ciphertext
        // words, and both tag words are checked with boundary backpressure.
        run_vector("4096-byte clean rerun", MAX_RECORD_BYTES, 1'b1);
        check_all_ram_zero("maximum successful consume");

        if (errors == 0)
            $display("ALL hdm_record_encrypt TESTS PASSED");
        else begin
            $display("%0d hdm_record_encrypt TESTS FAILED", errors);
            $fatal(1, "hdm_record_encrypt regression failed");
        end
        $finish;
    end

    initial begin
        repeat (TIMEOUT_CYCLES) @(posedge clk);
        $fatal(1, "TIMEOUT");
    end
endmodule
