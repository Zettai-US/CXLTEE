`timescale 1ns/1ps

// R-Tile integration contract: host CXL.mem writes arrive as independent
// 64-byte AXI transactions (AWLEN=0, WLAST=1).  The secure writer must
// assemble a complete record across those transactions, acknowledge only
// on-die buffering for intermediate lines, and withhold the final response
// until authentication, K1->K2 translation, and DDR commit complete.
module tb_cxltee_hdm_record_axi_writer_cacheline #(
    parameter int MAX_RECORD_BYTES = 4096
);
    localparam int MAX_OUTPUT_LINES = MAX_RECORD_BYTES / 64 + 2;
    localparam logic [3:0] WR_IDLE = 4'd0;
    localparam logic [3:0] WR_FETCH_LINE = 4'd5;
    localparam logic [3:0] WR_HAVE_LINE = 4'd6;
    localparam logic [3:0] WR_WAIT_B = 4'd9;
    localparam logic [2:0] LC_REVOKED = 3'd0;
    localparam int REVOKE_AT_FETCH = 0;
    localparam int REVOKE_AT_HELD_LINE = 1;
    localparam int REVOKE_AT_AW_STALL = 2;
    localparam int REVOKE_AT_W_STALL = 3;
    localparam int REVOKE_AT_B_STALL = 4;
    localparam logic [255:0] K1 =
        256'h37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f;
    localparam logic [255:0] K2 =
        256'h000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f;
    localparam logic [51:0] RECORD_BASE = 52'h4000;

    logic clk = 0;
    always #2 clk = ~clk;

    logic rst_n;
    logic keys_valid, session_valid, session_update, session_revoke;
    logic crypto_session_ready, busy, security_error;
    logic [255:0] k1_key, k2_key;
    logic [63:0] session_id, initial_sequence;
    logic [31:0] epoch;
    logic direction;
    logic [15:0] stream_id;
    logic [23:0] translator_error_status;
    logic scrub_request, scrub_epoch;
    logic scrub_done, scrub_ack_epoch;

    logic s_awvalid, s_awready;
    logic [7:0] s_awid;
    logic [51:0] s_awaddr;
    logic [9:0] s_awlen;
    logic [2:0] s_awsize;
    logic [1:0] s_awburst;
    logic [2:0] s_awprot;
    logic [3:0] s_awqos, s_awcache;
    logic [1:0] s_awlock;
    logic [3:0] s_awregion;
    logic s_awuser;
    logic s_wvalid, s_wready;
    logic [511:0] s_wdata;
    logic [63:0] s_wstrb;
    logic s_wlast, s_wuser;
    logic s_bvalid, s_bready;
    logic [7:0] s_bid;
    logic [1:0] s_bresp;
    logic s_buser;

    logic m_awvalid, m_awready;
    logic [7:0] m_awid;
    logic [51:0] m_awaddr;
    logic [9:0] m_awlen;
    logic [2:0] m_awsize;
    logic [1:0] m_awburst;
    logic [2:0] m_awprot;
    logic [3:0] m_awqos, m_awcache;
    logic [1:0] m_awlock;
    logic [3:0] m_awregion;
    logic m_awuser;
    logic m_wvalid, m_wready;
    logic [511:0] m_wdata;
    logic [63:0] m_wstrb;
    logic m_wlast, m_wuser;
    logic m_bvalid, m_bready;
    logic [7:0] m_bid;
    logic [1:0] m_bresp;
    logic m_buser;

    cxltee_hdm_record_axi_writer #(
        .MAX_RECORD_BYTES(MAX_RECORD_BYTES)
    ) dut (.*);

    logic [63:0] input_record [0:17];
    logic [63:0] expected_record [0:17];
    logic [63:0] captured_record [0:MAX_OUTPUT_LINES*8-1];
    logic [511:0] max_k1_cipher_lines [0:63];
    logic [511:0] max_k2_cipher_lines [0:63];
    logic [511:0] captured_output_lines [0:MAX_OUTPUT_LINES-1];
    logic [63:0] captured_output_strobes [0:MAX_OUTPUT_LINES-1];
    logic max_record_check_active;
    logic max_stall_enable, max_stall_done;
    logic [51:0] downstream_address;
    logic downstream_b_pending, allow_b_response;
    int downstream_aw_count, downstream_w_count, translator_feed_count;
    int translator_update_dispatch_count, translator_revoke_dispatch_count;
    int errors;

    task automatic check(input string name, input logic condition);
        if (condition) $display("PASS: %s", name);
        else begin $display("FAIL: %s", name); errors++; end
    endtask

    task automatic check_writer_registers_zero(input string ctx);
        check({ctx, ": consumed input line register is zero"},
              dut.beat_data === 512'h0);
        check({ctx, ": partial output line register is zero"},
              dut.output_line_assemble === 512'h0);
        check({ctx, ": downstream W holding register is zero"},
              dut.m_wdata_hold === 512'h0);
        check({ctx, ": synchronous output RAM read register is zero"},
              dut.output_ram_rd_data === 512'h0);
    endtask

    function automatic logic [511:0] max_header_line;
        logic [511:0] result;
        for (int lane = 0; lane < 8; lane++)
            result[lane*64 +: 64] = lane == 4 ?
                64'(MAX_RECORD_BYTES) : input_record[lane];
        return result;
    endfunction

    function automatic logic [511:0] expected_max_output_line(input int line);
        if (line == 0)
            expected_max_output_line = max_header_line();
        else if (line <= 64)
            expected_max_output_line = max_k2_cipher_lines[line-1];
        else
            expected_max_output_line = {
                384'h0, 128'h2965211ef4d042ba2e6679b7eef81291
            };
    endfunction

    task automatic check_writer_ram_zero(input string ctx);
        logic all_zero;
        all_zero = 1'b1;
        for (int line = 0; line < MAX_OUTPUT_LINES; line++)
            all_zero &= dut.u_output_line_ram.mem[line] == '0;
        check($sformatf("%s: all %0d line RAM entries erased", ctx,
                        MAX_OUTPUT_LINES), all_zero);
        check($sformatf("%s: last occupied lines %0d/%0d erased", ctx,
                        MAX_OUTPUT_LINES - 2, MAX_OUTPUT_LINES - 1),
              dut.u_output_line_ram.mem[MAX_OUTPUT_LINES-2] == '0 &&
              dut.u_output_line_ram.mem[MAX_OUTPUT_LINES-1] == '0);
        check_writer_registers_zero(ctx);
    endtask

    // The translator is a writer-owned client.  Exercise its physically
    // distinct parser, replay gate, AES/GHASH engines and secure RAMs instead
    // of treating translator_cleanup_done as a black-box assertion.
    task automatic preload_translator_scrub_holders;
        int timeout;
        begin
            timeout = 0;
            while (!(dut.u_translator.u_decrypt.zeroize_request &&
                     dut.u_translator.u_encrypt.zeroize_request &&
                     dut.u_translator.u_decrypt.u_release_gate.zeroize_request) &&
                   timeout < 64) begin
                @(negedge clk);
                timeout++;
            end
            if (timeout == 64)
                $fatal(1, "translator child scrub capture timeout");

            // The three clients can capture the common level on adjacent
            // cycles.  Rearm their per-level capture bits together so the
            // deliberately injected state below belongs to one fresh local
            // scrub pass in every child.
            dut.u_translator.u_decrypt.zeroize_seen = 1'b0;
            dut.u_translator.u_encrypt.zeroize_seen = 1'b0;
            dut.u_translator.u_decrypt.u_release_gate.zeroize_seen = 1'b0;

            // Dirty the full storage depths immediately before each child
            // consumes its registered zeroize request.
            for (int i = 0; i < MAX_RECORD_BYTES / 64; i++) begin
                dut.u_translator.u_decrypt.u_ciphertext_chunk_ram.mem[i] =
                    {8{64'hdec0_0000_0000_0000 ^ 64'(i)}};
                dut.u_translator.u_encrypt.u_plaintext_chunk_ram.mem[i] =
                    {8{64'h1a10_0000_0000_0000 ^ 64'(i)}};
                dut.u_translator.u_encrypt.u_ciphertext_chunk_ram.mem[i] =
                    {8{64'hc1f0_0000_0000_0000 ^ 64'(i)}};
            end
            for (int i = 0; i < MAX_RECORD_BYTES / 8; i++)
                dut.u_translator.u_decrypt.u_release_gate.
                    u_record_word_ram.mem[i] =
                        {8'hff, 64'hacce_0000_0000_0000 ^ 64'(i)};
            dut.u_translator.u_decrypt.occupied_chunk_count =
                7'(MAX_RECORD_BYTES / 64);
            dut.u_translator.u_encrypt.plaintext_occupied_count =
                7'(MAX_RECORD_BYTES / 64);
            dut.u_translator.u_encrypt.ciphertext_occupied_count =
                7'(MAX_RECORD_BYTES / 64);
            dut.u_translator.u_decrypt.u_release_gate.captured_beats =
                16'(MAX_RECORD_BYTES / 8);

            dut.u_translator.u_decrypt.ciphertext_assemble = '1;
            dut.u_translator.u_decrypt.cipher_chunk_reg = '1;
            dut.u_translator.u_decrypt.plaintext_chunk = '1;
            dut.u_translator.u_decrypt.record_aad_latched = '1;
            dut.u_translator.u_decrypt.record_tag_latched = '1;
            dut.u_translator.u_decrypt.record_nonce_latched = '1;
            dut.u_translator.u_decrypt.u_parser.captured_tag = '1;
            dut.u_translator.u_decrypt.u_parser.cipher_words_remaining = '1;
            dut.u_translator.u_decrypt.u_parser.error_status = '1;
            for (int i = 0; i < 8; i++)
                dut.u_translator.u_decrypt.u_parser.header_word[i] =
                    64'hface_0000_0000_0000 ^ 64'(i);

            dut.u_translator.u_encrypt.plaintext_assemble = '1;
            dut.u_translator.u_encrypt.plaintext_chunk_reg = '1;
            dut.u_translator.u_encrypt.ciphertext_output_chunk = '1;
            dut.u_translator.u_encrypt.aad_latched = '1;
            dut.u_translator.u_encrypt.nonce_latched = '1;
            dut.u_translator.u_encrypt.tag_latched = '1;

            // Dirty both AES key schedules and representative state from
            // every low-fanout secret/buffer/lane/GHASH cluster.
            for (int i = 0; i < 15; i++) begin
                dut.u_translator.u_decrypt.u_k1_decrypt.round_keys[i] = '1;
                dut.u_translator.u_encrypt.u_k2_encrypt.round_keys[i] = '1;
            end
            dut.u_translator.u_decrypt.u_k1_decrypt.key_prev_even = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.key_prev_odd = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.key_pending_even = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.counter = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.ghash_state = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.hash_subkey = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.data_reg = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.aad_buffer = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.hash_blocks_reg = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.h_reg = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.h2_reg = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.h3_reg = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.h4_reg = '1;
            dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.y_out = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.key_prev_even = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.key_prev_odd = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.key_pending_even = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.counter = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.ghash_state = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.hash_subkey = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.data_reg = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.aad_buffer = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.hash_blocks_reg = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.h_reg = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.h2_reg = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.h3_reg = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.h4_reg = '1;
            dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.y_out = '1;
        end
    endtask

    task automatic check_translator_holders_zero(input string ctx);
        int holder_errors_before;
        logic ram_zero;
        logic aes_zero;
        begin
            check({ctx, ": translator snapshot zero"},
                dut.u_translator.lifecycle_state == LC_REVOKED &&
                dut.u_translator.active_k1_key == 0 &&
                dut.u_translator.active_k2_key == 0 &&
                dut.u_translator.active_session_id == 0 &&
                dut.u_translator.active_epoch == 0 &&
                !dut.u_translator.active_direction &&
                dut.u_translator.active_stream_id == 0 &&
                dut.u_translator.active_initial_sequence == 0 &&
                !dut.u_translator.record_in_flight &&
                !dut.u_translator.encrypt_record_pending);
            check({ctx, ": decrypt and verified holds zero"},
                dut.u_translator.verified_aad == 0 &&
                dut.u_translator.verified_nonce == 0 &&
                dut.u_translator.verified_length == 0 &&
                dut.u_translator.plain_data == 0 &&
                dut.u_translator.u_decrypt.ciphertext_assemble == 0 &&
                dut.u_translator.u_decrypt.cipher_chunk_reg == 0 &&
                dut.u_translator.u_decrypt.plaintext_chunk == 0 &&
                dut.u_translator.u_decrypt.record_aad_latched == 0 &&
                dut.u_translator.u_decrypt.record_tag_latched == 0 &&
                dut.u_translator.u_decrypt.record_nonce_latched == 0 &&
                dut.u_translator.u_decrypt.occupied_chunk_count == 0);
            check({ctx, ": replay-release metadata zero"},
                !dut.u_translator.u_decrypt.u_release_gate.session_active &&
                dut.u_translator.u_decrypt.u_release_gate.active_session_id == 0 &&
                dut.u_translator.u_decrypt.u_release_gate.active_epoch == 0 &&
                !dut.u_translator.u_decrypt.u_release_gate.active_direction &&
                dut.u_translator.u_decrypt.u_release_gate.active_stream_id == 0 &&
                dut.u_translator.u_decrypt.u_release_gate.expected_sequence == 0 &&
                dut.u_translator.u_decrypt.u_release_gate.captured_beats == 0 &&
                dut.u_translator.u_decrypt.u_release_gate.output_word == 0 &&
                !dut.u_translator.u_decrypt.u_release_gate.output_word_valid);
            check({ctx, ": encrypt holds zero"},
                dut.u_translator.u_encrypt.plaintext_assemble == 0 &&
                dut.u_translator.u_encrypt.plaintext_chunk_reg == 0 &&
                dut.u_translator.u_encrypt.ciphertext_output_chunk == 0 &&
                dut.u_translator.u_encrypt.aad_latched == 0 &&
                dut.u_translator.u_encrypt.nonce_latched == 0 &&
                dut.u_translator.u_encrypt.tag_latched == 0 &&
                dut.u_translator.u_encrypt.plaintext_occupied_count == 0 &&
                dut.u_translator.u_encrypt.ciphertext_occupied_count == 0);
            // Keep each holder read and failure observable independently.
            // A single large automatic accumulator was code-generation sensitive
            // with Verilator 5.028 assertions: diagnostic reads changed its result.
            // These are the same predicates, plus named failures for attribution.
            holder_errors_before = errors;
            check({ctx, ": holder lifecycle_state == LC_REVOKED zero"}, dut.u_translator.lifecycle_state == LC_REVOKED);
            check({ctx, ": holder active_k1_key zero"}, dut.u_translator.active_k1_key == 0);
            check({ctx, ": holder active_k2_key zero"}, dut.u_translator.active_k2_key == 0);
            check({ctx, ": holder active_session_id zero"}, dut.u_translator.active_session_id == 0);
            check({ctx, ": holder active_epoch zero"}, dut.u_translator.active_epoch == 0);
            check({ctx, ": holder !active_direction zero"}, !dut.u_translator.active_direction);
            check({ctx, ": holder active_stream_id zero"}, dut.u_translator.active_stream_id == 0);
            check({ctx, ": holder active_initial_sequence zero"}, dut.u_translator.active_initial_sequence == 0);
            check({ctx, ": holder !record_in_flight zero"}, !dut.u_translator.record_in_flight);
            check({ctx, ": holder !encrypt_record_pending zero"}, !dut.u_translator.encrypt_record_pending);
            check({ctx, ": holder verified_aad zero"}, dut.u_translator.verified_aad == 0);
            check({ctx, ": holder verified_nonce zero"}, dut.u_translator.verified_nonce == 0);
            check({ctx, ": holder verified_length zero"}, dut.u_translator.verified_length == 0);
            check({ctx, ": holder plain_data zero"}, dut.u_translator.plain_data == 0);
            check({ctx, ": holder u_decrypt.ciphertext_assemble zero"}, dut.u_translator.u_decrypt.ciphertext_assemble == 0);
            check({ctx, ": holder u_decrypt.cipher_chunk_reg zero"}, dut.u_translator.u_decrypt.cipher_chunk_reg == 0);
            check({ctx, ": holder u_decrypt.plaintext_chunk zero"}, dut.u_translator.u_decrypt.plaintext_chunk == 0);
            check({ctx, ": holder u_decrypt.record_aad_latched zero"}, dut.u_translator.u_decrypt.record_aad_latched == 0);
            check({ctx, ": holder u_decrypt.record_tag_latched zero"}, dut.u_translator.u_decrypt.record_tag_latched == 0);
            check({ctx, ": holder u_decrypt.record_nonce_latched zero"}, dut.u_translator.u_decrypt.record_nonce_latched == 0);
            check({ctx, ": holder u_decrypt.occupied_chunk_count zero"}, dut.u_translator.u_decrypt.occupied_chunk_count == 0);
            check({ctx, ": holder u_decrypt.u_parser.header_index zero"}, dut.u_translator.u_decrypt.u_parser.header_index == 0);
            check({ctx, ": holder u_decrypt.u_parser. cipher_words_remaining zero"}, dut.u_translator.u_decrypt.u_parser. cipher_words_remaining == 0);
            check({ctx, ": holder u_decrypt.u_parser.captured_tag zero"}, dut.u_translator.u_decrypt.u_parser.captured_tag == 0);
            check({ctx, ": holder u_decrypt.u_parser.error_status zero"}, dut.u_translator.u_decrypt.u_parser.error_status == 0);
            check({ctx, ": holder !u_decrypt.u_release_gate.session_active zero"}, !dut.u_translator.u_decrypt.u_release_gate.session_active);
            check({ctx, ": holder u_decrypt.u_release_gate. active_session_id zero"}, dut.u_translator.u_decrypt.u_release_gate. active_session_id == 0);
            check({ctx, ": holder u_decrypt.u_release_gate.active_epoch zero"}, dut.u_translator.u_decrypt.u_release_gate.active_epoch == 0);
            check({ctx, ": holder !u_decrypt.u_release_gate.active_direction zero"}, !dut.u_translator.u_decrypt.u_release_gate.active_direction);
            check({ctx, ": holder u_decrypt.u_release_gate. active_stream_id zero"}, dut.u_translator.u_decrypt.u_release_gate. active_stream_id == 0);
            check({ctx, ": holder u_decrypt.u_release_gate. expected_sequence zero"}, dut.u_translator.u_decrypt.u_release_gate. expected_sequence == 0);
            check({ctx, ": holder u_decrypt.u_release_gate.captured_beats zero"}, dut.u_translator.u_decrypt.u_release_gate.captured_beats == 0);
            check({ctx, ": holder u_decrypt.u_release_gate.output_word zero"}, dut.u_translator.u_decrypt.u_release_gate.output_word == 0);
            check({ctx, ": holder !u_decrypt.u_release_gate.output_word_valid zero"}, !dut.u_translator.u_decrypt.u_release_gate.output_word_valid);
            check({ctx, ": holder u_encrypt.plaintext_assemble zero"}, dut.u_translator.u_encrypt.plaintext_assemble == 0);
            check({ctx, ": holder u_encrypt.plaintext_chunk_reg zero"}, dut.u_translator.u_encrypt.plaintext_chunk_reg == 0);
            check({ctx, ": holder u_encrypt.ciphertext_output_chunk zero"}, dut.u_translator.u_encrypt.ciphertext_output_chunk == 0);
            check({ctx, ": holder u_encrypt.aad_latched zero"}, dut.u_translator.u_encrypt.aad_latched == 0);
            check({ctx, ": holder u_encrypt.nonce_latched zero"}, dut.u_translator.u_encrypt.nonce_latched == 0);
            check({ctx, ": holder u_encrypt.tag_latched zero"}, dut.u_translator.u_encrypt.tag_latched == 0);
            check({ctx, ": holder u_encrypt.plaintext_occupied_count zero"}, dut.u_translator.u_encrypt.plaintext_occupied_count == 0);
            check({ctx, ": holder u_encrypt.ciphertext_occupied_count zero"}, dut.u_translator.u_encrypt.ciphertext_occupied_count == 0);
            for (int i = 0; i < 8; i++)
                check({ctx, ": holder u_decrypt.u_parser.header_word[i] zero"}, dut.u_translator.u_decrypt.u_parser.header_word[i] == 0);
            for (int i = 0; i < MAX_RECORD_BYTES / 64; i++) begin
                check({ctx, ": holder u_decrypt. u_ciphertext_chunk_ram.mem[i] zero"}, dut.u_translator.u_decrypt. u_ciphertext_chunk_ram.mem[i] == 0);
                check({ctx, ": holder u_encrypt. u_plaintext_chunk_ram.mem[i] zero"}, dut.u_translator.u_encrypt. u_plaintext_chunk_ram.mem[i] == 0);
                check({ctx, ": holder u_encrypt. u_ciphertext_chunk_ram.mem[i] zero"}, dut.u_translator.u_encrypt. u_ciphertext_chunk_ram.mem[i] == 0);
            end
            for (int i = 0; i < MAX_RECORD_BYTES / 8; i++)
                check({ctx, ": holder u_decrypt.u_release_gate. u_record_word_ram.mem[i] zero"}, dut.u_translator.u_decrypt.u_release_gate. u_record_word_ram.mem[i] == 0);
            ram_zero = 1'b1;
            for (int i = 0; i < MAX_RECORD_BYTES / 64; i++) begin
                ram_zero &= dut.u_translator.u_decrypt.
                    u_ciphertext_chunk_ram.mem[i] == 0;
                ram_zero &= dut.u_translator.u_encrypt.
                    u_plaintext_chunk_ram.mem[i] == 0;
                ram_zero &= dut.u_translator.u_encrypt.
                    u_ciphertext_chunk_ram.mem[i] == 0;
            end
            for (int i = 0; i < MAX_RECORD_BYTES / 8; i++)
                ram_zero &= dut.u_translator.u_decrypt.u_release_gate.
                    u_record_word_ram.mem[i] == 0;
            check({ctx, ": all nested crypto RAM entries zero"}, ram_zero);
            for (int i = 0; i < 15; i++) begin
                check({ctx, ": holder u_decrypt. u_k1_decrypt.round_keys[i] zero"}, dut.u_translator.u_decrypt. u_k1_decrypt.round_keys[i] == 0);
                check({ctx, ": holder u_encrypt. u_k2_encrypt.round_keys[i] zero"}, dut.u_translator.u_encrypt. u_k2_encrypt.round_keys[i] == 0);
            end
            check({ctx, ": holder u_decrypt.u_k1_decrypt.key_prev_even zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.key_prev_even == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.key_prev_odd zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.key_prev_odd == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.key_pending_even zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.key_pending_even == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.counter zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.counter == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.ghash_state zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.ghash_state == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.hash_subkey zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.hash_subkey == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.data_reg zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.data_reg == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.aad_buffer zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.aad_buffer == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.hash_blocks_reg zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.hash_blocks_reg == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.u_ghash4.h_reg zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.h_reg == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.u_ghash4.h2_reg zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.h2_reg == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.u_ghash4.h3_reg zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.h3_reg == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.u_ghash4.h4_reg zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.h4_reg == 0);
            check({ctx, ": holder u_decrypt.u_k1_decrypt.u_ghash4.y_out zero"}, dut.u_translator.u_decrypt.u_k1_decrypt.u_ghash4.y_out == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.key_prev_even zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.key_prev_even == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.key_prev_odd zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.key_prev_odd == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.key_pending_even zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.key_pending_even == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.counter zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.counter == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.ghash_state zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.ghash_state == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.hash_subkey zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.hash_subkey == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.data_reg zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.data_reg == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.aad_buffer zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.aad_buffer == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.hash_blocks_reg zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.hash_blocks_reg == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.u_ghash4.h_reg zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.h_reg == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.u_ghash4.h2_reg zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.h2_reg == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.u_ghash4.h3_reg zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.h3_reg == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.u_ghash4.h4_reg zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.h4_reg == 0);
            check({ctx, ": holder u_encrypt.u_k2_encrypt.u_ghash4.y_out zero"}, dut.u_translator.u_encrypt.u_k2_encrypt.u_ghash4.y_out == 0);
            aes_zero =
                dut.u_translator.u_decrypt.u_k1_decrypt.key_prev_even == 0 &&
                dut.u_translator.u_decrypt.u_k1_decrypt.key_prev_odd == 0 &&
                dut.u_translator.u_decrypt.u_k1_decrypt.key_pending_even == 0 &&
                dut.u_translator.u_decrypt.u_k1_decrypt.counter == 0 &&
                dut.u_translator.u_decrypt.u_k1_decrypt.ghash_state == 0 &&
                dut.u_translator.u_decrypt.u_k1_decrypt.hash_subkey == 0 &&
                dut.u_translator.u_decrypt.u_k1_decrypt.data_reg == 0 &&
                dut.u_translator.u_decrypt.u_k1_decrypt.aad_buffer == 0 &&
                dut.u_translator.u_decrypt.u_k1_decrypt.hash_blocks_reg == 0 &&
                dut.u_translator.u_encrypt.u_k2_encrypt.key_prev_even == 0 &&
                dut.u_translator.u_encrypt.u_k2_encrypt.key_prev_odd == 0 &&
                dut.u_translator.u_encrypt.u_k2_encrypt.key_pending_even == 0 &&
                dut.u_translator.u_encrypt.u_k2_encrypt.counter == 0 &&
                dut.u_translator.u_encrypt.u_k2_encrypt.ghash_state == 0 &&
                dut.u_translator.u_encrypt.u_k2_encrypt.hash_subkey == 0 &&
                dut.u_translator.u_encrypt.u_k2_encrypt.data_reg == 0 &&
                dut.u_translator.u_encrypt.u_k2_encrypt.aad_buffer == 0 &&
                dut.u_translator.u_encrypt.u_k2_encrypt.hash_blocks_reg == 0;
            for (int i = 0; i < 15; i++) begin
                aes_zero &= dut.u_translator.u_decrypt.
                    u_k1_decrypt.round_keys[i] == 0;
                aes_zero &= dut.u_translator.u_encrypt.
                    u_k2_encrypt.round_keys[i] == 0;
            end
            check({ctx, ": both AES schedules and working state zero"}, aes_zero);
            check({ctx, ": parser/replay/AES/GHASH/crypto-RAM holders zero"},
                  errors == holder_errors_before);
        end
    endtask

    task automatic pulse_session_update;
        int timeout;
        // Release every raw lifecycle cause before waiting for the prior
        // event to retire.  Retirement intentionally remains blocked while
        // any cause is asserted.
        session_revoke = 1'b0;
        session_valid = 1'b1;
        keys_valid = 1'b1;
        timeout = 0;
        while (dut.lifecycle_event_pending && timeout < 200000) begin
            @(negedge clk);
            timeout++;
        end
        if (dut.lifecycle_event_pending)
            $fatal(1, "prior lifecycle event retirement timeout");
        timeout = 0;
        while ((!dut.rst_n_local || !dut.u_translator.rst_n_local) &&
               timeout < 16) begin
            @(negedge clk);
            timeout++;
        end
        if (!dut.rst_n_local || !dut.u_translator.rst_n_local)
            $fatal(1, "local reset release timeout");
        @(negedge clk); session_update = 1;
        @(posedge clk); @(negedge clk); session_update = 0;
        timeout = 0;
        while (!crypto_session_ready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!crypto_session_ready)
            $fatal(1, "session update readiness timeout");
        check_writer_registers_zero("session re-arm");
    endtask

    task automatic send_cacheline(
        input int line,
        input logic [511:0] data,
        input logic [63:0] strb,
        input logic [1:0] expected_resp
    );
        int timeout;
        @(negedge clk);
        s_awaddr = RECORD_BASE + (line * 64);
        s_awlen = 0;
        s_awsize = 6;
        s_awburst = 0;
        s_awlock = 0;
        s_awvalid = 1;
        timeout = 0;
        while (!s_awready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_awready)
            $fatal(1, "AW readiness timeout on cache line %0d", line);
        @(posedge clk); @(negedge clk); s_awvalid = 0;

        s_wdata = data;
        s_wstrb = strb;
        s_wlast = 1;
        s_wvalid = 1;
        timeout = 0;
        while (!s_wready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_wready)
            $fatal(1, "W readiness timeout on cache line %0d", line);
        @(posedge clk); @(negedge clk); s_wvalid = 0;

        timeout = 0;
        while (!s_bvalid && timeout < 1000000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_bvalid)
            $fatal(1, "B response timeout on cache line %0d", line);
        check($sformatf("cache line %0d response", line),
              s_bresp == expected_resp);
        @(posedge clk);
    endtask

    task automatic accept_aw_only(input int line);
        int timeout;
        begin
            @(negedge clk);
            s_awaddr = RECORD_BASE + (line * 64);
            s_awlen = 0;
            s_awsize = 6;
            s_awburst = 0;
            s_awlock = 0;
            s_awvalid = 1;
            timeout = 0;
            while (!s_awready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_awready)
                $fatal(1, "AW-only readiness timeout on line %0d", line);
            @(posedge clk);
            @(negedge clk);
            s_awvalid = 0;
        end
    endtask

    task automatic send_w_only(
        input logic [511:0] data,
        input logic [63:0] strb
    );
        int timeout;
        begin
            @(negedge clk);
            s_wdata = data;
            s_wstrb = strb;
            s_wlast = 1;
            s_wvalid = 1;
            timeout = 0;
            while (!s_wready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_wready)
                $fatal(1, "owed W drain timeout");
            @(posedge clk);
            @(negedge clk);
            s_wvalid = 0;
        end
    endtask

    task automatic send_max_partial_record;
        logic [511:0] line;
        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[lane];
        line[4*64 +: 64] = 64'(MAX_RECORD_BYTES);
        send_cacheline(0, line, 64'hffff_ffff_ffff_ffff, 2'b00);

        for (int payload_line = 0;
             payload_line < MAX_RECORD_BYTES / 64;
             payload_line++) begin
            for (int lane = 0; lane < 8; lane++)
                line[lane*64 +: 64] =
                    64'hc1f3_0000_0000_0000 |
                    (64'(payload_line * 8) + 64'(lane));
            send_cacheline(payload_line + 1, line,
                           64'hffff_ffff_ffff_ffff, 2'b00);
        end
    endtask

    task automatic send_record(input logic corrupt_tag);
        logic [511:0] line;
        int timeout;
        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[lane];
        send_cacheline(0, line, 64'hffff_ffff_ffff_ffff, 2'b00);

        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[8+lane];
        send_cacheline(1, line, 64'hffff_ffff_ffff_ffff, 2'b00);

        line = '0;
        line[63:0] = input_record[16] ^ (corrupt_tag ? 64'h1 : 64'h0);
        line[127:64] = input_record[17];
        send_cacheline(2, line, 64'h0000_0000_0000_ffff,
                       corrupt_tag ? 2'b10 : 2'b00);

        timeout = 0;
        while (!dut.writer_scrub_done && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!dut.writer_scrub_done)
            $fatal(1, "writer cleanup timeout after complete record");
        @(negedge clk);
        check_writer_ram_zero(corrupt_tag ?
                              "rejected record cleanup" :
                              "successful record cleanup");
    endtask

    task automatic send_valid_max_record;
        logic [511:0] tag_line;
        send_cacheline(0, max_header_line(),
                       64'hffff_ffff_ffff_ffff, 2'b00);
        for (int line = 0; line < 64; line++)
            send_cacheline(line + 1, max_k1_cipher_lines[line],
                           64'hffff_ffff_ffff_ffff, 2'b00);
        tag_line = '0;
        tag_line[127:0] = 128'h2dd076a34f1980f85d3b17fccffeeba0;
        send_cacheline(65, tag_line, 64'h0000_0000_0000_ffff,
                       2'b00);
    endtask

    task automatic stall_aw_and_w_on_line(input int line);
        logic [92:0] aw_payload;
        logic [577:0] w_payload;
        int timeout;
        timeout = 0;
        while (!(m_awvalid && dut.emit_line_index == 11'(line)) &&
               timeout < 1000000) begin
            @(negedge clk);
            timeout++;
        end
        if (!m_awvalid)
            $fatal(1, "maximum-record AW stall target %0d timeout", line);
        m_awready = 1'b0;
        aw_payload = {m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                      m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                      m_awuser};
        repeat (8) begin
            @(negedge clk);
            check($sformatf("line %0d stalled AW remains valid", line),
                  m_awvalid);
            check($sformatf("line %0d complete AW payload stable", line),
                  {m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                   m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                   m_awuser} === aw_payload);
        end
        m_awready = 1'b1;

        timeout = 0;
        while (!(m_wvalid && dut.emit_line_index == 11'(line)) &&
               timeout < 1000000) begin
            @(negedge clk);
            timeout++;
        end
        if (!m_wvalid)
            $fatal(1, "maximum-record W stall target %0d timeout", line);
        m_wready = 1'b0;
        w_payload = {m_wdata, m_wstrb, m_wlast, m_wuser};
        repeat (8) begin
            @(negedge clk);
            check($sformatf("line %0d stalled W remains valid", line),
                  m_wvalid);
            check($sformatf("line %0d complete W payload stable", line),
                  {m_wdata, m_wstrb, m_wlast, m_wuser} === w_payload);
        end
        m_wready = 1'b1;
    endtask

    task automatic stall_maximum_boundaries;
        stall_aw_and_w_on_line(0);
        stall_aw_and_w_on_line(32);
        stall_aw_and_w_on_line(65);
    endtask

    task automatic update_in_pre_aw_phase(
        input logic [3:0] target_state,
        input string ctx
    );
        int aw_base;
        int w_base;
        int timeout;
        pulse_session_update();
        aw_base = downstream_aw_count;
        w_base = downstream_w_count;
        send_first_line(2'b00);
        send_second_line_at(1, 2'b00);
        @(negedge clk);
        s_bready = 1'b0;
        send_final_tag_without_waiting_for_b();
        timeout = 0;
        while (dut.state != target_state && timeout < 200000) begin
            @(negedge clk);
            timeout++;
        end
        if (dut.state != target_state)
            $fatal(1, "%s lifecycle target timeout", ctx);
        if (target_state == WR_FETCH_LINE)
            check({ctx, ": RAM fetch request is active"},
                  dut.output_ram_rd_en);
        else begin
            check({ctx, ": synchronous RAM output is held before AW"},
                  !dut.output_ram_rd_en && !m_awvalid);
        end
        session_update = 1'b1;
        #1;
        check({ctx, ": lifecycle closes public readiness"},
              !crypto_session_ready && !s_awready);
        check({ctx, ": lifecycle suppresses pre-AW output"},
              !m_awvalid && !m_wvalid);
        @(posedge clk);
        @(negedge clk);
        check({ctx, ": capture edge latches lifecycle work"},
              dut.lifecycle_event_pending);
        check({ctx, ": capture edge creates no public handshake"},
              !m_awvalid && !m_wvalid &&
              downstream_aw_count == aw_base &&
              downstream_w_count == w_base);
        session_update = 1'b0;
        @(posedge clk);
        @(negedge clk);
        check({ctx, ": cancellation returns host SLVERR"},
              s_bvalid && s_bresp == 2'b10);
        check({ctx, ": cancellation emits no downstream line"},
              downstream_aw_count == aw_base &&
              downstream_w_count == w_base);

        timeout = 0;
        while (!(dut.writer_scrub_done && dut.translator_session_ready) &&
               timeout < 200000) begin
            check({ctx, ": readiness stays closed during old cleanup"},
                  !crypto_session_ready && !s_awready);
            @(negedge clk);
            timeout++;
        end
        if (!(dut.writer_scrub_done && dut.translator_session_ready))
            $fatal(1, "%s old-context cleanup timeout", ctx);
        check_writer_ram_zero({ctx, ": cleanup while old B is held"});
        repeat (8) begin
            check({ctx, ": old final B remains pending after cleanup"},
                  s_bvalid && s_bresp == 2'b10);
            check({ctx, ": readiness remains closed until old B retires"},
                  !crypto_session_ready && !s_awready);
            @(negedge clk);
        end

        s_bready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        timeout = 0;
        while (!crypto_session_ready && timeout < 200000) begin
            @(negedge clk);
            timeout++;
        end
        if (!crypto_session_ready)
            $fatal(1, "%s cancellation scrub timeout", ctx);
        check_writer_ram_zero({ctx, ": cancellation"});

        pulse_session_update();
        send_record(1'b0);
        repeat (5) @(posedge clk);
        check({ctx, ": replacement session commits one fresh record"},
              downstream_aw_count == aw_base + 3 &&
              downstream_w_count == w_base + 3);
        for (int word = 0; word < 18; word++)
            check($sformatf("%s: replacement word %0d is bit-exact",
                            ctx, word),
                  captured_record[word] == expected_record[word]);
    endtask

    task automatic drive_lifecycle_level(
        input int event_kind,
        input logic asserted
    );
        case (event_kind)
            0: session_update = asserted;
            1: session_revoke = asserted;
            2: session_valid = !asserted;
            default: keys_valid = !asserted;
        endcase
    endtask

    task automatic drive_revoke_cause(
        input int cause_kind,
        input logic asserted
    );
        case (cause_kind)
            0: session_revoke = asserted;
            1: session_valid = !asserted;
            2: keys_valid = !asserted;
            default: $fatal(1, "unsupported revoke cause");
        endcase
    endtask

    task automatic recover_after_case_failure;
        begin
            rst_n = 1'b0;
            session_valid = 1'b0;
            session_update = 1'b0;
            session_revoke = 1'b0;
            keys_valid = 1'b1;
            s_awvalid = 1'b0;
            s_wvalid = 1'b0;
            s_bready = 1'b1;
            repeat (5) @(posedge clk);
            @(negedge clk);
            rst_n = 1'b1;
            pulse_session_update();
        end
    endtask

    task automatic finish_revoked_event_and_rearm(
        input string ctx,
        input int update_base,
        input int revoke_base,
        input int expected_update_dispatches,
        input int expected_revoke_dispatches,
        input int aw_base,
        input int w_base
    );
        int timeout;
        int rearm_update_base;
        logic readiness_leak;
        begin
            s_awvalid = 1'b0;
            readiness_leak = 1'b0;
            timeout = 0;
            while ((dut.lifecycle_event_pending ||
                    dut.u_translator.lifecycle_state != LC_REVOKED ||
                    !dut.u_translator.decrypt_zeroize_done ||
                    !dut.u_translator.encrypt_zeroize_done ||
                    !dut.translator_cleanup_done ||
                    !dut.writer_scrub_done || dut.state != WR_IDLE) &&
                   timeout < 4000) begin
                readiness_leak |= crypto_session_ready || s_awready ||
                                  m_awvalid || m_wvalid;
                @(posedge clk);
                @(negedge clk);
                timeout++;
            end
            check({ctx, ": revoke cleanup and pending event retire"},
                  timeout < 4000 && !dut.lifecycle_event_pending &&
                  dut.writer_scrub_done &&
                  dut.translator_cleanup_done &&
                  dut.u_translator.decrypt_zeroize_done &&
                  dut.u_translator.encrypt_zeroize_done);
            check({ctx, ": final translator state remains revoked"},
                  dut.u_translator.lifecycle_state == LC_REVOKED &&
                  !dut.translator_session_ready && !crypto_session_ready);
            check({ctx, ": dispatch counts are exact"},
                  translator_update_dispatch_count ==
                      update_base + expected_update_dispatches &&
                  translator_revoke_dispatch_count ==
                      revoke_base + expected_revoke_dispatches);
            check({ctx, ": no admission or output leaks before rearm"},
                  !readiness_leak && downstream_aw_count == aw_base &&
                  downstream_w_count == w_base &&
                  !m_awvalid && !m_wvalid);

            // A replacement update is legal only after every revoke cause is
            // low and the old revoke has fully retired.
            if (timeout < 4000 && !dut.lifecycle_event_pending &&
                dut.u_translator.lifecycle_state == LC_REVOKED) begin
                rearm_update_base = translator_update_dispatch_count;
                pulse_session_update();
                check({ctx,
                       ": post-retirement update dispatches exactly once"},
                      translator_update_dispatch_count ==
                          rearm_update_base + 1 &&
                      translator_revoke_dispatch_count ==
                          revoke_base + expected_revoke_dispatches);
                check({ctx,
                       ": clean session recovers only after proper rearm"},
                      crypto_session_ready &&
                      dut.translator_session_ready &&
                      !dut.lifecycle_event_pending);
            end else begin
                // Keep independent cases running after this one has already
                // recorded its lost, downgraded, or unretired event failure.
                recover_after_case_failure();
            end
        end
    endtask

    task automatic update_then_revoke_without_gap(
        input int cause_kind,
        input string ctx
    );
        int update_base;
        int revoke_base;
        int aw_base;
        int w_base;
        begin
            while (!crypto_session_ready)
                @(negedge clk);
            update_base = translator_update_dispatch_count;
            revoke_base = translator_revoke_dispatch_count;
            aw_base = downstream_aw_count;
            w_base = downstream_w_count;
            @(negedge clk);
            s_awvalid = 1'b1;
            session_update = 1'b1;
            #1;
            check({ctx, ": update immediately closes admission"},
                  !crypto_session_ready && !s_awready);
            @(posedge clk);
            @(negedge clk);
            session_update = 1'b0;
            drive_revoke_cause(cause_kind, 1'b1);
            #1;
            check({ctx, ": adjacent revoke keeps admission closed"},
                  !crypto_session_ready && !s_awready &&
                  !m_awvalid && !m_wvalid);
            @(posedge clk);
            @(negedge clk);
            drive_revoke_cause(cause_kind, 1'b0);
            check({ctx, ": revoke capture upgrades pending classification"},
                  dut.lifecycle_event_pending &&
                  dut.lifecycle_event_is_revoke &&
                  dut.lifecycle_dispatch_pending);
            @(posedge clk);
            @(negedge clk);
            finish_revoked_event_and_rearm(
                ctx, update_base, revoke_base, 1, 1, aw_base, w_base);
        end
    endtask

    task automatic revoke_then_update_without_gap(
        input int cause_kind,
        input string ctx
    );
        int update_base;
        int revoke_base;
        int aw_base;
        int w_base;
        begin
            while (!crypto_session_ready)
                @(negedge clk);
            update_base = translator_update_dispatch_count;
            revoke_base = translator_revoke_dispatch_count;
            aw_base = downstream_aw_count;
            w_base = downstream_w_count;
            @(negedge clk);
            s_awvalid = 1'b1;
            drive_revoke_cause(cause_kind, 1'b1);
            @(posedge clk);
            @(negedge clk);
            drive_revoke_cause(cause_kind, 1'b0);
            session_update = 1'b1;
            #1;
            check({ctx, ": adjacent update cannot reopen admission"},
                  !crypto_session_ready && !s_awready &&
                  !m_awvalid && !m_wvalid);
            @(posedge clk);
            @(negedge clk);
            session_update = 1'b0;
            check({ctx, ": pending revoke classification is monotonic"},
                  dut.lifecycle_event_pending &&
                  dut.lifecycle_event_is_revoke);
            @(posedge clk);
            @(negedge clk);
            finish_revoked_event_and_rearm(
                ctx, update_base, revoke_base, 0, 1, aw_base, w_base);
        end
    endtask

    task automatic simultaneous_update_and_revoke;
        int update_base;
        int revoke_base;
        int aw_base;
        int w_base;
        begin
            while (!crypto_session_ready)
                @(negedge clk);
            update_base = translator_update_dispatch_count;
            revoke_base = translator_revoke_dispatch_count;
            aw_base = downstream_aw_count;
            w_base = downstream_w_count;
            @(negedge clk);
            s_awvalid = 1'b1;
            session_update = 1'b1;
            session_revoke = 1'b1;
            #1;
            check("simultaneous update+revoke closes admission immediately",
                  !crypto_session_ready && !s_awready &&
                  !m_awvalid && !m_wvalid);
            @(posedge clk);
            @(negedge clk);
            session_update = 1'b0;
            session_revoke = 1'b0;
            check("simultaneous update+revoke captures revoke class",
                  dut.lifecycle_event_pending &&
                  dut.lifecycle_event_is_revoke &&
                  dut.lifecycle_dispatch_pending);
            @(posedge clk);
            @(negedge clk);
            finish_revoked_event_and_rearm(
                "simultaneous update+revoke", update_base, revoke_base,
                0, 1, aw_base, w_base);
        end
    endtask

    task automatic adjacent_revoke_causes_are_one_shot;
        int update_base;
        int revoke_base;
        int aw_base;
        int w_base;
        begin
            while (!crypto_session_ready)
                @(negedge clk);
            update_base = translator_update_dispatch_count;
            revoke_base = translator_revoke_dispatch_count;
            aw_base = downstream_aw_count;
            w_base = downstream_w_count;
            @(negedge clk);
            session_revoke = 1'b1;
            @(posedge clk);
            @(negedge clk);
            session_revoke = 1'b0;
            session_valid = 1'b0;
            @(posedge clk);
            @(negedge clk);
            session_valid = 1'b1;
            keys_valid = 1'b0;
            @(posedge clk);
            @(negedge clk);
            keys_valid = 1'b1;
            @(posedge clk);
            @(negedge clk);
            finish_revoked_event_and_rearm(
                "adjacent revoke/!valid/!keys", update_base, revoke_base,
                0, 1, aw_base, w_base);
        end
    endtask

    task automatic idle_lifecycle_cleanup_and_clear_race;
        int timeout;
        begin
            while (!crypto_session_ready)
                @(negedge clk);
            @(negedge clk);
            session_update = 1'b1;
            #1;
            check("idle event immediately closes public admission",
                  !crypto_session_ready && !s_awready);
            @(posedge clk);
            @(negedge clk);
            session_update = 1'b0;
            @(posedge clk);
            @(negedge clk);
            check("idle event explicitly acknowledges writer cleanup",
                  dut.lifecycle_cleanup_started &&
                  !dut.writer_scrub_done && dut.writer_flush_active);
            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            check("idle event completes bounded writer and translator cleanup",
                  crypto_session_ready && dut.writer_scrub_done &&
                  dut.translator_session_ready);

            // Reassert exactly on the edge where the released first event is
            // otherwise eligible to clear. Capture must win over clear.
            @(negedge clk);
            session_update = 1'b1;
            @(posedge clk);
            @(negedge clk);
            session_update = 1'b0;
            timeout = 0;
            while (!(dut.lifecycle_event_pending &&
                     dut.writer_scrub_done &&
                     dut.translator_session_ready &&
                     !session_update && !session_revoke &&
                     session_valid && keys_valid &&
                     dut.state == WR_IDLE) &&
                   timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            check("first idle event reaches its clear edge", timeout < 2000);
            session_update = 1'b1;
            #1;
            check("clear-edge reassertion closes admission immediately",
                  !crypto_session_ready && !s_awready);
            @(posedge clk);
            @(negedge clk);
            check("clear-edge event capture has priority over pending clear",
                  dut.lifecycle_event_pending &&
                  dut.lifecycle_dispatch_pending);
            session_update = 1'b0;
            @(posedge clk);
            @(negedge clk);
            check("clear-edge event dispatch pulses exactly once",
                  !dut.lifecycle_dispatch_pending);
            @(posedge clk);
            @(negedge clk);
            check("clear-edge event arms a fresh zero-depth cleanup",
                  dut.lifecycle_cleanup_started &&
                  (!dut.writer_scrub_done || dut.writer_flush_active));
            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            check("clear-edge event completes once and rearms admission",
                  crypto_session_ready && timeout < 2000);
        end
    endtask

    task automatic held_lifecycle_with_output_cleanup(
        input int event_kind,
        input string ctx
    );
        int aw_base;
        int w_base;
        int hold_cycle;
        int timeout;
        int scrub_starts;
        int done_edges;
        int admission_fires;
        int ready_edges;
        int update_dispatch_base;
        int revoke_dispatch_base;
        logic [$clog2(MAX_OUTPUT_LINES)-1:0] previous_scrub_index;
        logic previous_scrub_active;
        logic previous_scrub_done;
        logic previous_ready;
        logic saw_scrub;
        begin
            pulse_session_update();
            aw_base = downstream_aw_count;
            w_base = downstream_w_count;
            send_first_line(2'b00);
            send_second_line_at(1, 2'b00);
            @(negedge clk);
            s_bready = 1'b0;
            send_final_tag_without_waiting_for_b();
            timeout = 0;
            while (dut.state != WR_FETCH_LINE && timeout < 200000) begin
                @(negedge clk);
                timeout++;
            end
            if (dut.state != WR_FETCH_LINE)
                $fatal(1, "%s output cleanup target timeout", ctx);
            check({ctx, ": has actual buffered output lines"},
                  dut.output_line_count != 0);

            update_dispatch_base = translator_update_dispatch_count;
            revoke_dispatch_base = translator_revoke_dispatch_count;
            s_awaddr = RECORD_BASE;
            s_awvalid = 1'b1;
            drive_lifecycle_level(event_kind, 1'b1);
            #1;
            check({ctx, ": raw event immediately suppresses admission"},
                  !crypto_session_ready && !s_awready);
            check({ctx, ": raw event emits no pre-AW output"},
                  !m_awvalid && !m_wvalid);

            scrub_starts = 0;
            done_edges = 0;
            admission_fires = 0;
            ready_edges = 0;
            previous_scrub_index = 0;
            previous_scrub_active = dut.writer_scrub_active;
            previous_scrub_done = dut.writer_scrub_done;
            previous_ready = crypto_session_ready;
            saw_scrub = 1'b0;
            for (hold_cycle = 0; hold_cycle < 32; hold_cycle++) begin
                @(posedge clk);
                if (s_awvalid && s_awready)
                    admission_fires++;
                @(negedge clk);
                check({ctx, ": held event keeps admission closed"},
                      !crypto_session_ready && !s_awready &&
                      dut.lifecycle_event_pending);
                if (!previous_scrub_active && dut.writer_scrub_active)
                    scrub_starts++;
                if (dut.writer_scrub_active) begin
                    if (saw_scrub)
                        check({ctx, ": writer scrub index is monotonic"},
                              dut.writer_scrub_index ==
                                  previous_scrub_index + 1);
                    else
                        check({ctx, ": writer scrub starts at index zero"},
                              dut.writer_scrub_index == 0);
                    previous_scrub_index = dut.writer_scrub_index;
                    saw_scrub = 1'b1;
                end
                if (!previous_scrub_done && dut.writer_scrub_done)
                    done_edges++;
                if (!previous_ready && crypto_session_ready)
                    ready_edges++;
                previous_scrub_active = dut.writer_scrub_active;
                previous_scrub_done = dut.writer_scrub_done;
                previous_ready = crypto_session_ready;
            end
            check({ctx, ": held event starts writer scrub exactly once"},
                  scrub_starts == 1);
            check({ctx, ": held event acknowledges writer cleanup exactly once"},
                  done_edges == 1);
            check({ctx, ": held event never admits a replacement AW"},
                  admission_fires == 0 && ready_edges == 0);
            check({ctx, ": held event cannot reload completed counters"},
                  dut.writer_scrub_done && !dut.writer_scrub_active &&
                  dut.writer_scrub_index == 0);
            check({ctx, ": held event dispatches exactly once"},
                  event_kind == 0 ?
                      (translator_update_dispatch_count ==
                           update_dispatch_base + 1 &&
                       translator_revoke_dispatch_count ==
                           revoke_dispatch_base) :
                      (translator_update_dispatch_count ==
                           update_dispatch_base &&
                       translator_revoke_dispatch_count ==
                           revoke_dispatch_base + 1));
            check({ctx, ": old transaction returns SLVERR without DDR output"},
                  s_bvalid && s_bresp == 2'b10 &&
                  downstream_aw_count == aw_base &&
                  downstream_w_count == w_base);

            drive_lifecycle_level(event_kind, 1'b0);
            @(posedge clk);
            @(negedge clk);
            s_bready = 1'b1;
            @(posedge clk);
            @(negedge clk);
            timeout = 0;
            while (dut.lifecycle_event_pending && timeout < 200000) begin
                check({ctx, ": revoke/update retires before rearm"},
                      !s_awready && !crypto_session_ready);
                @(posedge clk);
                if (s_awvalid && s_awready)
                    admission_fires++;
                @(negedge clk);
                timeout++;
            end
            check({ctx, ": lifecycle event retires after owner cleanup"},
                  !dut.lifecycle_event_pending && timeout < 200000);
            if (event_kind != 0)
                pulse_session_update();
            timeout = 0;
            while (!crypto_session_ready && timeout < 200000) begin
                check({ctx, ": attempted AW waits for both cleanup owners"},
                      !s_awready &&
                      (!dut.writer_scrub_done ||
                       !dut.translator_session_ready ||
                       dut.lifecycle_event_pending ||
                       dut.state != WR_IDLE));
                @(posedge clk);
                if (s_awvalid && s_awready)
                    admission_fires++;
                @(negedge clk);
                timeout++;
            end
            check({ctx, ": readiness rises only after complete cleanup"},
                  crypto_session_ready && dut.writer_scrub_done &&
                  dut.translator_session_ready &&
                  !dut.lifecycle_event_pending && dut.state == WR_IDLE);
            check({ctx, ": replacement attempt had no early handshake"},
                  admission_fires == 0);
            s_awvalid = 1'b0;
            check_writer_ram_zero({ctx, ": held cleanup"});

            send_record(1'b0);
            repeat (5) @(posedge clk);
            check({ctx, ": clean replacement record commits bit-exact lines"},
                  downstream_aw_count == aw_base + 3 &&
                  downstream_w_count == w_base + 3);
            for (int word = 0; word < 18; word++)
                check($sformatf("%s: recovery word %0d is bit-exact",
                                ctx, word),
                      captured_record[word] == expected_record[word]);
        end
    endtask

    task automatic send_final_tag_without_waiting_for_b;
        logic [511:0] line;
        int timeout;
        line = '0;
        line[63:0] = input_record[16];
        line[127:64] = input_record[17];

        @(negedge clk);
        s_awaddr = RECORD_BASE + 52'(2 * 64);
        s_awlen = 0;
        s_awsize = 6;
        s_awburst = 0;
        s_awlock = 0;
        s_awvalid = 1;
        timeout = 0;
        while (!s_awready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_awready)
            $fatal(1, "AW readiness timeout on stalled-output tag line");
        @(posedge clk); @(negedge clk); s_awvalid = 0;

        s_wdata = line;
        s_wstrb = 64'h0000_0000_0000_ffff;
        s_wlast = 1;
        s_wvalid = 1;
        timeout = 0;
        while (!s_wready && timeout < 2000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_wready)
            $fatal(1, "W readiness timeout on stalled-output tag line");
        @(posedge clk); @(negedge clk); s_wvalid = 0;
    endtask

    task automatic scrub_with_accepted_axi_obligations;
        int timeout;
        int aw_base;
        int w_base;
        logic [511:0] dirty_line;
        begin
            pulse_session_update();
            dirty_line = {8{64'hc5c5_d1e7_a55a_0001}};
            for (int line = 0; line < MAX_OUTPUT_LINES; line++)
                dut.u_output_line_ram.mem[line] = dirty_line ^ 512'(line);

            aw_base = downstream_aw_count;
            w_base = downstream_w_count;
            send_first_line(2'b00);
            send_second_line_at(1, 2'b00);
            @(negedge clk);
            s_bready = 1'b0;
            allow_b_response = 1'b0;
            send_final_tag_without_waiting_for_b();

            timeout = 0;
            while (dut.state != WR_WAIT_B && timeout < 200000) begin
                @(negedge clk);
                timeout++;
            end
            if (dut.state != WR_WAIT_B)
                $fatal(1, "scrub accepted-AXI B target timeout");
            check("scrub target has accepted downstream AW and W",
                  downstream_aw_count == aw_base + 1 &&
                  downstream_w_count == w_base + 1 && m_bready);

            scrub_epoch = ~scrub_epoch;
            #1;
            check("scrub epoch mismatch immediately closes writer",
                  !crypto_session_ready && !s_awready);
            @(posedge clk);
            @(negedge clk);
            check("writer withdraws old scrub completion on epoch mismatch",
                  !scrub_done && scrub_ack_epoch != scrub_epoch);
            scrub_request = 1'b1;
            preload_translator_scrub_holders();
            repeat (8) begin
                check("scrub ack waits for accepted downstream B",
                      !scrub_done && dut.state == WR_WAIT_B && m_bready);
                @(negedge clk);
            end

            allow_b_response = 1'b1;
            timeout = 0;
            while (!s_bvalid && timeout < 200000) begin
                check("scrub ack also waits for host B retirement", !scrub_done);
                @(negedge clk);
                timeout++;
            end
            if (!s_bvalid)
                $fatal(1, "scrub host B retirement timeout");
            check("scrub returns SLVERR for the interrupted record",
                  s_bresp == 2'b10);
            repeat (3) begin
                check("held host B prevents scrub acknowledgement", !scrub_done);
                @(negedge clk);
            end
            s_bready = 1'b1;

            timeout = 0;
            while (!scrub_done && timeout < 200000) begin
                @(negedge clk);
                timeout++;
            end
            if (!scrub_done)
                $fatal(1, "full writer scrub timeout");
            check("writer scrub acknowledges the exact epoch",
                  scrub_ack_epoch == scrub_epoch);
            check("writer scrub retires every AXI obligation",
                  dut.state == WR_IDLE && !m_awvalid && !m_wvalid &&
                  !m_bready && !s_bvalid && !dut.downstream_aw_presented);
            check_writer_ram_zero("explicit full-depth writer scrub");
            check("writer scrub erases translator session and plaintext state",
                  dut.u_translator.active_k1_key == 0 &&
                  dut.u_translator.active_k2_key == 0 &&
                  dut.u_translator.active_session_id == 0 &&
                  dut.u_translator.active_epoch == 0 &&
                  dut.u_translator.active_initial_sequence == 0 &&
                  !dut.u_translator.record_in_flight &&
                  !dut.u_translator.encrypt_record_pending &&
                  dut.u_translator.verified_aad == 0 &&
                  dut.u_translator.verified_nonce == 0 &&
                  dut.u_translator.verified_length == 0 &&
                  dut.u_translator.plain_data == 0);
            check_translator_holders_zero("explicit full-depth writer scrub");
            repeat (4) @(negedge clk);
            check("held writer scrub request is idempotent",
                  scrub_done && scrub_ack_epoch == scrub_epoch);
            scrub_request = 1'b0;
            pulse_session_update();
        end
    endtask

    task automatic send_first_line(input logic [1:0] expected_resp);
        logic [511:0] line;
        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[lane];
        send_cacheline(0, line, 64'hffff_ffff_ffff_ffff, expected_resp);
    endtask

    task automatic send_second_line_at(
        input int address_line,
        input logic [1:0] expected_resp
    );
        logic [511:0] line;
        line = '0;
        for (int lane = 0; lane < 8; lane++)
            line[lane*64 +: 64] = input_record[8+lane];
        send_cacheline(address_line, line, 64'hffff_ffff_ffff_ffff,
                       expected_resp);
    endtask

    task automatic revoke_in_output_phase(
        input int phase,
        input string ctx
    );
        logic [92:0] aw_payload;
        logic [577:0] w_payload;
        logic [10:0] host_b_payload;
        int aw_base;
        int w_base;
        int owed_lines;
        int timeout;
        time revoke_started;

        pulse_session_update();
        aw_base = downstream_aw_count;
        w_base = downstream_w_count;
        send_first_line(2'b00);
        send_second_line_at(1, 2'b00);

        @(negedge clk);
        s_bready = 1'b0;
        case (phase)
            REVOKE_AT_AW_STALL: m_awready = 1'b0;
            REVOKE_AT_W_STALL:  m_wready = 1'b0;
            REVOKE_AT_B_STALL:  allow_b_response = 1'b0;
            default: ;
        endcase
        send_final_tag_without_waiting_for_b();

        timeout = 0;
        case (phase)
            REVOKE_AT_FETCH: begin
                while (dut.state != WR_FETCH_LINE && timeout < 200000) begin
                    @(negedge clk);
                    timeout++;
                end
                if (dut.state != WR_FETCH_LINE)
                    $fatal(1, "%s target timeout", ctx);
                check({ctx, ": RAM fetch request is active"},
                      dut.output_ram_rd_en);
            end
            REVOKE_AT_HELD_LINE: begin
                while (dut.state != WR_HAVE_LINE && timeout < 200000) begin
                    @(negedge clk);
                    timeout++;
                end
                if (dut.state != WR_HAVE_LINE)
                    $fatal(1, "%s target timeout", ctx);
                check({ctx, ": synchronous line is held before AW"},
                      !dut.output_ram_rd_en && !m_awvalid);
            end
            REVOKE_AT_AW_STALL: begin
                while (!m_awvalid && timeout < 200000) begin
                    @(negedge clk);
                    timeout++;
                end
                if (!m_awvalid)
                    $fatal(1, "%s target timeout", ctx);
                aw_payload = {
                    m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                    m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                    m_awuser
                };
            end
            REVOKE_AT_W_STALL: begin
                while (!m_wvalid && timeout < 200000) begin
                    @(negedge clk);
                    timeout++;
                end
                if (!m_wvalid)
                    $fatal(1, "%s target timeout", ctx);
                w_payload = {m_wdata, m_wstrb, m_wlast, m_wuser};
            end
            REVOKE_AT_B_STALL: begin
                while (dut.state != WR_WAIT_B && timeout < 200000) begin
                    @(negedge clk);
                    timeout++;
                end
                if (dut.state != WR_WAIT_B)
                    $fatal(1, "%s target timeout", ctx);
                check({ctx, ": AW and W are already owed"},
                      downstream_aw_count == aw_base + 1 &&
                      downstream_w_count == w_base + 1);
            end
            default: $fatal(1, "%s invalid phase %0d", ctx, phase);
        endcase

        session_valid = 1'b0;
        session_revoke = 1'b1;
        revoke_started = $time;
        #1;
        check({ctx, ": revoke closes public readiness"},
              !crypto_session_ready && !s_awready);
        case (phase)
            REVOKE_AT_FETCH,
            REVOKE_AT_HELD_LINE:
                check({ctx, ": revoke suppresses pre-AW output"},
                      !m_awvalid && !m_wvalid);
            REVOKE_AT_AW_STALL: begin
                check({ctx, ": revoke retains owed AW"}, m_awvalid);
                check({ctx, ": owed AW payload is stable at revoke"},
                      {m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                       m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                       m_awuser} === aw_payload);
            end
            REVOKE_AT_W_STALL: begin
                check({ctx, ": revoke retains owed W"}, m_wvalid);
                check({ctx, ": owed W bundle is stable at revoke"},
                      {m_wdata, m_wstrb, m_wlast, m_wuser} === w_payload);
            end
            REVOKE_AT_B_STALL:
                check({ctx, ": revoke retains downstream B obligation"},
                      dut.state == WR_WAIT_B && m_bready);
            default: ;
        endcase
        @(posedge clk);
        @(negedge clk);
        session_revoke = 1'b0;

        case (phase)
            REVOKE_AT_AW_STALL: begin
                repeat (8) begin
                    check({ctx, ": stalled AW remains valid"}, m_awvalid);
                    check({ctx, ": stalled AW payload remains stable"},
                          {m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                           m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                           m_awuser} === aw_payload);
                    @(negedge clk);
                end
                m_awready = 1'b1;
            end
            REVOKE_AT_W_STALL: begin
                repeat (8) begin
                    check({ctx, ": stalled W remains valid"}, m_wvalid);
                    check({ctx, ": stalled W bundle remains stable"},
                          {m_wdata, m_wstrb, m_wlast, m_wuser} === w_payload);
                    @(negedge clk);
                end
                m_wready = 1'b1;
            end
            REVOKE_AT_B_STALL: begin
                repeat (8) begin
                    check({ctx, ": downstream B wait is retained"},
                          dut.state == WR_WAIT_B && m_bready);
                    check({ctx, ": no later output line leaks"},
                          downstream_aw_count == aw_base + 1 &&
                          downstream_w_count == w_base + 1 &&
                          !m_awvalid && !m_wvalid);
                    @(negedge clk);
                end
                allow_b_response = 1'b1;
            end
            default: ;
        endcase

        owed_lines = phase >= REVOKE_AT_AW_STALL ? 1 : 0;
        timeout = 0;
        while (!s_bvalid && timeout < 200000) begin
            @(negedge clk);
            timeout++;
        end
        if (!s_bvalid)
            $fatal(1, "%s host response timeout", ctx);
        check({ctx, ": final host response is SLVERR"},
              s_bresp == 2'b10);
        check({ctx, ": only the protocol-owed line completes"},
              downstream_aw_count == aw_base + owed_lines &&
              downstream_w_count == w_base + owed_lines);
        host_b_payload = {s_bid, s_bresp, s_buser};
        repeat (3) begin
            check({ctx, ": held host B remains valid"}, s_bvalid);
            check({ctx, ": held host B payload remains stable"},
                  {s_bid, s_bresp, s_buser} === host_b_payload);
            @(negedge clk);
        end
        s_bready = 1'b1;
        @(posedge clk);
        @(negedge clk);

        timeout = 0;
        while (!dut.writer_scrub_done && timeout < 2000) begin
            check({ctx, ": scrub emits no later output line"},
                  downstream_aw_count == aw_base + owed_lines &&
                  downstream_w_count == w_base + owed_lines &&
                  !m_awvalid && !m_wvalid);
            @(negedge clk);
            timeout++;
        end
        if (!dut.writer_scrub_done)
            $fatal(1, "%s writer scrub timeout", ctx);
        check({ctx, ": writer scrub is bounded"},
              (($time - revoke_started) / 4) < 1200);
        check_writer_ram_zero({ctx, ": revoke cleanup"});

        pulse_session_update();
        check({ctx, ": replacement session is ready"},
              session_valid && keys_valid && crypto_session_ready);
        check({ctx, ": re-arm leaks no old output line"},
              downstream_aw_count == aw_base + owed_lines &&
              downstream_w_count == w_base + owed_lines);

        send_record(1'b0);
        repeat (5) @(posedge clk);
        check({ctx, ": clean session commits a fresh record"},
              downstream_aw_count == aw_base + owed_lines + 3 &&
              downstream_w_count == w_base + owed_lines + 3);
        for (int word = 0; word < 18; word++)
            check($sformatf("%s: recovery word %0d is bit-exact", ctx, word),
                  captured_record[word] == expected_record[word]);
        check_writer_ram_zero({ctx, ": clean recovery consume"});
    endtask

    // The DDR-facing side also uses the R-Tile/mc_top single-beat contract.
    always_ff @(posedge clk) begin
        if (!rst_n) begin
            downstream_address <= '0;
            downstream_aw_count <= 0;
            downstream_w_count <= 0;
            translator_feed_count <= 0;
            translator_update_dispatch_count <= 0;
            translator_revoke_dispatch_count <= 0;
            m_bvalid <= 0;
            downstream_b_pending <= 0;
            m_bid <= 0;
            m_bresp <= 0;
            m_buser <= 0;
            for (int i = 0; i < MAX_OUTPUT_LINES*8; i++)
                captured_record[i] <= '0;
            for (int i = 0; i < MAX_OUTPUT_LINES; i++) begin
                captured_output_lines[i] <= '0;
                captured_output_strobes[i] <= '0;
            end
        end else begin
            assert (!(dut.output_ram_rd_en && dut.output_ram_wr_en))
                else $fatal(1, "writer line RAM read/write overlap");
            if (dut.output_ram_rd_en)
                assert (dut.output_ram_rd_addr < 7'(MAX_OUTPUT_LINES))
                    else $fatal(1, "writer line RAM read address wrapped");
            if (dut.output_ram_wr_en)
                assert (dut.output_ram_wr_addr < 7'(MAX_OUTPUT_LINES))
                    else $fatal(1, "writer line RAM write address wrapped");
            assert (dut.output_line_count <= 7'(MAX_OUTPUT_LINES))
                else $fatal(1, "writer output line count exceeded depth");
            assert (dut.writer_scrub_limit <= 7'(MAX_OUTPUT_LINES))
                else $fatal(1, "writer scrub limit exceeded depth");
            if (dut.translator_in_valid && dut.translator_in_ready)
                translator_feed_count <= translator_feed_count + 1;
            if (dut.translator_session_update)
                translator_update_dispatch_count <=
                    translator_update_dispatch_count + 1;
            if (dut.translator_session_revoke)
                translator_revoke_dispatch_count <=
                    translator_revoke_dispatch_count + 1;
            if (m_awvalid && m_awready) begin
                check("downstream AW is one cache line",
                      m_awlen == 0 && m_awsize == 6 && m_awburst == 0);
                downstream_address <= m_awaddr;
                downstream_aw_count <= downstream_aw_count + 1;
                m_bid <= m_awid;
            end
            if (m_wvalid && m_wready) begin
                int base_word;
                int output_line;
                output_line = int'((downstream_address - RECORD_BASE) >> 6);
                base_word = output_line * 8;
                check("downstream WLAST marks one cache line", m_wlast);
                check("downstream output line address is in range",
                      output_line >= 0 && output_line < MAX_OUTPUT_LINES);
                if (output_line >= 0 && output_line < MAX_OUTPUT_LINES) begin
                    captured_output_lines[output_line] <= m_wdata;
                    captured_output_strobes[output_line] <= m_wstrb;
                    if (max_record_check_active) begin
                        check($sformatf("maximum output line %0d all 512 bits",
                                        output_line),
                              m_wdata ===
                                  expected_max_output_line(output_line));
                        check($sformatf("maximum output line %0d strobe",
                                        output_line),
                              m_wstrb === (output_line == 65 ?
                                  64'h0000_0000_0000_ffff :
                                  64'hffff_ffff_ffff_ffff));
                    end
                end
                for (int lane = 0; lane < 8; lane++) begin
                    if (m_wstrb[lane*8 +: 8] == 8'hff)
                        captured_record[base_word + lane] <=
                            m_wdata[lane*64 +: 64];
                end
                downstream_w_count <= downstream_w_count + 1;
                downstream_b_pending <= 1'b1;
            end
            if (downstream_b_pending && allow_b_response && !m_bvalid)
                m_bvalid <= 1'b1;
            if (m_bvalid && m_bready) begin
                m_bvalid <= 0;
                downstream_b_pending <= 0;
            end
        end
    end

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

        // Independent Python-cryptography AES-GCM vectors reused from the
        // direct K1 decrypt and K2 encrypt owner regressions.
max_k1_cipher_lines[0] = 512'hdd6f76c8d67c1ff89b3c2184237b5169c39a3cd9b8fcab6a3a81b031eadf77ae4da8ede71b74eb4f812bcaf66bccef390672597c77d968433ae0e9801ca96da5;
        max_k1_cipher_lines[1] = 512'h7b7785d1065a32b4b41a4c8e4c11116dbceeec9560be5d2de2827448ca571df887101b8b57811ba6d1c7e0fec492bf6cbe9cacb6a5dedcc331cdf37e22113a00;
        max_k1_cipher_lines[2] = 512'h98f8ff7252e1bfee2cdab18c9b775fb372337e203f057df26636d00be0af9da5cb750add621178110565bd484dfbdcf28620daaecd583b0426af0facf6bae194;
        max_k1_cipher_lines[3] = 512'h894094e8e424f8f2f16e439210b415750b71df9ba1b6325c71b78ae3345ed2d89b37299e3864c1caf65efdd0a5457ecf635755b77626c2cf8ca8706d84e8408b;
        max_k1_cipher_lines[4] = 512'hb6e7207a775861ed2bcc0d64a862924bdfa03697f25ed19c5de3aa9c673a7502b39138e7ff1b3095ec7619688a383d4eb75e243300ddb629b1048caf626f1292;
        max_k1_cipher_lines[5] = 512'h58513a4eacac6d1e97888cdc07daa803f1546b35c6ef500bef6351c367d3280a2fd01ee2eb5ec62cc15f7c06a5969fd609b4fd17c96d7ebba9a1a83ea6d7db63;
        max_k1_cipher_lines[6] = 512'h648fef1ac5fcc8ed128d38a478367d251785a762a97cabd77399653e527d32bd9abb57264491c0279d677f8e184a2aba8357b559b19d1871d08f2f44a9f251af;
        max_k1_cipher_lines[7] = 512'h78d8a5c5b984995538de879c23074bd6d372a29626ff153be2d518d8b6dc2b0ceccf22c7b4012325799609b366e13f8ef5cfbde666737f2c1281616b72c471f9;
        max_k1_cipher_lines[8] = 512'h56ed06aaff0a9963d24504cbe7c5335353fd251030df0cc691bb89d9f29027b2effe009cabe30e9ba90481771c31945509201e05549c11e2a3795020aa05a4b1;
        max_k1_cipher_lines[9] = 512'h120bfa74edc1b32e022d6c53e0fbf83967f9583dced433c623e5856d50268370a8ee4a7a43e1288ae65d52b13930fd1dd0377939533c556f17b0d7c2a120147c;
        max_k1_cipher_lines[10] = 512'he77b5d8aa2facebdc3f7aa820d0477fceae30bf538b7f0cf4b411985278dcd607d79bbbeb3160044b2f7956c3ea107ca0fdde2e13e7ad9a979a9f8e2d7daa77f;
        max_k1_cipher_lines[11] = 512'hcd3f4ca21bc4836d8d26ca9a61a9b82bf8a348f3e0a2e7dc9b60b015a9d886757cd2d2d0d55b113d6405296cb21298d89089b95a4be9e547ddd43f7bac2d9f2b;
        max_k1_cipher_lines[12] = 512'h815504de52f1a173a7457d9ffd696b3e7643e70d140b3b57c74e6a2f4c8dc5cd77e8287695e56b65d79eeb46e0cbc48dc3fc7d56c181a15cfd17516d9dc00ff0;
        max_k1_cipher_lines[13] = 512'h61357f511d07c03db2a75a471d093589309fbdc9820a28c800ce6e607032c6c65ff8b0e46933c68dfa28e0ad11b371ea110ad16a4ab048086869d1d399e64038;
        max_k1_cipher_lines[14] = 512'h9bc2f0c411edb170eb0cb7e379a72b98c92a3eb8d46efdb271de019203f35d6bab3ef1cc078cd961b7a236916bb9ef7dfc1d9231cc7e3e87bd3e4a82c3d0fab6;
        max_k1_cipher_lines[15] = 512'hada5b37e30576ceff62263d04f791fa50023296633f76c4b5a27a3e0cc4f86287953d948f94f63a85ec3a8cfbac40ce561486b305205fda7b9a5e54810a40688;
        max_k1_cipher_lines[16] = 512'hbae8732f03c720f597d2f69682da40931a956e8c34acdd00982e3daa4008e3af09d47a0555f69fb6a64078413d74610df9564a1f5340fd267ddff62a65c4c33d;
        max_k1_cipher_lines[17] = 512'h55ec6cb841cb003e63293f01aff76de449c42afea2020c0d521ae4198f197fb513459695b4a98b67c497e9ef4f6e1ebe6ebbef0c2251b69230e13b4ef205d0e9;
        max_k1_cipher_lines[18] = 512'h93c45b9ea5e1d1d72159fa6d52e499df8dcdf0b6e47d7f0118e21f8b4d96995d00c2836ad7f67ec3576a13a953ce01bbb3f8bb622aa4cfdd6ebe86ec3fc57ff8;
        max_k1_cipher_lines[19] = 512'hf1242bbd42cbddb97671cd7882387de9c3e364dd8afe4a08df0aa96343ead91ae5422ef91d05f7843142258e913d95aa1017efc5d6b25f4121762a229ae208b5;
        max_k1_cipher_lines[20] = 512'h79facdd0581c0080b6a3e1cda2bafa6a624061770fae0222a6e76a15d174b481036ef1e1344228fbd8a73692c2900becd700e53ebbed1dc144f9a22d5f043bb8;
        max_k1_cipher_lines[21] = 512'h86ef7f797d2049f8e09d0744cb2ef30e77632180d092f9564c93393887b7bce9b8d3029674bfdb78ed3751907db9164199caa6d118bfd9f34d28838657cc7e70;
        max_k1_cipher_lines[22] = 512'hc203bb45277afcaa467781380b4bb5b4395f98cfc2d5208e3c425806753c0e8e4292337415293ca0aa4cf6cc071ef8e0c352b99d57917a64f12d3cf5ae060e68;
        max_k1_cipher_lines[23] = 512'hc30d5d4b691ed4416c968d651394f38da52ebefe14937b4abfceafb9539b5b0cfb47f719ffdfcf8744a1b55986c1716d004ef339cadd2c30d3b3f5334b176d76;
        max_k1_cipher_lines[24] = 512'h9fddda67b7d485d5c536615568992c4544e2ddbf32086b63702033747423274bfea679f82b63fd36eb5bcdad2a59ba7b2bf054405e92b7ec734cba717853c3c7;
        max_k1_cipher_lines[25] = 512'hfe50b5db1a22d8a84fe2fdfbd1fd6cf11b8ac6e7e2f139882fa946e71800d6d897f29c544b46b7366fc0f39768ebb3b9e8a096c92667eb1be43e9a2451c79276;
        max_k1_cipher_lines[26] = 512'h77fdcd3077b848bdc229ca28b355a054b4d25cc5742c033e919196678f32cfaa8196f2e39e7c90fbc097dc6a8f1d81aaf0a2fcde0fae0dd65797b975be72ab78;
        max_k1_cipher_lines[27] = 512'ha9053369bd9a3adf1054e33deeafa4656891478ec7af6617aeb7fa56b8becfae7655f3cf3d8c122decceec86ef1a208995809339f4bb54a640e0020756677f5b;
        max_k1_cipher_lines[28] = 512'hbb8786f49e7dbef255c115a45aff5e2ac516dc3ca1c3f51d20b80ec7b7f82f556b52a9a6d4cc211cc2992c668dbc82db6fb75eb4eb533a74509e147a254b5caf;
        max_k1_cipher_lines[29] = 512'hf5ee816d45fb903e69ef7cc8b8a589b2ec0cc5ea3cbc0000cff91e92910245045aef558639090577606212bd62bae82d28e039b34c7c94722f238baf5ae7d0c3;
        max_k1_cipher_lines[30] = 512'h3c2cc9a35d0f6c28345624cceb8b38b4c9662e509dfe3a9b2cbabca541b7e1d5c13b2d84de71ef33754d286031fad668b68a31b9aaa1c8aa1117204b4806fe8b;
        max_k1_cipher_lines[31] = 512'h6abbc5f581261271b23e6c755dd1d4b233ffee1856c4920c98b131f352c3f27a0b3f4f8a82f884f88b4291a2d91ea85f11a0f9d522ab56b5fb69de0d5da12963;
        max_k1_cipher_lines[32] = 512'h5f19882fd29f1139b4df42b394c17ceec204ce81e9ee078361a2ef2280b386962e8f0584d9879b1948c00dbff7bbdc761aa308f567d47dd090ffa36ae0559733;
        max_k1_cipher_lines[33] = 512'haf18002c4187f174b43e161bf9e60761e9023dbdec391f723d1b8d69eff811fd172f607e2a34587ffce3587e10db14eb7ef0efab428ade5a14b4c2bef779c81a;
        max_k1_cipher_lines[34] = 512'h63adb45a7b2c702e40e5b3e8c60fdc83d24d58f8cacb5a28935e639aca9a73e9c417d9af624044e918e17ac49f564513fd9da8bd63b854ea45c4d4317c664d4c;
        max_k1_cipher_lines[35] = 512'hf4fafd60ef984cc4128c478449cc506b54fb6cc40d2d3445e7eb164a2175ac9668c1a74d92fa76eddb2ff081637db582ff76dd34faa39b08a02fc73b254c3c5e;
        max_k1_cipher_lines[36] = 512'h0c738258af4dddc98c4d5159a6eadeec0ae7e8d982dd5d3613af5a1454c0c2d6708638f68f37d2df46233bf780030fe0de12c3db86158c1edb83cd86907f929f;
        max_k1_cipher_lines[37] = 512'h5c296f0a177d8c769ee10b2d9aaab713fa1e979101ee0dc60c990788b9ee0d73942eae0394014fe26697a22c1dfb915c859714058b61722c53e8fa56a0bdc1cd;
        max_k1_cipher_lines[38] = 512'h3f4568972da22a3e9fc52b99719203a52d8a15a02fa7389c8a611dd60b485286a0c48b325e7f7e15a97cd427b67e04513648bdfa0a07af65c2b109c7d50d303c;
        max_k1_cipher_lines[39] = 512'h33a14ef0d5c77bd1c083c64d7ef5d23a5e9567004ce7394f54a00e787e1bda30d4a7e3413dd8a1e5019a707542fc84c95467ad0129a1229fc8de530a9fb2940c;
        max_k1_cipher_lines[40] = 512'h74d1f04b66ef14827f6c5be4afb43aa1de71e2269fa3ffe48a0e1aaedb9e3595e9342fbd70a6c3ce5ad920f08a007b85e53f0952fa22e7e499a250dec5004607;
        max_k1_cipher_lines[41] = 512'hb117122dc83bacccbda51d40ed86ee26e5f3c68ecb0f14ddb9e5284c32c79fa7292e6a0783f17682ca6d439bfbb22f34bc1f61f6ef1b0a9817aea4c2034b5ccb;
        max_k1_cipher_lines[42] = 512'h410115cad7e40c9d8c5402a8156fcbd685eda0ef5515f0607bb4193f1b8a00137203555277c1e3f25ff98f812ccad256ffb1148742dcf19c4d78489fc2fcec9f;
        max_k1_cipher_lines[43] = 512'ha1c7a088c60c9c8a7fb346f33177fb9729e85d083912f8299928576968447342ca019eee69d17deffd0256ed18cee065f1e486c456654460cc5f02763bc89190;
        max_k1_cipher_lines[44] = 512'h3463eaabab8abd98243e1fbd21e2290b5a51e28d349fb3833a01c9993f9ab202b8f2dde2ca75b78b874f822763214ccbf944c1187bcb9bdf82eb484d15b3baec;
        max_k1_cipher_lines[45] = 512'h1389c3f1ab5ce7be0e3a2126b3839badfad124c56fe8cd53fc13f9533951472c9ef33c3d2a5078cbc1629b81c77aad5e0fe5c583660fa43708dee19809607893;
        max_k1_cipher_lines[46] = 512'hd0f0b7b0be5c7f567951be9e202b68220fc63fc062182d2aff65dd6736491fc79f1114410fb831a215779b320bd4dffbc814d559e55d56fd36127114f89826b0;
        max_k1_cipher_lines[47] = 512'h85560262c92a004b1a9f1446f9ac28a9161cd88c478e35ee02bfc69c01df5c222b6d6baff6333a211a5dc8b0afc625eaea649c2240692a0b79f7d9954554fcfb;
        max_k1_cipher_lines[48] = 512'h8ebd703c6ac2e88d0419d4894126c644323a800a66c882c7e9942411bee7b45c0d981d626b5cc8f4ac617552a468bf020c7976be0801e536db819b6bc207e3f3;
        max_k1_cipher_lines[49] = 512'h76f4dfe4a5189f0564a8bf4d5bb995f85ee37aa2d760ea3ba3d42f72e7c6dae600852f091008ff616ffbf91ed6e7fa11d5d341efa445ebd0210382a00974b595;
        max_k1_cipher_lines[50] = 512'h1d89b3243d5cd3b13a05f614c4c9f835e337a364258804d320b213d438985b6c5fff71758b9612d80d71a6d23a741a0feea4aae0640b591ce96190d24f2f388e;
        max_k1_cipher_lines[51] = 512'h4be4f94ca9b533a223d7554f6337c406080593942ed984e58902662bb0a7a70aff9eda8d41092c56c02799e6b93ee59b23d586b40212f19b602f2ec454f5f2dc;
        max_k1_cipher_lines[52] = 512'h8b5699b6b8dea2c22d16b1601c58d8618bea1e562f59461a51efc1e50809fd8455ea7976a1fad3c83071373fe1062426369d15ae4a49fd14ecc1781bfefcc3b3;
        max_k1_cipher_lines[53] = 512'haf1c6621adec24f41c5a4c79007f662ce4fa56c869bf108c5dffe2b633a9f3a463cb24570e5385703b46ef3150ed0731818d37185a2fbd1fa8d118ee540b1b34;
        max_k1_cipher_lines[54] = 512'h92085d2c005f95d8fb096667bd027130151debb00887317e89bbdce072f1ed15880341886937f056d4ab750815e16890040105747c1c41601f2159a2beea7bfb;
        max_k1_cipher_lines[55] = 512'h63cd4ebfc8f444df7e316fdc58581d5b662361234550e347f6c4d2c2ece82a9e1774b232ea94b638a50a004b789820cfed22f75ea590f1efc75b6af1f3805d25;
        max_k1_cipher_lines[56] = 512'h46eee5b597c759d0184e3b0a28a65625e09211c780991aa3f68e4ef92d7da1e63fb890f44b38abe1ef273d753d3ead1ff57a17f3c3afca2224744a3d351a60db;
        max_k1_cipher_lines[57] = 512'h925cc077bf985fc0474d529d32e2a61666fe13a7f3c564f9c97b52c7c92ed9884cc5d974d3cb9581142f47d959c3a6d0f65189b863506f7bdf8ba47eeff312cf;
        max_k1_cipher_lines[58] = 512'hae31a54fedd77f53d776c81db058475f813cd8cab2adb8114875fd99259a9b30f74b8929f155bc37a5ca0cbbae8ea1cfa3f8d201bb574b29e78c156bd8974f6c;
        max_k1_cipher_lines[59] = 512'h3e23d26c553cfdf856464c6ef5d843cafdf96cbe8d1c4c38dcb3380e6d181c305398d8acb5c2190a1b50a0000423b3512ccfd4850a386d81245fd40235eb6a38;
        max_k1_cipher_lines[60] = 512'h541e8c3cb3aeb1ee18a47b5b1349d29617763ea39b1cf4f552e2af4f0d9570fed107c4827bf73c7d8a4acb92a1736f6e86b491ee2424a026bd74ffd6ac0045e2;
        max_k1_cipher_lines[61] = 512'h200f92aea63ddaeea2fd51b99c1e14ed7e3a5bb5816780b1b6bd4ffd06be6eb846855974abeb975cf9cdf03ae9af57d0350722655aef7a56174e2730d7a80582;
        max_k1_cipher_lines[62] = 512'h56d3d2de267bd200f57ff27cba95da86ce030184ed14f25ad5b344612db58fb9f9edb1d7532feb5791f0520f784061b9c88dce63ad7c43d7956482a3ba2138b1;
        max_k1_cipher_lines[63] = 512'h635b198b053a51b748c98fcde80b1163709b6a1bcd8f84ad3659d0c3a7c7094d4519b0487b5a23a7958dbe9b8a523d7f0479342cdd06d2c4ea671ee20af045b7;

max_k2_cipher_lines[0] = 512'he6c2eaacb7cd1fcda1a4b06507701b8f73081a8f22b41175cd6a54bdc11259b6d6b0d361aac1fa10b9d085b81497e6853273976a24fd16df146c19c404f2e33c;
        max_k2_cipher_lines[1] = 512'hc8ab6397a9740f2bd0165cc803efc090fa50b7ab8e4fb24e2b44ae75d110d3ffda7e6cc92b116696f76f734e55335f32934fc794c3e9323138d220d1e5c23d21;
        max_k2_cipher_lines[2] = 512'hd9e066fb8332eb3cc230f7aabbb6a606662106584093e6a2f435f21bc95e65f43ca531f0321d9f43184a277aecc6ab5560296ff7ec0d675a4d362e7791579a6d;
        max_k2_cipher_lines[3] = 512'h4555f711660cac2cece6bac8ea3c64867887f72a4c0464ded8e7612fc9932bc2de80ce002a301d7df177c737f35723cd9e32bce7f51296dd7e5dc53e85f51510;
        max_k2_cipher_lines[4] = 512'hf6f798eba7a0f9d9637347c0df5d53a6211bd372f4fc6f46fee883653410c2bf1a85da41af2e23bbe510d664eec1b213f16ab755aa0b56d62afaf5e4aab7bdbe;
        max_k2_cipher_lines[5] = 512'h9e4cc8ac93ea099bcda403c94325229dba06b4ec5b5cf3fc2d105e596afce1126ba172e3f94c64e138d44a229413e1bd137576d2673f1070cd6931ff5f018fce;
        max_k2_cipher_lines[6] = 512'hfa2de1bdb85c0932bbbdef806eca01d35b6b6099bcbe5fd5d80fdecbb4f625b197be5f2c110f798de87342f51ea6684837a703036c47dfd5fca2d163a10a7b06;
        max_k2_cipher_lines[7] = 512'he9b2a6ba2f8cfd826d0d9362d321e196d7b653c7a69c4321bf7ad78eef94c7b2e92f254793e2c723491417b062ca7111fa32dc9e754aee7bc9c090fc01ef8115;
        max_k2_cipher_lines[8] = 512'h69d88ffa26fd45229f72b36c13bf1b1bb04c25377f24d5cefd9830a46986d816a7ccc018562fe38ad044491a8f362f2c3b1c3115e65e88c4999459dec5f07e06;
        max_k2_cipher_lines[9] = 512'h9a9c00855ab8637ca228184c4e5a9ca688f84eefb7fa7b2d0c3b3c2d7229a6a3d3612b7e48b3baeb246c7d47daf87e82071af5b3050995dffa126e5d8704118d;
        max_k2_cipher_lines[10] = 512'h2786188113600cb10f358ed687e6dd576a462220bde42945710943a700dcfce8a8407e0299f178586d1095f3201654af68265d22ea8327d18b064fdb32e3ac20;
        max_k2_cipher_lines[11] = 512'hd5aa18d57aee3ee38136795473f9f3fec3c95f7fd16e378272b3a9a00c99e2082dd183d0845e828bd4901e7e4cad00f9b98cc89deab4862d694180b392f60df6;
        max_k2_cipher_lines[12] = 512'hbb68e832a055e891c723cca0260bf2616ae52be33f6b5a65550b3e0f87cc16af23a807c8b5ce4360236c6f52d83d051f44c8991379b1e4eca6149156a359796f;
        max_k2_cipher_lines[13] = 512'h53e2fa3660adeaf1de67f419d747b72ba6bb861478b20f7d5ed440248fe572c9192eeecf88d8f1781cfa6ab0af658acaf87cff17af2b644af5625a5f2d621dd6;
        max_k2_cipher_lines[14] = 512'h532378ed2e138337da2248983eee745d2046328c0360b481f8868f824c7d82ca6a45897b66cd36d74db72b284e460a455ad4a38582683cbf6f7a2dac248d8500;
        max_k2_cipher_lines[15] = 512'hc0ee502187d328377192b2438df7c5877492634b7e7ea92184824fe73e98ef25c86f42be328432aa428714e833ec09a3ac98ef59c74772729b2514360a42e12e;
        max_k2_cipher_lines[16] = 512'h8093935e1c429f46f56f5d52784a4df235231520d0b37e06238c052004aa0a7da09c2992df72485ecf5168377f22a5f9a4c705a6102ac8f932d604d9cad57d51;
        max_k2_cipher_lines[17] = 512'h3acfaa511e6005e699a267f283aca5e5251dda4554c5e31940dbeec9f393116309e14b16002ab83c2aa2bdef58a7a6b13db87b8fcc0d79d607bcb69ca394792a;
        max_k2_cipher_lines[18] = 512'h690b80f5c4e3cc358545889df78ebfa233efda96eb6915e377b2f287f7b0bc80724100dc4588600521ce34e7fcd4806b3b0b9c30eb3ccebd3caec7b061095b49;
        max_k2_cipher_lines[19] = 512'h01006af673ac2b5e2b5694749203c1f528bf8c75e519d4697f05f208473db7b152ab9f98aba9c46904fe94a6cc781bdca60d06db8445a9d16f8f60b96e62988a;
        max_k2_cipher_lines[20] = 512'h4a84845247c74e4933324b7b62a69e3a04af4238a099abd2a530cd4a7c5bcd143b526cf8f332279fcfd762b8510802a9eb1db86cc8ef7dd787c6f90570338643;
        max_k2_cipher_lines[21] = 512'h086a6f23c12fe328679a4d55004ecd011adfea5e1ddb30fe4bb3f8153a7a0a6f602323d429e4d316ae10a8e01ff5bce6a1473978816ccb43bbafcd0c28509daa;
        max_k2_cipher_lines[22] = 512'hda3be52c5544f93aada17bd57dfcb8895469c3a45c86f23a53b23bc31d17ad470ae01dff31588dd68bef6a32d42bdccb51acbbdc1ff7ff489b50c24889b9c435;
        max_k2_cipher_lines[23] = 512'ha3501bc529fd8cd7fd73ad069adad63b5b411923963d92e5701b063aca97ae41c9c04475fa8e8360e3fef861a5d624eab06465d25c4d1d9c13ee16bd6ae7d1f8;
        max_k2_cipher_lines[24] = 512'hcd8135058fde62e18507c5b3da72328f3f1b87cee51e5a118099e2437623da3054db72f123a900e4ffd811948b4f4801b05d01e89a02f40d218019dd98334802;
        max_k2_cipher_lines[25] = 512'hc018202426f0d39550f3b3d15ade7b630fbcbb2cd6f17a8ae1416969c47cec9273cde18a6584792d268a80edddb39caddbb63308752283abbf3a5ae4b36d0eb1;
        max_k2_cipher_lines[26] = 512'hc7e2098e112dc5b316738573e9887bf1f8d118cc79cebf1fe7b5ae797d60ef397c5245164b673531386b40e6755a1e8493106f3e523e2884905dcf9974bae9d4;
        max_k2_cipher_lines[27] = 512'hfc7a292630be748317f46334c0789065ddcbae61af602fc0ba39d807a73ca7202518eb84c2b804445672a108147e3096d3c84d4e483b0bd922a56c07b03026c9;
        max_k2_cipher_lines[28] = 512'h4ff603cb0cfc1eb172ee20d204cb3aec44227e64d1f218bec9b88d4f9cfa0ffa7bc34b53f4b0eb9ad777573d87be64237e152860ca47d89a3330a0ae93a95920;
        max_k2_cipher_lines[29] = 512'h14d2c5658e6aa3f07b1ed7e3220fc9731933645c1a741a0ee2402d4b0e5c32ae452cc6735022f0f53aed96791fcc8e2c9b0702bf64e409c8f902453d5784ac8d;
        max_k2_cipher_lines[30] = 512'hbea271f2e140a4e9327963e60781405300205e6fa64f533189162b52aafd57e9eed7c66175408e6cd1998e67fadcacbc22225ecb9661e3ec266f40ceade55f9c;
        max_k2_cipher_lines[31] = 512'h47d458907926df19c6d72e432c512233b0bd6c908dd58e850142737872fbb2f734ea3c79e636da3d4de4ad6b795b2b7089262b8ccee79dd10d39b007aee054e3;
        max_k2_cipher_lines[32] = 512'h27dafcc345cc13b9a4a1d21d297c1a4a38b97796840b5f45d8e772520153a484414242f686302ff5995e124c83a5dbe11d19b450a7eb6ff091c5b546025b26e3;
        max_k2_cipher_lines[33] = 512'he6a7b405c03964ed0ec1970c9338c9f0427a4b7e06e6d38979ac8b4d2b79cc38e418b9405cccfd96676b5fc13c685fd91e35fe1652000f965409468f238b0858;
        max_k2_cipher_lines[34] = 512'h459f9a49edb5f19f6f603a2c5843147f9e0a2a32d3fcbaa166d47d7a483eed88a3f12f53b79fcb05b5782b417eb9948ddf5b03c3a0ff73c21b663aee7400d985;
        max_k2_cipher_lines[35] = 512'h69baba2956d007d1d37e96723956cd473218b284f3a131df7df2810630df966bf9d25754f45cd78fed84c719fd3f259a5a32a85eca73f09166b2940c8cf69c5b;
        max_k2_cipher_lines[36] = 512'hf65cca3304c9749f16e3bd14c3671a12916cd3d5a055e071d720f56e021870b1a606f7f85ac07b4cca67282773ef6e9d99648d1af3faab57a1dabebe36ced73a;
        max_k2_cipher_lines[37] = 512'h12c3cb52db72c24c9f3025749ded233828e1c130e9bf96f1a13ecb0d7c42f6128a6e6f4e28ce0875ed55a032bf41909559781d0d95af49a4e349af8b84001211;
        max_k2_cipher_lines[38] = 512'h22a121ff25d17d3b9866e9cfdf5255a35aa0aa1345cb6d7389f824ce480c48c0e03d1c3b8ca87febca87f1d848d73be0900158b73d47f863aa80c92855d0ffa9;
        max_k2_cipher_lines[39] = 512'hd27a267c8b9aea1583addc9dd271d258c752a473f10230990e9b0054c97928b02ff4246fde6f7ecb79d3ede1e27f99451f3af1f1305e9e9062c90a0ced90d3e4;
        max_k2_cipher_lines[40] = 512'h985adc382ef2e0be63a5e5d68d9b5ed2df6de9605a37b4a40895f0dee85bd67d326ed19dd9089c6eb37d3bcba5e0fff0ea092d0f34c7ae541a03f8e1c5dedfb0;
        max_k2_cipher_lines[41] = 512'h016c1a543a9e642e6e34ea9246c952ff0f6b6d7bc5f9427aae51f95b295582f6bc24bde4d5ec8f868a7d7bf3bf697b33d60af3d47ac1ab00b6a3ca952a8df86f;
        max_k2_cipher_lines[42] = 512'hbcac6943de39b490c11b3ba13298a52b306f241f9ab2862010ccfc3e9c74e2fe9f8f88f02ff14851c80adf24030fd7ae6882419452cfbbf4f0c84a9f887e5248;
        max_k2_cipher_lines[43] = 512'h74aca0fee5a1ea73a9e9eaf3274d31ace02d62d94d6dc73ce3991ad4a65f5653ae7796db70680438d8413f5d001270cf4256b4155794545480b50c5d2a17317f;
        max_k2_cipher_lines[44] = 512'h2356092e22b85fae5aed164bab5aee0979347005c24a6bb0e3a35e8be029e5115fce5625307bc0ea4788e3295415ba676e9d328e6378d42d4c2767fb74ef6e0f;
        max_k2_cipher_lines[45] = 512'h9a31cb944d65eda07de9df9c665239f2791b43a11b08828840b3ff3b804272ba1350a5849d70750044611260d46d7d66bc09441de7a453d51823b4510d1fe978;
        max_k2_cipher_lines[46] = 512'h4c36c2332239255e0a8fb246a6a1829f20f1b28287b4363842645894cc10e9e3cfaa4a196157be36be3cc0e8f8aa5ae47bb720ef1eadf0b52dee66f6471ed772;
        max_k2_cipher_lines[47] = 512'h99fbdfc0ad7f7afa2b4a27213cb9394991e4ab03aaba7c185e6b15b412fc99118544b6abcd37d5a0e28edc54ca3fea4a8c3075bfe17bda8ad47f93a64b164b99;
        max_k2_cipher_lines[48] = 512'h7de641d0cc0503f66fc5190a9d7d37b147e866150e27b991a9946136d2e1b9a260222d245aa2a2c089f707aa232bc5059792ba7f49b77116eaaefb7fa9c41f06;
        max_k2_cipher_lines[49] = 512'h5aeb66e0d4bf73da761fcc2ad02286ca404cb55b954bf541f8b03fa3c4e2a3c38daf76e6cb7dc84d4396f7ce3f4d305750c233e60bcfc95aa60b05b50768a120;
        max_k2_cipher_lines[50] = 512'h7caf80b865f0343cb9aea15ce9109374ac80bf6892f4bd50039e094e5d202e7adb004263358fdfcab9b849b6cc00bbb1bb13f31565819f9ff27abb9dd147a8d5;
        max_k2_cipher_lines[51] = 512'he1095741feb3208a1eb811ff0af174005673cec8447c0e4cf2e3475afbf07765f40fac882cb0eb3c1aa01de03e50275a354ed1acf075ca06daa80562e091a6f8;
        max_k2_cipher_lines[52] = 512'h5d8f6c4f19980679c38f42f420371dd7dee381bb9fc04c9f0f8a716a32f3fccc2c5bd55e564834d40efaf15e14738d55c4de09251f3851aca697bbd3b34c3d3b;
        max_k2_cipher_lines[53] = 512'h30837f556a9e2867ca05cbd1bafaad9072574ff86f8e6de8deb1eb9a5d6f9baaab02600ca3f885ac12cd260a33efd6552120211dd010b70b8d28cd3bc79f83cc;
        max_k2_cipher_lines[54] = 512'hf7a18e173ff289504946b547871662c8585dc94dcb9ea40bd205cc76b4294d22becfd8ef0a748a344d08858625a5af0790e75b64a70cf0dec5ec304af6a25d1f;
        max_k2_cipher_lines[55] = 512'h7383fc2f6a2a6d0f3347ea1fc2de164458474496580af5309398210b67e81773c918d821ce50b9b29ef8b96d01cd0ca4b00b4e54f9e46d6d1d9198893fb0db07;
        max_k2_cipher_lines[56] = 512'hbc8aa3c8856da788da8b5b3b98d9b19faf54e5b6e5ba89879abe6986a838c4d5422eab8c8e65f4a1211ef8dd0ccb9ba5b36b4fb1886f8346d2a3c0f35a1f2469;
        max_k2_cipher_lines[57] = 512'he74579a64bbe8982f81dd8c4a1e304d1e9ff39e2ad2be34f8347b288c48633ec2edb746ac638af65edfb4dc69a46ef169b43e4e9ea188f4f9da4be7fb3e3dde5;
        max_k2_cipher_lines[58] = 512'h39aa47b22e65ce90a3468a05574954425171ced266aa97d7c3ac901694cf129fc2c9dbcf53383425ebd31f659a422bce578a8c9086e731231438c63529fe3bff;
        max_k2_cipher_lines[59] = 512'h20fb3562f61e974c4ed5a816474815139238c66e56a3fb7f06bded2c9f51a109abe3c3ed11d063e6825c896699dc78ffe89bb7edb1236a9733a800b317ba51b3;
        max_k2_cipher_lines[60] = 512'hc4e5bb8b1cb587e9e45e40ccfaa99b5574dc07ffa035752731ea285974da7608a6c9b632b99a14d48f0a8eea47bfe6a81bfd395701a2d1a73788ae86d55aec89;
        max_k2_cipher_lines[61] = 512'h4df8511f0976f6d44badca381e999148a0dfa112feaec6c5571fafd18f3702cfdfa12f34323b6cbeee02e2098f996bb497c89a15f150ec94b4a213ed06b80f3f;
        max_k2_cipher_lines[62] = 512'h3d9e2ba256d997f3deaf32d88eb3212d890f7e348431688e62772d13384f40ea0ea53b7bdc3926aa817d77dcb411c8660947ffe4ad70bbaf0a460543df66fd20;
        max_k2_cipher_lines[63] = 512'h0fc679ed5f2deedabab02c212aab39adc65cef28ca18501e109ad020cfbac36e0d4d676aee7cb754efe3f76abe547a0b598b9b692ebd1bc052e2f423e297a164;

        rst_n=0; keys_valid=1; k1_key=K1; k2_key=K2;
        session_valid=0; session_update=0; session_revoke=0;
        session_id=64'h1122334455667788; epoch=32'h01020304;
        direction=0; stream_id=16'h1234; initial_sequence=5;
        s_awvalid=0; s_awid=8'h5a; s_awaddr=RECORD_BASE; s_awlen=0;
        s_awsize=6; s_awburst=0; s_awprot=0; s_awqos=0; s_awcache=0;
        s_awlock=0; s_awregion=0; s_awuser=0;
        s_wvalid=0; s_wdata=0; s_wstrb=0; s_wlast=1; s_wuser=0;
        s_bready=1; m_awready=1; m_wready=1; allow_b_response=1;
        max_record_check_active=0; max_stall_enable=0; errors=0;
        scrub_request=0; scrub_epoch=0;
        repeat (5) @(posedge clk);
        @(negedge clk);
        dut.u_output_line_ram.mem[0] = {8{64'h1111_0000_0000_0000}};
        dut.u_output_line_ram.mem[MAX_OUTPUT_LINES-2] =
            {8{64'h6464_0000_0000_0000}};
        dut.u_output_line_ram.mem[MAX_OUTPUT_LINES-1] =
            {8{64'h6565_0000_0000_0000}};
        rst_n=1;
        pulse_session_update();

        check($sformatf("writer owns exactly %0d complete output cache lines",
                        MAX_OUTPUT_LINES),
              $bits(dut.u_output_line_ram.mem) == MAX_OUTPUT_LINES * 512);
        check_writer_ram_zero("reset full-depth scrub");

        send_record(0);
        repeat (5) @(posedge clk);
        check("valid record commits three single-beat writes",
              downstream_aw_count == 3 && downstream_w_count == 3);
        for (int i = 0; i < 18; i++)
            check($sformatf("stored K2 word %0d matches vector", i),
                  captured_record[i] == expected_record[i]);

        pulse_session_update();
        send_record(1);
        repeat (5) @(posedge clk);
        check("bad K1 tag adds no downstream write",
              downstream_aw_count == 3 && downstream_w_count == 3);

        // A line at any address other than base + line_index*64 must abort
        // the protected assembly instead of being spliced into the record.
        pulse_session_update();
        send_first_line(2'b00);
        send_second_line_at(2, 2'b10);
        repeat (5) @(posedge clk);
        check("discontinuous address adds no downstream write",
              downstream_aw_count == 3 && downstream_w_count == 3);
        check_writer_ram_zero("discontinuous-address rejection cleanup");

        // Revocation between independently acknowledged cache lines must
        // discard the partial record.  Fill the complete maximum ciphertext
        // extent but omit the tag so authentication never starts. The new
        // session must remain closed while all 64 occupied ciphertext chunks
        // are scrubbed.
        pulse_session_update();
        send_max_partial_record();
        @(negedge clk); session_revoke = 1;
        #1;
        check("revoke immediately withdraws AW readiness", !s_awready);
        check("revoke immediately withdraws crypto readiness",
              !crypto_session_ready);
        check("revoke presents no stale host response", !s_bvalid);
        check("revoke presents no stale downstream write",
              !m_awvalid && !m_wvalid);
        @(posedge clk); @(negedge clk); session_revoke = 0;
        check("maximum partial revoke adds no downstream write",
              downstream_aw_count == 3 && downstream_w_count == 3);

        begin
            int scrub_wait_cycles;
            scrub_wait_cycles = 0;
            while (dut.lifecycle_event_pending &&
                   scrub_wait_cycles < 2000) begin
                @(negedge clk);
                scrub_wait_cycles++;
            end
            if (dut.lifecycle_event_pending)
                $fatal(1, "maximum-record revoke retirement timeout");
            @(negedge clk); session_update = 1;
            @(posedge clk); @(negedge clk); session_update = 0;
            while (!crypto_session_ready && scrub_wait_cycles < 2000) begin
                @(negedge clk);
                scrub_wait_cycles++;
            end
            if (!crypto_session_ready)
                $fatal(1, "maximum-record scrub readiness timeout");
            check("maximum-record readiness waits for sequential scrub",
                  scrub_wait_cycles >= MAX_RECORD_BYTES / 64);
            check("maximum-record scrub finishes within bounded overhead",
                  scrub_wait_cycles < 1200);
        end
        check("session revoke discards partial record", !busy);
        check("session revoke leaves no downstream write",
              downstream_aw_count == 3 && downstream_w_count == 3);
        check_writer_ram_zero("maximum partial revoke cleanup");

        send_record(0);
        repeat (5) @(posedge clk);
        check("fresh session commits after partial-record revoke",
              downstream_aw_count == 6 && downstream_w_count == 6);

        // Accumulate a complete translated record in writer-owned storage and
        // expose its first downstream AW while AWREADY is stalled. Once VALID
        // is visible, a lifecycle update must preserve the AW and its payload,
        // finish that line's AW/W/B obligation, suppress later lines, then
        // scrub all occupied words before the replacement session is ready.
        pulse_session_update();
        send_first_line(2'b00);
        send_second_line_at(1, 2'b00);
        m_awready = 0;
        send_final_tag_without_waiting_for_b();
        begin
            int timeout;
            timeout = 0;
            while (!(m_awvalid && dut.output_word_count == 18) &&
                   timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!(m_awvalid && dut.output_word_count == 18))
                $fatal(1, "writer output-fill timeout");
        end
        check("stalled translated output has not committed",
              downstream_aw_count == 6 && downstream_w_count == 6);

        begin
            logic [92:0] stalled_aw_payload;
            int timeout;

            stalled_aw_payload = {
                m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                m_awuser
            };
            s_bready = 0;
            @(negedge clk); session_update = 1;
            #1;
            check("output-buffer update immediately withdraws readiness",
                  !crypto_session_ready && !s_awready);
            check("stalled downstream AW remains valid across lifecycle",
                  m_awvalid);
            check("stalled downstream AW payload is stable across lifecycle",
                  {m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                   m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                   m_awuser} == stalled_aw_payload);
            @(posedge clk); @(negedge clk); session_update = 0;
            repeat (3) begin
                check("stalled downstream AW remains valid until accepted",
                      m_awvalid);
                check("stalled downstream AW payload remains stable",
                      {m_awid, m_awaddr, m_awlen, m_awsize, m_awburst,
                       m_awprot, m_awqos, m_awcache, m_awlock, m_awregion,
                       m_awuser} == stalled_aw_payload);
                @(negedge clk);
            end

            m_awready = 1;
            timeout = 0;
            while (!s_bvalid && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_bvalid)
                $fatal(1, "stalled-AW lifecycle host response timeout");
            check("stalled-AW lifecycle returns host SLVERR",
                  s_bresp == 2'b10);
            check("stalled-AW lifecycle completes exactly one output line",
                  downstream_aw_count == 7 && downstream_w_count == 7);
            s_bready = 1;
            @(posedge clk);
            @(negedge clk);
        end
        begin
            int scrub_cycles;
            int timeout;
            scrub_cycles = 0;
            timeout = 0;
            while (!dut.writer_scrub_done && timeout < 2000) begin
                check("public readiness stays closed during writer scrub",
                      !crypto_session_ready);
                @(negedge clk);
                scrub_cycles++;
                timeout++;
            end
            if (!dut.writer_scrub_done)
                $fatal(1, "writer-owned output scrub timeout");
            check("writer scrub and read-data flush are bounded",
                  scrub_cycles >= 4 && scrub_cycles <= 6);
            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "post-output-scrub session readiness timeout");
        end
        check_writer_ram_zero("stalled-AW lifecycle cleanup");
        check("stalled-AW lifecycle emits no later output lines",
              downstream_aw_count == 7 && downstream_w_count == 7);

        send_record(0);
        repeat (5) @(posedge clk);
        check("fresh session commits after writer-owned scrub",
              downstream_aw_count == 10 && downstream_w_count == 10);
        for (int i = 0; i < 18; i++)
            check($sformatf("post-writer-scrub K2 word %0d matches", i),
                  captured_record[i] == expected_record[i]);

        // Once downstream AW has committed, lifecycle cancellation must keep
        // the matching W/B obligation alive, abort later lines, return host
        // SLVERR, and only then scrub/reopen the replacement session.
        pulse_session_update();
        send_first_line(2'b00);
        send_second_line_at(1, 2'b00);
        m_wready = 0;
        send_final_tag_without_waiting_for_b();
        begin
            int timeout;
            timeout = 0;
            while (!m_wvalid && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!m_wvalid)
                $fatal(1, "committed downstream W stall timeout");
        end
        check("committed cancel has exactly one downstream AW",
              downstream_aw_count == 11 && downstream_w_count == 10);
        @(negedge clk); session_update = 1;
        #1;
        check("committed lifecycle keeps required W valid", m_wvalid);
        check("committed lifecycle remains fail closed",
              !crypto_session_ready && !s_awready);
        @(posedge clk); @(negedge clk); session_update = 0;
        m_wready = 1;
        begin
            int timeout;
            timeout = 0;
            while (!s_bvalid && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_bvalid)
                $fatal(1, "committed lifecycle host response timeout");
        end
        check("committed lifecycle returns host SLVERR", s_bresp == 2'b10);
        begin
            int timeout;
            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "committed lifecycle scrub readiness timeout");
        end
        check_writer_ram_zero("committed lifecycle cleanup");
        check("committed lifecycle finishes only one downstream line",
              downstream_aw_count == 11 && downstream_w_count == 11);

        send_record(0);
        repeat (5) @(posedge clk);
        check("fresh session commits after committed-write scrub",
              downstream_aw_count == 14 && downstream_w_count == 14);
        for (int i = 0; i < 18; i++)
            check($sformatf("post-commit-scrub K2 word %0d matches", i),
                  captured_record[i] == expected_record[i]);

        // An accepted AW creates an upstream W/B obligation even if a
        // lifecycle update arrives before W. Drain the owed W, but never feed
        // it into the replacement translator session; return SLVERR and reopen
        // only after the old protocol/context obligation has retired.
        begin
            logic [511:0] first_line;
            int feed_before;
            int aw_before;
            int w_before;
            int timeout;

            first_line = '0;
            for (int lane = 0; lane < 8; lane++)
                first_line[lane*64 +: 64] = input_record[lane];

            pulse_session_update();
            feed_before = translator_feed_count;
            aw_before = downstream_aw_count;
            w_before = downstream_w_count;
            accept_aw_only(0);

            @(negedge clk);
            session_update = 1;
            #1;
            check("delayed-W update closes public session readiness",
                  !crypto_session_ready && !s_awready);
            check("delayed-W update retains owed W drain readiness", s_wready);
            @(posedge clk);
            @(negedge clk);
            session_update = 0;

            s_bready = 0;
            send_w_only(first_line, 64'hffff_ffff_ffff_ffff);
            timeout = 0;
            while (!s_bvalid && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_bvalid)
                $fatal(1, "delayed-W lifecycle response timeout");
            check("delayed-W lifecycle returns SLVERR", s_bresp == 2'b10);
            check("delayed-W lifecycle never feeds replacement translator",
                  translator_feed_count == feed_before);
            check("delayed-W lifecycle produces no downstream DDR traffic",
                  downstream_aw_count == aw_before &&
                  downstream_w_count == w_before);
            s_bready = 1;
            @(posedge clk);
            @(negedge clk);

            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "delayed-W lifecycle recovery timeout");
            check("delayed-W lifecycle discards old writer context",
                  !dut.record_active);
            check_writer_ram_zero("delayed-W lifecycle cleanup");

            aw_before = downstream_aw_count;
            w_before = downstream_w_count;
            send_record(0);
            repeat (5) @(posedge clk);
            check("fresh record commits after delayed-W lifecycle abort",
                  downstream_aw_count == aw_before + 3 &&
                  downstream_w_count == w_before + 3);
            for (int i = 0; i < 18; i++)
                check($sformatf("post-delayed-W K2 word %0d matches", i),
                      captured_record[i] == expected_record[i]);
        end

        // The intermediate B may be backpressured after its line has entered
        // the translator. Once BVALID is visible, a lifecycle update must keep
        // BID/BRESP/BUSER stable while aborting the partial record and prevent
        // its continuation under the replacement session.
        begin
            logic [10:0] stalled_b_payload;
            int feed_after_line;
            int aw_before;
            int w_before;
            int timeout;

            pulse_session_update();
            aw_before = downstream_aw_count;
            w_before = downstream_w_count;
            s_bready = 0;
            send_first_line(2'b00);
            feed_after_line = translator_feed_count;
            check("intermediate B is held before lifecycle update", s_bvalid);
            stalled_b_payload = {s_bid, s_bresp, s_buser};

            @(negedge clk);
            session_update = 1;
            #1;
            check("stalled-B update closes public session readiness",
                  !crypto_session_ready && !s_awready);
            @(posedge clk);
            @(negedge clk);
            session_update = 0;
            check("stalled intermediate B remains present", s_bvalid);
            check("stalled intermediate B payload remains stable",
                  {s_bid, s_bresp, s_buser} == stalled_b_payload);
            check("already-present intermediate B remains OKAY",
                  s_bresp == 2'b00);
            repeat (3) begin
                check("stalled intermediate B remains valid until accepted",
                      s_bvalid);
                check("stalled intermediate B payload stays stable",
                      {s_bid, s_bresp, s_buser} == stalled_b_payload);
                @(negedge clk);
            end
            check("stalled-B lifecycle adds no translator feed",
                  translator_feed_count == feed_after_line);
            check("stalled-B lifecycle produces no downstream DDR traffic",
                  downstream_aw_count == aw_before &&
                  downstream_w_count == w_before);

            s_bready = 1;
            @(posedge clk);
            @(negedge clk);
            timeout = 0;
            while (!crypto_session_ready && timeout < 2000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "stalled-B lifecycle recovery timeout");
            check("stalled-B lifecycle discards old writer context",
                  !dut.record_active);
            check_writer_ram_zero("stalled-B lifecycle cleanup");

            aw_before = downstream_aw_count;
            w_before = downstream_w_count;
            send_record(0);
            repeat (5) @(posedge clk);
            check("fresh record commits after stalled-B lifecycle abort",
                  downstream_aw_count == aw_before + 3 &&
                  downstream_w_count == w_before + 3);
            for (int i = 0; i < 18; i++)
                check($sformatf("post-stalled-B K2 word %0d matches", i),
                      captured_record[i] == expected_record[i]);
        end

        update_in_pre_aw_phase(WR_FETCH_LINE,
                               "update during output RAM fetch");
        update_in_pre_aw_phase(WR_HAVE_LINE,
                               "update with fetched output line held");

        // Delay the downstream B after AW and W have both been accepted. A
        // lifecycle event must retain that response obligation, emit no later
        // line, then return the final host response as SLVERR and scrub.
        begin
            int aw_base;
            int w_base;
            int timeout;
            pulse_session_update();
            aw_base = downstream_aw_count;
            w_base = downstream_w_count;
            send_first_line(2'b00);
            send_second_line_at(1, 2'b00);
            @(negedge clk);
            allow_b_response = 1'b0;
            s_bready = 1'b0;
            send_final_tag_without_waiting_for_b();
            timeout = 0;
            while (dut.state != WR_WAIT_B && timeout < 200000) begin
                @(negedge clk);
                timeout++;
            end
            if (dut.state != WR_WAIT_B)
                $fatal(1, "downstream B-stall lifecycle target timeout");
            check("B stall begins after one complete AW/W obligation",
                  downstream_aw_count == aw_base + 1 &&
                  downstream_w_count == w_base + 1);
            @(negedge clk);
            session_update = 1'b1;
            #1;
            check("B-stall lifecycle closes public readiness",
                  !crypto_session_ready && !s_awready);
            @(posedge clk);
            @(negedge clk);
            session_update = 1'b0;
            repeat (8) begin
                check("B-stall lifecycle retains downstream response wait",
                      dut.state == WR_WAIT_B && m_bready);
                check("B-stall lifecycle emits no later AW/W",
                      downstream_aw_count == aw_base + 1 &&
                      downstream_w_count == w_base + 1 &&
                      !m_awvalid && !m_wvalid);
                @(negedge clk);
            end
            allow_b_response = 1'b1;
            timeout = 0;
            while (!s_bvalid && timeout < 200000) begin
                @(negedge clk);
                timeout++;
            end
            if (!s_bvalid)
                $fatal(1, "B-stall lifecycle host response timeout");
            check("B-stall lifecycle returns host SLVERR",
                  s_bresp == 2'b10);
            s_bready = 1'b1;
            @(posedge clk);
            @(negedge clk);
            timeout = 0;
            while (!crypto_session_ready && timeout < 200000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "B-stall lifecycle scrub timeout");
            check_writer_ram_zero("B-stall lifecycle cancellation");
        end

        revoke_in_output_phase(REVOKE_AT_FETCH,
                               "session_revoke during output RAM fetch");
        revoke_in_output_phase(REVOKE_AT_HELD_LINE,
                               "session_revoke with fetched output line held");
        revoke_in_output_phase(REVOKE_AT_AW_STALL,
                               "session_revoke during downstream AW stall");
        revoke_in_output_phase(REVOKE_AT_W_STALL,
                               "session_revoke during downstream W stall");
        revoke_in_output_phase(REVOKE_AT_B_STALL,
                               "session_revoke during downstream B stall");

        idle_lifecycle_cleanup_and_clear_race();
        update_then_revoke_without_gap(
            0, "update immediately followed by session_revoke");
        update_then_revoke_without_gap(
            1, "update immediately followed by !session_valid");
        update_then_revoke_without_gap(
            2, "update immediately followed by !keys_valid");
        revoke_then_update_without_gap(
            0, "session_revoke immediately followed by update");
        revoke_then_update_without_gap(
            1, "!session_valid immediately followed by update");
        revoke_then_update_without_gap(
            2, "!keys_valid immediately followed by update");
        simultaneous_update_and_revoke();
        adjacent_revoke_causes_are_one_shot();
        held_lifecycle_with_output_cleanup(0,
            "32-cycle session_update with buffered output");
        held_lifecycle_with_output_cleanup(1,
            "32-cycle session_revoke with buffered output");
        held_lifecycle_with_output_cleanup(2,
            "32-cycle !session_valid with buffered output");
        held_lifecycle_with_output_cleanup(3,
            "32-cycle !keys_valid with buffered output");
        scrub_with_accepted_axi_obligations();

        // Fault-inject a translator contract violation by reducing the
        // declared output length after the valid input header was accepted.
        // The eleventh output word must be treated as an overrun: bounded
        // cleanup, no address wrap, and no downstream AW.
        begin
            int aw_base;
            int w_base;
            int timeout;
            pulse_session_update();
            aw_base = downstream_aw_count;
            w_base = downstream_w_count;
            send_first_line(2'b00);
            send_second_line_at(1, 2'b00);
            @(negedge clk);
            force dut.expected_words = 10'd10;
            s_bready = 1'b0;
            send_final_tag_without_waiting_for_b();
            timeout = 0;
            while (!s_bvalid && timeout < 2000) begin
                if ((timeout & 63) == 0)
                    check("malformed translator output count remains bounded",
                          dut.output_line_count <= 7'(MAX_OUTPUT_LINES) &&
                          dut.writer_scrub_limit <= 7'(MAX_OUTPUT_LINES));
                @(negedge clk);
                timeout++;
            end
            if (!s_bvalid)
                $fatal(1,
                    "translator overrun rejection timeout state=%0d words=%0d lines=%0d out_valid=%0b out_ready=%0b overrun=%0b",
                    dut.state, dut.output_word_count, dut.output_line_count,
                    dut.translator_out_valid, dut.translator_out_ready,
                    dut.translator_output_overrun);
            check("translator overrun returns host SLVERR",
                  s_bresp == 2'b10);
            check("translator overrun issues no downstream AW/W",
                  downstream_aw_count == aw_base &&
                  downstream_w_count == w_base && !m_awvalid && !m_wvalid);
            release dut.expected_words;
            s_bready = 1'b1;
            @(posedge clk);
            @(negedge clk);
            timeout = 0;
            while (!crypto_session_ready && timeout < 200000) begin
                @(negedge clk);
                timeout++;
            end
            if (!crypto_session_ready)
                $fatal(1, "translator overrun bounded scrub timeout");
            check_writer_ram_zero("translator overrun cancellation");
        end

        // The default-capacity run retains the 4096-byte/66-line boundary
        // proof. Smaller legal parameter runs exercise the same record and
        // lifecycle machinery without using this fixed 4096-byte KAT vector.
        if (MAX_RECORD_BYTES == 4096) begin
            int aw_base;
            int w_base;
            pulse_session_update();
            aw_base = downstream_aw_count;
            w_base = downstream_w_count;
            max_record_check_active = 1'b1;
            max_stall_enable = 1'b1;
            send_valid_max_record();
            wait (max_stall_done);
            max_stall_enable = 1'b0;
            max_record_check_active = 1'b0;
            repeat (5) @(posedge clk);
            check("4096-byte record emits exactly 66 downstream AW lines",
                  downstream_aw_count == aw_base + MAX_OUTPUT_LINES);
            check("4096-byte record emits exactly 66 downstream W lines",
                  downstream_w_count == w_base + MAX_OUTPUT_LINES);
            for (int line = 0; line < MAX_OUTPUT_LINES; line++) begin
                check($sformatf("captured maximum line %0d is bit-exact", line),
                      captured_output_lines[line] ===
                          expected_max_output_line(line));
                check($sformatf("captured maximum strobe %0d is exact", line),
                      captured_output_strobes[line] === (line == 65 ?
                          64'h0000_0000_0000_ffff :
                          64'hffff_ffff_ffff_ffff));
            end
            check_writer_ram_zero("maximum successful consume");
        end

        if (errors == 0) begin
            $display("ALL cache-line secure writer TESTS PASSED");
        end else begin
            $display("%0d cache-line secure writer TESTS FAILED", errors);
            $fatal(1, "cache-line secure writer regression failed");
        end
        $finish;
    end

    initial begin
        repeat (2000000) @(posedge clk);
        $fatal(1, "TIMEOUT");
    end

    initial begin
        max_stall_done = 1'b0;
        if (MAX_RECORD_BYTES == 4096) begin
            wait (max_stall_enable);
            stall_maximum_boundaries();
        end
        max_stall_done = 1'b1;
    end
endmodule
