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

    output logic         runtime_measurement_valid,
    output logic [383:0] runtime_measurement_digest,
    output logic [31:0]  runtime_security_version,
    output logic         debug_policy_ok,
    output logic         attestation_authorized,
    output logic [63:0]  authorized_session_id,
    output logic         evidence_error
);
    localparam logic [2:0] RUNTIME_VERIFY = 3'd2;
    localparam logic [2:0] POLICY_LOCKED = 3'd3;
    localparam logic [2:0] RUN = 3'd4;

    logic measurement_locked;
    logic debug_locked;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            measurement_locked <= 1'b0;
            debug_locked <= 1'b0;
            runtime_measurement_valid <= 1'b0;
            runtime_measurement_digest <= '0;
            runtime_security_version <= '0;
            debug_policy_ok <= 1'b0;
            attestation_authorized <= 1'b0;
            authorized_session_id <= '0;
            evidence_error <= 1'b0;
        end else begin
            if (measurement_commit) begin
                if (policy_state != RUNTIME_VERIFY || measurement_locked ||
                    measurement_digest_in == '0) begin
                    evidence_error <= 1'b1;
                end else begin
                    measurement_locked <= 1'b1;
                    runtime_measurement_valid <= 1'b1;
                    runtime_measurement_digest <= measurement_digest_in;
                    runtime_security_version <= security_version_in;
                end
            end

            if (debug_commit) begin
                if (policy_state != RUNTIME_VERIFY || debug_locked) begin
                    evidence_error <= 1'b1;
                end else begin
                    debug_locked <= 1'b1;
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
        @(posedge clk) measurement_locked && !measurement_commit |=>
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
`endif
endmodule
