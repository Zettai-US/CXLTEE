// Composed Stage 1 trust controller: frozen CSRs, immutable evidence,
// secure-boot policy, lock-once IOPMP, and write-only active/next key vault.
`timescale 1ns/1ps

module cxltee_trust_control (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         boot_wr_en,
    input  logic [7:0]   boot_addr,
    input  logic [31:0]  boot_wdata,
    output logic [31:0]  boot_rdata,
    input  logic         trust_wr_en,
    input  logic         trust_rd_en,
    input  logic [11:0]  trust_addr,
    input  logic [31:0]  trust_wdata,
    output logic [31:0]  trust_rdata,

    // Attestation courier host BAR view. Place avmm_cdc_bridge before this
    // port when the BAR clock differs from clk.
    input  logic [11:0]  attest_host_address,
    input  logic         attest_host_write,
    input  logic         attest_host_read,
    input  logic [63:0]  attest_host_writedata,
    input  logic [7:0]   attest_host_byteenable,
    output logic         attest_host_waitrequest,
    output logic [63:0]  attest_host_readdata,
    output logic         attest_host_readdatavalid,

    // Rocket-local 64-bit MMIO view used by sb_attestation_send_recv().
    input  logic [11:0]  attest_fw_address,
    input  logic         attest_fw_write,
    input  logic         attest_fw_read,
    input  logic [63:0]  attest_fw_writedata,
    input  logic [7:0]   attest_fw_byteenable,
    output logic         attest_fw_waitrequest,
    output logic [63:0]  attest_fw_readdata,
    output logic         attest_fw_readdatavalid,

    input  logic [63:0]  current_session_id,
    input  logic         session_ready,
    input  logic         session_revoke,
    input  logic         external_fatal_error,
    input  logic         crypto_direction,
    output logic [255:0] active_key_to_crypto,
    output logic         active_key_valid,

    input  logic         req_valid,
    input  logic         req_write,
    input  logic [3:0]   req_source,
    input  logic [63:0]  req_address,
    input  logic [31:0]  req_length_bytes,
    output logic         request_grant,
    output logic         request_deny,

    output logic [2:0]   policy_state,
    output logic [7:0]   policy_error,
    output logic         control_plane_enable,
    output logic         bulk_data_enable,
    output logic         runtime_exec_enable,
    output logic         security_zeroize,
    output logic         iopmp_locked,
    output logic         keys_ready,
    output logic [383:0] runtime_measurement_digest,
    output logic [31:0]  runtime_security_version,
    output logic [63:0]  authorized_session_id
);
    logic measurement_commit;
    logic [383:0] measurement_digest;
    logic [31:0] security_version;
    logic debug_commit, debug_allow;
    logic attestation_commit, attestation_allow;
    logic [63:0] attested_session_id;
    logic runtime_measurement_valid;
    logic debug_policy_ok;
    logic attestation_authorized;
    logic evidence_error;

    logic iopmp_cfg_write, iopmp_cfg_entry_enable, iopmp_cfg_lock;
    logic iopmp_cfg_allow_read, iopmp_cfg_allow_write;
    logic [1:0] iopmp_cfg_index;
    logic [63:0] iopmp_cfg_base, iopmp_cfg_limit;
    logic [15:0] iopmp_cfg_source_mask;
    logic key_install_valid, key_install_direction, key_install_next;
    logic [255:0] key_install_data;
    logic key_rotate_valid, key_rotate_direction;
    logic attest_req_pending, attest_req_consume;
    logic [11:0] attest_req_length, attest_req_read_address;
    logic [63:0] attest_req_read_data;
    logic attest_resp_write, attest_resp_publish, attest_resp_pending;
    logic [11:0] attest_resp_write_address, attest_resp_publish_length;
    logic [63:0] attest_resp_write_data;
    logic [7:0] attest_resp_write_byteenable;
    logic attest_mailbox_error;

    cxltee_stage1_mmio u_stage1_mmio (
        .clk(clk), .rst_n(rst_n),
        .wr_en(trust_wr_en), .rd_en(trust_rd_en),
        .addr(trust_addr), .wdata(trust_wdata), .rdata(trust_rdata),
        .measurement_commit(measurement_commit),
        .measurement_digest(measurement_digest),
        .security_version(security_version),
        .debug_commit(debug_commit), .debug_allow(debug_allow),
        .attestation_commit(attestation_commit),
        .attestation_allow(attestation_allow),
        .attested_session_id(attested_session_id),
        .iopmp_cfg_write(iopmp_cfg_write),
        .iopmp_cfg_index(iopmp_cfg_index),
        .iopmp_cfg_entry_enable(iopmp_cfg_entry_enable),
        .iopmp_cfg_allow_read(iopmp_cfg_allow_read),
        .iopmp_cfg_allow_write(iopmp_cfg_allow_write),
        .iopmp_cfg_base(iopmp_cfg_base),
        .iopmp_cfg_limit(iopmp_cfg_limit),
        .iopmp_cfg_source_mask(iopmp_cfg_source_mask),
        .iopmp_cfg_lock(iopmp_cfg_lock),
        .key_install_valid(key_install_valid),
        .key_install_direction(key_install_direction),
        .key_install_next(key_install_next),
        .key_install_data(key_install_data),
        .key_rotate_valid(key_rotate_valid),
        .key_rotate_direction(key_rotate_direction),
        .runtime_measurement_valid(runtime_measurement_valid),
        .debug_policy_ok(debug_policy_ok),
        .attestation_authorized(attestation_authorized),
        .iopmp_locked(iopmp_locked),
        .evidence_error(evidence_error)
    );

    cxltee_stage1_evidence u_evidence (
        .clk(clk), .rst_n(rst_n), .policy_state(policy_state),
        .measurement_commit(measurement_commit),
        .measurement_digest_in(measurement_digest),
        .security_version_in(security_version),
        .debug_commit(debug_commit), .debug_allow(debug_allow),
        .attestation_commit(attestation_commit),
        .attestation_allow(attestation_allow),
        .attested_session_id(attested_session_id),
        .current_session_id(current_session_id),
        .session_revoke(session_revoke),
        .security_zeroize(security_zeroize),
        .runtime_measurement_valid(runtime_measurement_valid),
        .runtime_measurement_digest(runtime_measurement_digest),
        .runtime_security_version(runtime_security_version),
        .debug_policy_ok(debug_policy_ok),
        .attestation_authorized(attestation_authorized),
        .authorized_session_id(authorized_session_id),
        .evidence_error(evidence_error)
    );

    cxltee_attestation_fw_mmio u_attest_fw_mmio (
        .clk(clk), .rst_n(rst_n),
        .fw_address(attest_fw_address),
        .fw_write(attest_fw_write), .fw_read(attest_fw_read),
        .fw_writedata(attest_fw_writedata),
        .fw_byteenable(attest_fw_byteenable),
        .fw_waitrequest(attest_fw_waitrequest),
        .fw_readdata(attest_fw_readdata),
        .fw_readdatavalid(attest_fw_readdatavalid),
        .req_pending(attest_req_pending), .req_length(attest_req_length),
        .req_read_address(attest_req_read_address),
        .req_read_data(attest_req_read_data),
        .req_consume(attest_req_consume),
        .resp_write(attest_resp_write),
        .resp_write_address(attest_resp_write_address),
        .resp_write_data(attest_resp_write_data),
        .resp_write_byteenable(attest_resp_write_byteenable),
        .resp_publish(attest_resp_publish),
        .resp_publish_length(attest_resp_publish_length),
        .resp_pending(attest_resp_pending),
        .mailbox_error(attest_mailbox_error)
    );

    cxltee_attestation_mailbox u_attest_mailbox (
        .clk(clk), .rst_n(rst_n),
        .control_plane_enable(control_plane_enable),
        .security_clear(security_zeroize || session_revoke),
        .avmm_address(attest_host_address),
        .avmm_write(attest_host_write), .avmm_read(attest_host_read),
        .avmm_writedata(attest_host_writedata),
        .avmm_byteenable(attest_host_byteenable),
        .avmm_waitrequest(attest_host_waitrequest),
        .avmm_readdata(attest_host_readdata),
        .avmm_readdatavalid(attest_host_readdatavalid),
        .req_pending(attest_req_pending), .req_length(attest_req_length),
        .req_read_address(attest_req_read_address),
        .req_read_data(attest_req_read_data),
        .req_consume(attest_req_consume),
        .resp_write(attest_resp_write),
        .resp_write_address(attest_resp_write_address),
        .resp_write_data(attest_resp_write_data),
        .resp_write_byteenable(attest_resp_write_byteenable),
        .resp_publish(attest_resp_publish),
        .resp_publish_length(attest_resp_publish_length),
        .resp_pending(attest_resp_pending),
        .mailbox_error(attest_mailbox_error)
    );

    cxltee_security_boundary #(
        .IOPMP_ENTRY_COUNT(4), .SOURCE_WIDTH(4)
    ) u_boundary (
        .clk(clk), .rst_n(rst_n),
        .boot_mmio_wr_en(boot_wr_en),
        .boot_mmio_addr(boot_addr),
        .boot_mmio_wdata(boot_wdata),
        .boot_mmio_rdata(boot_rdata),
        .runtime_measurement_valid(runtime_measurement_valid),
        .debug_policy_ok(debug_policy_ok),
        .attestation_authorized(attestation_authorized),
        .session_ready(session_ready),
        .session_revoke(session_revoke),
        .external_fatal_error(external_fatal_error || evidence_error),
        .iopmp_cfg_write(iopmp_cfg_write),
        .iopmp_cfg_index(iopmp_cfg_index),
        .iopmp_cfg_entry_enable(iopmp_cfg_entry_enable),
        .iopmp_cfg_allow_read(iopmp_cfg_allow_read),
        .iopmp_cfg_allow_write(iopmp_cfg_allow_write),
        .iopmp_cfg_base(iopmp_cfg_base),
        .iopmp_cfg_limit(iopmp_cfg_limit),
        .iopmp_cfg_source_mask(iopmp_cfg_source_mask),
        .iopmp_cfg_lock(iopmp_cfg_lock),
        .key_install_valid(key_install_valid),
        .key_install_direction(key_install_direction),
        .key_install_next(key_install_next),
        .key_install_data(key_install_data),
        .key_install_accepted(),
        .key_rotate_valid(key_rotate_valid),
        .key_rotate_direction(key_rotate_direction),
        .key_rotate_accepted(),
        .crypto_direction(crypto_direction),
        .active_key_to_crypto(active_key_to_crypto),
        .active_key_valid(active_key_valid),
        .req_valid(req_valid), .req_write(req_write),
        .req_source(req_source),
        .req_address(req_address), .req_length_bytes(req_length_bytes),
        .request_grant(request_grant), .request_deny(request_deny),
        .policy_state(policy_state), .policy_error(policy_error),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(runtime_exec_enable),
        .security_zeroize(security_zeroize),
        .iopmp_locked(iopmp_locked), .keys_ready(keys_ready)
    );
endmodule
