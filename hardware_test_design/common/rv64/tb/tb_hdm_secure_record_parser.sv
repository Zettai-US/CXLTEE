`timescale 1ns/1ps

module tb_hdm_secure_record_parser;

    localparam logic [31:0] MAGIC = 32'h4358_4c54;
    localparam logic [63:0] SESSION_ID = 64'h1122_3344_5566_7788;
    localparam logic [31:0] EPOCH = 32'h0000_0009;
    localparam logic [15:0] STREAM_ID = 16'h002a;
    localparam logic [63:0] SEQUENCE = 64'h0000_0000_0000_0005;
    localparam logic [95:0] NONCE = {EPOCH, SEQUENCE};

    logic clk = 1'b0;
    always #2 clk = ~clk;

    logic rst_n = 1'b0;
    logic zeroize = 1'b0;
    logic clear_error;

    logic        in_valid;
    logic        in_ready;
    logic [63:0] in_data;

    logic         record_valid;
    logic         record_ready;
    logic [63:0]  record_session_id;
    logic [31:0]  record_epoch;
    logic         record_direction;
    logic [15:0]  record_stream_id;
    logic [63:0]  record_sequence;
    logic [15:0]  record_length;
    logic [95:0]  record_nonce;
    logic [511:0] record_aad;

    logic        cipher_valid;
    logic        cipher_ready;
    logic [63:0] cipher_data;
    logic        cipher_last;

    logic         tag_valid;
    logic         tag_ready;
    logic [127:0] tag;

    logic       fatal_error;
    logic [7:0] error_status;

    hdm_secure_record_parser #(
        .MAX_PAYLOAD_BYTES(64)
    ) dut (.*);

    int errors = 0;
    int cipher_beats = 0;
    logic [63:0] captured_cipher [0:7];
    logic        captured_last [0:7];

    always_ff @(posedge clk) begin
        if (!rst_n) begin
            cipher_beats <= 0;
        end else if (cipher_valid && cipher_ready) begin
            captured_cipher[cipher_beats] <= cipher_data;
            captured_last[cipher_beats] <= cipher_last;
            cipher_beats <= cipher_beats + 1;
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

    task automatic send_word(input logic [63:0] word);
        @(negedge clk);
        in_valid = 1'b1;
        in_data = word;
        while (!in_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        in_valid = 1'b0;
    endtask

    task automatic send_header(
        input logic [31:0] magic,
        input logic [31:0] payload_length
    );
        send_word({16'h0000, 8'd8, 8'd1, magic});
        send_word(SESSION_ID);
        send_word({15'h0000, STREAM_ID, 1'b0, EPOCH});
        send_word(SEQUENCE);
        send_word({32'h0000_0000, payload_length});
        send_word(NONCE[63:0]);
        send_word({32'h0000_0000, NONCE[95:64]});
        send_word(64'h0000_0000_0000_0000);
    endtask

    task automatic pulse_clear_error;
        @(negedge clk);
        clear_error = 1'b1;
        @(posedge clk);
        @(negedge clk);
        clear_error = 1'b0;
    endtask

    initial begin
        clear_error = 1'b0;
        in_valid = 1'b0;
        in_data = 64'h0;
        record_ready = 1'b0;
        cipher_ready = 1'b0;
        tag_ready = 1'b0;

        wait_cycles(5);
        rst_n = 1'b1;
        wait_cycles(3);

        // Valid v1 record: 64-byte header, 64-byte ciphertext, 16-byte tag.
        send_header(MAGIC, 32'd64);
        wait_cycles(2);
        check("metadata held while consumer stalled", record_valid == 1'b1);
        check("session id parsed", record_session_id == SESSION_ID);
        check("epoch parsed", record_epoch == EPOCH);
        check("direction parsed", record_direction == 1'b0);
        check("stream id parsed", record_stream_id == STREAM_ID);
        check("sequence parsed", record_sequence == SEQUENCE);
        check("length parsed", record_length == 16'd64);
        check("nonce parsed", record_nonce == NONCE);
        check("AAD preserves first header word",
              record_aad[63:0] == {16'h0000, 8'd8, 8'd1, MAGIC});
        check("AAD preserves final header word", record_aad[511:448] == 64'h0);
        check("input blocked until metadata accepted", in_ready == 1'b0);

        @(negedge clk);
        record_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        record_ready = 1'b0;

        // Ciphertext must follow downstream backpressure and identify its end.
        @(negedge clk);
        in_valid = 1'b1;
        in_data = 64'haaaa_bbbb_cccc_dddd;
        wait_cycles(2);
        check("cipher backpressure reaches ingress", in_ready == 1'b0);
        check("stalled ciphertext is presented", cipher_valid == 1'b1);
        check("first ciphertext beat is not last", cipher_last == 1'b0);
        @(negedge clk);
        cipher_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        in_valid = 1'b0;

        for (int i = 1; i < 8; i++)
            send_word(64'h1111_2222_3333_4400 | 64'(i));
        wait_cycles(1);
        check("eight ciphertext beats transferred", cipher_beats == 8);
        check("ciphertext data preserved",
              captured_cipher[0] == 64'haaaa_bbbb_cccc_dddd &&
              captured_cipher[7] == 64'h1111_2222_3333_4407);
        check("ciphertext last framing preserved",
              !captured_last[0] && captured_last[7]);

        // Tag is assembled little-word first and held until accepted.
        tag_ready = 1'b0;
        send_word(64'h0123_4567_89ab_cdef);
        send_word(64'hfedc_ba98_7654_3210);
        wait_cycles(2);
        check("tag held while consumer stalled", tag_valid == 1'b1);
        check("tag words assembled", tag == 128'hfedc_ba98_7654_3210_0123_4567_89ab_cdef);
        check("new record blocked until tag accepted", in_ready == 1'b0);
        @(negedge clk);
        tag_ready = 1'b1;
        @(posedge clk);
        @(negedge clk);
        tag_ready = 1'b0;
        wait_cycles(1);
        check("parser returns to header state", in_ready == 1'b1);

        // Invalid magic fails closed instead of scanning attacker data.
        send_header(32'hdead_beef, 32'd64);
        wait_cycles(2);
        check("bad magic sets fatal error", fatal_error == 1'b1);
        check("bad magic sets header error", error_status[0] == 1'b1);
        check("fatal parser accepts no more input", in_ready == 1'b0);
        check("bad header emits no metadata", record_valid == 1'b0);
        pulse_clear_error();
        wait_cycles(1);
        check("explicit clear rearms parser", !fatal_error && in_ready);

        // Payload must be nonzero, bounded, and 64-byte aligned in v1.
        send_header(MAGIC, 32'd16);
        wait_cycles(2);
        check("misaligned length fails closed", fatal_error == 1'b1);
        check("misaligned length sets length error", error_status[1] == 1'b1);
        check("invalid length emits no additional ciphertext", cipher_beats == 8);

        if (errors == 0)
            $display("ALL hdm_secure_record_parser TESTS PASSED");
        else
            $display("%0d hdm_secure_record_parser TESTS FAILED", errors);
        $finish;
    end

    initial begin
        #100000;
        $display("TIMEOUT");
        $finish;
    end

endmodule
