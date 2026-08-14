// AES-256-GCM known-answer test from NIST CAVP CAVS 14.0,
// gcmEncryptExtIV256.rsp:
//   IVlen=96, PTlen=256, AADlen=128, Taglen=128, Count=0.

`timescale 1ns/1ps

module tb_aes_gcm_256_nist;

    localparam logic [255:0] KAT_KEY =
        256'h37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f;
    localparam logic [95:0] KAT_IV = 96'h5c1b21c8998ed6299006d3f9;
    localparam logic [127:0] KAT_AAD = 128'h22ed235946235a85a45bc5fad7140bfa;
    localparam logic [255:0] KAT_PT =
        256'h948258e5ef20c508a81f51e96a518388ad4260e3cdc76bcc10c7b2c06b80b3be;
    localparam logic [255:0] KAT_CT =
        256'h7542a4d1e7fc1ebe3f447fe71af298163b335f8b08d33ccdcad228a74700f100;
    localparam logic [127:0] KAT_TAG =
        128'h1fbf49cc46f458bf6e88f6370975e6d4;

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
    int data_output_count = 0;
    int auth_result_count = 0;
    logic [255:0] captured_output;
    logic [127:0] captured_tag;
    logic captured_auth_fail;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            data_output_count <= 0;
            auth_result_count <= 0;
            captured_output <= '0;
            captured_tag <= '0;
            captured_auth_fail <= 1'b0;
        end else begin
            if (data_out_valid) begin
                captured_output <= data_out[255:0];
                data_output_count <= data_output_count + 1;
            end
            if (tag_valid)
                captured_tag <= tag_out;
            if (auth_valid) begin
                captured_auth_fail <= auth_fail;
                auth_result_count <= auth_result_count + 1;
            end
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

    task automatic start_operation(
        input logic operation_encrypt,
        input logic [127:0] expected_tag
    );
        int timeout;
        @(negedge clk);
        while (!ready) @(negedge clk);
        encrypt = operation_encrypt;
        tag_in = expected_tag;
        start = 1'b1;
        @(posedge clk);
        @(negedge clk);
        start = 1'b0;
        zeroize = 1'b0;
        timeout = 0;
        while (!dut.u_ghash4.powers_valid && timeout < 300) begin
            @(posedge clk);
            timeout++;
        end
        check("lookahead GHASH powers become valid", timeout < 300);
    endtask

    task automatic send_aad;
        @(negedge clk);
        aad = KAT_AAD;
        aad_last = 1'b1;
        aad_valid = 1'b1;
        while (!aad_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        aad_valid = 1'b0;
        aad_last = 1'b0;
    endtask

    task automatic send_data(input logic [255:0] payload);
        @(negedge clk);
        data_in = {256'h0, payload};
        data_blocks = 3'd2;
        data_last = 1'b1;
        data_valid = 1'b1;
        while (!data_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        data_valid = 1'b0;
        data_last = 1'b0;
    endtask

    task automatic wait_for_done;
        int timeout;
        timeout = 0;
        while (!done && timeout < 600) begin
            @(posedge clk);
            timeout++;
        end
        check("operation completes", timeout < 600);
        @(negedge clk);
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

        wait_cycles(5);
        rst_n = 1'b1;
        wait_cycles(32);
        check("reset does not expand an unrequested key",
              !dut.key_expanded && !ready && !dut.key_expand_active);

        @(negedge clk);
        key_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        key_valid = 1'b0;
        wait_cycles(3);
        while (!ready) @(posedge clk);

        // Lifecycle zeroization has priority over a simultaneous operation
        // and key load. Expanded key state and all externally visible result
        // state must be erased before a later session can load a new key.
        @(negedge clk);
        zeroize = 1'b1;
        key_valid = 1'b1;
        start = 1'b1;
        data_valid = 1'b1;
        aad_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        zeroize = 1'b0;
        key_valid = 1'b0;
        start = 1'b0;
        data_valid = 1'b0;
        aad_valid = 1'b0;
        wait_cycles(1);
        check("zeroize invalidates expanded key", !dut.key_expanded);
        check("zeroize erases first and last round keys",
              dut.round_keys[0] == '0 && dut.round_keys[14] == '0);
        check("zeroize erases crypto outputs",
              data_out == '0 && tag_out == '0 && !data_out_valid &&
              !tag_valid && !done && !auth_valid);
        check("zeroize requires a new key expansion", !ready);
        wait_cycles(32);
        check("zeroize does not expand an unrequested key",
              !dut.key_expanded && !ready && !dut.key_expand_active);

        @(negedge clk);
        key_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        key_valid = 1'b0;
        while (!ready) @(posedge clk);

        // NIST authenticated encryption.
        start_operation(1'b1, 128'h0);
        send_aad();
        send_data(KAT_PT);
        wait_for_done();
        wait_cycles(1);
        check("encryption emits one data block", data_output_count == 1);
        $display("KAT ciphertext expected=%064h actual=%064h", KAT_CT,
                 captured_output[255:0]);
        $display("KAT tag        expected=%032h actual=%032h", KAT_TAG,
                 captured_tag);
        check("NIST ciphertext matches", captured_output == KAT_CT);
        check("NIST tag matches", captured_tag == KAT_TAG);

        // NIST authenticated decryption.
        data_output_count = 0;
        auth_result_count = 0;
        start_operation(1'b0, KAT_TAG);
        send_aad();
        send_data(KAT_CT);
        wait_for_done();
        wait_cycles(1);
        check("decryption emits one data block", data_output_count == 1);
        check("NIST plaintext matches", captured_output == KAT_PT);
        check("valid tag produces one auth result", auth_result_count == 1);
        check("valid tag is accepted", captured_auth_fail == 1'b0);

        // A one-bit tag corruption must be rejected.
        data_output_count = 0;
        auth_result_count = 0;
        start_operation(1'b0, KAT_TAG ^ 128'h1);
        send_aad();
        send_data(KAT_CT);
        wait_for_done();
        wait_cycles(1);
        check("bad tag still produces one verdict", auth_result_count == 1);
        check("bad tag is rejected", captured_auth_fail == 1'b1);

        if (errors == 0) begin
            $display("ALL aes_gcm_256 NIST TESTS PASSED");
            $finish;
        end else begin
            $fatal(1, "%0d aes_gcm_256 NIST TESTS FAILED", errors);
        end
    end

    initial begin
        #200000;
        $fatal(1, "TIMEOUT");
    end

endmodule
