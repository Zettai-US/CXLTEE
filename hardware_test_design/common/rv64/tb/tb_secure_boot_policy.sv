`timescale 1ns/1ps

module tb_secure_boot_policy;
    localparam logic [2:0] RESET_LOCKED   = 3'd0;
    localparam logic [2:0] STAGE1_RUNNING = 3'd1;
    localparam logic [2:0] RUNTIME_VERIFY = 3'd2;
    localparam logic [2:0] POLICY_LOCKED  = 3'd3;
    localparam logic [2:0] RUN            = 3'd4;
    localparam logic [2:0] FAIL_STOP      = 3'd5;

    localparam logic [7:0] ENTER_STAGE1     = 8'h01;
    localparam logic [7:0] BEGIN_VERIFY     = 8'h02;
    localparam logic [7:0] RUNTIME_VERIFIED = 8'h03;

    logic clk = 1'b0;
    logic rst_n = 1'b0;
    logic cmd_valid = 1'b0;
    logic [7:0] cmd = '0;
    logic root_of_trust_ready = 1'b0;
    logic runtime_measurement_valid = 1'b0;
    logic iopmp_locked = 1'b0;
    logic debug_policy_ok = 1'b0;
    logic attestation_authorized = 1'b0;
    logic keys_valid = 1'b0;
    logic session_ready = 1'b0;
    logic session_revoke = 1'b0;
    logic fatal_security_error = 1'b0;
    logic [2:0] state;
    logic [7:0] error_code;
    logic control_plane_enable;
    logic bulk_data_enable;
    logic runtime_exec_enable;
    logic zeroize;

    /* verilator lint_off BLKSEQ */
    always #5 clk = ~clk;
    /* verilator lint_on BLKSEQ */

    secure_boot_policy dut (
        .clk(clk),
        .rst_n(rst_n),
        .cmd_valid(cmd_valid),
        .cmd(cmd),
        .root_of_trust_ready(root_of_trust_ready),
        .runtime_measurement_valid(runtime_measurement_valid),
        .iopmp_locked(iopmp_locked),
        .debug_policy_ok(debug_policy_ok),
        .attestation_authorized(attestation_authorized),
        .keys_valid(keys_valid),
        .session_ready(session_ready),
        .session_revoke(session_revoke),
        .fatal_security_error(fatal_security_error),
        .state(state),
        .error_code(error_code),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(runtime_exec_enable),
        .zeroize(zeroize)
    );

    task automatic tick;
        @(posedge clk);
        #1;
    endtask

    task automatic reset_dut;
        rst_n = 1'b0;
        cmd_valid = 1'b0;
        cmd = '0;
        root_of_trust_ready = 1'b0;
        runtime_measurement_valid = 1'b0;
        iopmp_locked = 1'b0;
        debug_policy_ok = 1'b0;
        attestation_authorized = 1'b0;
        keys_valid = 1'b0;
        session_ready = 1'b0;
        session_revoke = 1'b0;
        fatal_security_error = 1'b0;
        repeat (2) tick();
        rst_n = 1'b1;
        tick();
    endtask

    task automatic command(input logic [7:0] value);
        cmd = value;
        cmd_valid = 1'b1;
        tick();
        cmd_valid = 1'b0;
        cmd = '0;
    endtask

    task automatic expect_state(input logic [2:0] expected,
                                input string label_text);
        if (state !== expected)
            $fatal(1, "%s: expected state %0d, got %0d",
                   label_text, expected, state);
        $display("PASS: %s", label_text);
    endtask

    task automatic expect_no_admission(input string label_text);
        if (control_plane_enable || bulk_data_enable || runtime_exec_enable)
            $fatal(1, "%s: an admission output was asserted", label_text);
        $display("PASS: %s", label_text);
    endtask

    task automatic reach_policy_locked;
        command(ENTER_STAGE1);
        expect_state(STAGE1_RUNNING, "ENTER_STAGE1 advances once");
        command(BEGIN_VERIFY);
        expect_state(RUNTIME_VERIFY, "BEGIN_VERIFY advances once");
        root_of_trust_ready = 1'b1;
        runtime_measurement_valid = 1'b1;
        iopmp_locked = 1'b1;
        debug_policy_ok = 1'b1;
        command(RUNTIME_VERIFIED);
        expect_state(POLICY_LOCKED, "verified runtime reaches policy lock");
    endtask

    initial begin
        reset_dut();
        expect_state(RESET_LOCKED, "reset enters RESET_LOCKED");
        expect_no_admission("reset denies all admission");
        if (!zeroize) $fatal(1, "reset state did not request zeroization");

        command(8'h55);
        expect_state(FAIL_STOP, "invalid reset command fails closed");
        command(ENTER_STAGE1);
        expect_state(FAIL_STOP, "FAIL_STOP is sticky");

        reset_dut();
        command(ENTER_STAGE1);
        expect_state(STAGE1_RUNNING,
                     "Stage 1 may run before SDM evidence is qualified");
        expect_no_admission("pre-attestation Stage 1 keeps admission closed");
        if (!zeroize)
            $fatal(1, "pre-attestation Stage 1 released zeroization");
        command(BEGIN_VERIFY);
        expect_state(RUNTIME_VERIFY,
                     "runtime verification may begin before root commit");
        expect_no_admission("runtime verification keeps admission closed");

        reset_dut();
        command(ENTER_STAGE1);
        command(BEGIN_VERIFY);
        command(RUNTIME_VERIFIED);
        expect_state(FAIL_STOP, "missing verification prerequisites fail closed");
        if (error_code != 8'h02)
            $fatal(1, "wrong missing-prerequisite error: %02x", error_code);

        reset_dut();
        reach_policy_locked();
        if (!control_plane_enable || !runtime_exec_enable || bulk_data_enable)
            $fatal(1, "POLICY_LOCKED exposed the wrong admissions");
        $display("PASS: POLICY_LOCKED enables control but not bulk data");

        attestation_authorized = 1'b1;
        keys_valid = 1'b1;
        session_ready = 1'b1;
        tick();
        expect_state(RUN, "all prerequisites enter RUN");
        if (!bulk_data_enable) $fatal(1, "RUN did not enable bulk data");

        keys_valid = 1'b0;
        #1;
        if (bulk_data_enable)
            $fatal(1, "key loss did not remove admission immediately");
        tick();
        expect_state(POLICY_LOCKED, "key loss exits RUN");

        keys_valid = 1'b1;
        tick();
        expect_state(RUN, "restored ready session can re-enter RUN");
        session_ready = 1'b0;
        session_revoke = 1'b1;
        #1;
        if (!zeroize || bulk_data_enable)
            $fatal(1, "revocation did not zeroize and deny immediately");
        tick();
        expect_state(POLICY_LOCKED, "revocation exits RUN");
        session_revoke = 1'b0;

        fatal_security_error = 1'b1;
        tick();
        fatal_security_error = 1'b0;
        expect_state(FAIL_STOP, "fatal error enters FAIL_STOP");
        if (!zeroize) $fatal(1, "FAIL_STOP did not hold zeroization");

        reset_dut();
        reach_policy_locked();
        attestation_authorized = 1'b1;
        keys_valid = 1'b1;
        session_ready = 1'b1;
        tick();
        iopmp_locked = 1'b0;
        #1;
        if (bulk_data_enable)
            $fatal(1, "IOPMP lock loss did not deny immediately");
        tick();
        expect_state(FAIL_STOP, "IOPMP lock loss fails closed");

        reset_dut();
        reach_policy_locked();
        root_of_trust_ready = 1'b0;
        #1;
        expect_no_admission("SDM root loss removes all admission immediately");
        tick();
        expect_state(FAIL_STOP, "SDM root loss after boot fails closed");

        $display("ALL secure_boot_policy TESTS PASSED");
        $finish;
    end
endmodule
