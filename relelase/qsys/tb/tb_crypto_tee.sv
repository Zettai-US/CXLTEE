// tb_crypto_tee.sv - Testbench for CXL TEE Crypto Modules
// Tests: AES-GCM-256 encryption/decryption + HKDF key derivation

`timescale 1ns/1ps

module tb_crypto_tee;

    // =========================================================================
    // Clock and Reset
    // =========================================================================
    logic clk = 0;
    logic rst_n = 0;

    always #5 clk = ~clk;  // 100 MHz

    // =========================================================================
    // Test Signals - AES-GCM
    // =========================================================================
    logic        aes_start;
    logic        aes_encrypt;
    logic        aes_ready;
    logic        aes_done;
    logic        aes_auth_fail;
    logic [255:0] aes_key;
    logic        aes_key_valid;
    logic [95:0] aes_iv;
    logic [511:0] aes_data_in;
    logic        aes_data_valid;
    logic        aes_data_last;
    logic [511:0] aes_data_out;
    logic        aes_data_out_valid;
    logic [127:0] aes_aad;
    logic        aes_aad_valid;
    logic        aes_aad_last;
    logic [127:0] aes_tag_out;
    logic [127:0] aes_tag_in;
    logic        aes_tag_valid;

    // =========================================================================
    // Test Signals - HKDF
    // =========================================================================
    logic        hkdf_start;
    logic        hkdf_ready;
    logic        hkdf_done;
    logic [255:0] hkdf_ikm;
    logic [255:0] hkdf_salt;
    logic        hkdf_salt_valid;
    logic [127:0] hkdf_info;
    logic [511:0] hkdf_okm;  // 64 bytes = 512 bits (MAX_OKM_BYTES=64)
    logic        hkdf_okm_valid;

    // =========================================================================
    // Test Data - declared at module level for Verilator
    // =========================================================================
    logic [511:0] plaintext_original;
    logic [511:0] ciphertext_captured;
    logic [127:0] tag_captured;
    logic [511:0] decrypted_result;
    logic auth_result;

    // Additional test variables
    logic [511:0] ciphertext_iv1;
    logic [511:0] ciphertext_iv2;
    logic [127:0] tag_iv1;
    logic [127:0] tag_iv2;
    logic [255:0] root_key;
    logic [255:0] derived_aes_key;
    logic [95:0]  derived_iv_base;
    logic [255:0] derived_aes_key2;
    logic [95:0]  derived_iv_base2;
    logic [511:0] test_data;
    logic [511:0] enc_result;
    logic [511:0] dec_result;
    logic [127:0] auth_tag;
    logic auth_ok;

    // Test counters
    integer tests_passed;
    integer tests_failed;

    // =========================================================================
    // DUT Instantiation - AES-GCM-256
    // =========================================================================
    aes_gcm_256 u_aes_gcm (
        .clk(clk),
        .rst_n(rst_n),
        .start(aes_start),
        .encrypt(aes_encrypt),
        .ready(aes_ready),
        .done(aes_done),
        .auth_fail(aes_auth_fail),
        .key(aes_key),
        .key_valid(aes_key_valid),
        .iv(aes_iv),
        .data_in(aes_data_in),
        .data_valid(aes_data_valid),
        .data_last(aes_data_last),
        .data_out(aes_data_out),
        .data_out_valid(aes_data_out_valid),
        .aad(aes_aad),
        .aad_valid(aes_aad_valid),
        .aad_last(aes_aad_last),
        .tag_out(aes_tag_out),
        .tag_in(aes_tag_in),
        .tag_valid(aes_tag_valid)
    );

    // =========================================================================
    // DUT Instantiation - HKDF-SHA256
    // =========================================================================
    hkdf_sha256 #(
        .MAX_IKM_BYTES(32),
        .MAX_INFO_BYTES(16),
        .MAX_OKM_BYTES(64)
    ) u_hkdf (
        .clk(clk),
        .rst_n(rst_n),
        .start(hkdf_start),
        .ready(hkdf_ready),
        .done(hkdf_done),
        .ikm(hkdf_ikm),             // 256 bits (MAX_IKM_BYTES=32)
        .ikm_len(8'd32),
        .salt(hkdf_salt),
        .salt_valid(hkdf_salt_valid),
        .info(hkdf_info),           // 128 bits (MAX_INFO_BYTES=16)
        .info_len(8'd16),
        .okm_len(8'd44),
        .okm(hkdf_okm),             // 512 bits (MAX_OKM_BYTES=64)
        .okm_valid(hkdf_okm_valid)
    );

    // =========================================================================
    // Test Tasks
    // =========================================================================

    task automatic reset_dut();
        $display("\n[%0t] Resetting DUT...", $time);
        rst_n = 0;
        aes_start = 0;
        aes_encrypt = 1;
        aes_key_valid = 0;
        aes_data_valid = 0;
        aes_data_last = 0;
        aes_aad_valid = 0;
        aes_aad_last = 0;
        aes_tag_in = 0;
        hkdf_start = 0;
        hkdf_salt_valid = 0;
        tests_passed = 0;
        tests_failed = 0;
        repeat(10) @(posedge clk);
        rst_n = 1;
        repeat(5) @(posedge clk);
        $display("[%0t] Reset complete", $time);
    endtask

    task automatic load_aes_key(input [255:0] key);
        $display("[%0t] Loading AES-256 key: %h", $time, key);
        @(posedge clk);
        aes_key = key;
        aes_key_valid = 1;
        @(posedge clk);
        aes_key_valid = 0;
        // Wait for key expansion
        repeat(50) @(posedge clk);
        $display("[%0t] Key loaded, ready=%b", $time, aes_ready);
    endtask

    task automatic encrypt_block(
        input [511:0] plaintext,
        input [95:0]  iv,
        input [127:0] aad
    );
        $display("[%0t] Encrypting 512-bit block...", $time);
        $display("  Plaintext: %h", plaintext);

        // Wait for ready
        while (!aes_ready) @(posedge clk);

        // Start encryption
        @(posedge clk);
        aes_encrypt = 1;
        aes_iv = iv;
        aes_aad = aad;
        aes_aad_valid = 1;
        aes_aad_last = 1;
        aes_start = 1;
        @(posedge clk);
        aes_start = 0;
        aes_aad_valid = 0;

        // Wait then provide data
        repeat(20) @(posedge clk);

        // Provide plaintext
        aes_data_in = plaintext;
        aes_data_valid = 1;
        aes_data_last = 1;
        @(posedge clk);
        aes_data_valid = 0;
        aes_data_last = 0;

        // Wait for output
        while (!aes_data_out_valid) @(posedge clk);
        ciphertext_captured = aes_data_out;

        // Wait for done
        while (!aes_done) @(posedge clk);
        tag_captured = aes_tag_out;

        $display("[%0t] Encryption complete", $time);
        $display("  Ciphertext: %h", ciphertext_captured);
        $display("  Tag:        %h", tag_captured);
    endtask

    task automatic decrypt_block(
        input [511:0]  ciphertext,
        input [95:0]   iv,
        input [127:0]  aad,
        input [127:0]  expected_tag
    );
        $display("[%0t] Decrypting 512-bit block...", $time);

        // Wait for ready
        while (!aes_ready) @(posedge clk);

        // Start decryption
        @(posedge clk);
        aes_encrypt = 0;
        aes_iv = iv;
        aes_aad = aad;
        aes_aad_valid = 1;
        aes_aad_last = 1;
        aes_tag_in = expected_tag;
        aes_start = 1;
        @(posedge clk);
        aes_start = 0;
        aes_aad_valid = 0;

        // Wait then provide ciphertext
        repeat(20) @(posedge clk);

        aes_data_in = ciphertext;
        aes_data_valid = 1;
        aes_data_last = 1;
        @(posedge clk);
        aes_data_valid = 0;
        aes_data_last = 0;

        // Wait for output
        while (!aes_data_out_valid) @(posedge clk);
        decrypted_result = aes_data_out;

        // Wait for done
        while (!aes_done) @(posedge clk);
        auth_result = !aes_auth_fail;

        $display("[%0t] Decryption complete", $time);
        $display("  Plaintext:  %h", decrypted_result);
        $display("  Auth OK:    %b", auth_result);
    endtask

    task automatic run_hkdf(
        input [255:0] ikm,
        input [127:0] info
    );
        $display("[%0t] Running HKDF key derivation...", $time);

        // Wait for ready
        while (!hkdf_ready) @(posedge clk);

        @(posedge clk);
        hkdf_ikm = ikm;
        hkdf_salt = 256'h0;
        hkdf_salt_valid = 0;
        hkdf_info = info;
        hkdf_start = 1;
        @(posedge clk);
        hkdf_start = 0;

        // Wait for done (HKDF takes many cycles)
        repeat(5000) begin
            @(posedge clk);
            if (hkdf_done) break;
        end

        // OKM is 44 bytes = 352 bits (AES key 256 bits + IV base 96 bits)
        // Stored in MSB-first order in okm[511:160]
        derived_aes_key = hkdf_okm[511:256];  // First 32 bytes
        derived_iv_base = hkdf_okm[255:160];  // Next 12 bytes

        $display("[%0t] HKDF complete", $time);
        $display("  Derived Key: %h", derived_aes_key);
        $display("  Derived IV:  %h", derived_iv_base);
    endtask

    // =========================================================================
    // Main Test Sequence
    // =========================================================================
    initial begin
        $display("==========================================");
        $display("  CXL TEE Crypto Testbench");
        $display("==========================================");

        reset_dut();

        // ---------------------------------------------------------------------
        // Test 1: Basic AES-GCM Encrypt/Decrypt Round-trip
        // ---------------------------------------------------------------------
        $display("\n========== TEST 1: AES-GCM Round-trip ==========");

        // Test key
        load_aes_key(256'h0123456789ABCDEF_FEDCBA9876543210_0123456789ABCDEF_FEDCBA9876543210);

        // Test plaintext (512 bits)
        plaintext_original = 512'hDEADBEEF_CAFEBABE_12345678_9ABCDEF0_DEADBEEF_CAFEBABE_12345678_9ABCDEF0_DEADBEEF_CAFEBABE_12345678_9ABCDEF0_DEADBEEF_CAFEBABE_12345678_9ABCDEF0;

        // Encrypt
        encrypt_block(
            plaintext_original,
            96'hAABBCCDD_EEFF0011_22334455,
            128'h0000_0000_1234_5678
        );

        // Verify ciphertext is different
        if (ciphertext_captured == plaintext_original) begin
            $display("[FAIL] Ciphertext equals plaintext!");
            tests_failed = tests_failed + 1;
        end else begin
            $display("[PASS] Ciphertext differs from plaintext");
            tests_passed = tests_passed + 1;
        end

        // Decrypt
        decrypt_block(
            ciphertext_captured,
            96'hAABBCCDD_EEFF0011_22334455,
            128'h0000_0000_1234_5678,
            tag_captured
        );

        // Verify round-trip
        if (decrypted_result == plaintext_original && auth_result) begin
            $display("[PASS] Round-trip successful!");
            tests_passed = tests_passed + 1;
        end else begin
            $display("[FAIL] Round-trip failed!");
            $display("  Expected: %h", plaintext_original);
            $display("  Got:      %h", decrypted_result);
            tests_failed = tests_failed + 1;
        end

        // ---------------------------------------------------------------------
        // Test 2: Wrong Tag Detection
        // ---------------------------------------------------------------------
        $display("\n========== TEST 2: Auth Failure Detection ==========");

        decrypt_block(
            ciphertext_captured,
            96'hAABBCCDD_EEFF0011_22334455,
            128'h0000_0000_1234_5678,
            128'hBAD0BAD0_BAD0BAD0_BAD0BAD0_BAD0BAD0  // Wrong tag
        );

        if (!auth_result) begin
            $display("[PASS] Auth failure detected!");
            tests_passed = tests_passed + 1;
        end else begin
            $display("[FAIL] Auth failure NOT detected!");
            tests_failed = tests_failed + 1;
        end

        // ---------------------------------------------------------------------
        // Test 3: Different IV = Different Ciphertext
        // ---------------------------------------------------------------------
        $display("\n========== TEST 3: IV Uniqueness ==========");

        encrypt_block(
            plaintext_original,
            96'h111111111111_111111111111,
            128'h0
        );
        ciphertext_iv1 = ciphertext_captured;
        tag_iv1 = tag_captured;

        encrypt_block(
            plaintext_original,
            96'h222222222222_222222222222,
            128'h0
        );
        ciphertext_iv2 = ciphertext_captured;
        tag_iv2 = tag_captured;

        if (ciphertext_iv1 != ciphertext_iv2) begin
            $display("[PASS] Different IVs produce different ciphertexts");
            tests_passed = tests_passed + 1;
        end else begin
            $display("[FAIL] Same ciphertext with different IVs!");
            tests_failed = tests_failed + 1;
        end

        // ---------------------------------------------------------------------
        // Test 4: HKDF Key Derivation
        // ---------------------------------------------------------------------
        $display("\n========== TEST 4: HKDF Key Derivation ==========");

        root_key = 256'hFEDCBA98_76543210_FEDCBA98_76543210_FEDCBA98_76543210_FEDCBA98_76543210;

        run_hkdf(root_key, 128'h43584C5F5445455F4B455900000000);  // "CXL_TEE_KEY"

        if (derived_aes_key != 256'h0 && derived_iv_base != 96'h0) begin
            $display("[PASS] HKDF produced non-zero keys");
            tests_passed = tests_passed + 1;
        end else begin
            $display("[FAIL] HKDF produced zero keys!");
            tests_failed = tests_failed + 1;
        end

        // ---------------------------------------------------------------------
        // Summary
        // ---------------------------------------------------------------------
        $display("\n==========================================");
        $display("  TEST SUMMARY");
        $display("==========================================");
        $display("  Passed: %0d", tests_passed);
        $display("  Failed: %0d", tests_failed);
        $display("==========================================");

        if (tests_failed == 0)
            $display("\n*** ALL TESTS PASSED ***\n");
        else
            $display("\n*** SOME TESTS FAILED ***\n");

        $finish;
    end

    // =========================================================================
    // Timeout Watchdog
    // =========================================================================
    initial begin
        #5000000;  // 5ms timeout
        $display("\n[ERROR] Simulation timeout!");
        $finish;
    end

    // =========================================================================
    // Waveform Dump
    // =========================================================================
    initial begin
        $dumpfile("tb_crypto_tee.vcd");
        $dumpvars(0, tb_crypto_tee);
    end

endmodule
