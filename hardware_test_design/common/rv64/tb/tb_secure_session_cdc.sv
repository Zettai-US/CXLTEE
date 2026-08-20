`timescale 1ns/1ps

module tb_secure_session_cdc;
    logic src_clk = 0;
    logic dst_clk = 0;
    always #5 src_clk = ~src_clk;
    always #3 dst_clk = ~dst_clk;

    logic src_rst_n, dst_rst_n;
    logic src_commit, src_revoke, src_ready, src_accepted;
    logic [63:0] session_id_src, initial_sequence_src;
    logic [31:0] epoch_src;
    logic direction_src;
    logic [15:0] stream_id_src;
    logic [255:0] k1_key_src, k2_key_src;
    logic session_valid_dst, session_update_dst, session_revoke_dst;
    logic [63:0] session_id_dst, initial_sequence_dst;
    logic [31:0] epoch_dst;
    logic direction_dst;
    logic [15:0] stream_id_dst;
    logic [255:0] k1_key_dst, k2_key_dst;

    secure_session_cdc dut (.*);

    int errors = 0;
    int update_count = 0;
    int revoke_count = 0;

    always_ff @(posedge dst_clk) begin
        if (!dst_rst_n) begin
            update_count <= 0;
            revoke_count <= 0;
        end else begin
            if (session_update_dst) update_count <= update_count + 1;
            if (session_revoke_dst) revoke_count <= revoke_count + 1;
        end
    end

    task automatic check(input string name, input logic condition);
        if (condition) $display("PASS: %s", name);
        else begin $display("FAIL: %s", name); errors++; end
    endtask

    task automatic pulse_commit;
        @(negedge src_clk);
        while (!src_ready) @(negedge src_clk);
        src_commit = 1'b1;
        @(posedge src_clk);
        @(negedge src_clk);
        src_commit = 1'b0;
    endtask

    task automatic pulse_revoke;
        @(negedge src_clk);
        while (!src_ready) @(negedge src_clk);
        src_revoke = 1'b1;
        @(posedge src_clk);
        @(negedge src_clk);
        src_revoke = 1'b0;
    endtask

    task automatic wait_source_ready;
        int timeout = 0;
        while (!src_ready && timeout < 30) begin
            @(posedge src_clk);
            timeout++;
        end
        check("source handshake completes", timeout < 30);
    endtask

    initial begin
        src_rst_n = 0; dst_rst_n = 0;
        src_commit = 0; src_revoke = 0;
        session_id_src = 64'h1111_2222_3333_4444;
        epoch_src = 32'h0102_0304;
        direction_src = 1'b0;
        stream_id_src = 16'h1234;
        initial_sequence_src = 64'd9;
        k1_key_src = 256'h00112233445566778899aabbccddeeff_102132435465768798a9bacbdcedfe0f;
        k2_key_src = 256'hffeeddccbbaa99887766554433221100_0ffedccba98765432100123456789abc;

        repeat (4) @(posedge src_clk);
        src_rst_n = 1;
        dst_rst_n = 1;
        repeat (3) @(posedge src_clk);
        check("source starts ready", src_ready);
        check("destination starts revoked", !session_valid_dst);

        pulse_commit();
        check("commit makes source busy", !src_ready);

        // Inputs may change immediately after acceptance; the CDC must deliver
        // the latched snapshot, not a torn mixture of old and new values.
        session_id_src = 64'hdead_beef_dead_beef;
        epoch_src = 32'hffff_ffff;
        direction_src = 1'b1;
        stream_id_src = 16'heeee;
        initial_sequence_src = 64'hffff_ffff_ffff_ffff;
        k1_key_src = '1;
        k2_key_src = '1;

        wait (session_update_dst);
        @(negedge dst_clk);
        check("commit activates destination session", session_valid_dst);
        check("session id snapshot is atomic", session_id_dst == 64'h1111_2222_3333_4444);
        check("epoch snapshot is atomic", epoch_dst == 32'h0102_0304);
        check("direction snapshot is atomic", direction_dst == 1'b0);
        check("stream snapshot is atomic", stream_id_dst == 16'h1234);
        check("sequence snapshot is atomic", initial_sequence_dst == 64'd9);
        check("K1 snapshot is atomic", k1_key_dst ==
              256'h00112233445566778899aabbccddeeff_102132435465768798a9bacbdcedfe0f);
        check("K2 snapshot is atomic", k2_key_dst ==
              256'hffeeddccbbaa99887766554433221100_0ffedccba98765432100123456789abc);
        wait_source_ready();
        check("one commit produces one update pulse", update_count == 1);

        // Rotate to a second epoch and sequence.
        session_id_src = 64'h5555_6666_7777_8888;
        epoch_src = 32'h0506_0708;
        direction_src = 1'b1;
        stream_id_src = 16'hbeef;
        initial_sequence_src = 64'd100;
        k1_key_src = 256'h1234;
        k2_key_src = 256'h5678;
        pulse_commit();
        wait (update_count == 2);
        wait_source_ready();
        check("rotation replaces session id", session_id_dst == 64'h5555_6666_7777_8888);
        check("rotation replaces epoch", epoch_dst == 32'h0506_0708);
        check("rotation replaces initial sequence", initial_sequence_dst == 64'd100);
        check("rotation replaces both keys", k1_key_dst == 256'h1234 && k2_key_dst == 256'h5678);

        pulse_revoke();
        wait (session_revoke_dst);
        @(negedge dst_clk);
        check("revoke invalidates destination session", !session_valid_dst);
        check("revoke zeroizes K1", k1_key_dst == '0);
        check("revoke zeroizes K2", k2_key_dst == '0);
        check("revoke zeroizes metadata", session_id_dst == '0 && epoch_dst == '0 &&
              direction_dst == 0 && stream_id_dst == '0 && initial_sequence_dst == '0);
        wait_source_ready();
        check("one revoke produces one revoke pulse", revoke_count == 1);

        if (errors == 0) $display("ALL secure_session_cdc TESTS PASSED");
        else $display("%0d secure_session_cdc TESTS FAILED", errors);
        $finish;
    end

    initial begin #20000; $display("TIMEOUT"); $finish; end
endmodule
