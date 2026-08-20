// Composition boundary for frozen boot-policy MMIO and the policy FSM.

`timescale 1ns/1ps

module secure_boot_control (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        mmio_wr_en,
    input  logic [7:0]  mmio_addr,
    input  logic [31:0] mmio_wdata,
    output logic [31:0] mmio_rdata,
    input  logic        root_of_trust_ready,
    input  logic        runtime_measurement_valid,
    input  logic        iopmp_locked,
    input  logic        debug_policy_ok,
    input  logic        attestation_authorized,
    input  logic        keys_valid,
    input  logic        session_ready,
    input  logic        session_revoke,
    input  logic        fatal_security_error,
    output logic [2:0]  policy_state,
    output logic [7:0]  error_code,
    output logic        control_plane_enable,
    output logic        bulk_data_enable,
    output logic        runtime_exec_enable,
    output logic        zeroize
);
    logic       cmd_valid;
    logic [7:0] cmd;

    secure_boot_mmio u_mmio (
        .clk(clk),
        .rst_n(rst_n),
        .wr_en(mmio_wr_en),
        .addr(mmio_addr),
        .wdata(mmio_wdata),
        .rdata(mmio_rdata),
        .cmd_valid(cmd_valid),
        .cmd(cmd),
        .policy_state(policy_state),
        .error_code(error_code),
        .root_of_trust_ready(root_of_trust_ready),
        .zeroize(zeroize),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(runtime_exec_enable)
    );

    secure_boot_policy u_policy (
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
        .state(policy_state),
        .error_code(error_code),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(runtime_exec_enable),
        .zeroize(zeroize)
    );
endmodule
