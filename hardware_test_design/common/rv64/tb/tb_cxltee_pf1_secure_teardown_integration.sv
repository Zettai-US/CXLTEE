`timescale 1ns/1ps

module tb_cxltee_pf1_secure_teardown_integration;
    localparam logic [63:0] SID = 64'hc001_cafe_0123_4567;
    localparam logic [31:0] SEP = 32'h2a;
    localparam logic [3:0] ST_OPEN = 4'd1, ST_WAIT_FW = 4'd3;
    localparam logic [3:0] ST_WAIT_DRAIN = 4'd4;
    localparam logic [3:0] ST_RESET_SCRUB = 4'd5, ST_CLEAN = 4'd7;
    localparam logic [3:0] ST_FAULT_PRE = 4'd8, ST_FAULT_POST = 4'd9;
    localparam logic [3:0] ST_REQUIESCE = 4'd10;

    logic cxl_clk = 0, sys_clk = 0, pf1_clk = 0;
    logic cxl_rst_n = 0, sys_rst_n = 0, pf1_rst_n = 0;
    always #2 cxl_clk = ~cxl_clk;
    always #3 sys_clk = ~sys_clk;
    always #5 pf1_clk = ~pf1_clk;

    initial begin
        #2_000_000;
        $display("WATCHDOG state=%0d active=%0b epoch=%0b protocol=%0b source_protocol=%0b source_meta=%0b candidate_protocol=%0b cand_hold=%0b cand_accept=%0b cand_inflight=%0b cdc_ready=%0b cdc_valid=%0b sys_close=%0b sys_done=%0b quarantine=%0b reload_req=%0b reload_auth=%0b unlocked=%0b lock=%0b",
            teardown_state, teardown_active, teardown_epoch,
            protocol_fault_cxl, dut.source_protocol_fault_cxl,
            dut.source_protocol_fault_meta_cxl, candidate_protocol_fault,
            dut.candidate_hold_valid_sys,
            dut.candidate_boundary_accepted_sys,
            dut.candidate_cdc_inflight_sys, secure_session_cdc_ready,
            secure_session_valid_cxl, sys_close, sys_done,
            restart_quarantine_active, runtime_reload_request,
            runtime_reload_authorized, runtime_reload_unlocked,
            runtime_reload_lock_rearmed);
        $display("WATCHDOG clients island=%0b/%0b pf1=%0b/%0b cxl=%0b/%0b cand_clean=%0b/%0b lease_clean=%0b/%0b base=%0b captured=%0b/%0b session_src=%0b/%0b attest_s=%0b/%0b writers=%0b/%0b,%0b/%0b",
            island_sys_done, island_sys_epoch, pf1_done, pf1_epoch,
            cxl_done, cxl_epoch, candidate_source_clean,
            candidate_source_clean_epoch, lease_source_clean,
            lease_source_clean_epoch, dut.security_base_done,
            dut.sys_completion_captured, dut.sys_completion_epoch,
            dut.session_src_flush_done_sys,
            dut.session_src_flush_ack_epoch_sys,
            attest_s_done, attest_s_epoch, writer0_done, writer0_epoch,
            writer1_done, writer1_epoch);
        $display("WATCHDOG ordering release_cxl=%0b release_sys=%0b qcap=%0b/%0b reload_started=%0b bootgen=%0d island_q=%0b island_ready=%0b/%0b",
            dut.restart_release_request_cxl, restart_release_request,
            dut.quarantine_entry_captured, dut.quarantine_entry_epoch,
            dut.runtime_reload_cycle_started, boot_generation,
            restart_quarantine_active, restart_locked_ready,
            restart_locked_ready_epoch);
        $fatal(1, "integration watchdog timeout");
    end

    logic session_reset_request, session_reset_accepted;
    logic session_reset_transport_ready;
    logic pf1_memory_access_en, pf1_bus_master_en;
    logic candidate_valid, candidate_authorized;
    logic [63:0] candidate_session_id;
    logic [31:0] candidate_session_epoch;
    logic candidate_direction;
    logic [15:0] candidate_stream_id;
    logic [63:0] candidate_initial_sequence;
    logic [255:0] candidate_k1_key, candidate_k2_key;
    logic candidate_accept, candidate_reject;
    logic active_session_snapshot_valid;
    logic [63:0] active_session_id_snapshot;
    logic [31:0] active_session_epoch_snapshot;
    logic lease_refresh_valid;
    logic [63:0] lease_refresh_session_id;
    logic [31:0] lease_refresh_session_epoch;
    logic policy_run, attestation_authorized, root_evidence_live;
    logic lease_refresh_accept, lease_refresh_reject;
    logic fw_quiesce_request, rocket_stop_new_axi;
    logic rocket_local_reset_request, private_scrub_request;
    logic restart_release_request, teardown_active;
    logic clean_for_new_session, session_dependent_close, teardown_epoch;
    logic [5:0] teardown_cause;
    logic protocol_fault_cxl;
    logic [3:0] pf0_bulk_open_cxl;
    logic pre_reset_fault, post_reset_fault;
    logic [1:0] fault_phase;
    logic [3:0] teardown_state;
    logic [63:0] teardown_count, teardown_last_cycles;

    logic fw_ack_valid, fw_ack_epoch;
    logic [1:0] axi_accept, axi_retire, mmio_accept, mmio_retire;
    logic [1:0] converter_accept, converter_retire;
    logic firmware_quiesced_ack, firmware_quiesced_ack_epoch;
    logic rocket_initial_drain_done, rocket_initial_drain_ack_epoch;
    logic rocket_local_reset_observed, rocket_local_reset_ack_epoch;
    logic island_sys_done, island_sys_epoch;
    logic restart_locked_ready, restart_locked_ready_epoch;
    logic restart_drain_done, restart_drain_ack_epoch;
    logic rocket_local_rst_n, rocket_accept_enable;
    logic restart_quarantine_active, runtime_reload_authorized;
    logic runtime_reload_request, runtime_reload_unlocked;
    logic [31:0] boot_generation;
    logic [7:0] obligation_count;
    logic runtime_reload_lock_rearmed, measured_locked_ready, measured_epoch;
    logic runtime_exec_enable, runtime_write_lock_active;
    logic [6:0] reset_config_sentinels;

    logic stage1_done, stage1_epoch, workspace_done, workspace_epoch;
    logic trust_done, trust_epoch;
    logic kim_done, kim_epoch, pull_done, pull_epoch;
    logic kim_done_raw;
    logic mask_kim_done = 1'b0;
    // Inject a missing observation at the coordinator boundary without forcing
    // the participant's own output low and contradicting its local assertions.
    assign kim_done = kim_done_raw && !mask_kim_done;
    logic attest_m_done, attest_m_epoch, attest_s_done, attest_s_epoch;
    logic session_src_done, session_src_epoch;
    logic session_dst_done, session_dst_epoch;
    logic writer0_done, writer0_epoch, writer1_done, writer1_epoch;
    logic [2:0] writer0_close_cycles, writer1_close_cycles;
    logic pf1_done, pf1_epoch, sys_done, sys_epoch, cxl_done, cxl_epoch;
    logic pf1_close, sys_close, cxl_close;
    logic pf1_status_known;
    logic candidate_source_clean, candidate_source_clean_epoch;
    logic lease_source_clean, lease_source_clean_epoch;
    logic candidate_protocol_fault;
    logic teardown_active_pf1, teardown_epoch_pf1;
    logic teardown_active_sys, teardown_epoch_sys;
    logic secure_session_source_idle;
    logic secure_session_cdc_ready, secure_session_cdc_accepted;
    logic secure_session_valid_cxl, secure_session_update_cxl;
    logic secure_session_revoke_cxl;
    logic [63:0] secure_session_id_cxl;
    logic [31:0] secure_session_epoch_cxl;
    logic secure_session_direction_cxl;
    logic [15:0] secure_session_stream_id_cxl;
    logic [63:0] secure_session_initial_sequence_cxl;
    logic [255:0] secure_session_k1_cxl, secure_session_k2_cxl;

    cxltee_pf1_teardown_integration #(
        .CXL_CLOCK_HZ(64'd128), .LEASE_CYCLES(64'd128),
        // Leave enough margin for two independently acknowledged PF1 writes
        // to cross both CDC directions while the ordered-teardown test holds
        // firmware quiesce.  The timeout test below still exercises expiry.
        .PRE_RESET_TIMEOUT_CYCLES(64'd256),
        .WALKER_TIMEOUT_CYCLES(64'd50_000),
        .RESTART_TIMEOUT_CYCLES(64'd32),
        .RESTART_DRAIN_TIMEOUT_CYCLES(64'd16)
    ) dut (
        .cxl_clk, .cxl_reset_n(cxl_rst_n),
        .sys_clk, .sys_reset_n(sys_rst_n),
        .pf1_clk, .pf1_reset_n(pf1_rst_n),
        .session_reset_request_pf1(session_reset_request),
        .session_reset_accepted_pf1(session_reset_accepted),
        .session_reset_transport_ready_pf1(session_reset_transport_ready),
        .pf1_memory_access_en, .pf1_bus_master_en,
        .candidate_request_sys(candidate_valid),
        .candidate_session_id_in_sys(candidate_session_id),
        .candidate_session_epoch_in_sys(candidate_session_epoch),
        .candidate_policy_run_in_sys(candidate_authorized),
        .candidate_attestation_authorized_in_sys(candidate_authorized),
        .candidate_root_evidence_live_in_sys(candidate_authorized),
        .candidate_direction_in_sys(candidate_direction),
        .candidate_stream_id_in_sys(candidate_stream_id),
        .candidate_initial_sequence_in_sys(candidate_initial_sequence),
        .candidate_k1_key_in_sys(candidate_k1_key),
        .candidate_k2_key_in_sys(candidate_k2_key),
        .lease_request_sys(lease_refresh_valid),
        .trusted_policy_run_sys(policy_run),
        .trusted_authorized_session_id_sys(SID),
        .trusted_root_evidence_live_sys(root_evidence_live),
        .session_revoke_sys(1'b0),
        .firmware_quiesced_ack_sys(firmware_quiesced_ack),
        .firmware_quiesced_ack_epoch_sys(firmware_quiesced_ack_epoch),
        .rocket_initial_drain_done_sys(rocket_initial_drain_done),
        .rocket_initial_drain_ack_epoch_sys(
            rocket_initial_drain_ack_epoch),
        .rocket_local_reset_observed_sys(rocket_local_reset_observed),
        .rocket_local_reset_ack_epoch_sys(
            rocket_local_reset_ack_epoch),
        .restart_locked_ready_sys(restart_locked_ready),
        .restart_locked_ready_epoch_sys(restart_locked_ready_epoch),
        .restart_drain_done_sys(restart_drain_done),
        .restart_drain_ack_epoch_sys(restart_drain_ack_epoch),
        .runtime_reload_request_sys(runtime_reload_request),
        .runtime_reload_unlocked_sys(runtime_reload_unlocked),
        .runtime_reload_lock_rearmed_sys(runtime_reload_lock_rearmed),
        .kim_scrub_done_pf1(kim_done),
        .kim_scrub_ack_epoch_pf1(kim_epoch),
        .pull_scrub_done_pf1(pull_done),
        .pull_scrub_ack_epoch_pf1(pull_epoch),
        .attest_m_flush_done_pf1(attest_m_done),
        .attest_m_flush_ack_epoch_pf1(attest_m_epoch),
        .security_scrub_done_sys(island_sys_done),
        .security_scrub_ack_epoch_sys(island_sys_epoch),
        .attest_s_flush_done_sys(attest_s_done),
        .attest_s_flush_ack_epoch_sys(attest_s_epoch),
        .writer0_lifecycle_done_cxl(writer0_done),
        .writer0_lifecycle_ack_epoch_cxl(writer0_epoch),
        .writer1_lifecycle_done_cxl(writer1_done),
        .writer1_lifecycle_ack_epoch_cxl(writer1_epoch),
        .pf1_local_close(pf1_close), .sys_local_close(sys_close),
        .cxl_local_close(cxl_close), .pf1_status_known,
        .teardown_active_pf1, .teardown_epoch_pf1,
        .teardown_active_sys, .teardown_epoch_sys,
        .fw_quiesce_request_sys(fw_quiesce_request),
        .rocket_stop_new_axi_sys(rocket_stop_new_axi),
        .rocket_local_reset_request_sys(rocket_local_reset_request),
        .private_scrub_request_sys(private_scrub_request),
        .restart_release_request_sys(restart_release_request),
        .pre_reset_fault_sys(pre_reset_fault),
        .post_reset_fault_sys(post_reset_fault),
        .runtime_reload_authorized_sys(runtime_reload_authorized),
        .candidate_source_clean, .candidate_source_clean_epoch,
        .lease_source_clean, .lease_source_clean_epoch,
        .candidate_protocol_fault,
        .secure_session_source_idle_sys(secure_session_source_idle),
        .pf0_bulk_open_cxl,
        .secure_session_cdc_ready_sys(secure_session_cdc_ready),
        .secure_session_cdc_accepted_sys(secure_session_cdc_accepted),
        .secure_session_valid_cxl, .secure_session_update_cxl,
        .secure_session_revoke_cxl, .secure_session_id_cxl,
        .secure_session_epoch_cxl, .secure_session_direction_cxl,
        .secure_session_stream_id_cxl,
        .secure_session_initial_sequence_cxl,
        .secure_session_k1_cxl, .secure_session_k2_cxl,
        .teardown_active_cxl(teardown_active),
        .clean_for_new_session_cxl(clean_for_new_session),
        .session_dependent_close_cxl(session_dependent_close),
        .teardown_epoch_cxl(teardown_epoch), .teardown_cause_cxl(teardown_cause),
        .protocol_fault_cxl,
        .pre_reset_fault_cxl(), .post_reset_fault_cxl(),
        .fault_phase_cxl(fault_phase), .teardown_state_cxl(teardown_state),
        .teardown_count_cxl(teardown_count),
        .teardown_last_cycles_cxl(teardown_last_cycles),
        .active_session_snapshot_valid_cxl(active_session_snapshot_valid),
        .active_session_id_snapshot_cxl(active_session_id_snapshot),
        .active_session_epoch_snapshot_cxl(active_session_epoch_snapshot),
        .pf1_done, .pf1_ack_epoch(pf1_epoch),
        .sys_done, .sys_ack_epoch(sys_epoch),
        .cxl_done, .cxl_ack_epoch(cxl_epoch)
    );

    assign candidate_accept = dut.candidate_accept_cxl;
    assign candidate_reject = dut.candidate_reject_cxl;
    assign lease_refresh_accept = dut.lease_accept_cxl;
    assign lease_refresh_reject = dut.lease_reject_cxl;

    logic [31:0] session_reset_accept_count;
    always_ff @(posedge pf1_clk or negedge pf1_rst_n) begin
        if (!pf1_rst_n)
            session_reset_accept_count <= 32'b0;
        else if (session_reset_accepted)
            session_reset_accept_count <= session_reset_accept_count + 32'd1;
    end

    cxltee_rocket_security_island island (
        .clk(sys_clk), .sys_rst_n, .teardown_epoch, .fw_quiesce_request,
        .rocket_stop_new_axi, .rocket_local_reset_request,
        .private_scrub_request, .restart_release_request,
        .pre_reset_fault, .post_reset_fault, .fw_ack_valid, .fw_ack_epoch,
        .axi_accept, .axi_retire, .mmio_accept, .mmio_retire,
        .converter_accept, .converter_retire,
        .stage1_done, .stage1_epoch, .workspace_done, .workspace_epoch,
        .fabric_done(trust_done), .fabric_epoch(trust_epoch),
        .boot_reset_locked(1'b1), .zeroized_proof(1'b1),
        .runtime_reload_lock_rearmed, .measured_locked_ready, .measured_epoch,
        .ip2hdm_reset_n(reset_config_sentinels[6]),
        .cxl_rst_n_sync(reset_config_sentinels[5]),
        .secure_writer_rst_n_sync(reset_config_sentinels[4]),
        .ip2cafu_avmm_rstn(reset_config_sentinels[3]),
        .mc_ipresetn(reset_config_sentinels[2]),
        .emif_reset_n(reset_config_sentinels[1]),
        .emif_cal_reset_n(reset_config_sentinels[0]), .firmware_quiesced_ack,
        .firmware_quiesced_ack_epoch, .rocket_initial_drain_done,
        .rocket_initial_drain_ack_epoch, .rocket_local_reset_observed,
        .rocket_local_reset_ack_epoch, .sys_scrub_done(island_sys_done),
        .sys_scrub_ack_epoch(island_sys_epoch), .restart_locked_ready,
        .restart_locked_ready_epoch, .restart_drain_done,
        .restart_drain_ack_epoch, .rocket_local_rst_n,
        .rocket_uncore_rst_n(), .rocket_debug_rst_n(),
        .rocket_debug_jtag_rst_n(), .rocket_accept_enable,
        .restart_quarantine_active,
        .runtime_reload_authorized(runtime_reload_request),
        .boot_generation, .boot_generation_exhausted(), .obligation_count
    );

    // These are the real scrub/flush clients. Other protocol inputs are idle.
    /* verilator lint_off PINMISSING */
    rv64_stage1_tcm #(.INIT_FILE("")) stage1 (
        .clk(sys_clk), .rst_n(sys_rst_n), .scrub_request(private_scrub_request),
        .scrub_epoch(teardown_epoch), .firmware_quiesced(firmware_quiesced_ack),
        .local_reset_active(!rocket_local_rst_n), .scrub_done(stage1_done),
        .scrub_done_epoch(stage1_epoch));
    rv64_secure_local_ram #(.BASE_ADDR(35'h0_8008_0000),
        .END_ADDR(35'h0_8008_0040), .EXECUTABLE(1'b0),
        .LOCK_WRITES_ON_EXEC(1'b0)) workspace (
        .clk(sys_clk), .rst_n(sys_rst_n), .exec_enable(1'b0),
        .scrub_request(private_scrub_request), .scrub_epoch(teardown_epoch),
        .firmware_quiesced(firmware_quiesced_ack),
        .local_reset_active(!rocket_local_rst_n), .scrub_done(workspace_done),
        .scrub_done_epoch(workspace_epoch), .reload_unlock_request(1'b0),
        .reload_unlock_epoch(1'b0), .current_reset_epoch(teardown_epoch));
    rv64_secure_local_ram #(.BASE_ADDR(35'h0_8004_0000),
        .END_ADDR(35'h0_8004_0040), .EXECUTABLE(1'b1),
        .LOCK_WRITES_ON_EXEC(1'b1)) runtime_ram (
        .clk(sys_clk), .rst_n(sys_rst_n), .exec_enable(runtime_exec_enable),
        .scrub_request(1'b0), .scrub_epoch(teardown_epoch),
        .firmware_quiesced(firmware_quiesced_ack),
        .local_reset_active(!rocket_local_rst_n),
        .reload_unlock_request(runtime_reload_authorized &&
                               !runtime_exec_enable),
        .reload_unlock_epoch(teardown_epoch),
        .current_reset_epoch(teardown_epoch),
        .reload_unlocked(runtime_reload_unlocked),
        .write_lock_active(runtime_write_lock_active));
    assign runtime_reload_lock_rearmed = runtime_write_lock_active;
    assign measured_locked_ready = runtime_exec_enable &&
                                   runtime_write_lock_active;
    cxltee_trust_control trust (
        .clk(sys_clk), .rst_n(sys_rst_n), .scrub_request(sys_close),
        .scrub_epoch(teardown_epoch), .scrub_done(trust_done),
        .scrub_ack_epoch(trust_epoch),
        .teardown_reset_request(private_scrub_request),
        .teardown_reset_epoch(teardown_epoch),
        .current_boot_generation(boot_generation),
        .root_refresh_authorized(1'b0));
    key_install_mailbox kim (
        .clk(pf1_clk), .rst_n(pf1_rst_n), .scrub_request(pf1_close),
        .scrub_epoch(teardown_epoch), .scrub_done(kim_done_raw),
        .scrub_ack_epoch(kim_epoch));
    cxl_gpu_pull_window #(.FIFO_DEPTH(4)) pull (
        .clk(pf1_clk), .rst_n(pf1_rst_n), .scrub_request(pf1_close),
        .scrub_epoch(teardown_epoch), .scrub_done(pull_done),
        .scrub_ack_epoch(pull_epoch), .session_reset_accepted(1'b0));
    avmm_cdc_bridge #(.ADDR_W(12), .DATA_W(64), .BE_W(8), .BURST_W(1)) attest (
        .m_clk(pf1_clk), .m_rst_n(pf1_rst_n), .m_flush_active(pf1_close),
        .m_flush_epoch(teardown_epoch), .m_flush_done(attest_m_done),
        .m_flush_ack_epoch(attest_m_epoch), .s_clk(sys_clk),
        .s_rst_n(sys_rst_n), .s_flush_active(sys_close),
        .s_flush_epoch(teardown_epoch), .s_flush_done(attest_s_done),
        .s_flush_ack_epoch(attest_s_epoch));
    /* verilator lint_on PINMISSING */

    always_ff @(posedge cxl_clk or negedge cxl_rst_n) begin
        if (!cxl_rst_n) begin
            writer0_done <= 1'b1; writer0_epoch <= 1'b0;
            writer1_done <= 1'b1; writer1_epoch <= 1'b0;
            writer0_close_cycles <= 3'b0;
            writer1_close_cycles <= 3'b0;
        end else if (cxl_close) begin
            if (writer0_epoch != teardown_epoch) begin
                writer0_done <= 1'b0;
                writer0_close_cycles <= writer0_close_cycles + 3'd1;
                if (writer0_close_cycles == 3'd2) begin
                    writer0_done <= 1'b1;
                    writer0_epoch <= teardown_epoch;
                end
            end
            if (writer1_epoch != teardown_epoch) begin
                writer1_done <= 1'b0;
                writer1_close_cycles <= writer1_close_cycles + 3'd1;
                if (writer1_close_cycles == 3'd4) begin
                    writer1_done <= 1'b1;
                    writer1_epoch <= teardown_epoch;
                end
            end
        end else begin
            writer0_close_cycles <= 3'b0;
            writer1_close_cycles <= 3'b0;
        end
    end

    logic status_update, status_active, status_clean, status_fault;
    logic [1:0] status_fault_phase;
    logic status_epoch;
    logic [5:0] status_cause;
    logic [63:0] status_count, status_last_cycles;
    cxltee_teardown_status_cdc status_cdc (
        .src_clk(cxl_clk), .src_rst_n(cxl_rst_n), .src_status_update(1'b1),
        .src_active(teardown_active), .src_clean(clean_for_new_session),
        .src_fault(pre_reset_fault || post_reset_fault || protocol_fault_cxl),
        .src_fault_phase(fault_phase), .src_epoch(teardown_epoch),
        .src_cause(teardown_cause), .src_count(teardown_count),
        .src_last_cycles(teardown_last_cycles), .src_busy(),
        .dst_clk(pf1_clk), .dst_rst_n(pf1_rst_n), .dst_ready(1'b1),
        .dst_status_update(status_update), .dst_active(status_active),
        .dst_clean(status_clean),
        .dst_fault(status_fault), .dst_fault_phase(status_fault_phase),
        .dst_epoch(status_epoch), .dst_cause(status_cause),
        .dst_count(status_count), .dst_last_cycles(status_last_cycles));
    wire observed_status_active = pf1_status_known ? status_active : 1'b1;
    wire observed_status_clean = pf1_status_known ? status_clean : 1'b0;
    wire observed_status_fault = pf1_status_known ? status_fault : 1'b1;

    task automatic tick(input int n = 1);
        repeat (n) begin @(posedge cxl_clk); #1; end
    endtask
    task automatic reset_all;
        begin
            mask_kim_done = 1'b0;
            session_reset_request = 0; candidate_valid = 0;
            candidate_authorized = 0; candidate_session_id = 0;
            candidate_session_epoch = 0; lease_refresh_valid = 0;
            candidate_direction = 0; candidate_stream_id = 0;
            candidate_initial_sequence = 0;
            candidate_k1_key = 0; candidate_k2_key = 0;
            lease_refresh_session_id = 0; lease_refresh_session_epoch = 0;
            policy_run = 1; attestation_authorized = 1; root_evidence_live = 1;
            pf1_memory_access_en = 1; pf1_bus_master_en = 1;
            fw_ack_valid = 0; fw_ack_epoch = 0;
            axi_accept = 0; axi_retire = 0; mmio_accept = 0; mmio_retire = 0;
            converter_accept = 0; converter_retire = 0;
            runtime_exec_enable = 0;
            measured_epoch = 0; reset_config_sentinels = 7'h7f;
            cxl_rst_n = 0; sys_rst_n = 0; pf1_rst_n = 0;
            tick(4); sys_rst_n = 1; pf1_rst_n = 1; cxl_rst_n = 1;
            repeat (4) @(posedge sys_clk);
            runtime_exec_enable = 1;
            repeat (2) @(posedge sys_clk);
            runtime_exec_enable = 0;
            tick(8);
            if (!runtime_reload_lock_rearmed)
                $fatal(1, "runtime RAM did not enter its real write lock");
        end
    endtask

    task automatic pulse_session_reset_expect_accept;
        logic [31:0] accepts_before;
        int wait_cycles;
        begin
            wait (session_reset_transport_ready);
            accepts_before = session_reset_accept_count;
            session_reset_request = 1'b1;
            for (wait_cycles = 0;
                 wait_cycles < 32 &&
                 session_reset_accept_count == accepts_before;
                 wait_cycles++)
                @(posedge pf1_clk);
            #1;
            if (session_reset_accept_count != accepts_before + 32'd1)
                $fatal(1, "distinct SESSION_RESET write was not acknowledged exactly once");
            session_reset_request = 1'b0;
            wait (session_reset_transport_ready);
        end
    endtask

    task automatic test_pf1_reset_does_not_forge_reset_ack;
        logic [31:0] accepts_before;
        begin
            reset_all();
            wait (session_reset_transport_ready);
            accepts_before = session_reset_accept_count;

            // Model an old CXL acknowledgement still asserted while PF1 is
            // independently reset.  Recovery must baseline/drain that level,
            // never reinterpret it as a new transaction acknowledgement.
            force dut.session_reset_ack_cxl = 1'b1;
            pf1_rst_n = 1'b0;
            repeat (2) @(posedge pf1_clk);
            pf1_rst_n = 1'b1;
            repeat (6) @(posedge pf1_clk);
            if (session_reset_accept_count != accepts_before ||
                session_reset_transport_ready)
                $fatal(1, "PF1-only reset forged a SESSION_RESET acknowledgement");

            release dut.session_reset_ack_cxl;
            wait (session_reset_transport_ready);
            pulse_session_reset_expect_accept();
            if (session_reset_accept_count != accepts_before + 32'd1)
                $fatal(1, "SESSION_RESET was lost after PF1 ack-channel recovery");
        end
    endtask

    task automatic request_teardown_and_ack_firmware;
        begin
            pulse_session_reset_expect_accept();
            wait_state(ST_WAIT_FW, 32);
            fw_ack_epoch = teardown_epoch;
            fw_ack_valid = 1;
            repeat (3) @(posedge sys_clk);
            fw_ack_valid = 0;
            wait_state(ST_RESET_SCRUB, 64);
        end
    endtask

    task automatic wait_restart_quarantine(input logic complete_relock = 1'b1);
        begin
            wait (island_sys_done && pf1_done && cxl_done &&
                  candidate_source_clean && lease_source_clean);
            if (sys_done)
                $fatal(1, "sys_done ignored runtime reload relock");
            if (runtime_reload_authorized)
                $fatal(1, "runtime unlocked before quarantine capture");
            wait_state(4'd6, 128);
            $display("TRACE entered quarantine epoch=%0b syscap=%0b/%0b",
                teardown_epoch, dut.sys_completion_captured,
                dut.sys_completion_epoch);
            if (rocket_local_rst_n || restart_quarantine_active)
                $fatal(1, "Rocket reset released before quarantine reload");
            wait (runtime_reload_authorized);
            $display("TRACE runtime reload authorized qcap=%0b/%0b",
                dut.quarantine_entry_captured, dut.quarantine_entry_epoch);
            if (rocket_local_rst_n)
                $fatal(1, "Rocket reset released before reload unlock accepted");
            wait (runtime_reload_unlocked);
            $display("TRACE runtime RAM unlocked old_lock=%0b",
                runtime_reload_lock_rearmed);
            if (sys_done || runtime_reload_lock_rearmed || rocket_local_rst_n)
                $fatal(1, "sys completion accepted a transient old lock");
            wait (restart_release_request && rocket_local_rst_n);
            if (!restart_quarantine_active)
                $fatal(1, "restart quarantine did not release only Rocket reset");
            if (complete_relock) begin
                measured_epoch = teardown_epoch;
                runtime_exec_enable = 1;
                wait (runtime_reload_lock_rearmed && !runtime_reload_unlocked);
                wait (sys_done);
            end
        end
    endtask
    task automatic open_session;
        begin
            candidate_session_id = SID; candidate_session_epoch = SEP;
            candidate_direction = 1'b1;
            candidate_stream_id = 16'h55aa;
            candidate_initial_sequence = 64'h1020_3040_5060_7080;
            candidate_k1_key = 256'h1111_2222_3333_4444_5555_6666_7777_8888_9999_aaaa_bbbb_cccc_dddd_eeee_ffff_0001;
            candidate_k2_key = 256'hffff_eeee_dddd_cccc_bbbb_aaaa_9999_8888_7777_6666_5555_4444_3333_2222_1111_0002;
            candidate_authorized = 1; candidate_valid = 1;
            repeat (2) @(posedge sys_clk);
            candidate_valid = 0; candidate_authorized = 0;
            wait_state(ST_OPEN, 64);
            wait (candidate_source_clean && secure_session_valid_cxl);
            if (teardown_state != ST_OPEN || active_session_id_snapshot != SID ||
                active_session_epoch_snapshot != SEP) begin
                $display("candidate debug state=%0d accept=%0b reject=%0b valid=%0b id=%h epoch=%h cause=%b",
                    teardown_state, candidate_accept, candidate_reject,
                    active_session_snapshot_valid, active_session_id_snapshot,
                    active_session_epoch_snapshot, teardown_cause);
                $display("mse raw=%b meta=%b sync=%b prev=%b armed=%b bme raw=%b meta=%b sync=%b prev=%b armed=%b",
                    pf1_memory_access_en,
                    dut.u_pf1_secure_teardown_boundary.pf1_mse_sync_meta,
                    dut.u_pf1_secure_teardown_boundary.pf1_mse_sync,
                    dut.u_pf1_secure_teardown_boundary.pf1_mse_previous,
                    dut.u_pf1_secure_teardown_boundary.pf1_mse_fall_armed,
                    pf1_bus_master_en,
                    dut.u_pf1_secure_teardown_boundary.pf1_bme_sync_meta,
                    dut.u_pf1_secure_teardown_boundary.pf1_bme_sync,
                    dut.u_pf1_secure_teardown_boundary.pf1_bme_previous,
                    dut.u_pf1_secure_teardown_boundary.pf1_bme_fall_armed);
                $fatal(1, "candidate identity/proof was not retained atomically");
            end
            if (secure_session_id_cxl != SID ||
                secure_session_k1_cxl != candidate_k1_key ||
                secure_session_k2_cxl != candidate_k2_key ||
                dut.candidate_k1_key_sys != 256'b0 ||
                dut.candidate_k2_key_sys != 256'b0)
                $fatal(1, "accepted candidate was not captured then erased");
            tick(3);
        end
    endtask
    task automatic wait_state(input logic [3:0] wanted, input int limit);
        int i;
        begin
            for (i = 0; i < limit && teardown_state != wanted; i++) tick();
            if (teardown_state != wanted)
                $fatal(1, "state timeout wanted=%0d got=%0d", wanted, teardown_state);
        end
    endtask

    task automatic test_ordered_three_domain_teardown;
        logic epoch_before_repeat;
        begin
            reset_all(); open_session();
            @(negedge sys_clk);
            axi_accept = 2'd1;
            @(posedge sys_clk); #1;
            axi_accept = 0;
            if (obligation_count != 1)
                $fatal(1, "initial Rocket obligation was not retained");
            pulse_session_reset_expect_accept();
            wait_state(ST_WAIT_FW, 32);
            if (rocket_local_reset_request || private_scrub_request)
                $fatal(1, "local reset/scrub preceded firmware ack");
            if (!cxl_close)
                $fatal(1, "CXL active-or-mismatch closure escaped");
            if (pf0_bulk_open_cxl != 4'b0000)
                $fatal(1, "active teardown left a PF0 bulk gate open");
            tick(12);
            if (teardown_state != ST_WAIT_FW)
                $fatal(1, "reordered PF1/CXL acks advanced system phase");
            if (sys_done)
                $fatal(1, "system aggregate omitted a required teardown term");
            epoch_before_repeat = teardown_epoch;
            pulse_session_reset_expect_accept();
            tick(2);
            if (teardown_epoch != epoch_before_repeat ||
                teardown_state != ST_WAIT_FW)
                $fatal(1, "repeated reset retoggled/restarted active teardown");
            fw_ack_epoch = teardown_epoch; fw_ack_valid = 1;
            repeat (3) @(posedge sys_clk); fw_ack_valid = 0;
            wait_state(ST_WAIT_DRAIN, 64);
            if (rocket_local_reset_request || private_scrub_request ||
                obligation_count != 1)
                $fatal(1, "walker/reset started before initial Rocket drain");
            @(negedge sys_clk);
            axi_retire = 2'd1;
            @(posedge sys_clk); #1;
            axi_retire = 0;
            wait_state(ST_RESET_SCRUB, 64);
            wait (rocket_local_reset_request);
            if (reset_config_sentinels != 7'h7f)
                $fatal(1, "shared reset/config sentinel changed with Rocket reset");
            wait_restart_quarantine(1'b1);
            wait_state(ST_CLEAN, 128);
            if (active_session_snapshot_valid || active_session_id_snapshot != 0)
                $fatal(1, "dirty candidate survived teardown");
        end
    endtask

    task automatic test_lease_uses_retained_session;
        begin
            reset_all(); open_session();
            // Mutating firmware's staging identity after acceptance cannot
            // redirect refresh.  The request is populated from the retained
            // accepted-session snapshot, not these candidate staging wires.
            candidate_session_id = SID ^ 64'hffff;
            candidate_session_epoch = SEP + 1;
            lease_refresh_session_id = active_session_id_snapshot;
            lease_refresh_session_epoch = active_session_epoch_snapshot;
            lease_refresh_valid = 1;
            wait (dut.lease_hold_valid_sys);
            lease_refresh_valid = 0;
            wait (lease_refresh_accept);
            wait (lease_source_clean);
            if (lease_refresh_reject || teardown_state != ST_OPEN ||
                dut.lease_session_id_sys != 64'b0 ||
                dut.lease_session_epoch_sys != 32'b0)
                $fatal(1, "staging mutation redirected retained-session lease");
            tick(2);
        end
    endtask

    task automatic test_inflight_bundles_wait_for_reject;
        logic [63:0] held_candidate_id, held_lease_id;
        logic [31:0] held_candidate_epoch, held_lease_epoch;
        begin
            reset_all(); open_session();
            candidate_session_id = SID ^ 64'h10;
            candidate_session_epoch = SEP + 1;
            candidate_authorized = 1;
            candidate_k1_key = {256{1'b1}};
            candidate_k2_key = {128{2'b10}};
            candidate_valid = 1;
            lease_refresh_session_id = SID;
            lease_refresh_session_epoch = SEP;
            lease_refresh_valid = 1;
            held_candidate_id = candidate_session_id;
            held_candidate_epoch = candidate_session_epoch;
            held_lease_id = lease_refresh_session_id;
            held_lease_epoch = lease_refresh_session_epoch;
            wait (dut.candidate_hold_valid_sys && dut.lease_hold_valid_sys);
            if (dut.candidate_session_id_sys != held_candidate_id ||
                dut.candidate_session_epoch_sys != held_candidate_epoch ||
                dut.lease_session_id_sys != SID ||
                dut.lease_session_epoch_sys != SEP)
                $fatal(1, "source bundle was not retained before decision");
            candidate_valid = 0;
            lease_refresh_valid = 0;
            candidate_authorized = 0;
            // Once captured, a reset may close the system side, but neither
            // bundle may disappear until its explicit boundary decision
            // returns.  Starting teardown only after capture also ensures the
            // retained lease identity cannot be replaced by close-time zeros.
            fork
                begin
                    pulse_session_reset_expect_accept();
                    wait_state(ST_WAIT_FW, 32);
                end
                begin
                    wait (candidate_reject && lease_refresh_reject);
                    if (dut.candidate_session_id_sys != held_candidate_id ||
                        dut.candidate_session_epoch_sys != held_candidate_epoch)
                        $fatal(1, "candidate changed before reject decision");
                end
            join
            wait (candidate_source_clean && lease_source_clean);
            if (!candidate_reject && !lease_refresh_reject &&
                !teardown_active)
                $fatal(1, "active teardown did not explicitly reject bundles");
            if (dut.candidate_k1_key_sys != 256'b0 ||
                dut.candidate_k2_key_sys != 256'b0 ||
                active_session_id_snapshot != SID)
                $fatal(1, "rejected source bundle was not erased");
            tick(2);
        end
    endtask

    task automatic test_dirty_candidate_preserves_snapshot;
        begin
            reset_all(); open_session();
            candidate_session_id = SID ^ 64'h1;
            candidate_session_epoch = SEP;
            candidate_authorized = 1;
            candidate_k1_key = 256'hdead_beef;
            candidate_k2_key = 256'hfeed_face;
            candidate_valid = 1;
            wait (dut.candidate_hold_valid_sys);
            candidate_valid = 0;
            candidate_authorized = 0;
            wait (candidate_reject);
            if (active_session_id_snapshot != SID ||
                active_session_epoch_snapshot != SEP)
                $fatal(1, "dirty candidate overwrote retained session identity");
            wait (candidate_source_clean);
            if (dut.candidate_k1_key_sys != 256'b0 ||
                dut.candidate_k2_key_sys != 256'b0)
                $fatal(1, "dirty-rejected candidate key copies survived");
            wait_state(ST_WAIT_FW, 32);
            if (!teardown_active || !teardown_cause[4])
                $fatal(1, "dirty candidate did not trigger closed teardown");
            fw_ack_epoch = teardown_epoch;
            fw_ack_valid = 1;
            repeat (3) @(posedge sys_clk);
            fw_ack_valid = 0;
            wait_state(ST_RESET_SCRUB, 64);
            wait_restart_quarantine(1'b1);
            wait_state(ST_CLEAN, 128);
            if (!candidate_source_clean ||
                candidate_source_clean_epoch != teardown_epoch)
                $fatal(1, "dirty source was not erased before CLEAN_LOCKED");
        end
    endtask

    task automatic test_mse_bme_arming;
        begin
            reset_all(); pf1_memory_access_en = 0; pf1_bus_master_en = 0;
            tick(4); open_session(); tick(4);
            if (teardown_active) $fatal(1, "disabled-before-open edge fired");
            pf1_memory_access_en = 1; pf1_bus_master_en = 1; tick(4);
            pf1_memory_access_en = 0; tick(4);
            if (!teardown_active || !teardown_cause[1]) $fatal(1, "MSE fall lost");
            reset_all(); open_session(); pf1_bus_master_en = 0; tick(4);
            if (!teardown_active || !teardown_cause[2]) $fatal(1, "BME fall lost");
        end
    endtask

    task automatic test_pre_timeout_status;
        int status_wait;
        begin
            reset_all(); open_session();
            pulse_session_reset_expect_accept();
            wait_state(ST_FAULT_PRE, 384);
            if (rocket_local_reset_request || !rocket_local_rst_n)
                $fatal(1, "pre-reset timeout asserted local reset");
            for (status_wait = 0;
                 status_wait < 40 && !(status_update && status_fault);
                 status_wait++)
                @(posedge pf1_clk);
            #1;
            if (status_wait == 40 || !status_active || status_clean ||
                !status_fault ||
                status_fault_phase != 2'd1 ||
                status_epoch != teardown_epoch || !status_cause[0] ||
                status_count != 0 || status_last_cycles != 0)
                $fatal(1, "atomic status lost fault phase");
        end
    endtask

    task automatic test_post_reset_walker_timeout;
        begin
            reset_all(); open_session();
            force stage1_done = 1'b0;
            request_teardown_and_ack_firmware();
            wait_state(ST_FAULT_POST, 55_000);
            // The owner state is in cxl_clk; allow the explicit two-flop
            // post-fault request synchronizer to settle in sys_clk while
            // continuously proving that the already-held local reset never
            // opens during that CDC latency.
            repeat (4) begin
                @(posedge sys_clk); #1;
                if (rocket_local_rst_n)
                    $fatal(1, "walker fault released local reset during CDC");
            end
            if (!post_reset_fault || fault_phase != 2'd2 ||
                rocket_local_rst_n || !rocket_local_reset_request)
                $fatal(1, "walker timeout did not fail closed under local reset");
            if (reset_config_sentinels != 7'h7f)
                $fatal(1, "walker fault changed a shared reset/config sentinel");
            release stage1_done;
        end
    endtask

    task automatic test_restart_timeout_second_drain;
        logic restart_epoch;
        begin
            reset_all(); open_session();
            request_teardown_and_ack_firmware();
            // Keep measured lock-ready withheld so the owner remains in the
            // restart phase long enough to exercise its timeout/requiesce path.
            wait_restart_quarantine(1'b0);
            restart_epoch = teardown_epoch;
            $display("TRACE restart quarantine state=%0d epoch=%0b obligations=%0d local_rst_n=%0b",
                teardown_state, teardown_epoch, obligation_count,
                rocket_local_rst_n);

            // Work admitted only after the first reset is released becomes a
            // distinct restart obligation.  Timeout must stop admission and
            // drain it before the controller may reassert local reset.
            @(negedge sys_clk);
            axi_accept = 2'd1;
            @(posedge sys_clk); #1;
            axi_accept = 0;
            if (obligation_count != 1)
                $fatal(1, "restart work was not accepted as a new obligation");
            wait_state(ST_REQUIESCE, 64);
            // The state transition is owned by cxl_clk; prove the separate
            // stop-new request reaches sys_clk before allowing the outstanding
            // restart obligation to retire.
            while (!rocket_stop_new_axi) begin
                @(posedge sys_clk); #1;
                if (!rocket_local_rst_n)
                    $fatal(1, "restart requiesce reset before stop-new CDC");
            end
            $display("TRACE restart requiesce state=%0d epoch=%0b obligations=%0d stop=%0b",
                teardown_state, teardown_epoch, obligation_count,
                rocket_stop_new_axi);
            if (!rocket_local_rst_n || restart_drain_done)
                $fatal(1, "restart timeout skipped the distinct second drain");
            @(negedge sys_clk);
            axi_retire = 2'd1;
            @(posedge sys_clk); #1;
            axi_retire = 0;
            if (obligation_count != 0 || teardown_epoch != restart_epoch)
                $fatal(1, "restart obligation did not retire in the original epoch");
            wait_state(ST_FAULT_POST, 64);
            $display("TRACE restart post-fault state=%0d epoch=%0b obligations=%0d post=%0b",
                teardown_state, teardown_epoch, obligation_count,
                post_reset_fault);
            repeat (4) @(posedge sys_clk);
            if (rocket_local_rst_n || !post_reset_fault ||
                fault_phase != 2'd2 || teardown_epoch != restart_epoch ||
                teardown_count != 0)
                $fatal(1, "restart drain completion did not reassert reset closed");
            if (reset_config_sentinels != 7'h7f)
                $fatal(1, "restart fault changed a shared reset/config sentinel");
        end
    endtask

    task automatic pulse_pf1_reset_and_check(input logic closed_after_sync);
        begin
            pf1_rst_n = 1'b0;
            repeat (2) @(posedge pf1_clk);
            #1;
            if (pf1_status_known || !pf1_close ||
                !observed_status_active || observed_status_clean ||
                !observed_status_fault)
                $fatal(1, "PF1 reset exposed fail-open close/status");
            pf1_rst_n = 1'b1;
            @(posedge pf1_clk); #1;
            if (pf1_status_known || !pf1_close)
                $fatal(1, "PF1 reopened before synchronized snapshot");
            wait (pf1_status_known);
            repeat (2) @(posedge pf1_clk);
            if (pf1_close != closed_after_sync)
                $fatal(1, "PF1 synchronized close state is incorrect");
        end
    endtask

    task automatic test_pf1_independent_reset_fail_closed;
        begin
            reset_all(); open_session();
            wait (pf1_status_known && !pf1_close);
            pulse_pf1_reset_and_check(1'b0);

            pulse_session_reset_expect_accept();
            wait_state(ST_WAIT_FW, 32);
            pulse_pf1_reset_and_check(1'b1);

            wait_state(ST_FAULT_PRE, 384);
            pulse_pf1_reset_and_check(1'b1);
        end
    endtask

    task automatic test_epoch_mismatch_only_closes_each_domain;
        begin
            reset_all(); open_session();
            wait (!pf1_close && !sys_close && !cxl_close);
            if (pf0_bulk_open_cxl != 4'b1111 || teardown_active)
                $fatal(1, "open session did not expose four PF0 bulk gates");
            mask_kim_done = 1'b1;
            wait (pf1_close);
            if (teardown_active || sys_close || cxl_close)
                $fatal(1, "PF1 epoch mismatch was not domain-local");
            mask_kim_done = 1'b0;

            reset_all(); open_session();
            wait (!pf1_close && !sys_close && !cxl_close);
            force dut.sys_completion_epoch = ~dut.teardown_epoch_sys;
            wait (sys_close);
            if (teardown_active || pf1_close || cxl_close)
                $fatal(1, "system epoch mismatch was not domain-local");
            release dut.sys_completion_epoch;

            reset_all(); open_session();
            wait (!pf1_close && !sys_close && !cxl_close);
            force writer0_done = 1'b0;
            wait (cxl_close);
            if (teardown_active || pf1_close || sys_close ||
                pf0_bulk_open_cxl != 4'b0000)
                $fatal(1, "CXL epoch mismatch did not close all four PF0 bulk gates");
            release writer0_done;
        end
    endtask

    task automatic test_simultaneous_decision_reject_dominates;
        begin
            reset_all();
            cxl_rst_n = 1'b0;
            candidate_session_id = SID;
            candidate_session_epoch = SEP;
            candidate_authorized = 1'b1;
            candidate_k1_key = {256{1'b1}};
            candidate_k2_key = {256{1'b1}};
            candidate_valid = 1'b1;
            repeat (2) @(posedge sys_clk);
            candidate_valid = 1'b0;
            candidate_authorized = 1'b0;
            wait (dut.candidate_hold_valid_sys);
            force dut.candidate_accept_sync_sys =
                ~dut.candidate_accept_seen_sys;
            force dut.candidate_reject_sync_sys =
                ~dut.candidate_reject_seen_sys;
            @(posedge sys_clk); #1;
            release dut.candidate_accept_sync_sys;
            release dut.candidate_reject_sync_sys;
            if (!candidate_protocol_fault ||
                dut.candidate_hold_valid_sys ||
                dut.candidate_commit_sys || !candidate_source_clean ||
                dut.candidate_k1_key_sys != 256'b0 ||
                dut.candidate_k2_key_sys != 256'b0 ||
                secure_session_valid_cxl)
                $fatal(1, "simultaneous accept/reject did not reject closed");
            repeat (3) @(posedge sys_clk);
            if (!candidate_protocol_fault)
                $fatal(1, "candidate protocol fault was not sticky");
            cxl_rst_n = 1'b1;
            wait (protocol_fault_cxl && teardown_cause[5] && cxl_close);
            wait (pf1_status_known && status_fault && status_cause[5]);
            if (status_clean || !pf1_close || pf0_bulk_open_cxl != 4'b0000)
                $fatal(1, "protocol fault was not authoritative in PF1/CXL status");

            // A sticky decision-protocol fault is a terminal fail-closed
            // source state.  It must not be consumable as a one-shot reset
            // level followed by a later candidate or lease reopening.
            candidate_session_id = SID ^ 64'h20;
            candidate_session_epoch = SEP + 2;
            candidate_authorized = 1'b1;
            candidate_k1_key = {128{2'b01}};
            candidate_k2_key = {128{2'b10}};
            candidate_valid = 1'b1;
            lease_refresh_valid = 1'b1;
            repeat (4) @(posedge sys_clk);
            candidate_valid = 1'b0;
            lease_refresh_valid = 1'b0;
            candidate_authorized = 1'b0;
            repeat (4) @(posedge sys_clk);
            if (!candidate_protocol_fault || !sys_close ||
                secure_session_source_idle ||
                dut.candidate_hold_valid_sys || dut.lease_hold_valid_sys ||
                dut.candidate_boundary_accepted_sys ||
                dut.candidate_cdc_inflight_sys || dut.candidate_commit_sys ||
                secure_session_valid_cxl)
                $fatal(1, "sticky protocol fault allowed future source activity");
        end
    endtask

    task automatic test_teardown_after_boundary_accept_before_cdc_launch;
        begin
            reset_all();
            // Hold only the downstream session CDC unavailable.  The CXL
            // teardown boundary must still accept and retain the candidate.
            force dut.secure_session_cdc_ready_sys = 1'b0;
            candidate_session_id = SID;
            candidate_session_epoch = SEP;
            candidate_authorized = 1'b1;
            candidate_k1_key = {256{1'b1}};
            candidate_k2_key = {128{2'b10}};
            candidate_valid = 1'b1;
            repeat (2) @(posedge sys_clk);
            candidate_valid = 1'b0;
            candidate_authorized = 1'b0;
            wait (dut.candidate_boundary_accepted_sys);
            if (!dut.candidate_hold_valid_sys ||
                dut.candidate_cdc_inflight_sys ||
                dut.candidate_k1_key_sys == 256'b0 ||
                dut.candidate_k2_key_sys == 256'b0)
                $fatal(1, "test did not reach accepted-before-launch window");

            pulse_session_reset_expect_accept();
            wait (sys_close);
            repeat (2) @(posedge sys_clk);
            if (!candidate_source_clean ||
                candidate_source_clean_epoch != teardown_epoch_sys ||
                dut.candidate_hold_valid_sys ||
                dut.candidate_boundary_accepted_sys ||
                dut.candidate_cdc_inflight_sys ||
                dut.candidate_k1_key_sys != 256'b0 ||
                dut.candidate_k2_key_sys != 256'b0)
                $fatal(1, "teardown did not erase accepted unlaunched candidate");
            release dut.secure_session_cdc_ready_sys;
        end
    endtask

    task automatic test_teardown_after_cdc_launch_before_ack;
        begin
            reset_all();
            // Stall the destination acknowledgement after the source launch.
            // Teardown must use the matching source-flush epoch as cleanup
            // proof instead of waiting for src_ready, which is closed by flush.
            force dut.u_task7_secure_session_cdc.ack_toggle_dst = 1'b0;
            candidate_session_id = SID;
            candidate_session_epoch = SEP;
            candidate_authorized = 1'b1;
            candidate_k1_key = {128{2'b01}};
            candidate_k2_key = {256{1'b1}};
            candidate_valid = 1'b1;
            repeat (2) @(posedge sys_clk);
            candidate_valid = 1'b0;
            candidate_authorized = 1'b0;
            wait (dut.candidate_cdc_inflight_sys);
            if (!dut.candidate_hold_valid_sys ||
                !dut.candidate_boundary_accepted_sys ||
                secure_session_cdc_ready)
                $fatal(1, "test did not reach launched-before-ack window");

            pulse_session_reset_expect_accept();
            wait (sys_close && dut.session_src_flush_done_sys &&
                  dut.session_src_flush_ack_epoch_sys == teardown_epoch_sys);
            repeat (2) @(posedge sys_clk);
            if (!candidate_source_clean ||
                candidate_source_clean_epoch != teardown_epoch_sys ||
                dut.candidate_hold_valid_sys ||
                dut.candidate_boundary_accepted_sys ||
                dut.candidate_cdc_inflight_sys ||
                dut.candidate_k1_key_sys != 256'b0 ||
                dut.candidate_k2_key_sys != 256'b0)
                $fatal(1, "source-flush ack did not erase inflight candidate");
            release dut.u_task7_secure_session_cdc.ack_toggle_dst;
        end
    endtask

    initial begin
        test_ordered_three_domain_teardown();
        test_lease_uses_retained_session();
        test_inflight_bundles_wait_for_reject();
        test_dirty_candidate_preserves_snapshot();
        test_mse_bme_arming();
        test_pre_timeout_status();
        test_post_reset_walker_timeout();
        test_restart_timeout_second_drain();
        test_pf1_independent_reset_fail_closed();
        test_pf1_reset_does_not_forge_reset_ack();
        test_epoch_mismatch_only_closes_each_domain();
        $display("TRACE starting simultaneous-decision protocol-fault test");
        test_simultaneous_decision_reject_dominates();
        $display("TRACE starting accepted-before-CDC-launch reset test");
        test_teardown_after_boundary_accept_before_cdc_launch();
        $display("TRACE starting inflight-before-ack reset test");
        test_teardown_after_cdc_launch_before_ack();
        $display("PASS: PF1 secure teardown three-domain integration");
        $finish;
    end
endmodule
