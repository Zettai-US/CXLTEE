// Composition point for secure boot state, I/O admission, and fabric keys.
// All high-bandwidth requests pass through the IOPMP grant output; software
// commands alone can never assert that grant.
`timescale 1ns/1ps

module cxltee_security_boundary #(
    parameter integer IOPMP_ENTRY_COUNT = 4,
    parameter integer SOURCE_WIDTH = 4,
    parameter integer IOPMP_INDEX_WIDTH = $clog2(IOPMP_ENTRY_COUNT)
) (
    input  logic clk,
    input  logic rst_n,

    input  logic boot_mmio_wr_en,
    input  logic [7:0] boot_mmio_addr,
    input  logic [31:0] boot_mmio_wdata,
    output logic [31:0] boot_mmio_rdata,

    input  logic runtime_measurement_valid,
    input  logic debug_policy_ok,
    input  logic attestation_authorized,
    input  logic session_ready,
    input  logic session_revoke,
    input  logic external_fatal_error,

    input  logic iopmp_cfg_write,
    input  logic [IOPMP_INDEX_WIDTH-1:0] iopmp_cfg_index,
    input  logic iopmp_cfg_entry_enable,
    input  logic iopmp_cfg_allow_read,
    input  logic iopmp_cfg_allow_write,
    input  logic [63:0] iopmp_cfg_base,
    input  logic [63:0] iopmp_cfg_limit,
    input  logic [(1<<SOURCE_WIDTH)-1:0] iopmp_cfg_source_mask,
    input  logic iopmp_cfg_lock,

    input  logic key_install_valid,
    input  logic key_install_direction,
    input  logic key_install_next,
    input  logic [255:0] key_install_data,
    output logic key_install_accepted,
    input  logic key_rotate_valid,
    input  logic key_rotate_direction,
    output logic key_rotate_accepted,

    input  logic crypto_direction,
    output logic [255:0] active_key_to_crypto,
    output logic active_key_valid,

    input  logic req_valid,
    input  logic req_write,
    input  logic [SOURCE_WIDTH-1:0] req_source,
    input  logic [63:0] req_address,
    input  logic [31:0] req_length_bytes,
    output logic request_grant,
    output logic request_deny,

    output logic [2:0] policy_state,
    output logic [7:0] policy_error,
    output logic control_plane_enable,
    output logic bulk_data_enable,
    output logic runtime_exec_enable,
    output logic security_zeroize,
    output logic iopmp_locked,
    output logic keys_ready
);
    logic iopmp_config_error;
    logic key_rotation_error;
    logic fatal_security_error;

    assign fatal_security_error = external_fatal_error ||
                                  iopmp_config_error || key_rotation_error;

    secure_boot_control u_boot_control (
        .clk(clk),
        .rst_n(rst_n),
        .mmio_wr_en(boot_mmio_wr_en),
        .mmio_addr(boot_mmio_addr),
        .mmio_wdata(boot_mmio_wdata),
        .mmio_rdata(boot_mmio_rdata),
        .runtime_measurement_valid(runtime_measurement_valid),
        .iopmp_locked(iopmp_locked),
        .debug_policy_ok(debug_policy_ok),
        .attestation_authorized(attestation_authorized),
        .keys_valid(keys_ready),
        .session_ready(session_ready),
        .session_revoke(session_revoke),
        .fatal_security_error(fatal_security_error),
        .policy_state(policy_state),
        .error_code(policy_error),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(runtime_exec_enable),
        .zeroize(security_zeroize)
    );

    cxltee_iopmp #(
        .ENTRY_COUNT(IOPMP_ENTRY_COUNT),
        .SOURCE_WIDTH(SOURCE_WIDTH),
        .ENTRY_INDEX_WIDTH(IOPMP_INDEX_WIDTH)
    ) u_iopmp (
        .clk(clk),
        .rst_n(rst_n),
        .cfg_write(iopmp_cfg_write),
        .cfg_index(iopmp_cfg_index),
        .cfg_entry_enable(iopmp_cfg_entry_enable),
        .cfg_allow_read(iopmp_cfg_allow_read),
        .cfg_allow_write(iopmp_cfg_allow_write),
        .cfg_base(iopmp_cfg_base),
        .cfg_limit(iopmp_cfg_limit),
        .cfg_source_mask(iopmp_cfg_source_mask),
        .cfg_lock(iopmp_cfg_lock),
        .policy_locked(iopmp_locked),
        .config_error(iopmp_config_error),
        .bulk_data_enable(bulk_data_enable),
        .keyed(keys_ready),
        .req_valid(req_valid),
        .req_write(req_write),
        .req_source(req_source),
        .req_address(req_address),
        .req_length_bytes(req_length_bytes),
        .grant(request_grant),
        .deny(request_deny)
    );

    cxltee_key_vault u_key_vault (
        .clk(clk),
        .rst_n(rst_n),
        .install_valid(key_install_valid),
        .install_authorized(control_plane_enable && attestation_authorized),
        .install_direction(key_install_direction),
        .install_next(key_install_next),
        .install_key(key_install_data),
        .install_accepted(key_install_accepted),
        .rotate_valid(key_rotate_valid),
        .rotate_direction(key_rotate_direction),
        .rotate_accepted(key_rotate_accepted),
        .rotation_error(key_rotation_error),
        .security_zeroize(security_zeroize),
        .crypto_direction(crypto_direction),
        .active_key_to_crypto(active_key_to_crypto),
        .active_key_valid(active_key_valid),
        /* verilator lint_off PINCONNECTEMPTY */
        .any_key_valid(),
        /* verilator lint_on PINCONNECTEMPTY */
        .both_active_valid(keys_ready)
    );

`ifndef SYNTHESIS
    property grant_implies_complete_trust;
        @(posedge clk) request_grant |->
            (bulk_data_enable && iopmp_locked && keys_ready &&
             attestation_authorized && session_ready);
    endproperty
    assert property (grant_implies_complete_trust);
`endif
endmodule
