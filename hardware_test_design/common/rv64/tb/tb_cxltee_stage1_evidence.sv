`timescale 1ns/1ps

module tb_cxltee_stage1_evidence;
    logic clk = 0;
    logic rst_n = 0;
    always #5 clk <= ~clk;

    logic [2:0] policy_state;
    logic measurement_commit;
    logic [383:0] measurement_digest_in;
    logic [31:0] security_version_in;
    logic debug_commit;
    logic debug_allow;
    logic attestation_commit;
    logic attestation_allow;
    logic [63:0] attested_session_id;
    logic [63:0] current_session_id;
    logic session_revoke;
    logic security_zeroize;
    logic runtime_measurement_valid;
    logic [383:0] runtime_measurement_digest;
    logic [31:0] runtime_security_version;
    logic debug_policy_ok;
    logic attestation_authorized;
    logic [63:0] authorized_session_id;
    logic evidence_error;

    localparam logic [2:0] RESET_LOCKED = 3'd0;
    localparam logic [2:0] RUNTIME_VERIFY = 3'd2;
    localparam logic [2:0] POLICY_LOCKED = 3'd3;
    localparam logic [2:0] RUN = 3'd4;

    cxltee_stage1_evidence dut (.*);

    task automatic check(input logic condition, input string name);
        if (!condition) begin
            $error("FAIL: %s", name);
            $fatal(1);
        end
        $display("PASS: %s", name);
    endtask

    task automatic pulse_measurement;
        @(negedge clk); measurement_commit = 1;
        @(negedge clk); measurement_commit = 0;
    endtask

    task automatic pulse_debug(input logic allow);
        @(negedge clk); debug_allow = allow; debug_commit = 1;
        @(negedge clk); debug_commit = 0;
    endtask

    task automatic pulse_attestation(input logic allow,
                                     input logic [63:0] reported_session);
        @(negedge clk);
        attestation_allow = allow;
        attested_session_id = reported_session;
        attestation_commit = 1;
        @(negedge clk); attestation_commit = 0;
    endtask

    initial begin
        policy_state = RESET_LOCKED;
        measurement_commit = 0;
        measurement_digest_in = 384'h123456;
        security_version_in = 32'd7;
        debug_commit = 0;
        debug_allow = 0;
        attestation_commit = 0;
        attestation_allow = 0;
        attested_session_id = 0;
        current_session_id = 64'h55aa;
        session_revoke = 0;
        security_zeroize = 0;

        repeat (2) @(negedge clk);
        rst_n = 1;
        #1;
        check(!runtime_measurement_valid && !debug_policy_ok &&
              !attestation_authorized && !evidence_error,
              "reset denies all evidence");

        policy_state = RUNTIME_VERIFY;
        pulse_measurement();
        #1;
        check(runtime_measurement_valid &&
              runtime_measurement_digest == 384'h123456 &&
              runtime_security_version == 7,
              "runtime measurement latches exactly in verify state");
        pulse_debug(1);
        #1;
        check(debug_policy_ok && !evidence_error,
              "approved debug lifecycle latches once");

        policy_state = POLICY_LOCKED;
        pulse_attestation(1, 64'h55aa);
        #1;
        check(attestation_authorized && authorized_session_id == 64'h55aa,
              "attestation authorization binds current session");
        policy_state = RUN;
        session_revoke = 1;
        @(negedge clk); session_revoke = 0;
        #1;
        check(!attestation_authorized && authorized_session_id == 0,
              "session revoke clears only session evidence");
        check(runtime_measurement_valid && debug_policy_ok,
              "session revoke preserves immutable boot evidence");

        security_zeroize = 1;
        @(negedge clk); security_zeroize = 0;
        check(!attestation_authorized,
              "security zeroize keeps session authorization cleared");

        @(negedge clk); rst_n = 0;
        @(negedge clk); rst_n = 1;
        policy_state = RESET_LOCKED;
        pulse_measurement();
        #1;
        check(evidence_error && !runtime_measurement_valid,
              "out-of-order measurement commit fails closed");

        @(negedge clk); rst_n = 0;
        @(negedge clk); rst_n = 1;
        policy_state = RUNTIME_VERIFY;
        measurement_digest_in = 0;
        pulse_measurement();
        #1;
        check(evidence_error && !runtime_measurement_valid,
              "zero runtime measurement is rejected");

        @(negedge clk); rst_n = 0;
        @(negedge clk); rst_n = 1;
        policy_state = POLICY_LOCKED;
        current_session_id = 64'h55aa;
        pulse_attestation(1, 64'h55ab);
        #1;
        check(evidence_error && !attestation_authorized,
              "attestation for another session is rejected");

        @(negedge clk); rst_n = 0;
        @(negedge clk); rst_n = 1;
        policy_state = POLICY_LOCKED;
        current_session_id = 64'h55aa;
        pulse_attestation(0, 64'h55aa);
        #1;
        check(!evidence_error && !attestation_authorized,
              "negative attestation is a clean denial");

        $display("ALL cxltee_stage1_evidence TESTS PASSED");
        $finish;
    end
endmodule
