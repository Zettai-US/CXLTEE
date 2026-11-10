// Fail-safe consumer for production SDM/configuration security evidence.
// The inputs must come from a hard or independently authenticated boundary;
// this block validates and latches evidence but cannot manufacture trust.
`timescale 1ns/1ps

module cxltee_sdm_root_gate (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         sdm_evidence_valid,
    input  logic         configuration_authenticated,
    input  logic         production_lifecycle,
    input  logic         debug_locked,
    input  logic [383:0] configuration_measurement,
    // One-cycle decision from the authenticated Stage 1 verifier. The
    // verifier has already checked the SDM signature/certificate/policy; this
    // block makes that decision immutable for the reset epoch.
    input  logic         stage1_evidence_commit,
    input  logic         stage1_configuration_authenticated,
    input  logic         stage1_production_lifecycle,
    input  logic         stage1_debug_locked,
    input  logic [383:0] stage1_configuration_measurement,
    input  logic [31:0]  stage1_evidence_generation,
    input  logic [31:0]  current_boot_generation,
    input  logic         root_refresh_authorized,
    output logic         root_of_trust_ready,
    output logic         evidence_seen,
    output logic         root_lost,
    output logic [383:0] configuration_measurement_latched,
    output logic         fresh_root_generation_valid,
    output logic [31:0]  fresh_root_generation,
    output logic         root_refresh_current
);
    logic hard_evidence_valid;
    logic stage1_evidence_valid;
    logic hard_measurement_matches;
    logic evidence_source_hard;

    assign hard_evidence_valid = sdm_evidence_valid &&
                                 configuration_authenticated &&
                                 production_lifecycle && debug_locked &&
                                 (|configuration_measurement);
    assign stage1_evidence_valid = stage1_evidence_commit &&
                                   stage1_configuration_authenticated &&
                                   stage1_production_lifecycle &&
                                   stage1_debug_locked &&
                                   (|stage1_configuration_measurement);
    assign hard_measurement_matches = configuration_measurement ==
                                      configuration_measurement_latched;
    assign root_of_trust_ready = evidence_seen && !root_lost &&
                                 (!evidence_source_hard ||
                                  (hard_evidence_valid &&
                                   hard_measurement_matches));
    assign fresh_root_generation_valid = evidence_seen && !root_lost;
    assign root_refresh_current = fresh_root_generation_valid &&
                                  fresh_root_generation ==
                                      current_boot_generation;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            evidence_seen <= 1'b0;
            root_lost <= 1'b0;
            evidence_source_hard <= 1'b0;
            fresh_root_generation <= '0;
            configuration_measurement_latched <= '0;
        end else if (!evidence_seen) begin
            if (stage1_evidence_commit) begin
                if (stage1_evidence_valid &&
                    current_boot_generation == 0 &&
                    stage1_evidence_generation == 0) begin
                    evidence_seen <= 1'b1;
                    evidence_source_hard <= 1'b0;
                    configuration_measurement_latched <=
                        stage1_configuration_measurement;
                    fresh_root_generation <= stage1_evidence_generation;
                end else begin
                    root_lost <= 1'b1;
                end
            end else if (hard_evidence_valid) begin
                if (current_boot_generation == 0) begin
                    evidence_seen <= 1'b1;
                    evidence_source_hard <= 1'b1;
                    configuration_measurement_latched <=
                        configuration_measurement;
                    fresh_root_generation <= 0;
                end else begin
                    root_lost <= 1'b1;
                end
            end
        end else begin
            if (stage1_evidence_commit) begin
                if (root_refresh_authorized && stage1_evidence_valid &&
                    stage1_evidence_generation == current_boot_generation &&
                    stage1_evidence_generation != fresh_root_generation &&
                    stage1_configuration_measurement ==
                        configuration_measurement_latched)
                    fresh_root_generation <= stage1_evidence_generation;
                else
                    root_lost <= 1'b1;
            end else if (evidence_source_hard &&
                         (!hard_evidence_valid || !hard_measurement_matches))
                root_lost <= 1'b1;
        end
    end

`ifndef SYNTHESIS
    property ready_has_complete_evidence;
        @(posedge clk) root_of_trust_ready |->
            (evidence_seen && !root_lost &&
             (!evidence_source_hard ||
              (sdm_evidence_valid && configuration_authenticated &&
               production_lifecycle && debug_locked &&
               (|configuration_measurement) &&
               hard_measurement_matches)));
    endproperty
    assert property (ready_has_complete_evidence);

    property lost_is_sticky;
        @(posedge clk) disable iff (!rst_n) root_lost |=> root_lost;
    endproperty
    assert property (lost_is_sticky);

    property refresh_proof_matches_current_generation;
        @(posedge clk) root_refresh_current |->
            (fresh_root_generation_valid &&
             fresh_root_generation == current_boot_generation);
    endproperty
    assert property (refresh_proof_matches_current_generation);
`endif
endmodule
