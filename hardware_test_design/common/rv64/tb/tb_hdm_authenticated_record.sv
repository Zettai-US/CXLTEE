`timescale 1ns/1ps

module tb_hdm_authenticated_record;

    localparam logic [63:0] SESSION_ID = 64'h0123_4567_89ab_cdef;
    localparam logic [31:0] EPOCH      = 32'h0000_0007;
    localparam logic        DIRECTION  = 1'b0;
    localparam logic [15:0] STREAM_ID  = 16'h0042;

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
        .MAX_RECORD_BYTES(64)
    ) dut (.*);

    int errors = 0;
    int output_beats = 0;
    logic [63:0] captured_data [0:7];
    logic [7:0]  captured_keep [0:7];
    logic        captured_last [0:7];

    always_ff @(posedge clk) begin
        if (!rst_n) begin
            output_beats <= 0;
        end else if (out_valid && out_ready) begin
            captured_data[output_beats] <= out_data;
            captured_keep[output_beats] <= out_keep;
            captured_last[output_beats] <= out_last;
            output_beats <= output_beats + 1;
        end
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
        send_auth(1'b1);
        wait_cycles(2);
        check("accepted record respects downstream backpressure", output_beats == 0);
        check("authenticated record is eligible for release", record_accepted == 1'b0);
        out_ready = 1'b1;
        wait_cycles(4);
        check("valid record releases two beats", output_beats == 2);
        check("valid record preserves first data", captured_data[0] == 64'h1111_2222_3333_4444);
        check("valid record preserves second data", captured_data[1] == 64'haaaa_bbbb_cccc_dddd);
        check("valid record marks final beat", !captured_last[0] && captured_last[1]);
        check("valid record advances sequence", expected_sequence == 64'd1);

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
        wait_cycles(3);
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
