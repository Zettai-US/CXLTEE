// Composed Stage 1 trust controller: frozen CSRs, immutable evidence,
// secure-boot policy, lock-once IOPMP, and write-only active/next key vault.
`timescale 1ns/1ps

module cxltee_trust_control #(
    parameter bit ALLOW_MANAGED_DEPLOYMENT = 1'b0,
    parameter bit NATIVE_KEY_PROFILE = 1'b0
) (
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

    // Authenticated hard-security evidence. These pins must not be driven by
    // firmware or by a fabric constant in a production image.
    input  logic         sdm_evidence_valid,
    input  logic         configuration_authenticated,
    input  logic         production_lifecycle,
    input  logic         debug_locked,
    input  logic [383:0] configuration_measurement,
    input  logic         root_refresh_authorized,
    input  logic [31:0]  current_boot_generation,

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
    output logic [255:0] active_tx_key,
    output logic [255:0] active_rx_key,
    output logic         active_tx_valid,
    output logic         active_rx_valid,
    output logic [255:0] active_producer_key,
    output logic         active_producer_valid,
    output logic         gpu_keys_ready,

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
    output logic         runtime_evidence_current,
    output logic         runtime_evidence_epoch,
    output logic [63:0]  authorized_session_id,
    output logic         root_of_trust_ready,
    output logic         sdm_evidence_seen,
    output logic         sdm_root_lost,
    output logic [383:0] configuration_measurement_latched,
    output logic         fresh_root_generation_valid,
    output logic [31:0]  fresh_root_generation,
    output logic         root_refresh_current,
    output logic         root_refresh_pending,

    // Ordered mirror of the Stage-1 IOPMP programming interface.  The live
    // HDM path transfers these events into its own clock domain and enforces a
    // second, identically configured lock-once filter at each AXI boundary.
    output logic         iopmp_mirror_cfg_write,
    output logic [1:0]   iopmp_mirror_cfg_index,
    output logic         iopmp_mirror_entry_enable,
    output logic         iopmp_mirror_allow_read,
    output logic         iopmp_mirror_allow_write,
    output logic [63:0]  iopmp_mirror_base,
    output logic [63:0]  iopmp_mirror_limit,
    output logic [15:0]  iopmp_mirror_source_mask,
    output logic         iopmp_mirror_lock,

    input  logic         scrub_request,
    input  logic         scrub_epoch,
    output logic         scrub_done,
    output logic         scrub_ack_epoch,
    input  logic         teardown_reset_request,
    input  logic         teardown_reset_epoch,
    output logic         teardown_reset_locked,
    output logic         teardown_reset_ack_epoch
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
    logic key_install_valid, key_install_producer;
    logic key_install_direction, key_install_next;
    logic [255:0] key_install_data;
    logic key_rotate_valid, key_rotate_producer, key_rotate_direction;
    logic key_install_accepted, key_rotate_accepted, key_rotation_error;
    logic kdf_seed_valid, kdf_derive_valid, kdf_clear_error;
    logic [255:0] kdf_seed_data;
    logic kdf_seeded, kdf_busy, kdf_done, kdf_operation_error;
    logic kdf_seed_accepted, kdf_derive_accepted;
    logic [31:0] kdf_generation;
    logic attest_req_pending, attest_req_consume;
    logic [11:0] attest_req_length, attest_req_read_address;
    logic [15:0] attest_req_offset, attest_req_total;
    logic [1:0] attest_req_flags;
    logic [63:0] attest_req_read_data;
    logic attest_resp_write, attest_resp_publish, attest_resp_pending;
    logic [11:0] attest_resp_write_address, attest_resp_publish_length;
    logic [15:0] attest_resp_publish_offset, attest_resp_publish_total;
    logic [1:0] attest_resp_publish_flags;
    logic [63:0] attest_resp_write_data;
    logic [7:0] attest_resp_write_byteenable;
    logic attest_mailbox_error;
    logic stage1_root_commit;
    logic stage1_configuration_authenticated;
    logic stage1_production_lifecycle;
    logic stage1_debug_locked;
    logic stage1_managed_deployment;
    logic managed_deployment_latched;
    logic [383:0] stage1_configuration_measurement;
    logic [31:0] stage1_root_generation;
    logic raw_request_grant, raw_request_deny;
    logic raw_control_plane_enable, raw_bulk_data_enable;
    logic raw_runtime_exec_enable;
    logic stage1_mmio_scrub_done, stage1_mmio_scrub_ack_epoch;
    logic evidence_scrub_done, evidence_scrub_ack_epoch;
    logic attest_fw_scrub_done, attest_fw_scrub_ack_epoch;
    logic attest_mailbox_scrub_done, attest_mailbox_scrub_ack_epoch;
    logic security_clients_scrub_done, security_clients_scrub_ack_epoch;
    logic boot_policy_rst_n;
    wire scrub_pending = scrub_epoch != scrub_ack_epoch;
    wire teardown_reset_pending =
        teardown_reset_epoch != teardown_reset_ack_epoch;
    wire boot_policy_requires_current_evidence =
        policy_state == 3'd0 || policy_state == 3'd1 ||
        policy_state == 3'd2;
    wire runtime_measurement_policy_current = runtime_measurement_valid &&
        (!boot_policy_requires_current_evidence || runtime_evidence_current);
    wire debug_policy_current = debug_policy_ok &&
        (!boot_policy_requires_current_evidence || runtime_evidence_current);
    wire all_trust_clients_scrubbed =
        stage1_mmio_scrub_done &&
        stage1_mmio_scrub_ack_epoch == scrub_epoch &&
        evidence_scrub_done && evidence_scrub_ack_epoch == scrub_epoch &&
        attest_fw_scrub_done && attest_fw_scrub_ack_epoch == scrub_epoch &&
        attest_mailbox_scrub_done &&
        attest_mailbox_scrub_ack_epoch == scrub_epoch &&
        security_clients_scrub_done &&
        security_clients_scrub_ack_epoch == scrub_epoch;

    assign iopmp_mirror_cfg_write = iopmp_cfg_write;
    assign iopmp_mirror_cfg_index = iopmp_cfg_index;
    assign iopmp_mirror_entry_enable = iopmp_cfg_entry_enable;
    assign iopmp_mirror_allow_read = iopmp_cfg_allow_read;
    assign iopmp_mirror_allow_write = iopmp_cfg_allow_write;
    assign iopmp_mirror_base = iopmp_cfg_base;
    assign iopmp_mirror_limit = iopmp_cfg_limit;
    assign iopmp_mirror_source_mask = iopmp_cfg_source_mask;
    assign iopmp_mirror_lock = iopmp_cfg_lock;
    assign root_refresh_pending = current_boot_generation != 0 &&
                                  !root_refresh_current;
    assign request_grant = raw_request_grant && !root_refresh_pending;
    assign request_deny = raw_request_deny ||
                          (req_valid && root_refresh_pending);
    assign control_plane_enable = raw_control_plane_enable &&
                                  !root_refresh_pending;
    assign bulk_data_enable = raw_bulk_data_enable &&
                              !root_refresh_pending;
    assign runtime_exec_enable = raw_runtime_exec_enable &&
                                 !root_refresh_pending;

    cxltee_sdm_root_gate #(
        .ALLOW_MANAGED_DEPLOYMENT(ALLOW_MANAGED_DEPLOYMENT)
    ) u_sdm_root_gate (
        .clk(clk), .rst_n(rst_n),
        .sdm_evidence_valid(sdm_evidence_valid),
        .configuration_authenticated(configuration_authenticated),
        .production_lifecycle(production_lifecycle),
        .debug_locked(debug_locked),
        .configuration_measurement(configuration_measurement),
        .stage1_evidence_commit(stage1_root_commit),
        .stage1_configuration_authenticated(
            stage1_configuration_authenticated),
        .stage1_production_lifecycle(stage1_production_lifecycle),
        .stage1_debug_locked(stage1_debug_locked),
        .stage1_managed_deployment(stage1_managed_deployment),
        .stage1_configuration_measurement(
            stage1_configuration_measurement),
        .stage1_evidence_generation(stage1_root_generation),
        .current_boot_generation(current_boot_generation),
        .root_refresh_authorized(root_refresh_authorized),
        .root_of_trust_ready(root_of_trust_ready),
        .evidence_seen(sdm_evidence_seen),
        .root_lost(sdm_root_lost),
        .configuration_measurement_latched(
            configuration_measurement_latched),
        .fresh_root_generation_valid(fresh_root_generation_valid),
        .fresh_root_generation(fresh_root_generation),
        .root_refresh_current(root_refresh_current),
        .managed_deployment_latched(managed_deployment_latched)
    );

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
        .root_evidence_commit(stage1_root_commit),
        .root_configuration_authenticated(
            stage1_configuration_authenticated),
        .root_production_lifecycle(stage1_production_lifecycle),
        .root_debug_locked(stage1_debug_locked),
        .root_managed_deployment(stage1_managed_deployment),
        .root_configuration_measurement(
            stage1_configuration_measurement),
        .root_evidence_generation(stage1_root_generation),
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
        .key_install_producer(key_install_producer),
        .key_install_direction(key_install_direction),
        .key_install_next(key_install_next),
        .key_install_data(key_install_data),
        .key_rotate_valid(key_rotate_valid),
        .key_rotate_producer(key_rotate_producer),
        .key_rotate_direction(key_rotate_direction),
        .kdf_seed_valid(kdf_seed_valid),
        .kdf_seed_data(kdf_seed_data),
        .kdf_derive_valid(kdf_derive_valid),
        .kdf_clear_error(kdf_clear_error),
        .runtime_measurement_valid(runtime_measurement_valid),
        .debug_policy_ok(debug_policy_ok),
        .attestation_authorized(attestation_authorized),
        .iopmp_locked(iopmp_locked),
        .evidence_error(evidence_error),
        .key_install_accepted(key_install_accepted),
        .key_rotate_accepted(key_rotate_accepted),
        .key_rotation_error(key_rotation_error),
        .kdf_seeded(kdf_seeded), .kdf_busy(kdf_busy),
        .kdf_done(kdf_done),
        .kdf_operation_error(kdf_operation_error),
        .kdf_seed_accepted(kdf_seed_accepted),
        .kdf_derive_accepted(kdf_derive_accepted),
        .kdf_generation(kdf_generation),
        .root_of_trust_ready(root_of_trust_ready),
        .root_evidence_seen(sdm_evidence_seen),
        .root_lost(sdm_root_lost),
        .root_refresh_current(root_refresh_current),
        .managed_deployment_latched(managed_deployment_latched),
        .fresh_root_generation(fresh_root_generation),
        .security_zeroize(security_zeroize),
        .scrub_request(scrub_request),
        .scrub_epoch(scrub_epoch),
        .scrub_done(stage1_mmio_scrub_done),
        .scrub_ack_epoch(stage1_mmio_scrub_ack_epoch)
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
        .evidence_error(evidence_error),
        .runtime_evidence_current(runtime_evidence_current),
        .runtime_evidence_epoch(runtime_evidence_epoch),
        .scrub_request(scrub_request),
        .scrub_epoch(scrub_epoch),
        .scrub_done(evidence_scrub_done),
        .scrub_ack_epoch(evidence_scrub_ack_epoch)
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
        .req_offset(attest_req_offset), .req_total(attest_req_total),
        .req_flags(attest_req_flags),
        .req_read_address(attest_req_read_address),
        .req_read_data(attest_req_read_data),
        .req_consume(attest_req_consume),
        .resp_write(attest_resp_write),
        .resp_write_address(attest_resp_write_address),
        .resp_write_data(attest_resp_write_data),
        .resp_write_byteenable(attest_resp_write_byteenable),
        .resp_publish(attest_resp_publish),
        .resp_publish_length(attest_resp_publish_length),
        .resp_publish_offset(attest_resp_publish_offset),
        .resp_publish_total(attest_resp_publish_total),
        .resp_publish_flags(attest_resp_publish_flags),
        .resp_pending(attest_resp_pending),
        .mailbox_error(attest_mailbox_error),
        .scrub_request(scrub_request),
        .scrub_epoch(scrub_epoch),
        .scrub_done(attest_fw_scrub_done),
        .scrub_ack_epoch(attest_fw_scrub_ack_epoch)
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
        .req_offset(attest_req_offset), .req_total(attest_req_total),
        .req_flags(attest_req_flags),
        .req_read_address(attest_req_read_address),
        .req_read_data(attest_req_read_data),
        .req_consume(attest_req_consume),
        .resp_write(attest_resp_write),
        .resp_write_address(attest_resp_write_address),
        .resp_write_data(attest_resp_write_data),
        .resp_write_byteenable(attest_resp_write_byteenable),
        .resp_publish(attest_resp_publish),
        .resp_publish_length(attest_resp_publish_length),
        .resp_publish_offset(attest_resp_publish_offset),
        .resp_publish_total(attest_resp_publish_total),
        .resp_publish_flags(attest_resp_publish_flags),
        .resp_pending(attest_resp_pending),
        .mailbox_error(attest_mailbox_error),
        .scrub_request(scrub_request),
        .scrub_epoch(scrub_epoch),
        .scrub_done(attest_mailbox_scrub_done),
        .scrub_ack_epoch(attest_mailbox_scrub_ack_epoch)
    );

    cxltee_security_boundary #(
        .IOPMP_ENTRY_COUNT(4), .SOURCE_WIDTH(4),
        .NATIVE_KEY_PROFILE(NATIVE_KEY_PROFILE)
    ) u_boundary (
        .clk(clk), .rst_n(rst_n),
        .boot_policy_rst_n(boot_policy_rst_n),
        .boot_mmio_wr_en(boot_wr_en),
        .boot_mmio_addr(boot_addr),
        .boot_mmio_wdata(boot_wdata),
        .boot_mmio_rdata(boot_rdata),
        .root_of_trust_ready(root_of_trust_ready),
        .runtime_measurement_valid(runtime_measurement_policy_current),
        .debug_policy_ok(debug_policy_current),
        .attestation_authorized(attestation_authorized),
        .session_ready(session_ready),
        .session_revoke(session_revoke),
        .external_fatal_error(external_fatal_error || evidence_error ||
                              sdm_root_lost),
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
        .key_install_producer(key_install_producer),
        .key_install_direction(key_install_direction),
        .key_install_next(key_install_next),
        .key_install_data(key_install_data),
        .key_install_accepted(key_install_accepted),
        .key_rotate_valid(key_rotate_valid),
        .key_rotate_producer(key_rotate_producer),
        .key_rotate_direction(key_rotate_direction),
        .key_rotate_accepted(key_rotate_accepted),
        .key_rotation_error(key_rotation_error),
        .kdf_seed_valid(kdf_seed_valid),
        .kdf_seed_data(kdf_seed_data),
        .kdf_derive_valid(kdf_derive_valid),
        .kdf_clear_error(kdf_clear_error),
        .kdf_seeded(kdf_seeded), .kdf_busy(kdf_busy),
        .kdf_done(kdf_done),
        .kdf_operation_error(kdf_operation_error),
        .kdf_seed_accepted(kdf_seed_accepted),
        .kdf_derive_accepted(kdf_derive_accepted),
        .kdf_generation(kdf_generation),
        .crypto_direction(crypto_direction),
        .active_key_to_crypto(active_key_to_crypto),
        .active_key_valid(active_key_valid),
        .active_tx_key(active_tx_key),
        .active_rx_key(active_rx_key),
        .active_tx_valid(active_tx_valid),
        .active_rx_valid(active_rx_valid),
        .active_producer_key(active_producer_key),
        .active_producer_valid(active_producer_valid),
        .gpu_keys_ready(gpu_keys_ready),
        .req_valid(req_valid), .req_write(req_write),
        .req_source(req_source),
        .req_address(req_address), .req_length_bytes(req_length_bytes),
        .request_grant(raw_request_grant), .request_deny(raw_request_deny),
        .policy_state(policy_state), .policy_error(policy_error),
        .control_plane_enable(raw_control_plane_enable),
        .bulk_data_enable(raw_bulk_data_enable),
        .runtime_exec_enable(raw_runtime_exec_enable),
        .security_zeroize(security_zeroize),
        .iopmp_locked(iopmp_locked), .keys_ready(keys_ready),
        .scrub_request(scrub_request),
        .scrub_epoch(scrub_epoch),
        .scrub_done(security_clients_scrub_done),
        .scrub_ack_epoch(security_clients_scrub_ack_epoch)
    );

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else if (scrub_pending) begin
            scrub_done <= 1'b0;
            if (all_trust_clients_scrubbed) begin
                scrub_ack_epoch <= scrub_epoch;
                scrub_done <= 1'b1;
            end
        end
    end

    assign boot_policy_rst_n = rst_n &&
        !(teardown_reset_request && teardown_reset_pending);
    assign teardown_reset_locked =
        (teardown_reset_ack_epoch == teardown_reset_epoch) &&
        (policy_state == 3'd0) && security_zeroize;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            teardown_reset_ack_epoch <= 1'b0;
        end else if (teardown_reset_request && teardown_reset_pending &&
                     policy_state == 3'd0 && security_zeroize) begin
            teardown_reset_ack_epoch <= teardown_reset_epoch;
        end
    end

`ifndef SYNTHESIS
    assert property (@(posedge clk) scrub_done &&
        scrub_ack_epoch == scrub_epoch && scrub_request |->
        all_trust_clients_scrubbed && !keys_ready &&
        !attestation_authorized && !request_grant);
    assert property (@(posedge clk)
        policy_state == 3'd3 && $past(policy_state) == 3'd2 |->
        $past(runtime_evidence_current) &&
        $past(runtime_evidence_epoch) == $past(scrub_ack_epoch));
`endif
endmodule
