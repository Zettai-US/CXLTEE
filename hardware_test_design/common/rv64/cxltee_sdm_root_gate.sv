// Latch Stage1 or hard-security decisions; this block cannot manufacture trust.
// Default images require authenticated SDM evidence. Explicit managed images
// label operator-controlled UID/local-measurement evidence as a separate mode.
`timescale 1ns/1ps

module cxltee_sdm_root_gate #(
    // A distinct, opt-in image for operator-controlled enrollment. This mode
    // does not assert manufacturer attestation, production fuses or debug lock.
    parameter bit ALLOW_MANAGED_DEPLOYMENT = 1'b0
) (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         sdm_evidence_valid,
    input  logic         configuration_authenticated,
    input  logic         production_lifecycle,
    input  logic         debug_locked,
    input  logic [383:0] configuration_measurement,
    // One-cycle Stage1 decision: verified SDM signature/certificate/policy in
    // the default profile, or a UID-bound local measurement under a controlled
    // loader in managed mode. Authority stays immutable for the reset epoch.
    input  logic         stage1_evidence_commit,
    input  logic         stage1_configuration_authenticated,
    input  logic         stage1_production_lifecycle,
    input  logic         stage1_debug_locked,
    input  logic         stage1_managed_deployment,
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
    output logic         root_refresh_current,
    output logic         managed_deployment_latched
);
    logic hard_evidence_valid;
    logic stage1_evidence_valid;
    logic hard_measurement_matches;
    logic evidence_source_hard;

    assign hard_evidence_valid = sdm_evidence_valid &&
                                 configuration_authenticated &&
                                 production_lifecycle && debug_locked &&
                                 (|configuration_measurement);
    // The two profiles are mutually exclusive. Managed firmware cannot set
    // production flags, and the production image never accepts managed claims.
    assign stage1_evidence_valid = stage1_evidence_commit &&
        (|stage1_configuration_measurement) &&
        ((!stage1_managed_deployment && stage1_configuration_authenticated &&
          stage1_production_lifecycle && stage1_debug_locked) ||
         (ALLOW_MANAGED_DEPLOYMENT && stage1_managed_deployment &&
          !stage1_configuration_authenticated && !stage1_production_lifecycle &&
          !stage1_debug_locked));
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
            managed_deployment_latched <= 1'b0;
            fresh_root_generation <= '0;
            configuration_measurement_latched <= '0;
        end else if (!evidence_seen) begin
            if (stage1_evidence_commit) begin
                if (stage1_evidence_valid &&
                    current_boot_generation == 0 &&
                    stage1_evidence_generation == 0) begin
                    evidence_seen <= 1'b1;
                    evidence_source_hard <= 1'b0;
                    managed_deployment_latched <= stage1_managed_deployment;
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
                    stage1_managed_deployment == managed_deployment_latched &&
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
