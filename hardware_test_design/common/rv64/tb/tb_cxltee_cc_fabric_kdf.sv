`timescale 1ns/1ps

module tb_cxltee_cc_fabric_kdf;
    logic clk = 0;
    logic rst_n = 0;
    always #5 clk <= ~clk;

    logic seed_valid;
    logic derive_valid;
    logic operation_authorized;
    logic clear_error;
    logic security_zeroize;
    logic scrub_request;
    logic scrub_epoch;
    logic scrub_done;
    logic scrub_ack_epoch;
    logic [255:0] export_master_key;
    logic seed_accepted;
    logic derive_accepted;
    logic seeded;
    logic busy;
    logic done;
    logic operation_error;
    logic [31:0] generation;
    logic key_install_valid;
    logic key_install_direction;
    logic key_install_next;
    logic [255:0] key_install_data;
    logic key_install_accepted;
    logic key_rotate_pair_valid;
    logic key_rotate_pair_accepted;

    assign key_install_accepted = key_install_valid;
    assign key_rotate_pair_accepted = key_rotate_pair_valid;

    localparam logic [255:0] TEST_EMK =
        256'h000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f;
    localparam logic [255:0] H2D_0 =
        256'he3f1fc594115791c7ad6176d02e696533329d4c7eb7fbad9a70882c246d8b794;
    localparam logic [255:0] D2H_0 =
        256'h6b7ac6d072e898c454c348459297ce32234b47cacdedf388267c20decc436456;
    localparam logic [255:0] H2D_1 =
        256'h8c4a13fc1a49362fae39113b4d31000417252647ea7c108e6e741e3dea1ed9af;
    localparam logic [255:0] D2H_1 =
        256'h0a895801d543bbc35c5bfe388f844f9744551037dd7843bd2092b3e10f3c007d;

    cxltee_cc_fabric_kdf dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin
            $error("FAIL: %s", name);
            $fatal(1);
        end
        $display("PASS: %s", name);
    endtask

    task automatic pulse_seed;
        @(negedge clk);
        seed_valid = 1;
        @(negedge clk);
        seed_valid = 0;
        export_master_key = '0;
    endtask

    task automatic pulse_derive;
        @(negedge clk);
        derive_valid = 1;
        @(negedge clk);
        derive_valid = 0;
    endtask

    task automatic wait_done;
        int cycles = 0;
        while (!done && cycles < 2000) begin
            @(negedge clk);
            cycles++;
        end
        check(done, "operation completes within a bounded latency");
    endtask

    task automatic expect_pair(
        input logic [255:0] expected_h2d,
        input logic [255:0] expected_d2h,
        input logic expected_next,
        input logic expected_rotation
    );
        int installs = 0;
        int rotations = 0;
        int cycles = 0;
        while (!done && cycles < 2000) begin
            @(negedge clk);
            if (key_install_valid) begin
                if (installs == 0)
                    check(!key_install_direction &&
                          key_install_next == expected_next &&
                          key_install_data == expected_h2d,
                          "H2D key is exact and targets TX");
                else if (installs == 1)
                    check(key_install_direction &&
                          key_install_next == expected_next &&
                          key_install_data == expected_d2h,
                          "D2H key is exact and targets RX");
                else
                    check(0, "only two keys are installed per generation");
                installs++;
            end
            if (key_rotate_pair_valid)
                rotations++;
            cycles++;
        end
        check(done, "derive completes within a bounded latency");
        check(installs == 2, "derive installs exactly one directional key pair");
        check(rotations == (expected_rotation ? 1 : 0),
              expected_rotation ?
              "later generation atomically promotes the staged pair" :
              "initial generation needs no pair rotation");
    endtask

    task automatic check_kdf_exact_zero(input string name);
        logic exact_zero;
        exact_zero = dut.state == dut.IDLE && dut.emk_latched == 0 &&
            dut.seed == 0 && dut.h2d_key == 0 && dut.d2h_key == 0 &&
            !dut.command_was_seed && !seeded && !busy && !done &&
            !operation_error && generation == 0 && !seed_accepted &&
            !derive_accepted && !key_install_valid &&
            !key_install_direction && !key_install_next &&
            key_install_data == 0 && !key_rotate_pair_valid &&
            !dut.hmac_start && dut.hmac_key == 0 && dut.hmac_label == 0 &&
            dut.u_hmac.state == dut.u_hmac.IDLE && dut.u_hmac.ready &&
            !dut.u_hmac.done && dut.u_hmac.digest == 0 &&
            dut.u_hmac.key_latched == 0 &&
            dut.u_hmac.label_latched == 0 &&
            dut.u_hmac.inner_digest == 0 &&
            !dut.u_hmac.comp_start &&
            dut.u_hmac.comp_initial_state == 0 &&
            dut.u_hmac.comp_block == 0 &&
            dut.u_hmac.u_compress.ready &&
            !dut.u_hmac.u_compress.done &&
            dut.u_hmac.u_compress.state_out == 0 &&
            dut.u_hmac.u_compress.round == 0 &&
            !dut.u_hmac.u_compress.busy &&
            dut.u_hmac.u_compress.a == 0 &&
            dut.u_hmac.u_compress.b == 0 &&
            dut.u_hmac.u_compress.c == 0 &&
            dut.u_hmac.u_compress.d == 0 &&
            dut.u_hmac.u_compress.e == 0 &&
            dut.u_hmac.u_compress.f == 0 &&
            dut.u_hmac.u_compress.g == 0 &&
            dut.u_hmac.u_compress.h == 0;
        for (int i = 0; i < 8; i++)
            exact_zero &= dut.u_hmac.u_compress.base[i] == 0;
        for (int i = 0; i < 64; i++)
            exact_zero &= dut.u_hmac.u_compress.w[i] == 0;
        check(exact_zero, name);
    endtask

    initial begin
        seed_valid = 0;
        derive_valid = 0;
        operation_authorized = 0;
        clear_error = 0;
        security_zeroize = 0;
        scrub_request = 0;
        scrub_epoch = 0;
        export_master_key = '0;

        repeat (2) @(negedge clk);
        rst_n = 1;
        #1;
        check(!seeded && !busy && !operation_error && generation == 0,
              "reset contains no key schedule state");

        pulse_derive();
        #1;
        check(operation_error && !derive_accepted,
              "derive before seed fails closed");
        @(negedge clk); clear_error = 1;
        @(negedge clk); clear_error = 0;
        #1; check(!operation_error, "software can clear a reported command error");

        export_master_key = TEST_EMK;
        pulse_seed();
        #1;
        check(operation_error && !seeded && !seed_accepted,
              "unauthorized master-secret handoff is rejected");
        @(negedge clk); clear_error = 1;
        @(negedge clk); clear_error = 0;

        operation_authorized = 1;
        export_master_key = TEST_EMK;
        pulse_seed();
        wait_done();
        #1;
        check(seeded && seed_accepted && generation == 0 &&
              !operation_error,
              "authorized seed derives seed_0 without exposing it");

        pulse_derive();
        expect_pair(H2D_0, D2H_0, 0, 0);
        #1;
        check(derive_accepted && generation == 1 && !operation_error,
              "first exact key pair advances generation to one");

        pulse_derive();
        expect_pair(H2D_1, D2H_1, 1, 1);
        #1;
        check(derive_accepted && generation == 2 && !operation_error,
              "second exact key pair advances the forward ratchet");

        security_zeroize = 1;
        @(negedge clk);
        security_zeroize = 0;
        #1;
        check(!seeded && !busy && generation == 0 &&
              key_install_data == 0,
              "security zeroize erases seed, generation, and key handoff");

        pulse_derive();
        #1;
        check(operation_error && !key_install_valid,
              "no derived key is emitted after zeroize");

        // Preload durable seed/generation and then enter an in-flight HMAC so
        // recoverable teardown must erase command, working, and output state.
        @(negedge clk); clear_error = 1;
        @(negedge clk); clear_error = 0;
        export_master_key = TEST_EMK;
        pulse_seed();
        wait_done();
        pulse_derive();
        repeat (8) @(negedge clk);
        // Some KDF holder classes are phase-exclusive during a legal
        // derivation.  Dirty them hierarchically at this edge so one scrub
        // request proves the zeroization contract for every output/metadata
        // holder as well as the naturally active HMAC/SHA working state.
        dut.emk_latched = TEST_EMK;
        dut.h2d_key = H2D_1;
        dut.d2h_key = D2H_1;
        dut.done = 1'b1;
        dut.operation_error = 1'b1;
        dut.generation = 32'h42;
        dut.seed_accepted = 1'b1;
        dut.derive_accepted = 1'b1;
        dut.key_install_valid = 1'b1;
        dut.key_install_direction = 1'b1;
        dut.key_install_next = 1'b1;
        dut.key_install_data = D2H_1;
        dut.key_rotate_pair_valid = 1'b1;
        #1;
        check(busy && (dut.hmac_key != 0 ||
                       dut.u_hmac.key_latched != 0 ||
                       dut.u_hmac.u_compress.busy) &&
              dut.emk_latched != 0 && dut.seed != 0 &&
              dut.h2d_key != 0 && dut.d2h_key != 0 &&
              dut.done && dut.operation_error && dut.generation != 0 &&
              dut.seed_accepted && dut.derive_accepted &&
              dut.key_install_valid && dut.key_install_direction &&
              dut.key_install_next && dut.key_install_data != 0 &&
              dut.key_rotate_pair_valid,
              "every KDF secret, command, output, metadata, HMAC and SHA holder is preloaded");

        scrub_epoch = 1;
        repeat (2) @(negedge clk);
        check(!scrub_done && scrub_ack_epoch == 0,
              "withheld KDF scrub client blocks exact-epoch acknowledgement");
        scrub_request = 1;
        @(negedge clk);
        #1;
        check(scrub_done && scrub_ack_epoch == 1,
              "KDF acknowledges the requested scrub epoch");
        check_kdf_exact_zero(
            "KDF ack follows exact EMK/seed/working/output/metadata erasure");
        export_master_key = TEST_EMK;
        seed_valid = 1;
        derive_valid = 1;
        clear_error = 1;
        repeat (3) @(negedge clk);
        check(scrub_done && scrub_ack_epoch == 1,
              "held KDF scrub request retains the exact epoch acknowledgement");
        check_kdf_exact_zero(
            "held KDF scrub request fences seed, derive and error commands");
        seed_valid = 0;
        derive_valid = 0;
        clear_error = 0;

        $display("ALL cxltee_cc_fabric_kdf TESTS PASSED");
        $finish;
    end
endmodule
