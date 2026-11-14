// Stage 1-only trust-control CSR page. Secret staging words are write-only and
// erased immediately after the registered key handoff. All command outputs are
// one-cycle pulses, so downstream lock-once blocks own the durable state.
`timescale 1ns/1ps

module cxltee_stage1_mmio (
    input  logic         clk,
    input  logic         rst_n,
    input  logic         wr_en,
    input  logic         rd_en,
    input  logic [11:0]  addr,
    input  logic [31:0]  wdata,
    output logic [31:0]  rdata,

    output logic         measurement_commit,
    output logic [383:0] measurement_digest,
    output logic [31:0]  security_version,
    output logic         debug_commit,
    output logic         debug_allow,
    output logic         attestation_commit,
    output logic         attestation_allow,
    output logic [63:0]  attested_session_id,

    output logic         root_evidence_commit,
    output logic         root_configuration_authenticated,
    output logic         root_production_lifecycle,
    output logic         root_debug_locked,
    output logic         root_managed_deployment,
    output logic [383:0] root_configuration_measurement,
    output logic [31:0]  root_evidence_generation,

    output logic         iopmp_cfg_write,
    output logic [1:0]   iopmp_cfg_index,
    output logic         iopmp_cfg_entry_enable,
    output logic         iopmp_cfg_allow_read,
    output logic         iopmp_cfg_allow_write,
    output logic [63:0]  iopmp_cfg_base,
    output logic [63:0]  iopmp_cfg_limit,
    output logic [15:0]  iopmp_cfg_source_mask,
    output logic         iopmp_cfg_lock,

    output logic         key_install_valid,
    output logic         key_install_producer,
    output logic         key_install_direction,
    output logic         key_install_next,
    output logic [255:0] key_install_data,
    output logic         key_rotate_valid,
    output logic         key_rotate_producer,
    output logic         key_rotate_direction,

    output logic         kdf_seed_valid,
    output logic [255:0] kdf_seed_data,
    output logic         kdf_derive_valid,
    output logic         kdf_clear_error,

    input  logic         runtime_measurement_valid,
    input  logic         debug_policy_ok,
    input  logic         attestation_authorized,
    input  logic         iopmp_locked,
    input  logic         evidence_error,
    input  logic         key_install_accepted,
    input  logic         key_rotate_accepted,
    input  logic         key_rotation_error,
    input  logic         kdf_seeded,
    input  logic         kdf_busy,
    input  logic         kdf_done,
    input  logic         kdf_operation_error,
    input  logic         kdf_seed_accepted,
    input  logic         kdf_derive_accepted,
    input  logic [31:0]  kdf_generation,
    input  logic         root_of_trust_ready,
    input  logic         root_evidence_seen,
    input  logic         root_lost,
    input  logic         root_refresh_current,
    input  logic         managed_deployment_latched,
    input  logic [31:0]  fresh_root_generation,
    input  logic         security_zeroize,
    input  logic         scrub_request,
    input  logic         scrub_epoch,
    output logic         scrub_done,
    output logic         scrub_ack_epoch
);
    logic [31:0] measurement_words [0:11];
    logic [31:0] root_measurement_words [0:11];
    logic [31:0] key_words [0:7];
    logic [31:0] kdf_emk_words [0:7];
    logic [31:0] attested_session_lo, attested_session_hi;
    logic [31:0] iopmp_base_lo, iopmp_base_hi;
    logic [31:0] iopmp_limit_lo, iopmp_limit_hi;
    logic key_install_done_latched, key_rotate_done_latched;
    logic kdf_done_latched, kdf_seed_done_latched;
    logic kdf_derive_done_latched;
    wire scrub_pending = scrub_epoch != scrub_ack_epoch;
    wire recoverable_scrub = scrub_pending || scrub_request;

    always_comb begin
        measurement_digest = {
            measurement_words[11], measurement_words[10],
            measurement_words[9], measurement_words[8],
            measurement_words[7], measurement_words[6],
            measurement_words[5], measurement_words[4],
            measurement_words[3], measurement_words[2],
            measurement_words[1], measurement_words[0]
        };
        root_configuration_measurement = {
            root_measurement_words[11], root_measurement_words[10],
            root_measurement_words[9], root_measurement_words[8],
            root_measurement_words[7], root_measurement_words[6],
            root_measurement_words[5], root_measurement_words[4],
            root_measurement_words[3], root_measurement_words[2],
            root_measurement_words[1], root_measurement_words[0]
        };
        attested_session_id = {attested_session_hi, attested_session_lo};
        iopmp_cfg_base = {iopmp_base_hi, iopmp_base_lo};
        iopmp_cfg_limit = {iopmp_limit_hi, iopmp_limit_lo};

        rdata = 32'h0;
        if (rd_en) begin
            case (addr)
                12'h000:
                    rdata = {22'h0, managed_deployment_latched, root_refresh_current,
                             root_lost, root_evidence_seen,
                             root_of_trust_ready,
                             evidence_error, iopmp_locked,
                             attestation_authorized, debug_policy_ok,
                             runtime_measurement_valid};
                12'h224:
                    rdata = {29'h0, key_rotation_error,
                             key_rotate_done_latched,
                             key_install_done_latched};
                12'h264:
                    rdata = {26'h0, kdf_derive_done_latched,
                             kdf_seed_done_latched, kdf_operation_error,
                             kdf_done_latched, kdf_busy, kdf_seeded};
                12'h268: rdata = kdf_generation;
                12'h338: rdata = fresh_root_generation;
                default: rdata = 32'h0;
            endcase
        end
    end

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            measurement_commit <= 1'b0;
            security_version <= '0;
            debug_commit <= 1'b0;
            debug_allow <= 1'b0;
            attestation_commit <= 1'b0;
            attestation_allow <= 1'b0;
            attested_session_lo <= '0;
            attested_session_hi <= '0;
            root_evidence_commit <= 1'b0;
            root_configuration_authenticated <= 1'b0;
            root_production_lifecycle <= 1'b0;
            root_debug_locked <= 1'b0;
            root_managed_deployment <= 1'b0;
            root_evidence_generation <= '0;
            iopmp_cfg_write <= 1'b0;
            iopmp_cfg_index <= '0;
            iopmp_cfg_entry_enable <= 1'b0;
            iopmp_cfg_allow_read <= 1'b0;
            iopmp_cfg_allow_write <= 1'b0;
            iopmp_base_lo <= '0;
            iopmp_base_hi <= '0;
            iopmp_limit_lo <= '0;
            iopmp_limit_hi <= '0;
            iopmp_cfg_source_mask <= '0;
            iopmp_cfg_lock <= 1'b0;
            key_install_valid <= 1'b0;
            key_install_producer <= 1'b0;
            key_install_direction <= 1'b0;
            key_install_next <= 1'b0;
            key_install_data <= '0;
            key_rotate_valid <= 1'b0;
            key_rotate_producer <= 1'b0;
            key_rotate_direction <= 1'b0;
            kdf_seed_valid <= 1'b0;
            kdf_seed_data <= '0;
            kdf_derive_valid <= 1'b0;
            kdf_clear_error <= 1'b0;
            key_install_done_latched <= 1'b0;
            key_rotate_done_latched <= 1'b0;
            kdf_done_latched <= 1'b0;
            kdf_seed_done_latched <= 1'b0;
            kdf_derive_done_latched <= 1'b0;
            for (int i = 0; i < 12; i++)
                measurement_words[i] <= '0;
            for (int i = 0; i < 12; i++)
                root_measurement_words[i] <= '0;
            for (int i = 0; i < 8; i++)
                key_words[i] <= '0;
            for (int i = 0; i < 8; i++)
                kdf_emk_words[i] <= '0;
            scrub_done <= 1'b1;
            scrub_ack_epoch <= 1'b0;
        end else begin
            measurement_commit <= 1'b0;
            debug_commit <= 1'b0;
            attestation_commit <= 1'b0;
            root_evidence_commit <= 1'b0;
            iopmp_cfg_write <= 1'b0;
            iopmp_cfg_lock <= 1'b0;
            key_install_valid <= 1'b0;
            key_install_data <= '0;
            key_rotate_valid <= 1'b0;
            kdf_seed_valid <= 1'b0;
            kdf_seed_data <= '0;
            kdf_derive_valid <= 1'b0;
            kdf_clear_error <= 1'b0;

            if (scrub_pending) begin
                scrub_done <= 1'b0;
                if (scrub_request) begin
                    scrub_ack_epoch <= scrub_epoch;
                    scrub_done <= 1'b1;
                end
            end

            if (!recoverable_scrub && key_install_accepted)
                key_install_done_latched <= 1'b1;
            if (!recoverable_scrub && key_rotate_accepted)
                key_rotate_done_latched <= 1'b1;
            if (!recoverable_scrub && kdf_done)
                kdf_done_latched <= 1'b1;
            if (!recoverable_scrub && kdf_seed_accepted) begin
                kdf_done_latched <= 1'b1;
                kdf_seed_done_latched <= 1'b1;
            end
            if (!recoverable_scrub && kdf_derive_accepted) begin
                kdf_done_latched <= 1'b1;
                kdf_derive_done_latched <= 1'b1;
            end

            if (security_zeroize || recoverable_scrub) begin
                key_install_done_latched <= 1'b0;
                key_rotate_done_latched <= 1'b0;
                kdf_done_latched <= 1'b0;
                kdf_seed_done_latched <= 1'b0;
                kdf_derive_done_latched <= 1'b0;
                for (int i = 0; i < 8; i++) begin
                    key_words[i] <= '0;
                    kdf_emk_words[i] <= '0;
                end
            end

            if (recoverable_scrub) begin
                attestation_commit <= 1'b0;
                attestation_allow <= 1'b0;
                attested_session_lo <= '0;
                attested_session_hi <= '0;
                key_install_valid <= 1'b0;
                key_install_producer <= 1'b0;
                key_install_direction <= 1'b0;
                key_install_next <= 1'b0;
                key_install_data <= '0;
                key_rotate_valid <= 1'b0;
                key_rotate_producer <= 1'b0;
                key_rotate_direction <= 1'b0;
                kdf_seed_valid <= 1'b0;
                kdf_seed_data <= '0;
                kdf_derive_valid <= 1'b0;
                kdf_clear_error <= 1'b0;
                root_evidence_generation <= '0;
            end

            /*
             * Non-secret boot policy and root-evidence CSRs remain writable
             * while zeroization is asserted; Stage 1 needs them to establish
             * the prerequisites for POLICY_LOCKED. Secret key/KDF staging is
             * separately gated below and can never override the wipe.
             */
            if (wr_en && !recoverable_scrub) begin
                if (addr >= 12'h100 && addr <= 12'h12c &&
                    addr[1:0] == 2'b00) begin
                    measurement_words[addr[5:2]] <= wdata;
                end else if (addr >= 12'h300 && addr <= 12'h32c &&
                             addr[1:0] == 2'b00) begin
                    root_measurement_words[addr[5:2]] <= wdata;
                end else begin
                    case (addr)
                        12'h130: security_version <= wdata;
                        12'h134: begin
                            measurement_commit <= wdata[0];
                            debug_commit <= wdata[1];
                            debug_allow <= wdata[2];
                        end
                        12'h138: attested_session_lo <= wdata;
                        12'h13c: attested_session_hi <= wdata;
                        12'h140: begin
                            attestation_commit <= wdata[0];
                            attestation_allow <= wdata[1];
                        end
                        12'h330: begin
                            root_configuration_authenticated <= wdata[0];
                            root_production_lifecycle <= wdata[1];
                            root_debug_locked <= wdata[2];
                            root_managed_deployment <= wdata[3];
                        end
                        12'h334: begin
                            if (wdata[0])
                                root_evidence_commit <= 1'b1;
                        end
                        12'h338: root_evidence_generation <= wdata;
                        12'h180: iopmp_cfg_index <= wdata[1:0];
                        12'h184: begin
                            iopmp_cfg_entry_enable <= wdata[0];
                            iopmp_cfg_allow_read <= wdata[1];
                            iopmp_cfg_allow_write <= wdata[2];
                        end
                        12'h188: iopmp_base_lo <= wdata;
                        12'h18c: iopmp_base_hi <= wdata;
                        12'h190: iopmp_limit_lo <= wdata;
                        12'h194: iopmp_limit_hi <= wdata;
                        12'h198: iopmp_cfg_source_mask <= wdata[15:0];
                        12'h19c: begin
                            if (wdata[0])
                                iopmp_cfg_write <= 1'b1;
                            else if (wdata[1])
                                iopmp_cfg_lock <= 1'b1;
                        end
                        12'h220: begin
                            if (!security_zeroize && wdata[0]) begin
                                key_install_done_latched <= 1'b0;
                                key_install_valid <= 1'b1;
                                key_install_producer <= wdata[3];
                                key_install_direction <= wdata[1];
                                key_install_next <= wdata[2];
                                key_install_data <= {
                                    key_words[0], key_words[1],
                                    key_words[2], key_words[3],
                                    key_words[4], key_words[5],
                                    key_words[6], key_words[7]
                                };
                                for (int i = 0; i < 8; i++)
                                    key_words[i] <= '0;
                            end else if (!security_zeroize && wdata[8]) begin
                                key_rotate_done_latched <= 1'b0;
                                key_rotate_valid <= 1'b1;
                                key_rotate_producer <= wdata[10];
                                key_rotate_direction <= wdata[9];
                            end
                        end
                        12'h260: begin
                            if (!security_zeroize && wdata[0]) begin
                                kdf_done_latched <= 1'b0;
                                kdf_seed_done_latched <= 1'b0;
                                kdf_derive_done_latched <= 1'b0;
                                kdf_seed_valid <= 1'b1;
                                kdf_seed_data <= {
                                    kdf_emk_words[0], kdf_emk_words[1],
                                    kdf_emk_words[2], kdf_emk_words[3],
                                    kdf_emk_words[4], kdf_emk_words[5],
                                    kdf_emk_words[6], kdf_emk_words[7]
                                };
                                for (int i = 0; i < 8; i++)
                                    kdf_emk_words[i] <= '0;
                            end
                            if (!security_zeroize && wdata[1]) begin
                                kdf_done_latched <= 1'b0;
                                kdf_seed_done_latched <= 1'b0;
                                kdf_derive_done_latched <= 1'b0;
                                kdf_derive_valid <= 1'b1;
                            end
                            if (!security_zeroize && wdata[2])
                                kdf_clear_error <= 1'b1;
                        end
                        default: begin
                            if (!security_zeroize &&
                                addr >= 12'h200 && addr <= 12'h21c &&
                                addr[1:0] == 2'b00)
                                key_words[addr[4:2]] <= wdata;
                            else if (!security_zeroize &&
                                     addr >= 12'h240 && addr <= 12'h25c &&
                                     addr[1:0] == 2'b00)
                                kdf_emk_words[addr[4:2]] <= wdata;
                        end
                    endcase
                end
            end
        end
    end

`ifndef SYNTHESIS
    property key_pulse_is_one_cycle;
        @(posedge clk) key_install_valid |=> !key_install_valid;
    endproperty
    assert property (key_pulse_is_one_cycle);

    property secret_handoffs_are_one_cycle;
        @(posedge clk) kdf_seed_valid |=> !kdf_seed_valid && kdf_seed_data == 0;
    endproperty
    assert property (secret_handoffs_are_one_cycle);

    property root_commit_is_one_cycle;
        @(posedge clk) root_evidence_commit |=> !root_evidence_commit;
    endproperty
    assert property (root_commit_is_one_cycle);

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
        attested_session_lo == 0 && attested_session_hi == 0 &&
        !key_install_valid && key_install_data == 0 &&
        !kdf_seed_valid && kdf_seed_data == 0 &&
        !key_install_done_latched && !key_rotate_done_latched &&
        !kdf_done_latched && !kdf_seed_done_latched &&
        !kdf_derive_done_latched);
`endif
endmodule
