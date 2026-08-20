// Hardware-owned secure-boot policy. Firmware can request only ordered
// transitions; admission remains a function of hardware-observable gates.

`timescale 1ns/1ps

module secure_boot_policy (
    input  logic       clk,
    input  logic       rst_n,
    input  logic       cmd_valid,
    input  logic [7:0] cmd,
    input  logic       root_of_trust_ready,
    input  logic       runtime_measurement_valid,
    input  logic       iopmp_locked,
    input  logic       debug_policy_ok,
    input  logic       attestation_authorized,
    input  logic       keys_valid,
    input  logic       session_ready,
    input  logic       session_revoke,
    input  logic       fatal_security_error,
    output logic [2:0] state,
    output logic [7:0] error_code,
    output logic       control_plane_enable,
    output logic       bulk_data_enable,
    output logic       runtime_exec_enable,
    output logic       zeroize
);
    localparam logic [2:0] RESET_LOCKED   = 3'd0;
    localparam logic [2:0] STAGE1_RUNNING = 3'd1;
    localparam logic [2:0] RUNTIME_VERIFY = 3'd2;
    localparam logic [2:0] POLICY_LOCKED  = 3'd3;
    localparam logic [2:0] RUN            = 3'd4;
    localparam logic [2:0] FAIL_STOP      = 3'd5;

    localparam logic [7:0] ENTER_STAGE1     = 8'h01;
    localparam logic [7:0] BEGIN_VERIFY     = 8'h02;
    localparam logic [7:0] RUNTIME_VERIFIED = 8'h03;
    localparam logic [7:0] FORCE_FAIL       = 8'h7f;

    localparam logic [7:0] ERR_NONE         = 8'h00;
    localparam logic [7:0] ERR_TRANSITION   = 8'h01;
    localparam logic [7:0] ERR_PRECONDITION = 8'h02;
    localparam logic [7:0] ERR_FATAL        = 8'h03;

    logic persistent_preconditions;
    logic run_preconditions;

    assign persistent_preconditions = root_of_trust_ready &&
                                      runtime_measurement_valid &&
                                      iopmp_locked && debug_policy_ok;
    assign run_preconditions = persistent_preconditions &&
                               attestation_authorized &&
                               keys_valid && session_ready;

    assign runtime_exec_enable = root_of_trust_ready &&
                                 ((state == POLICY_LOCKED) || (state == RUN));
    assign control_plane_enable = root_of_trust_ready &&
                                  ((state == POLICY_LOCKED) || (state == RUN));
    assign bulk_data_enable = (state == RUN) && run_preconditions &&
                              !session_revoke && !fatal_security_error;
    /*
     * Stage 1 is the component that obtains and verifies SDM evidence, so it
     * must be allowed to execute before root_of_trust_ready can exist.  That
     * bootstrap permission is not data-path admission: key state remains
     * continuously zeroized until the verified runtime reaches POLICY_LOCKED.
     */
    assign zeroize = ((state != POLICY_LOCKED) && (state != RUN)) ||
                     !root_of_trust_ready || session_revoke ||
                     fatal_security_error;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= RESET_LOCKED;
            error_code <= ERR_NONE;
        end else if (fatal_security_error) begin
            state <= FAIL_STOP;
            error_code <= ERR_FATAL;
        end else if (((state == POLICY_LOCKED) || (state == RUN)) &&
                     !root_of_trust_ready) begin
            state <= FAIL_STOP;
            error_code <= ERR_PRECONDITION;
        end else begin
            case (state)
                RESET_LOCKED: begin
                    if (cmd_valid) begin
                        if (cmd == ENTER_STAGE1) begin
                            state <= STAGE1_RUNNING;
                        end else begin
                            state <= FAIL_STOP;
                            error_code <= ERR_TRANSITION;
                        end
                    end
                end

                STAGE1_RUNNING: begin
                    if (cmd_valid) begin
                        if (cmd == BEGIN_VERIFY) begin
                            state <= RUNTIME_VERIFY;
                        end else begin
                            state <= FAIL_STOP;
                            error_code <= ERR_TRANSITION;
                        end
                    end
                end

                RUNTIME_VERIFY: begin
                    if (cmd_valid) begin
                        if (cmd == FORCE_FAIL) begin
                            state <= FAIL_STOP;
                            error_code <= ERR_FATAL;
                        end else if (cmd != RUNTIME_VERIFIED) begin
                            state <= FAIL_STOP;
                            error_code <= ERR_TRANSITION;
                        end else if (!persistent_preconditions) begin
                            state <= FAIL_STOP;
                            error_code <= ERR_PRECONDITION;
                        end else begin
                            state <= POLICY_LOCKED;
                        end
                    end
                end

                POLICY_LOCKED: begin
                    if (!persistent_preconditions) begin
                        state <= FAIL_STOP;
                        error_code <= ERR_PRECONDITION;
                    end else if (cmd_valid) begin
                        state <= FAIL_STOP;
                        error_code <= (cmd == FORCE_FAIL) ?
                                      ERR_FATAL : ERR_TRANSITION;
                    end else if (run_preconditions) begin
                        state <= RUN;
                    end
                end

                RUN: begin
                    if (!persistent_preconditions) begin
                        state <= FAIL_STOP;
                        error_code <= ERR_PRECONDITION;
                    end else if (cmd_valid) begin
                        state <= FAIL_STOP;
                        error_code <= (cmd == FORCE_FAIL) ?
                                      ERR_FATAL : ERR_TRANSITION;
                    end else if (session_revoke || !keys_valid ||
                                 !session_ready ||
                                 !attestation_authorized) begin
                        state <= POLICY_LOCKED;
                    end
                end

                FAIL_STOP: begin
                    state <= FAIL_STOP;
                end

                default: begin
                    state <= FAIL_STOP;
                    error_code <= ERR_FATAL;
                end
            endcase
        end
    end
endmodule
