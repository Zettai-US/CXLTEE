`timescale 1ns/1ps

module tb_hdm_authenticated_record;

    localparam logic [63:0] SESSION_ID = 64'h0123_4567_89ab_cdef;
    localparam logic [31:0] EPOCH      = 32'h0000_0007;
    localparam logic        DIRECTION  = 1'b0;
    localparam logic [15:0] STREAM_ID  = 16'h0042;
    localparam int          MAX_RECORD_BEATS = 512;

    logic clk = 1'b0;
    always #2 clk = ~clk;

    logic rst_n = 1'b0;
    logic zeroize = 1'b0;
    logic zeroize_done;

    logic        session_valid;
    logic        session_ready;
    logic [63:0] session_id_in;
    logic [31:0] epoch_in;
    logic        direction_in;
    logic [15:0] stream_id_in;
    logic [63:0] initial_sequence_in;

    logic        record_valid;
    logic        record_ready;
    logic [63:0] record_session_id;
    logic [31:0] record_epoch;
    logic        record_direction;
    logic [15:0] record_stream_id;
    logic [63:0] record_sequence;
    logic [15:0] record_length;
    logic [95:0] record_nonce;

    logic        data_valid;
    logic        data_ready;
    logic [63:0] data;
    logic [7:0]  data_keep;
    logic        data_last;

    logic        auth_valid;
    logic        auth_ready;
    logic        auth_pass;

    logic        out_valid;
    logic        out_ready;
    logic [63:0] out_data;
    logic [7:0]  out_keep;
    logic        out_last;

    logic        clear_errors;
    logic        record_accepted;
    logic        record_rejected;
    logic [7:0]  error_status;
    logic [63:0] expected_sequence;

    hdm_authenticated_record #(
        .MAX_RECORD_BYTES(4096)
    ) dut (.*);

    int errors = 0;
    int output_beats = 0;
    int accepted_pulses = 0;
    int rejected_pulses = 0;
    int normal_accepts_before;
    int normal_accepts_after_auth;
    int malformed_accepts_before;
    int malformed_rejects_before;
    int malformed_output_before;
    int maximum_output_base;
    logic [63:0] captured_data [0:4095];
    logic [7:0]  captured_keep [0:4095];
    logic        captured_last [0:4095];

    always_ff @(posedge clk) begin
        if (!rst_n) begin
            output_beats <= 0;
            accepted_pulses <= 0;
            rejected_pulses <= 0;
        end else if (out_valid && out_ready) begin
            captured_data[output_beats] <= out_data;
            captured_keep[output_beats] <= out_keep;
            captured_last[output_beats] <= out_last;
            output_beats <= output_beats + 1;
        end
        if (rst_n && record_accepted)
            accepted_pulses <= accepted_pulses + 1;
        if (rst_n && record_rejected)
            rejected_pulses <= rejected_pulses + 1;
    end

    task automatic check(input string name, input logic condition);
        if (!condition) begin
            $display("FAIL: %s", name);
            errors++;
        end else begin
            $display("PASS: %s", name);
        end
    endtask

    task automatic wait_cycles(input int count);
        repeat (count) @(posedge clk);
    endtask

    task automatic wait_for_output_count(
        input int target_count,
        input int timeout_cycles
    );
        int cycle_count;
        begin
            cycle_count = 0;
            while (output_beats < target_count &&
                   cycle_count < timeout_cycles) begin
                @(posedge clk);
                #1;
                cycle_count++;
            end
        end
    endtask

    task automatic configure_session(input logic [63:0] initial_sequence);
        @(negedge clk);
        session_valid       = 1'b1;
        session_id_in       = SESSION_ID;
        epoch_in            = EPOCH;
        direction_in        = DIRECTION;
        stream_id_in        = STREAM_ID;
        initial_sequence_in = initial_sequence;
        do @(posedge clk); while (!session_ready);
        @(negedge clk);
        session_valid = 1'b0;
    endtask

    task automatic begin_record(
        input logic [63:0] seq,
        input logic [15:0] length,
        input logic [95:0] nonce
    );
        @(negedge clk);
        record_valid      = 1'b1;
        record_session_id = SESSION_ID;
        record_epoch      = EPOCH;
        record_direction  = DIRECTION;
        record_stream_id  = STREAM_ID;
        record_sequence   = seq;
        record_length     = length;
        record_nonce      = nonce;
        do @(posedge clk); while (!record_ready);
        @(negedge clk);
        record_valid = 1'b0;
    endtask

    task automatic send_beat(
        input logic [63:0] beat_data,
        input logic [7:0]  beat_keep,
        input logic        beat_last
    );
        @(negedge clk);
        data_valid = 1'b1;
        data       = beat_data;
        data_keep  = beat_keep;
        data_last  = beat_last;
        do @(posedge clk); while (!data_ready);
        @(negedge clk);
        data_valid = 1'b0;
        data_last  = 1'b0;
    endtask

    task automatic send_auth(input logic verdict);
        @(negedge clk);
        auth_valid = 1'b1;
        auth_pass  = verdict;
        do @(posedge clk); while (!auth_ready);
        @(negedge clk);
        auth_valid = 1'b0;
    endtask

    task automatic clear_sticky_errors;
        @(negedge clk);
        clear_errors = 1'b1;
        @(posedge clk);
        @(negedge clk);
        clear_errors = 1'b0;
    endtask

    function automatic logic [63:0] max_record_word(input int word_index);
        max_record_word = 64'hcafe_5a5a_0000_0000 ^ 64'(word_index);
    endfunction

    task automatic check_max_output_word(
        input int word_index,
        input string label_text
    );
        logic expected_last;
        begin
            expected_last = word_index == MAX_RECORD_BEATS - 1;
            if (!out_valid || out_data != max_record_word(word_index) ||
                out_keep != 8'hff || out_last != expected_last) begin
                $display("FAIL: %s word %0d valid=%0b data=%016x keep=%02x last=%0b",
                         label_text, word_index, out_valid, out_data, out_keep,
                         out_last);
                errors++;
            end
        end
    endtask

    task automatic capture_max_record(input logic [63:0] seq);
        int word_index;
        begin
            begin_record(seq, 16'd4096, {EPOCH, seq});
            for (word_index = 0; word_index < MAX_RECORD_BEATS;
                 word_index++) begin
                send_beat(max_record_word(word_index), 8'hff,
                          word_index == MAX_RECORD_BEATS - 1);
            end
        end
    endtask

    task automatic release_max_record(
        input bit exercise_stalls,
        input string label_text
    );
        int word_index;
        int stall_cycle;
        bit stall_word;
        begin
            for (word_index = 0; word_index < MAX_RECORD_BEATS;
                 word_index++) begin
                while (!out_valid)
                    @(negedge clk);
                stall_word = exercise_stalls &&
                             (word_index == 0 || word_index == 255 ||
                              word_index == 511);
                if (stall_word) begin
                    out_ready = 1'b0;
                    for (stall_cycle = 0; stall_cycle < 8;
                         stall_cycle++) begin
                        @(posedge clk);
                        #1;
                        check_max_output_word(word_index, label_text);
                    end
                end
                @(negedge clk);
                check_max_output_word(word_index, label_text);
                out_ready = 1'b1;
                @(posedge clk);
                #1;
                if (word_index == 0 || word_index == 254 ||
                    word_index == 510) begin
                    if (out_valid) begin
                        $display("FAIL: %s word %0d bypassed synchronous prefetch",
                                 label_text, word_index + 1);
                        errors++;
                    end
                end
                @(negedge clk);
                out_ready = 1'b0;
            end
        end
    endtask

    task automatic zeroize_at_max_prefetch(
        input int target_word,
        input logic [63:0] seq
    );
        int word_index;
        int scrub_cycle;
        int scrub_writes;
        int completion_edges;
        int output_before_zeroize;
        int accepts_before_zeroize;
        int fresh_output_base;
        string label_text;
        logic saw_scrub;
        logic saw_done_low;
        logic previous_done;
        logic [15:0] previous_scrub_index;
        begin
            label_text = $sformatf("zeroize prefetch word %0d", target_word);
            configure_session(seq);
            out_ready = 1'b0;
            capture_max_record(seq);
            send_auth(1'b1);

            // For word zero, send_auth returns during the first prefetch.
            // For later targets, stop immediately after accepting the prior
            // word, when the public output is suppressed for the next read.
            for (word_index = 0; word_index < target_word; word_index++) begin
                while (!out_valid)
                    @(negedge clk);
                check_max_output_word(word_index, label_text);
                out_ready = 1'b1;
                @(posedge clk);
                #1;
                @(negedge clk);
                out_ready = 1'b0;
            end

            output_before_zeroize = output_beats;
            // Include an auth-time pulse already visible in this half-cycle;
            // the clocked monitor accounts for it at the following edge.
            accepts_before_zeroize = accepted_pulses + int'(record_accepted);
            check($sformatf("%s samples the requested RAM prefetch",
                            label_text),
                  dut.record_ram_rd_en &&
                  dut.release_index == 16'(target_word));
            zeroize = 1'b1;
            #1;
            check($sformatf("%s suppresses output immediately", label_text),
                  !out_valid);

            // The auth-time acceptance pulse may already have armed the K2
            // engine. Once zeroize is visible it must never be repeated.
            @(posedge clk);
            #1;
            check($sformatf("%s does not acknowledge early", label_text),
                  !zeroize_done);
            scrub_cycle = 0;
            scrub_writes = 0;
            completion_edges = 0;
            saw_scrub = 1'b0;
            saw_done_low = !zeroize_done;
            previous_done = zeroize_done;
            previous_scrub_index = '0;
            while (!zeroize_done &&
                   scrub_cycle < MAX_RECORD_BEATS + 4) begin
                if (dut.zeroize_active) begin
                    if (saw_scrub)
                        check($sformatf("%s scrub index advances monotonically",
                                        label_text),
                              dut.scrub_index ==
                                  previous_scrub_index + 16'd1);
                    else
                        check($sformatf("%s scrub starts at index zero",
                                        label_text),
                              dut.scrub_index == 16'h0);
                    previous_scrub_index = dut.scrub_index;
                    saw_scrub = 1'b1;
                end
                if (dut.record_ram_wr_en)
                    scrub_writes++;
                @(posedge clk);
                #1;
                if (!zeroize_done)
                    saw_done_low = 1'b1;
                if (saw_done_low && !previous_done && zeroize_done)
                    completion_edges++;
                previous_done = zeroize_done;
                if (out_valid) begin
                    $display("FAIL: %s exposed output during scrub cycle %0d",
                             label_text, scrub_cycle + 1);
                    errors++;
                end
                scrub_cycle++;
            end
            check($sformatf("%s scrubs full occupied high-water count",
                            label_text),
                  zeroize_done && scrub_writes == MAX_RECORD_BEATS);
            check($sformatf("%s acknowledges zeroize exactly once",
                            label_text),
                  completion_edges == 1);
            check($sformatf("%s emits no aborted output after zeroize",
                            label_text),
                  output_beats == output_before_zeroize);
            check($sformatf("%s emits no acceptance pulse after zeroize",
                            label_text),
                  accepted_pulses == accepts_before_zeroize);
            check($sformatf("%s erases RAM words 0, 255, and 511",
                            label_text),
                  dut.u_record_word_ram.mem[0] == 72'h0 &&
                  dut.u_record_word_ram.mem[255] == 72'h0 &&
                  dut.u_record_word_ram.mem[511] == 72'h0);

            // A level is one lifecycle request, not a periodic scrub trigger.
            // Keep it asserted well after completion and require the scrub
            // index and acknowledgement to remain stable.
            repeat (32) begin
                @(posedge clk);
                #1;
                check($sformatf("%s held level does not restart scrub",
                                label_text),
                      zeroize_done && !dut.zeroize_active &&
                      dut.scrub_index == 16'h0 && !dut.record_ram_wr_en);
                check($sformatf("%s held level keeps one acknowledgement",
                                label_text),
                      completion_edges == 1);
                check($sformatf("%s held level emits no stale result",
                                label_text),
                      !out_valid && !record_accepted && !record_rejected);
            end

            @(negedge clk);
            zeroize = 1'b0;
            configure_session(seq);
            fresh_output_base = output_beats;
            capture_max_record(seq);
            out_ready = 1'b0;
            send_auth(1'b1);
            check($sformatf("%s fresh record waits for synchronous prefetch",
                            label_text),
                  !out_valid);
            release_max_record(1'b0,
                               $sformatf("%s fresh session", label_text));
            wait_cycles(2);
            check($sformatf("%s fresh session releases all 512 words",
                            label_text),
                  output_beats == fresh_output_base + MAX_RECORD_BEATS);
            check($sformatf("%s fresh session advances sequence exactly once",
                            label_text),
                  expected_sequence == seq + 64'd1);
        end
    endtask

    initial begin
        session_valid       = 1'b0;
        session_id_in       = '0;
        epoch_in            = '0;
        direction_in        = 1'b0;
        stream_id_in        = '0;
        initial_sequence_in = '0;
        record_valid        = 1'b0;
        record_session_id   = '0;
        record_epoch        = '0;
        record_direction    = 1'b0;
        record_stream_id    = '0;
        record_sequence     = '0;
        record_length       = '0;
        record_nonce        = '0;
        data_valid          = 1'b0;
        data                = '0;
        data_keep           = '0;
        data_last           = 1'b0;
        auth_valid          = 1'b0;
        auth_pass           = 1'b0;
        out_ready           = 1'b1;
        clear_errors        = 1'b0;

        wait_cycles(5);
        rst_n = 1'b1;
        wait_cycles(3);
        configure_session(64'd0);
        check("session initializes expected sequence", expected_sequence == 64'd0);

        // A valid two-beat record must remain invisible until auth passes.
        begin_record(64'd0, 16'd16, {EPOCH, 64'd0});
        send_beat(64'h1111_2222_3333_4444, 8'hff, 1'b0);
        send_beat(64'haaaa_bbbb_cccc_dddd, 8'hff, 1'b1);
        wait_cycles(3);
        check("valid record releases nothing before auth", output_beats == 0);

        out_ready = 1'b0;
        normal_accepts_before = accepted_pulses;
        send_auth(1'b1);
        @(posedge clk);
        #1;
        check("valid record emits exactly one auth-time acceptance pulse",
              accepted_pulses == normal_accepts_before + 1);
        normal_accepts_after_auth = accepted_pulses;
        wait_cycles(1);
        check("accepted record respects downstream backpressure", output_beats == 0);
        check("valid record does not repeat acceptance during prefetch",
              accepted_pulses == normal_accepts_after_auth);
        out_ready = 1'b1;
        wait_for_output_count(2, 20);
        check("valid record releases two beats", output_beats == 2);
        check("valid record preserves first data", captured_data[0] == 64'h1111_2222_3333_4444);
        check("valid record preserves second data", captured_data[1] == 64'haaaa_bbbb_cccc_dddd);
        check("valid record marks final beat", !captured_last[0] && captured_last[1]);
        check("valid record advances sequence", expected_sequence == 64'd1);
        check("valid record does not repeat acceptance during release",
              accepted_pulses == normal_accepts_after_auth);

        // A bad tag must release no data and must not consume the sequence.
        begin_record(64'd1, 16'd8, {EPOCH, 64'd1});
        send_beat(64'hdead_beef_cafe_f00d, 8'hff, 1'b1);
        send_auth(1'b0);
        wait_cycles(4);
        check("bad tag releases zero beats", output_beats == 2);
        check("bad tag sets authentication error", error_status[0] == 1'b1);
        check("bad tag does not advance sequence", expected_sequence == 64'd1);
        clear_sticky_errors();

        // The same sequence can be retried only with the deterministic nonce.
        begin_record(64'd1, 16'd8, {EPOCH, 64'd99});
        send_beat(64'h0123_4567_89ab_cdef, 8'hff, 1'b1);
        send_auth(1'b1);
        wait_cycles(3);
        check("wrong nonce releases zero beats", output_beats == 2);
        check("wrong nonce sets nonce error", error_status[4] == 1'b1);
        check("wrong nonce does not advance sequence", expected_sequence == 64'd1);
        clear_sticky_errors();

        // Length/keep disagreement is a protocol error and releases nothing.
        begin_record(64'd1, 16'd5, {EPOCH, 64'd1});
        send_beat(64'hffff_eeee_dddd_cccc, 8'hff, 1'b1);
        send_auth(1'b1);
        wait_cycles(3);
        check("invalid final keep releases zero beats", output_beats == 2);
        check("invalid final keep sets length error", error_status[2] == 1'b1);
        check("invalid final keep does not advance sequence", expected_sequence == 64'd1);
        clear_sticky_errors();

        // Retry sequence 1 correctly, then prove replayed sequence 0 is rejected.
        begin_record(64'd1, 16'd5, {EPOCH, 64'd1});
        send_beat(64'h0000_00ee_ddcc_bbaa, 8'h1f, 1'b1);
        send_auth(1'b1);
        wait_for_output_count(3, 10);
        check("partial final beat releases once", output_beats == 3);
        check("partial final keep preserved", captured_keep[2] == 8'h1f);
        check("second valid record advances sequence", expected_sequence == 64'd2);

        begin_record(64'd0, 16'd8, {EPOCH, 64'd0});
        send_beat(64'h9999_8888_7777_6666, 8'hff, 1'b1);
        send_auth(1'b1);
        wait_cycles(3);
        check("replay releases zero beats", output_beats == 3);
        check("replay sets sequence error", error_status[1] == 1'b1);
        check("replay leaves sequence unchanged", expected_sequence == 64'd2);

        // Invalid metadata is drained through the terminating delimiter and
        // authentication verdict before the next record boundary is opened.
        clear_sticky_errors();
        malformed_accepts_before = accepted_pulses;
        malformed_rejects_before = rejected_pulses;
        malformed_output_before = output_beats;
        begin_record(64'd2, 16'd0, {EPOCH, 64'd2});
        send_beat(64'hbad0_0000_0000_0000, 8'hff, 1'b1);
        send_auth(1'b0);
        wait_cycles(2);
        check("zero-length metadata is rejected exactly once",
              rejected_pulses == malformed_rejects_before + 1);
        check("zero-length metadata sets length error",
              error_status[2] == 1'b1);
        check("zero-length metadata releases no output",
              output_beats == malformed_output_before);
        check("zero-length metadata emits no acceptance pulse",
              accepted_pulses == malformed_accepts_before);
        check("zero-length metadata does not advance sequence",
              expected_sequence == 64'd2);

        clear_sticky_errors();
        begin_record(64'd2, 16'd8, {EPOCH, 64'd2});
        send_beat(64'h2200_0000_0000_0002, 8'hff, 1'b1);
        send_auth(1'b1);
        wait_for_output_count(malformed_output_before + 1, 10);
        check("record after zero-length drain releases correct data",
              captured_data[malformed_output_before] ==
              64'h2200_0000_0000_0002);
        check("record after zero-length drain advances sequence",
              expected_sequence == 64'd3);
        check("record after zero-length drain is accepted exactly once",
              accepted_pulses == malformed_accepts_before + 1);

        // A maximum-sized record proves the 512-entry addressing boundary.
        // The public output must expose a real synchronous-prefetch bubble,
        // then remain bit-exact and stable through long backpressure at the
        // first, middle-boundary, and final words.
        clear_sticky_errors();
        configure_session(64'd100);
        maximum_output_base = output_beats;
        out_ready = 1'b0;
        capture_max_record(64'd100);
        send_auth(1'b1);
        check("maximum record has no asynchronous first-word release",
              !out_valid);
        @(posedge clk);
        #1;
        check("maximum record waits for synchronous RAM result", !out_valid);
        release_max_record(1'b1, "maximum record backpressure");
        wait_cycles(2);
        check("maximum record releases exactly 512 words",
              output_beats == maximum_output_base + MAX_RECORD_BEATS);
        check("maximum record marks only word 511 last",
              !captured_last[maximum_output_base] &&
              !captured_last[maximum_output_base + 255] &&
              captured_last[maximum_output_base + 511]);
        check("maximum record advances sequence", expected_sequence == 64'd101);

        // Abort each synchronous-prefetch boundary, demand the full 512-word
        // high-water scrub, and then reuse the gate with the identical record.
        zeroize_at_max_prefetch(0,   64'd200);
        zeroize_at_max_prefetch(255, 64'd300);
        zeroize_at_max_prefetch(511, 64'd400);

        if (errors == 0) begin
            $display("ALL hdm_authenticated_record TESTS PASSED");
        end else begin
            $display("%0d hdm_authenticated_record TESTS FAILED", errors);
            $fatal(1, "hdm_authenticated_record regression failed");
        end
        $finish;
    end

    initial begin
        #100000;
        $fatal(1, "TIMEOUT");
    end

endmodule
