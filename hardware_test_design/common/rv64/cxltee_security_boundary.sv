// Composition point for secure boot state, I/O admission, and fabric keys.
// All high-bandwidth requests pass through the IOPMP grant output; software
// commands alone can never assert that grant.
`timescale 1ns/1ps

module cxltee_security_boundary #(
    parameter integer IOPMP_ENTRY_COUNT = 4,
    parameter integer SOURCE_WIDTH = 4,
    parameter integer IOPMP_INDEX_WIDTH = $clog2(IOPMP_ENTRY_COUNT),
    parameter bit NATIVE_KEY_PROFILE = 1'b0
) (
    input  logic clk,
    input  logic rst_n,
    input  logic boot_policy_rst_n,

    input  logic boot_mmio_wr_en,
    input  logic [7:0] boot_mmio_addr,
    input  logic [31:0] boot_mmio_wdata,
    output logic [31:0] boot_mmio_rdata,

    input  logic root_of_trust_ready,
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
    input  logic key_install_producer,
    input  logic key_install_direction,
    input  logic key_install_next,
    input  logic [255:0] key_install_data,
    output logic key_install_accepted,
    input  logic key_rotate_valid,
    input  logic key_rotate_producer,
    input  logic key_rotate_direction,
    output logic key_rotate_accepted,
    output logic key_rotation_error,

    input  logic         kdf_seed_valid,
    input  logic [255:0] kdf_seed_data,
    input  logic         kdf_derive_valid,
    input  logic         kdf_clear_error,
    output logic         kdf_seeded,
    output logic         kdf_busy,
    output logic         kdf_done,
    output logic         kdf_operation_error,
    output logic         kdf_seed_accepted,
    output logic         kdf_derive_accepted,
    output logic [31:0]  kdf_generation,

    input  logic crypto_direction,
    output logic [255:0] active_key_to_crypto,
    output logic active_key_valid,
    output logic [255:0] active_tx_key,
    output logic [255:0] active_rx_key,
    output logic active_tx_valid,
    output logic active_rx_valid,
    output logic [255:0] active_producer_key,
    output logic active_producer_valid,
    output logic gpu_keys_ready,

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
    output logic keys_ready,

    input  logic scrub_request,
    input  logic scrub_epoch,
    output logic scrub_done,
    output logic scrub_ack_epoch
);
    logic iopmp_config_error;
    logic fatal_security_error;
    logic kdf_key_install_valid, kdf_key_install_direction;
    logic kdf_key_install_next, kdf_key_install_accepted;
    logic [255:0] kdf_key_install_data;
    logic kdf_rotate_pair_valid, kdf_rotate_pair_accepted;
    logic vault_install_valid, vault_install_direction, vault_install_next;
    logic [255:0] vault_install_data;
    logic vault_install_accepted;
    logic vault_rotate_valid, vault_rotate_accepted;
    logic gpu_rotation_error;
    logic gpu_pair_ready;
    logic [255:0] vault_active_key_to_crypto;
    logic vault_active_key_valid;
    logic [255:0] vault_active_tx_key, vault_active_rx_key;
    logic vault_active_tx_valid, vault_active_rx_valid;
    logic producer_install_valid, producer_install_accepted;
    logic producer_install_next;
    logic [255:0] producer_install_data;
    logic producer_rotate_valid, producer_rotate_accepted;
    logic producer_rotation_error;
    logic [255:0] producer_active_key;
    logic producer_active_valid_raw;
    logic iopmp_decision_valid;
    logic iopmp_decision_grant;
    logic iopmp_decision_deny;
    logic gpu_vault_scrub_done, gpu_vault_scrub_ack_epoch;
    logic ingress_vault_scrub_done, ingress_vault_scrub_ack_epoch;
    logic kdf_scrub_done, kdf_scrub_ack_epoch;
    wire scrub_pending = scrub_epoch != scrub_ack_epoch;
    wire local_close = scrub_request || scrub_pending;
    wire all_security_clients_scrubbed =
        gpu_vault_scrub_done &&
        gpu_vault_scrub_ack_epoch == scrub_epoch &&
        ingress_vault_scrub_done &&
        ingress_vault_scrub_ack_epoch == scrub_epoch &&
        kdf_scrub_done && kdf_scrub_ack_epoch == scrub_epoch;

    assign key_rotation_error = gpu_rotation_error ||
                                producer_rotation_error;
    assign fatal_security_error = external_fatal_error ||
                                  iopmp_config_error || key_rotation_error;
    assign request_grant = iopmp_decision_valid && iopmp_decision_grant &&
                           bulk_data_enable && keys_ready &&
                           !security_zeroize && !local_close;
    assign request_deny = req_valid && !request_grant;

    logic boot_cmd_valid;
    logic [7:0] boot_cmd;

    // Keep the frozen command decoder in the retained system-reset domain,
    // but locally reset the policy FSM for each accepted teardown epoch.
    secure_boot_mmio u_boot_mmio (
        .clk(clk),
        .rst_n(rst_n),
        .wr_en(boot_mmio_wr_en && boot_policy_rst_n && !local_close),
        .addr(boot_mmio_addr),
        .wdata(boot_mmio_wdata),
        .rdata(boot_mmio_rdata),
        .cmd_valid(boot_cmd_valid),
        .cmd(boot_cmd),
        .policy_state(policy_state),
        .error_code(policy_error),
        .root_of_trust_ready(root_of_trust_ready),
        .zeroize(security_zeroize),
        .control_plane_enable(control_plane_enable),
        .bulk_data_enable(bulk_data_enable),
        .runtime_exec_enable(runtime_exec_enable)
    );

    secure_boot_policy u_boot_policy (
        .clk(clk),
        .rst_n(boot_policy_rst_n),
        .cmd_valid(boot_cmd_valid),
        .cmd(boot_cmd),
        .root_of_trust_ready(root_of_trust_ready),
        .runtime_measurement_valid(runtime_measurement_valid),
        .iopmp_locked(iopmp_locked),
        .debug_policy_ok(debug_policy_ok),
        .attestation_authorized(attestation_authorized),
        .keys_valid(keys_ready),
        .session_ready(session_ready),
        .session_revoke(session_revoke),
        .fatal_security_error(fatal_security_error),
        .state(policy_state),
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
        .decision_valid(iopmp_decision_valid),
        .grant(iopmp_decision_grant),
        .deny(iopmp_decision_deny)
    );

    cxltee_key_vault u_key_vault (
        .clk(clk),
        .rst_n(rst_n),
        .install_valid(vault_install_valid),
        .install_authorized(control_plane_enable && attestation_authorized &&
                            !local_close),
        .install_direction(vault_install_direction),
        .install_next(vault_install_next),
        .install_key(vault_install_data),
        .install_accepted(vault_install_accepted),
        .rotate_valid(vault_rotate_valid),
        .rotate_direction(key_rotate_direction),
        .rotate_accepted(vault_rotate_accepted),
        .rotate_pair_valid(kdf_rotate_pair_valid),
        .rotate_pair_accepted(kdf_rotate_pair_accepted),
        .rotation_error(gpu_rotation_error),
        .security_zeroize(security_zeroize),
        .scrub_request(scrub_request),
        .scrub_epoch(scrub_epoch),
        .scrub_done(gpu_vault_scrub_done),
        .scrub_ack_epoch(gpu_vault_scrub_ack_epoch),
        .crypto_direction(crypto_direction),
        .active_key_to_crypto(vault_active_key_to_crypto),
        .active_key_valid(vault_active_key_valid),
        .active_tx_key(vault_active_tx_key),
        .active_rx_key(vault_active_rx_key),
        .active_tx_valid(vault_active_tx_valid),
        .active_rx_valid(vault_active_rx_valid),
        /* verilator lint_off PINCONNECTEMPTY */
        .any_key_valid(),
        /* verilator lint_on PINCONNECTEMPTY */
        .both_active_valid(gpu_pair_ready)
    );

    cxltee_ingress_key_vault u_ingress_key_vault (
        .clk(clk), .rst_n(rst_n),
        .install_valid(producer_install_valid),
        .install_authorized(control_plane_enable &&
                            attestation_authorized),
        .install_next(producer_install_next),
        .install_key(producer_install_data),
        .install_accepted(producer_install_accepted),
        .rotate_valid(producer_rotate_valid),
        .rotate_accepted(producer_rotate_accepted),
        .rotation_error(producer_rotation_error),
        .security_zeroize(security_zeroize),
        .scrub_request(scrub_request),
        .scrub_epoch(scrub_epoch),
        .scrub_done(ingress_vault_scrub_done),
        .scrub_ack_epoch(ingress_vault_scrub_ack_epoch),
        .active_key(producer_active_key),
        .active_valid(producer_active_valid_raw)
    );

    // An epoch mismatch is itself a close event.  Physical erasure may wait
    // for the local scrub request, but no live key, valid bit, or readiness
    // indication may cross this public boundary during that interval.
    assign active_key_to_crypto = local_close ? '0 :
                                  vault_active_key_to_crypto;
    assign active_key_valid = !local_close && vault_active_key_valid;
    assign active_tx_key = local_close ? '0 : vault_active_tx_key;
    assign active_rx_key = local_close ? '0 : vault_active_rx_key;
    assign active_tx_valid = !local_close && vault_active_tx_valid;
    assign active_rx_valid = !local_close && vault_active_rx_valid;
    assign active_producer_key = local_close ? '0 : producer_active_key;
    assign active_producer_valid = !local_close && producer_active_valid_raw;
    assign gpu_keys_ready = !local_close && gpu_pair_ready;
    // Native profile: session_ready is the synchronized installed native K2
    // authority, not a firmware/host verdict. Legacy vault keys are never a
    // substitute for that slot. Bulk IOPMP access additionally requires the
    // separately committed session in the board CXL domain.
    assign keys_ready = !local_close && producer_active_valid_raw &&
                        (NATIVE_KEY_PROFILE ? session_ready : gpu_pair_ready);

    always_comb begin
        // A fabric-ratchet operation owns the vault handoff until it completes;
        // direct Stage 1 installs cannot interleave with a key generation.
        producer_install_valid = 1'b0;
        producer_install_next = key_install_next;
        producer_install_data = key_install_data;
        if (kdf_busy) begin
            vault_install_valid = kdf_key_install_valid;
            vault_install_direction = kdf_key_install_direction;
            vault_install_next = kdf_key_install_next;
            vault_install_data = kdf_key_install_data;
        end else begin
            vault_install_valid = key_install_valid &&
                                  !key_install_producer;
            vault_install_direction = key_install_direction;
            vault_install_next = key_install_next;
            vault_install_data = key_install_data;
            producer_install_valid = key_install_valid &&
                                     key_install_producer;
        end
        kdf_key_install_accepted = vault_install_accepted;
        key_install_accepted = !kdf_busy &&
            (key_install_producer ? producer_install_accepted :
                                    vault_install_accepted);
        vault_rotate_valid = key_rotate_valid && !key_rotate_producer &&
                             !kdf_busy;
        producer_rotate_valid = key_rotate_valid && key_rotate_producer &&
                                !kdf_busy;
        key_rotate_accepted = !kdf_busy &&
            (key_rotate_producer ? producer_rotate_accepted :
                                   vault_rotate_accepted);
    end

    cxltee_cc_fabric_kdf u_cc_fabric_kdf (
        .clk(clk), .rst_n(rst_n),
        .seed_valid(kdf_seed_valid), .derive_valid(kdf_derive_valid),
        .operation_authorized(control_plane_enable &&
                              attestation_authorized && !local_close),
        .clear_error(kdf_clear_error),
        .security_zeroize(security_zeroize),
        .scrub_request(scrub_request),
        .scrub_epoch(scrub_epoch),
        .scrub_done(kdf_scrub_done),
        .scrub_ack_epoch(kdf_scrub_ack_epoch),
        .export_master_key(kdf_seed_data),
        .seed_accepted(kdf_seed_accepted),
        .derive_accepted(kdf_derive_accepted),
        .seeded(kdf_seeded), .busy(kdf_busy), .done(kdf_done),
        .operation_error(kdf_operation_error),
        .generation(kdf_generation),
        .key_install_valid(kdf_key_install_valid),
        .key_install_direction(kdf_key_install_direction),
        .key_install_next(kdf_key_install_next),
        .key_install_data(kdf_key_install_data),
        .key_install_accepted(kdf_key_install_accepted),
        .key_rotate_pair_valid(kdf_rotate_pair_valid),
        .key_rotate_pair_accepted(kdf_rotate_pair_accepted)
    );

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else if (scrub_pending) begin
            scrub_done <= 1'b0;
            if (all_security_clients_scrubbed) begin
                scrub_ack_epoch <= scrub_epoch;
                scrub_done <= 1'b1;
            end
        end
    end

`ifndef SYNTHESIS
    property grant_implies_complete_trust;
        @(posedge clk) request_grant |->
            (bulk_data_enable && iopmp_locked && keys_ready &&
             attestation_authorized && session_ready);
    endproperty
    assert property (grant_implies_complete_trust);

    property raw_iopmp_decision_is_one_hot;
        @(posedge clk) iopmp_decision_valid |->
            (iopmp_decision_grant ^ iopmp_decision_deny);
    endproperty
    assert property (raw_iopmp_decision_is_one_hot);

    property direct_install_cannot_interleave_with_kdf;
        @(posedge clk) kdf_busy |-> !key_install_accepted;
    endproperty
    assert property (direct_install_cannot_interleave_with_kdf);

    property complete_keys_have_distinct_domains;
        @(posedge clk) keys_ready |->
            (NATIVE_KEY_PROFILE ? session_ready : gpu_pair_ready) && active_producer_valid;
    endproperty
    assert property (complete_keys_have_distinct_domains);

    assert property (@(posedge clk) scrub_done &&
        scrub_ack_epoch == scrub_epoch && scrub_request |->
        all_security_clients_scrubbed && !keys_ready && !request_grant);
`endif
endmodule
