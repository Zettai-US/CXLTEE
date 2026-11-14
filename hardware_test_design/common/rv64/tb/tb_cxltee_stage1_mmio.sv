`timescale 1ns/1ps

module tb_cxltee_stage1_mmio;
    logic clk = 0, rst_n = 0;
    always #5 clk <= ~clk;
    logic wr_en, rd_en;
    logic [11:0] addr;
    logic [31:0] wdata, rdata;
    logic measurement_commit, debug_commit, debug_allow;
    logic [383:0] measurement_digest;
    logic [31:0] security_version;
    logic attestation_commit, attestation_allow;
    logic [63:0] attested_session_id;
    logic root_evidence_commit;
    logic root_configuration_authenticated;
    logic root_production_lifecycle;
    logic root_debug_locked;
    logic root_managed_deployment;
    logic managed_deployment_latched = 0;
    logic [383:0] root_configuration_measurement;
    logic [31:0] root_evidence_generation;
    logic iopmp_cfg_write, iopmp_cfg_entry_enable, iopmp_cfg_lock;
    logic iopmp_cfg_allow_read, iopmp_cfg_allow_write;
    logic [1:0] iopmp_cfg_index;
    logic [63:0] iopmp_cfg_base, iopmp_cfg_limit;
    logic [15:0] iopmp_cfg_source_mask;
    logic key_install_valid, key_install_producer;
    logic key_install_direction, key_install_next;
    logic [255:0] key_install_data;
    logic key_rotate_valid, key_rotate_producer, key_rotate_direction;
    logic key_install_accepted = 0;
    logic key_rotate_accepted = 0;
    logic key_rotation_error = 0;
    logic kdf_seed_valid, kdf_derive_valid, kdf_clear_error;
    logic [255:0] kdf_seed_data;
    logic kdf_seeded = 0;
    logic kdf_busy = 0;
    logic kdf_done = 0;
    logic kdf_operation_error = 0;
    logic kdf_seed_accepted = 0;
    logic kdf_derive_accepted = 0;
    logic [31:0] kdf_generation = 0;
    logic root_of_trust_ready = 0;
    logic root_evidence_seen = 0;
    logic root_lost = 0;
    logic root_refresh_current = 0;
    logic [31:0] fresh_root_generation = 0;
    logic security_zeroize = 0;
    logic scrub_request = 0;
    logic scrub_epoch = 0;
    logic scrub_done;
    logic scrub_ack_epoch;
    logic runtime_measurement_valid = 1;
    logic debug_policy_ok = 1;
    logic attestation_authorized = 0;
    logic iopmp_locked = 0;
    logic evidence_error = 0;

    cxltee_stage1_mmio dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin $error("FAIL: %s", name); $fatal(1); end
        $display("PASS: %s", name);
    endtask
    task automatic write32(input logic [11:0] a, input logic [31:0] d);
        @(negedge clk); addr = a; wdata = d; wr_en = 1;
        @(negedge clk); wr_en = 0;
    endtask

    initial begin
        wr_en = 0; rd_en = 0; addr = 0; wdata = 0;
        repeat (2) @(negedge clk); rst_n = 1;

        security_zeroize = 1;
        for (int i = 0; i < 12; i++)
            write32(12'h300 + 12'(i*4), 32'hd1ce0000 + 32'(i));
        write32(12'h330, 32'h7);
        write32(12'h338, 32'h1234);
        write32(12'h334, 32'h1);
        #1;
        check(root_evidence_commit &&
              root_configuration_authenticated &&
              root_production_lifecycle && root_debug_locked &&
              root_configuration_measurement[31:0] == 32'hd1ce0000 &&
              root_configuration_measurement[383:352] == 32'hd1ce000b,
              "non-secret root evidence can commit during zeroization");
        check(root_evidence_generation == 32'h1234,
              "root commit carries an explicit boot generation");
        write32(12'h200, 32'hfeedface);
        write32(12'h220, 32'h1);
        #1;
        check(!key_install_valid && key_install_data == 0,
              "key staging and install remain blocked during zeroization");
        security_zeroize = 0;

        for (int i = 0; i < 12; i++)
            write32(12'h100 + 12'(i*4), 32'h1000 + 32'(i));
        write32(12'h130, 32'd9);
        write32(12'h134, 32'b111);
        #1;
        check(measurement_commit && debug_commit && debug_allow,
              "evidence commit pulses are decoded");
        check(measurement_digest[31:0] == 32'h1000 &&
              measurement_digest[383:352] == 32'h100b &&
              security_version == 9,
              "measurement staging preserves word order");
        @(negedge clk);
        check(!measurement_commit && !debug_commit,
              "evidence commit pulses self-clear");

        write32(12'h138, 32'h89abcdef);
        write32(12'h13c, 32'h01234567);
        write32(12'h140, 32'b11);
        #1;
        check(attestation_commit && attestation_allow &&
              attested_session_id == 64'h0123456789abcdef,
              "attestation commit binds staged session ID");

        write32(12'h180, 2);
        write32(12'h184, 7);
        write32(12'h188, 32'h76543210);
        write32(12'h18c, 32'hfedcba98);
        write32(12'h190, 32'h89abcdef);
        write32(12'h194, 32'h01234567);
        write32(12'h198, 32'h00000003);
        write32(12'h19c, 1);
        #1;
        check(iopmp_cfg_write && iopmp_cfg_index == 2 &&
              iopmp_cfg_entry_enable &&
              iopmp_cfg_allow_read && iopmp_cfg_allow_write &&
              iopmp_cfg_base == 64'hfedcba9876543210 &&
              iopmp_cfg_limit == 64'h0123456789abcdef &&
              iopmp_cfg_source_mask == 16'h0003,
              "IOPMP entry commit is atomic");
        write32(12'h19c, 2);
        #1; check(iopmp_cfg_lock, "IOPMP lock command is distinct");

        for (int i = 0; i < 8; i++)
            write32(12'h200 + 12'(i*4), 32'ha5a50000 + 32'(i));
        addr = 12'h200; rd_en = 1; #1;
        check(rdata == 0, "key staging has no readback");
        rd_en = 0;
        write32(12'h220, 32'b1111);
        #1;
        check(key_install_valid && key_install_producer &&
              key_install_direction && key_install_next &&
              key_install_data[255:224] == 32'ha5a50000 &&
              key_install_data[31:0] == 32'ha5a50007,
              "write-only key install emits the complete key once");
        @(negedge clk);
        check(!key_install_valid && key_install_data == 0,
              "key handoff staging is erased after install");
        write32(12'h220, 32'h700);
        #1;
        check(key_rotate_valid && key_rotate_producer &&
              key_rotate_direction,
              "key rotation command carries direction and domain");

        key_install_accepted = 1;
        @(negedge clk); key_install_accepted = 0;
        addr = 12'h224; rd_en = 1; #1;
        check(rdata[0], "key-install completion is sticky for firmware polling");
        rd_en = 0;

        for (int i = 0; i < 8; i++)
            write32(12'h240 + 12'(i*4), 32'h00010203 + 32'(i*32'h04040404));
        addr = 12'h240; rd_en = 1; #1;
        check(rdata == 0, "fabric-KDF master-secret staging has no readback");
        rd_en = 0;
        write32(12'h260, 1);
        #1;
        check(kdf_seed_valid &&
              kdf_seed_data ==
              256'h000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f,
              "seed command emits the complete write-only EMK once");
        @(negedge clk);
        check(!kdf_seed_valid && kdf_seed_data == 0,
              "EMK staging is erased immediately after handoff");

        kdf_seeded = 1;
        kdf_seed_accepted = 1;
        kdf_done = 1;
        kdf_generation = 7;
        @(negedge clk);
        kdf_seed_accepted = 0;
        kdf_done = 0;
        addr = 12'h264; rd_en = 1; #1;
        check(rdata[0] && rdata[2] && rdata[4] && !rdata[5],
              "KDF seed completion remains visible after its pulse");
        addr = 12'h268; #1;
        check(rdata == 7, "KDF generation is the only ratchet state readable");
        rd_en = 0;

        write32(12'h260, 2);
        #1;
        check(kdf_derive_valid, "derive command emits one bounded pulse");
        addr = 12'h264; rd_en = 1; #1;
        check(!rdata[2] && !rdata[4],
              "a new KDF command clears the old completion latch");
        rd_en = 0;

        kdf_operation_error = 1;
        write32(12'h260, 4);
        #1;
        check(kdf_clear_error, "KDF error clear is an explicit command pulse");
        kdf_operation_error = 0;

        write32(12'h240, 32'hdeadc0de);
        write32(12'h200, 32'hbad0cafe);
        security_zeroize = 1;
        @(negedge clk); security_zeroize = 0;
        write32(12'h260, 1);
        #1; check(kdf_seed_data == 0,
                  "security zeroize clears a partially staged EMK");
        write32(12'h220, 1);
        #1; check(key_install_data == 0,
                  "security zeroize clears a partially staged direct key");

        addr = 12'h000; rd_en = 1; #1;
        check(rdata[0] && rdata[1] && !rdata[2] && !rdata[3] && !rdata[4],
              "status exposes policy bits without secrets");
        rd_en = 0;

        write32(12'h330, 32'h8);
        check(root_managed_deployment && !root_configuration_authenticated &&
              !root_production_lifecycle && !root_debug_locked,
              "managed policy uses only its distinct authority bit");
        addr = 12'h000; rd_en = 1; #1;
        check(!rdata[9], "staging managed policy cannot change accepted authority");
        managed_deployment_latched = 1; #1;
        check(rdata[9], "status exposes only hardware-latched managed authority");
        rd_en = 0;
        managed_deployment_latched = 0;
        write32(12'h330, 32'h7);

        root_of_trust_ready = 1;
        root_evidence_seen = 1;
        root_refresh_current = 1;
        fresh_root_generation = 32'h1234;
        addr = 12'h000; rd_en = 1; #1;
        check(rdata[5] && rdata[6] && !rdata[7] && rdata[8],
              "status exposes qualified root without measurement readback");
        rd_en = 0;
        addr = 12'h338; rd_en = 1; #1;
        check(rdata == 32'h1234,
              "accepted root generation has non-secret status readback");
        rd_en = 0;

        // Preload all 18 session/key values and every completion latch.  Keep
        // immutable measurement, root-policy, and locked-IOPMP values as
        // sentinels proving recoverable teardown does not erase them.
        for (int i = 0; i < 8; i++) begin
            write32(12'h200 + 12'(i*4), 32'ha1000000 + 32'(i));
            write32(12'h240 + 12'(i*4), 32'hb2000000 + 32'(i));
        end
        write32(12'h138, 32'h55667788);
        write32(12'h13c, 32'h11223344);
        key_install_accepted = 1;
        key_rotate_accepted = 1;
        kdf_done = 1;
        kdf_seed_accepted = 1;
        kdf_derive_accepted = 1;
        @(negedge clk);
        key_install_accepted = 0;
        key_rotate_accepted = 0;
        kdf_done = 0;
        kdf_seed_accepted = 0;
        kdf_derive_accepted = 0;
        #1;
        begin
            logic all_session_nonzero =
                dut.attested_session_lo != 0 &&
                dut.attested_session_hi != 0 &&
                dut.key_install_done_latched &&
                dut.key_rotate_done_latched && dut.kdf_done_latched &&
                dut.kdf_seed_done_latched && dut.kdf_derive_done_latched;
            for (int i = 0; i < 8; i++)
                all_session_nonzero &= dut.key_words[i] != 0 &&
                                       dut.kdf_emk_words[i] != 0;
            check(all_session_nonzero,
                  "all 18 Stage-1 session/key values and latches preload");
        end

        scrub_epoch = 1;
        repeat (2) @(negedge clk);
        check(!scrub_done && scrub_ack_epoch == 0 &&
              attested_session_id == 0,
              "Stage-1 epoch mismatch closes session while ack is withheld");
        scrub_request = 1;
        @(negedge clk); #1;
        check(scrub_done && scrub_ack_epoch == 1,
              "Stage-1 MMIO acknowledges matching scrub epoch");
        begin
            logic exact_zero = dut.attested_session_lo == 0 &&
                dut.attested_session_hi == 0 &&
                !dut.key_install_done_latched &&
                !dut.key_rotate_done_latched && !dut.kdf_done_latched &&
                !dut.kdf_seed_done_latched && !dut.kdf_derive_done_latched &&
                !key_install_valid && key_install_data == 0 &&
                !key_rotate_valid && !kdf_seed_valid && kdf_seed_data == 0 &&
                !kdf_derive_valid && !kdf_clear_error;
            for (int i = 0; i < 8; i++)
                exact_zero &= dut.key_words[i] == 0 &&
                              dut.kdf_emk_words[i] == 0;
            check(exact_zero,
                  "Stage-1 ack follows exact 18-value and handoff erasure");
        end
        check(measurement_digest[31:0] == 32'h1000 &&
              measurement_digest[383:352] == 32'h100b &&
              security_version == 9 &&
              root_configuration_measurement[31:0] == 32'hd1ce0000 &&
              root_configuration_measurement[383:352] == 32'hd1ce000b &&
              root_configuration_authenticated &&
              root_production_lifecycle && root_debug_locked &&
              root_evidence_generation == 0 &&
              iopmp_cfg_index == 2 && iopmp_cfg_entry_enable &&
              iopmp_cfg_allow_read && iopmp_cfg_allow_write &&
              iopmp_cfg_base == 64'hfedcba9876543210 &&
              iopmp_cfg_limit == 64'h0123456789abcdef &&
              iopmp_cfg_source_mask == 16'h0003,
              "Stage-1 scrub preserves measurement root and IOPMP policy");
        repeat (3) @(negedge clk);
        check(scrub_done && scrub_ack_epoch == 1,
              "held Stage-1 scrub request is idempotent");

        $display("ALL cxltee_stage1_mmio TESTS PASSED");
        $finish;
    end
endmodule
