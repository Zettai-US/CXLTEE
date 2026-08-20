`timescale 1ns/1ps

module tb_cxltee_sdm_root_gate;
    logic clk = 1'b0;
    logic rst_n = 1'b0;
    logic sdm_evidence_valid = 1'b0;
    logic configuration_authenticated = 1'b0;
    logic production_lifecycle = 1'b0;
    logic debug_locked = 1'b0;
    logic [383:0] configuration_measurement = '0;
    logic stage1_evidence_commit = 1'b0;
    logic stage1_configuration_authenticated = 1'b0;
    logic stage1_production_lifecycle = 1'b0;
    logic stage1_debug_locked = 1'b0;
    logic [383:0] stage1_configuration_measurement = '0;
    logic root_of_trust_ready;
    logic evidence_seen;
    logic root_lost;
    logic [383:0] configuration_measurement_latched;

    /* verilator lint_off BLKSEQ */
    always #5 clk = ~clk;
    /* verilator lint_on BLKSEQ */

    cxltee_sdm_root_gate dut (
        .clk(clk),
        .rst_n(rst_n),
        .sdm_evidence_valid(sdm_evidence_valid),
        .configuration_authenticated(configuration_authenticated),
        .production_lifecycle(production_lifecycle),
        .debug_locked(debug_locked),
        .configuration_measurement(configuration_measurement),
        .stage1_evidence_commit(stage1_evidence_commit),
        .stage1_configuration_authenticated(
            stage1_configuration_authenticated),
        .stage1_production_lifecycle(stage1_production_lifecycle),
        .stage1_debug_locked(stage1_debug_locked),
        .stage1_configuration_measurement(
            stage1_configuration_measurement),
        .root_of_trust_ready(root_of_trust_ready),
        .evidence_seen(evidence_seen),
        .root_lost(root_lost),
        .configuration_measurement_latched(configuration_measurement_latched)
    );

    task automatic tick;
        @(posedge clk);
        #1;
    endtask

    task automatic check(input logic condition, input string label_text);
        if (!condition)
            $fatal(1, "FAIL: %s", label_text);
        $display("PASS: %s", label_text);
    endtask

    task automatic reset_dut;
        rst_n = 1'b0;
        sdm_evidence_valid = 1'b0;
        configuration_authenticated = 1'b0;
        production_lifecycle = 1'b0;
        debug_locked = 1'b0;
        configuration_measurement = '0;
        stage1_evidence_commit = 1'b0;
        stage1_configuration_authenticated = 1'b0;
        stage1_production_lifecycle = 1'b0;
        stage1_debug_locked = 1'b0;
        stage1_configuration_measurement = '0;
        repeat (2) tick();
        rst_n = 1'b1;
        tick();
    endtask

    initial begin
        logic [383:0] measurement_a;
        logic [383:0] measurement_b;

        measurement_a = {12{32'h0123_4567}};
        measurement_b = {12{32'h89ab_cdef}};

        reset_dut();
        check(!root_of_trust_ready && !evidence_seen && !root_lost,
               "reset starts without a trusted root");

        sdm_evidence_valid = 1'b1;
        configuration_authenticated = 1'b1;
        production_lifecycle = 1'b1;
        debug_locked = 1'b1;
        tick();
        check(!root_of_trust_ready && !evidence_seen,
               "zero configuration measurement is rejected");

        configuration_measurement = measurement_a;
        #1;
        check(!root_of_trust_ready,
               "raw pins do not bypass one-cycle evidence capture");
        tick();
        check(root_of_trust_ready && evidence_seen && !root_lost,
               "complete production evidence qualifies the root");
        check(configuration_measurement_latched == measurement_a,
               "qualified measurement is retained for attestation");

        configuration_measurement = measurement_b;
        #1;
        check(!root_of_trust_ready,
               "measurement mutation removes readiness immediately");
        tick();
        check(root_lost && !root_of_trust_ready,
               "measurement mutation latches root loss");

        configuration_measurement = measurement_a;
        tick();
        check(root_lost && !root_of_trust_ready,
               "root loss is sticky until reset");

        reset_dut();
        configuration_measurement = measurement_a;
        sdm_evidence_valid = 1'b1;
        configuration_authenticated = 1'b1;
        production_lifecycle = 1'b1;
        debug_locked = 1'b1;
        tick();
        check(root_of_trust_ready, "root can qualify after a cold reset");

        debug_locked = 1'b0;
        #1;
        check(!root_of_trust_ready,
               "debug unlock removes readiness combinationally");
        tick();
        check(root_lost && !root_of_trust_ready,
               "debug unlock latches root loss");

        reset_dut();
        stage1_configuration_measurement = measurement_a;
        stage1_configuration_authenticated = 1'b1;
        stage1_production_lifecycle = 1'b1;
        stage1_debug_locked = 1'b1;
        stage1_evidence_commit = 1'b1;
        tick();
        stage1_evidence_commit = 1'b0;
        check(root_of_trust_ready && evidence_seen && !root_lost &&
              configuration_measurement_latched == measurement_a,
              "verified Stage 1 evidence qualifies a persistent boot root");

        stage1_configuration_measurement = measurement_b;
        tick();
        check(root_of_trust_ready && !root_lost,
              "post-commit staging writes cannot mutate the qualified root");
        stage1_evidence_commit = 1'b1;
        tick();
        stage1_evidence_commit = 1'b0;
        check(root_lost && !root_of_trust_ready,
              "a second Stage 1 root commit fails closed until reset");

        reset_dut();
        stage1_configuration_measurement = measurement_a;
        stage1_configuration_authenticated = 1'b1;
        stage1_evidence_commit = 1'b1;
        tick();
        stage1_evidence_commit = 1'b0;
        check(root_lost && !root_of_trust_ready && !evidence_seen,
              "incomplete Stage 1 evidence fails closed");

        $display("ALL cxltee_sdm_root_gate TESTS PASSED");
        $finish;
    end
endmodule
