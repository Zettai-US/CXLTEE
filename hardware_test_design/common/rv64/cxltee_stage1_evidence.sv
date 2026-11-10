// Hardware latch boundary between trusted Stage 1 decisions and the runtime
// policy FSM. Boot evidence is write-once for the reset epoch. GPU attestation
// is bound to a concrete session and is revocable without rewriting boot state.
`timescale 1ns/1ps

module cxltee_stage1_evidence (
    input  logic         clk,
    input  logic         rst_n,
    input  logic [2:0]   policy_state,

    input  logic         measurement_commit,
    input  logic [383:0] measurement_digest_in,
    input  logic [31:0]  security_version_in,
    input  logic         debug_commit,
    input  logic         debug_allow,

    input  logic         attestation_commit,
    input  logic         attestation_allow,
    input  logic [63:0]  attested_session_id,
    input  logic [63:0]  current_session_id,
    input  logic         session_revoke,
    input  logic         security_zeroize,
    input  logic         scrub_request,
    input  logic         scrub_epoch,

    output logic         runtime_measurement_valid,
    output logic [383:0] runtime_measurement_digest,
    output logic [31:0]  runtime_security_version,
    output logic         debug_policy_ok,
    output logic         attestation_authorized,
    output logic [63:0]  authorized_session_id,
    output logic         evidence_error,
    output logic         runtime_evidence_current,
    output logic         runtime_evidence_epoch,
    output logic         scrub_done,
    output logic         scrub_ack_epoch
);
    localparam logic [2:0] RUNTIME_VERIFY = 3'd2;
    localparam logic [2:0] POLICY_LOCKED = 3'd3;
    localparam logic [2:0] RUN = 3'd4;

    logic measurement_locked;
    logic debug_locked;
    logic measurement_epoch;
    logic debug_epoch;
    wire scrub_pending = scrub_epoch != scrub_ack_epoch;

    assign runtime_evidence_current = measurement_locked && debug_locked &&
        runtime_measurement_valid && !evidence_error &&
        !scrub_pending && !scrub_request &&
        measurement_epoch == scrub_ack_epoch &&
        debug_epoch == scrub_ack_epoch;
    assign runtime_evidence_epoch = measurement_epoch;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            measurement_locked <= 1'b0;
            debug_locked <= 1'b0;
            measurement_epoch <= 1'b0;
            debug_epoch <= 1'b0;
            runtime_measurement_valid <= 1'b0;
            runtime_measurement_digest <= '0;
            runtime_security_version <= '0;
            debug_policy_ok <= 1'b0;
            attestation_authorized <= 1'b0;
            authorized_session_id <= '0;
            evidence_error <= 1'b0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else if (scrub_pending) begin
            // Epoch mismatch closes live authority immediately. Immutable
            // measurement/debug policy remains latched across teardown.
            attestation_authorized <= 1'b0;
            authorized_session_id <= '0;
            evidence_error <= 1'b0;
            scrub_done <= 1'b0;
            if (scrub_request) begin
                scrub_ack_epoch <= scrub_epoch;
                scrub_done <= 1'b1;
            end
        end else if (scrub_request) begin
            attestation_authorized <= 1'b0;
            authorized_session_id <= '0;
            evidence_error <= 1'b0;
        end else begin
            if (measurement_commit) begin
                if (policy_state != RUNTIME_VERIFY ||
                    measurement_digest_in == '0 || evidence_error) begin
                    evidence_error <= 1'b1;
                end else if (measurement_locked) begin
                    // Retained evidence may be reused exactly once after a
                    // completed scrub advances the serialized boot epoch.
                    // Reuse is compare-only: retained identity never changes.
                    if (measurement_epoch == scrub_ack_epoch ||
                        measurement_digest_in != runtime_measurement_digest ||
                        security_version_in != runtime_security_version) begin
                        evidence_error <= 1'b1;
                    end else begin
                        measurement_epoch <= scrub_ack_epoch;
                    end
                end else begin
                    measurement_locked <= 1'b1;
                    measurement_epoch <= scrub_ack_epoch;
                    runtime_measurement_valid <= 1'b1;
                    runtime_measurement_digest <= measurement_digest_in;
                    runtime_security_version <= security_version_in;
                end
            end

            if (debug_commit) begin
                if (policy_state != RUNTIME_VERIFY || evidence_error) begin
                    evidence_error <= 1'b1;
                end else if (debug_locked) begin
                    if (debug_epoch == scrub_ack_epoch ||
                        debug_allow != debug_policy_ok) begin
                        evidence_error <= 1'b1;
                    end else begin
                        debug_epoch <= scrub_ack_epoch;
                    end
                end else begin
                    debug_locked <= 1'b1;
                    debug_epoch <= scrub_ack_epoch;
                    debug_policy_ok <= debug_allow;
                end
            end

            if (session_revoke || security_zeroize) begin
                attestation_authorized <= 1'b0;
                authorized_session_id <= '0;
            end else if (attestation_commit) begin
                if (policy_state != POLICY_LOCKED && policy_state != RUN) begin
                    evidence_error <= 1'b1;
                    attestation_authorized <= 1'b0;
                    authorized_session_id <= '0;
                end else if (!attestation_allow) begin
                    attestation_authorized <= 1'b0;
                    authorized_session_id <= '0;
                end else if (current_session_id == 0 ||
                             attested_session_id != current_session_id) begin
                    evidence_error <= 1'b1;
                    attestation_authorized <= 1'b0;
                    authorized_session_id <= '0;
                end else begin
                    attestation_authorized <= 1'b1;
                    authorized_session_id <= current_session_id;
                end
            end
        end
    end

`ifndef SYNTHESIS
    property measurement_is_immutable;
        // Reset begins a new boot-evidence epoch and legitimately clears the
        // digest. Do not carry a previous epoch's stability obligation across it.
        @(posedge clk) disable iff (!rst_n)
            measurement_locked && !measurement_commit |=>
            $stable(runtime_measurement_digest) &&
            $stable(runtime_security_version);
    endproperty
    assert property (measurement_is_immutable);

    property authorization_is_session_bound;
        @(posedge clk) attestation_authorized |->
            (authorized_session_id != 0 &&
             authorized_session_id == current_session_id);
    endproperty
    assert property (authorization_is_session_bound);

    // Simulation history is valid only after one active edge in this reset
    // epoch, including resets that assert between sampled clock edges.
    logic scrub_checker_active;
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) scrub_checker_active <= 1'b0;
        else scrub_checker_active <= 1'b1;
    end
    assert property (@(posedge clk) disable iff (!rst_n)
        scrub_checker_active &&
        $past(scrub_request && scrub_epoch != scrub_ack_epoch) |->
        scrub_done && scrub_ack_epoch == scrub_epoch &&
        !attestation_authorized && authorized_session_id == 0 &&
        !evidence_error);

    assert property (@(posedge clk) runtime_evidence_current |->
        runtime_measurement_valid && !evidence_error &&
        measurement_epoch == debug_epoch &&
        runtime_evidence_epoch == scrub_ack_epoch);
`endif
endmodule
