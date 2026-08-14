`timescale 1ns/1ps

// Integration test for the untrusted CXL.mem record boundary.  The vector was
// generated independently with Python cryptography AESGCM using the exact v1
// header/AAD mapping documented by hdm_secure_record_parser.
module tb_hdm_authenticated_decrypt;

    localparam logic [255:0] K1 =
        256'h37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f;

    logic clk = 1'b0;
    always #2 clk = ~clk;

    logic rst_n;
    logic zeroize;
    logic zeroize_done;
    logic clear_error;
    logic keys_valid;
    logic [255:0] k1_key;
    logic session_valid;
    logic session_ready;
    logic [63:0] session_id;
    logic [31:0] epoch;
    logic direction;
    logic [15:0] stream_id;
    logic [63:0] initial_sequence;
    logic in_valid;
    logic in_ready;
    logic [63:0] in_data;
    logic out_valid;
    logic out_ready;
    logic [63:0] out_data;
    logic out_last;
    logic record_accepted;
    logic record_rejected;
    logic [511:0] verified_record_aad;
    logic [95:0] verified_record_nonce;
    logic [15:0] verified_record_length;
    logic fatal_error;
    logic [15:0] error_status;

    hdm_authenticated_decrypt dut (.*);

    logic [63:0] header [0:7];
    logic [63:0] ciphertext [0:7];
    logic [63:0] plaintext [0:7];
    logic [63:0] received [0:7];
    int received_count;
    int accepted_count;
    int rejected_count;
    int errors;

    always_ff @(posedge clk) begin
        if (!rst_n) begin
            received_count <= 0;
            accepted_count <= 0;
            rejected_count <= 0;
        end else begin
            if (out_valid && out_ready) begin
                if (received_count < 8)
                    received[received_count] <= out_data;
                received_count <= received_count + 1;
            end
            if (record_accepted)
                accepted_count <= accepted_count + 1;
            if (record_rejected)
                rejected_count <= rejected_count + 1;
        end
    end

    task automatic check(input string name, input logic condition);
        if (condition)
            $display("PASS: %s", name);
        else begin
            $display("FAIL: %s", name);
            errors++;
        end
    endtask

    task automatic send_word(input logic [63:0] word);
        @(negedge clk);
        in_data = word;
        in_valid = 1'b1;
        while (!in_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        in_valid = 1'b0;
    endtask

    task automatic configure;
        while (!session_ready) @(negedge clk);
        session_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        session_valid = 1'b0;
    endtask

    task automatic send_record(input logic corrupt_tag);
        for (int i = 0; i < 8; i++)
            send_word(header[i]);
        for (int i = 0; i < 8; i++)
            send_word(ciphertext[i]);
        send_word(64'h18a6fd6f47530a68 ^ {63'h0, corrupt_tag});
        send_word(64'hf0ee51f83b7bd1c1);
    endtask

    task automatic reset_and_configure;
        rst_n = 1'b0;
        repeat (5) @(posedge clk);
        rst_n = 1'b1;
        repeat (2) @(posedge clk);
        configure();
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

        ciphertext[0] = 64'hfde7ec841fab6ca5;
        ciphertext[1] = 64'hc97d54707cd3614a;
        ciphertext[2] = 64'h563cdfe278defe2b;
        ciphertext[3] = 64'h92b7f0fb006ef254;
        ciphertext[4] = 64'hdda69515c9fd568a;
        ciphertext[5] = 64'h2cb511f593d68247;
        ciphertext[6] = 64'h6c0b14b01049605f;
        ciphertext[7] = 64'h22504bf4ed4626c7;

        plaintext[0] = 64'h0706050403020100;
        plaintext[1] = 64'h0f0e0d0c0b0a0908;
        plaintext[2] = 64'h1716151413121110;
        plaintext[3] = 64'h1f1e1d1c1b1a1918;
        plaintext[4] = 64'h2726252423222120;
        plaintext[5] = 64'h2f2e2d2c2b2a2928;
        plaintext[6] = 64'h3736353433323130;
        plaintext[7] = 64'h3f3e3d3c3b3a3938;

        rst_n = 1'b0;
        zeroize = 1'b0;
        clear_error = 1'b0;
        keys_valid = 1'b1;
        k1_key = K1;
        session_valid = 1'b0;
        session_id = 64'h1122334455667788;
        epoch = 32'h01020304;
        direction = 1'b0;
        stream_id = 16'h1234;
        initial_sequence = 64'd5;
        in_valid = 1'b0;
        in_data = 64'h0;
        out_ready = 1'b1;
        received_count = 0;
        accepted_count = 0;
        rejected_count = 0;
        errors = 0;

        reset_and_configure();
        send_record(1'b0);
        check("next record is backpressured during authentication", !in_ready);
        wait (accepted_count == 1);
        wait (received_count == 8);
        repeat (3) @(posedge clk);
        check("valid record accepted exactly once", accepted_count == 1);
        check("valid record emits exactly eight words", received_count == 8);
        for (int i = 0; i < 8; i++)
            check($sformatf("plaintext word %0d matches", i), received[i] == plaintext[i]);
        check("valid record is not rejected", rejected_count == 0);
        check("valid record leaves no error", error_status == 16'h0);

        // Reset back to the same session/sequence and corrupt one tag bit.
        reset_and_configure();
        send_record(1'b1);
        wait (rejected_count == 1);
        repeat (120) @(posedge clk);
        check("bad tag rejected exactly once", rejected_count == 1);
        check("bad tag releases zero plaintext words", received_count == 0);
        check("authentication error is sticky", error_status[8]);
        check("parser did not lose framing", !fatal_error);

        if (errors == 0) begin
            $display("ALL hdm_authenticated_decrypt TESTS PASSED");
        end else begin
            $display("%0d hdm_authenticated_decrypt TESTS FAILED", errors);
            $fatal(1, "hdm_authenticated_decrypt regression failed");
        end
        $finish;
    end

    initial begin
        #400000;
        $fatal(1, "TIMEOUT");
    end

endmodule
