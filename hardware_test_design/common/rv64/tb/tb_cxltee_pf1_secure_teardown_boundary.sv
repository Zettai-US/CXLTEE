`timescale 1ns/1ps

module tb_cxltee_pf1_secure_teardown_boundary;
    localparam logic [63:0] SESSION_A = 64'h1111_2222_3333_4444;
    localparam logic [63:0] SESSION_B = 64'haaaa_bbbb_cccc_dddd;
    localparam logic [31:0] EPOCH_A = 32'd7;

    localparam logic [3:0] ST_CLEAN_IDLE          = 4'd0;
    localparam logic [3:0] ST_SESSION_OPEN        = 4'd1;
    localparam logic [3:0] ST_START_SCRUB         = 4'd2;
    localparam logic [3:0] ST_WAIT_FW_QUIESCE     = 4'd3;
    localparam logic [3:0] ST_WAIT_ROCKET_DRAIN   = 4'd4;
    localparam logic [3:0] ST_RESET_SCRUB         = 4'd5;
    localparam logic [3:0] ST_RESTART_QUARANTINE  = 4'd6;
    localparam logic [3:0] ST_CLEAN_LOCKED        = 4'd7;
    localparam logic [3:0] ST_FAULT_PRE_RESET     = 4'd8;
    localparam logic [3:0] ST_FAULT_POST_RESET    = 4'd9;
    localparam logic [3:0] ST_RESTART_REQUIESCE   = 4'd10;

    localparam logic [5:0] CAUSE_RESET    = 6'b000001;
    localparam logic [5:0] CAUSE_MSE      = 6'b000010;
    localparam logic [5:0] CAUSE_BME      = 6'b000100;
    localparam logic [5:0] CAUSE_LEASE    = 6'b001000;
    localparam logic [5:0] CAUSE_DIRTY    = 6'b010000;
    localparam logic [5:0] CAUSE_PROTOCOL = 6'b100000;

    localparam logic [1:0] FAULT_NONE          = 2'd0;
    localparam logic [1:0] FAULT_PRE_RESET     = 2'd1;
    localparam logic [1:0] FAULT_POST_RESET    = 2'd2;
    localparam logic [1:0] FAULT_RESTART_DRAIN = 2'd3;

    logic clk = 1'b0;
    always #5 clk = ~clk;

    logic ip2hdm_reset_n;
    logic session_reset_request;
    logic source_protocol_fault;
    logic session_reset_accepted;
    logic pf1_memory_access_en;
    logic pf1_bus_master_en;
    logic candidate_valid;
    logic candidate_authorized;
    logic [63:0] candidate_session_id;
    logic [31:0] candidate_session_epoch;
    logic candidate_accept;
    logic candidate_reject;
    logic active_session_snapshot_valid;
    logic [63:0] active_session_id_snapshot;
    logic [31:0] active_session_epoch_snapshot;
    logic lease_refresh_valid;
    logic [63:0] lease_refresh_session_id;
    logic [31:0] lease_refresh_session_epoch;
    logic policy_run;
    logic attestation_authorized;
    logic root_evidence_live;
    logic lease_refresh_accept;
    logic lease_refresh_reject;
    logic firmware_quiesced_ack;
    logic firmware_quiesced_ack_epoch;
    logic rocket_initial_drain_done;
    logic rocket_initial_drain_ack_epoch;
    logic rocket_local_reset_observed;
    logic rocket_local_reset_ack_epoch;
    logic pf1_scrub_done;
    logic pf1_scrub_ack_epoch;
    logic sys_scrub_done;
    logic sys_scrub_ack_epoch;
    logic cxl_scrub_done;
    logic cxl_scrub_ack_epoch;
    logic restart_locked_ready;
    logic restart_locked_ready_epoch;
    logic restart_drain_done;
    logic restart_drain_ack_epoch;
    logic fw_quiesce_request;
    logic rocket_stop_new_axi;
    logic rocket_local_reset_request;
    logic private_scrub_request;
    logic restart_release_request;
    logic teardown_active;
    logic clean_for_new_session;
    logic session_dependent_close;
    logic teardown_epoch;
    logic [5:0] teardown_cause;
    logic protocol_fault;
    logic pre_reset_fault;
    logic post_reset_fault;
    logic [1:0] fault_phase;
    logic [3:0] teardown_state;
    logic [63:0] teardown_count;
    logic [63:0] teardown_last_cycles;

    cxltee_pf1_secure_teardown_boundary #(
        .CXL_CLOCK_HZ(64'd64),
        .LEASE_CYCLES(64'd64),
        .PRE_RESET_TIMEOUT_CYCLES(64'd8),
        .WALKER_TIMEOUT_CYCLES(64'd8),
        .RESTART_TIMEOUT_CYCLES(64'd8),
        .RESTART_DRAIN_TIMEOUT_CYCLES(64'd8)
    ) dut (
        .clk,
        .ip2hdm_reset_n,
        .session_reset_request,
        .source_protocol_fault,
        .session_reset_accepted,
        .pf1_memory_access_en,
        .pf1_bus_master_en,
        .candidate_valid,
        .candidate_authorized,
        .candidate_session_id,
        .candidate_session_epoch,
        .candidate_accept,
        .candidate_reject,
        .active_session_snapshot_valid,
        .active_session_id_snapshot,
        .active_session_epoch_snapshot,
        .lease_refresh_valid,
        .lease_refresh_session_id,
        .lease_refresh_session_epoch,
        .policy_run,
        .attestation_authorized,
        .root_evidence_live,
        .lease_refresh_accept,
        .lease_refresh_reject,
        .firmware_quiesced_ack,
        .firmware_quiesced_ack_epoch,
        .rocket_initial_drain_done,
        .rocket_initial_drain_ack_epoch,
        .rocket_local_reset_observed,
        .rocket_local_reset_ack_epoch,
        .pf1_scrub_done,
        .pf1_scrub_ack_epoch,
        .sys_scrub_done,
        .sys_scrub_ack_epoch,
        .cxl_scrub_done,
        .cxl_scrub_ack_epoch,
        .restart_locked_ready,
        .restart_locked_ready_epoch,
        .restart_drain_done,
        .restart_drain_ack_epoch,
        .fw_quiesce_request,
        .rocket_stop_new_axi,
        .rocket_local_reset_request,
        .private_scrub_request,
        .restart_release_request,
        .teardown_active,
        .clean_for_new_session,
        .session_dependent_close,
        .teardown_epoch,
        .teardown_cause,
        .protocol_fault,
        .pre_reset_fault,
        .post_reset_fault,
        .fault_phase,
        .teardown_state,
        .teardown_count,
        .teardown_last_cycles
    );

    task automatic tick;
        @(posedge clk);
        #1;
    endtask

    task automatic check(input logic condition, input string message);
        if (condition !== 1'b1)
            $fatal(1, "%s", message);
    endtask

    task automatic clear_drives;
        session_reset_request = 1'b0;
        source_protocol_fault = 1'b0;
        candidate_valid = 1'b0;
        candidate_authorized = 1'b0;
        candidate_session_id = '0;
        candidate_session_epoch = '0;
        lease_refresh_valid = 1'b0;
        lease_refresh_session_id = '0;
        lease_refresh_session_epoch = '0;
        policy_run = 1'b1;
        attestation_authorized = 1'b1;
        root_evidence_live = 1'b1;
        firmware_quiesced_ack = 1'b0;
        firmware_quiesced_ack_epoch = 1'b0;
        rocket_initial_drain_done = 1'b0;
        rocket_initial_drain_ack_epoch = 1'b0;
        rocket_local_reset_observed = 1'b0;
        rocket_local_reset_ack_epoch = 1'b0;
        pf1_scrub_done = 1'b0;
        pf1_scrub_ack_epoch = 1'b0;
        sys_scrub_done = 1'b0;
        sys_scrub_ack_epoch = 1'b0;
        cxl_scrub_done = 1'b0;
        cxl_scrub_ack_epoch = 1'b0;
        restart_locked_ready = 1'b0;
        restart_locked_ready_epoch = 1'b0;
        restart_drain_done = 1'b0;
        restart_drain_ack_epoch = 1'b0;
    endtask

    task automatic reset_dut(input logic mse, input logic bme);
        clear_drives();
        pf1_memory_access_en = mse;
        pf1_bus_master_en = bme;
        ip2hdm_reset_n = 1'b0;
        repeat (3) tick();
        ip2hdm_reset_n = 1'b1;
        tick();
        check(teardown_state == ST_CLEAN_IDLE, "reset must enter CLEAN_IDLE");
        check(clean_for_new_session && session_dependent_close,
               "reset must be clean and closed");
    endtask

    task automatic pulse_candidate(
        input logic [63:0] id,
        input logic [31:0] session_epoch,
        input logic authorized
    );
        candidate_session_id = id;
        candidate_session_epoch = session_epoch;
        candidate_authorized = authorized;
        // The integration holds payload before synchronized valid arrives.
        candidate_valid = 1'b0;
        tick();
        candidate_valid = 1'b1;
        tick();
        candidate_valid = 1'b0;
        candidate_authorized = 1'b0;
    endtask

    task automatic open_session;
        pulse_candidate(SESSION_A, EPOCH_A, 1'b1);
        check(candidate_accept, "clean authorized candidate must be accepted");
        check(teardown_state == ST_SESSION_OPEN, "candidate must open session");
        check(active_session_snapshot_valid, "accepted candidate must set snapshot valid");
        check(active_session_id_snapshot == SESSION_A, "snapshot ID mismatch");
        check(active_session_epoch_snapshot == EPOCH_A, "snapshot epoch mismatch");
        tick();
        repeat (3) tick();
    endtask

    task automatic request_reset;
        session_reset_request = 1'b1;
        tick();
        session_reset_request = 1'b0;
        check(session_reset_accepted, "SESSION_RESET must be acknowledged");
        check(teardown_state == ST_START_SCRUB, "reset must start scrub");
    endtask

    task automatic enter_wait_fw;
        request_reset();
        tick();
        check(teardown_state == ST_WAIT_FW_QUIESCE, "must wait for firmware quiesce");
        check(fw_quiesce_request, "firmware quiesce request missing");
    endtask

    task automatic enter_wait_drain;
        enter_wait_fw();
        firmware_quiesced_ack = 1'b1;
        firmware_quiesced_ack_epoch = teardown_epoch;
        tick();
        firmware_quiesced_ack = 1'b0;
        check(teardown_state == ST_WAIT_ROCKET_DRAIN, "must wait for Rocket drain");
        check(rocket_stop_new_axi, "Rocket stop-new must assert before drain");
    endtask

    task automatic enter_reset_scrub;
        enter_wait_drain();
        rocket_initial_drain_done = 1'b1;
        rocket_initial_drain_ack_epoch = teardown_epoch;
        tick();
        rocket_initial_drain_done = 1'b0;
        check(teardown_state == ST_RESET_SCRUB, "matching drain must enter RESET_SCRUB");
        check(rocket_local_reset_request, "local reset must assert after drain");
    endtask

    task automatic observe_local_reset;
        check(!private_scrub_request && dut.walker_timer == 64'b0,
               "private walkers and their timer must wait for reset observation");
        rocket_local_reset_observed = 1'b1;
        rocket_local_reset_ack_epoch = teardown_epoch;
        tick();
        rocket_local_reset_observed = 1'b0;
        check(private_scrub_request && dut.walker_timer == 64'b0,
               "matching reset observation must release private walkers");
    endtask

    task automatic enter_restart_quarantine;
        enter_reset_scrub();
        observe_local_reset();
        pf1_scrub_done = 1'b1;
        pf1_scrub_ack_epoch = teardown_epoch;
        sys_scrub_done = 1'b1;
        sys_scrub_ack_epoch = teardown_epoch;
        cxl_scrub_done = 1'b1;
        cxl_scrub_ack_epoch = teardown_epoch;
        tick();
        check(teardown_state == ST_RESTART_QUARANTINE,
               "matching scrub proofs must enter restart quarantine");
        check(restart_release_request && !rocket_local_reset_request,
               "restart quarantine must release only the local reset");
    endtask

    task automatic complete_teardown;
        enter_restart_quarantine();
        restart_locked_ready = 1'b1;
        restart_locked_ready_epoch = teardown_epoch;
        tick();
        restart_locked_ready = 1'b0;
        check(teardown_state == ST_CLEAN_LOCKED, "locked-ready must complete teardown");
    endtask

    task automatic wait_for_state(input logic [3:0] wanted, input int limit);
        int cycles;
        cycles = 0;
        while ((teardown_state != wanted) && (cycles < limit)) begin
            tick();
            cycles++;
        end
        check(teardown_state == wanted, "timed out waiting for controller state");
    endtask

    task automatic schedule_mse_fall;
        pf1_memory_access_en = 1'b0;
        tick();
        tick();
    endtask

    task automatic schedule_bme_fall;
        pf1_bus_master_en = 1'b0;
        tick();
        tick();
    endtask

    task automatic schedule_both_falls;
        pf1_memory_access_en = 1'b0;
        pf1_bus_master_en = 1'b0;
        tick();
        tick();
    endtask

    task automatic test_clean_candidate_captures_snapshot;
        reset_dut(1'b1, 1'b1);
        open_session();
        check(!session_dependent_close, "open session must release the close predicate");
    endtask

    task automatic test_same_session_update_does_not_rewrite_snapshot;
        reset_dut(1'b1, 1'b1);
        open_session();
        candidate_session_id = SESSION_A;
        candidate_session_epoch = EPOCH_A;
        candidate_authorized = 1'b1;
        candidate_valid = 1'b1;
        tick();
        check(candidate_accept && !candidate_reject, "same-session update must be accepted");
        check(active_session_id_snapshot == SESSION_A &&
               active_session_epoch_snapshot == EPOCH_A,
               "same-session update must not rewrite retained identity");
        tick();
        check(!candidate_accept && !candidate_reject &&
               dut.lease_counter == 64'd63,
               "held candidate must be consumed once without reloading the lease");
        candidate_valid = 1'b0;
        candidate_authorized = 1'b0;
        tick();
        pulse_candidate(SESSION_A, EPOCH_A, 1'b1);
        check(candidate_accept, "candidate must rearm only after valid drops");
    endtask

    task automatic test_dirty_id_compared_before_snapshot_write;
        logic old_epoch;
        reset_dut(1'b1, 1'b1);
        open_session();
        old_epoch = teardown_epoch;
        pulse_candidate(SESSION_B, EPOCH_A, 1'b1);
        check(candidate_reject && !candidate_accept, "different ID must be rejected");
        check(active_session_snapshot_valid && active_session_id_snapshot == SESSION_A &&
               active_session_epoch_snapshot == EPOCH_A,
               "dirty-ID reject must preserve old snapshot");
        check(session_dependent_close && teardown_epoch != old_epoch,
               "dirty-ID reject must close and toggle once");
    endtask

    task automatic test_dirty_epoch_compared_before_snapshot_write;
        logic old_epoch;
        reset_dut(1'b1, 1'b1);
        open_session();
        old_epoch = teardown_epoch;
        pulse_candidate(SESSION_A, EPOCH_A + 1, 1'b1);
        check(candidate_reject && !candidate_accept, "different epoch must be rejected");
        check(active_session_snapshot_valid && active_session_id_snapshot == SESSION_A &&
               active_session_epoch_snapshot == EPOCH_A,
               "dirty-epoch reject must preserve old snapshot");
        check(session_dependent_close && teardown_epoch != old_epoch,
               "dirty-epoch reject must close and toggle once");
    endtask

    task automatic test_snapshot_retained_until_all_matching_acks;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_reset_scrub();
        observe_local_reset();
        pf1_scrub_done = 1'b1;
        pf1_scrub_ack_epoch = teardown_epoch;
        sys_scrub_done = 1'b1;
        sys_scrub_ack_epoch = teardown_epoch;
        cxl_scrub_done = 1'b1;
        cxl_scrub_ack_epoch = ~teardown_epoch;
        tick();
        check(teardown_state == ST_RESET_SCRUB && active_session_snapshot_valid,
               "stale domain ack must retain snapshot");
        cxl_scrub_ack_epoch = teardown_epoch;
        tick();
        check(teardown_state == ST_RESTART_QUARANTINE && active_session_snapshot_valid,
               "snapshot must survive scrub until measured restart");
        restart_locked_ready = 1'b1;
        restart_locked_ready_epoch = teardown_epoch;
        tick();
        check(!active_session_snapshot_valid, "final matching ack must clear snapshot");
    endtask

    task automatic test_snapshot_zero_after_success_only;
        reset_dut(1'b1, 1'b1);
        open_session();
        complete_teardown();
        check(!active_session_snapshot_valid && active_session_id_snapshot == 64'b0 &&
               active_session_epoch_snapshot == 32'b0,
               "successful teardown must zero all snapshot fields");
        check(teardown_count == 64'd1, "successful teardown count mismatch");
    endtask

    task automatic test_reset_beats_candidate_commit_same_cycle;
        reset_dut(1'b1, 1'b1);
        open_session();
        session_reset_request = 1'b1;
        candidate_valid = 1'b1;
        candidate_authorized = 1'b1;
        candidate_session_id = SESSION_A;
        candidate_session_epoch = EPOCH_A;
        tick();
        clear_drives();
        check(session_reset_accepted && candidate_reject && !candidate_accept,
               "reset must beat same-cycle candidate commit");
        check(teardown_cause == CAUSE_RESET, "reset-only cause mismatch");
    endtask

    task automatic test_reset_beats_lease_refresh_same_cycle;
        reset_dut(1'b1, 1'b1);
        open_session();
        session_reset_request = 1'b1;
        lease_refresh_valid = 1'b1;
        lease_refresh_session_id = SESSION_A;
        lease_refresh_session_epoch = EPOCH_A;
        tick();
        clear_drives();
        check(session_reset_accepted && lease_refresh_reject && !lease_refresh_accept,
               "reset must beat same-cycle lease refresh");
    endtask

    task automatic test_mse_fall_ignored_before_active_high_arm;
        reset_dut(1'b0, 1'b1);
        open_session();
        repeat (4) tick();
        check(teardown_state == ST_SESSION_OPEN && teardown_cause == 6'b0,
               "already-low MSE must not manufacture a falling edge");
    endtask

    task automatic test_bme_fall_ignored_before_active_high_arm;
        reset_dut(1'b1, 1'b0);
        open_session();
        repeat (4) tick();
        check(teardown_state == ST_SESSION_OPEN && teardown_cause == 6'b0,
               "already-low BME must not manufacture a falling edge");
    endtask

    task automatic test_mse_fall_beats_candidate_same_cycle;
        reset_dut(1'b1, 1'b1);
        open_session();
        schedule_mse_fall();
        candidate_valid = 1'b1;
        candidate_authorized = 1'b1;
        candidate_session_id = SESSION_A;
        candidate_session_epoch = EPOCH_A;
        tick();
        candidate_valid = 1'b0;
        check(candidate_reject && !candidate_accept && teardown_cause == CAUSE_MSE,
               "MSE fall must beat same-session candidate");
    endtask

    task automatic test_bme_fall_beats_lease_refresh_same_cycle;
        reset_dut(1'b1, 1'b1);
        open_session();
        schedule_bme_fall();
        lease_refresh_valid = 1'b1;
        lease_refresh_session_id = SESSION_A;
        lease_refresh_session_epoch = EPOCH_A;
        tick();
        lease_refresh_valid = 1'b0;
        check(lease_refresh_reject && !lease_refresh_accept && teardown_cause == CAUSE_BME,
               "BME fall must beat lease refresh");
    endtask

    task automatic test_all_simultaneous_causes_or_exact;
        reset_dut(1'b1, 1'b1);
        open_session();
        candidate_session_id = SESSION_B;
        candidate_session_epoch = EPOCH_A;
        while (dut.lease_counter > 64'd3)
            tick();
        schedule_both_falls();
        check(dut.lease_counter == 64'd1, "cause setup must reach lease expiry edge");
        session_reset_request = 1'b1;
        candidate_valid = 1'b1;
        candidate_authorized = 1'b1;
        candidate_session_id = SESSION_B;
        candidate_session_epoch = EPOCH_A;
        lease_refresh_valid = 1'b1;
        lease_refresh_session_id = SESSION_A;
        lease_refresh_session_epoch = EPOCH_A;
        tick();
        clear_drives();
        check(teardown_cause == (CAUSE_RESET | CAUSE_MSE | CAUSE_BME |
                                  CAUSE_LEASE | CAUSE_DIRTY),
               "simultaneous causes must be ORed exactly");
        check(candidate_reject && lease_refresh_reject && session_reset_accepted,
               "all lower-priority operations must be rejected/acknowledged");
    endtask

    task automatic test_expiry_beats_refresh_same_cycle;
        reset_dut(1'b1, 1'b1);
        open_session();
        while (dut.lease_counter > 64'd1)
            tick();
        lease_refresh_valid = 1'b1;
        lease_refresh_session_id = SESSION_A;
        lease_refresh_session_epoch = EPOCH_A;
        tick();
        lease_refresh_valid = 1'b0;
        check(teardown_cause == CAUSE_LEASE && lease_refresh_reject &&
               !lease_refresh_accept, "lease expiry must beat same-cycle refresh");
    endtask

    task automatic test_candidate_decision_beats_lease_refresh_same_cycle;
        reset_dut(1'b1, 1'b1);
        open_session();
        candidate_valid = 1'b1;
        candidate_authorized = 1'b1;
        candidate_session_id = SESSION_A;
        candidate_session_epoch = EPOCH_A;
        lease_refresh_valid = 1'b1;
        lease_refresh_session_id = SESSION_A;
        lease_refresh_session_epoch = EPOCH_A;
        tick();
        check(candidate_accept && lease_refresh_reject && !lease_refresh_accept,
               "candidate decision must beat lease refresh");
        candidate_valid = 1'b0;
        candidate_authorized = 1'b0;
        tick();
        check(!lease_refresh_accept && !lease_refresh_reject,
               "held rejected lease refresh must not be reconsidered");
        lease_refresh_valid = 1'b0;
        tick();
        lease_refresh_valid = 1'b1;
        tick();
        check(lease_refresh_accept && !lease_refresh_reject,
               "lease refresh must rearm only after valid drops");
        clear_drives();
    endtask

    task automatic test_repeated_triggers_do_not_retoggle_or_restart_timeout;
        logic epoch_once;
        logic [63:0] timer_before;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_wait_fw();
        epoch_once = teardown_epoch;
        candidate_session_id = SESSION_B;
        candidate_session_epoch = EPOCH_A;
        tick();
        timer_before = dut.pre_reset_timer;
        session_reset_request = 1'b1;
        candidate_valid = 1'b1;
        candidate_session_id = SESSION_B;
        candidate_session_epoch = EPOCH_A;
        tick();
        check(teardown_epoch == epoch_once, "repeated trigger must not retoggle epoch");
        check(dut.pre_reset_timer == timer_before + 1'b1,
               "repeated trigger must not restart phase timeout");
        check(session_reset_accepted && candidate_reject,
               "coalesced reset/candidate must be acknowledged/rejected");
        check(teardown_cause == (CAUSE_RESET | CAUSE_DIRTY),
               "repeated cause coalescing mismatch");
        candidate_valid = 1'b0;
        tick();
        check(!session_reset_accepted,
               "held reset request must receive exactly one acknowledgement");
        session_reset_request = 1'b0;
        tick();
        session_reset_request = 1'b1;
        tick();
        check(session_reset_accepted,
               "reset request must rearm only after request drops");
        clear_drives();
    endtask

    task automatic test_timeout_beats_final_acks_same_cycle;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_wait_fw();
        while (dut.pre_reset_timer < 64'd7)
            tick();
        firmware_quiesced_ack = 1'b1;
        firmware_quiesced_ack_epoch = teardown_epoch;
        tick();
        check(teardown_state == ST_FAULT_PRE_RESET && pre_reset_fault,
               "timeout must beat final firmware ack in the same cycle");
    endtask

    task automatic test_final_acks_plus_trigger_complete_closed;
        logic old_epoch;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_restart_quarantine();
        old_epoch = teardown_epoch;
        restart_locked_ready = 1'b1;
        restart_locked_ready_epoch = teardown_epoch;
        session_reset_request = 1'b1;
        candidate_valid = 1'b1;
        candidate_authorized = 1'b1;
        candidate_session_id = SESSION_A;
        candidate_session_epoch = EPOCH_A;
        tick();
        check(teardown_state == ST_CLEAN_LOCKED && clean_for_new_session &&
               session_dependent_close && !active_session_snapshot_valid,
               "final ack plus trigger must complete closed and keyless");
        check(teardown_epoch == old_epoch && session_reset_accepted &&
               candidate_reject && !candidate_accept,
               "completion triggers must coalesce without new epoch");
        session_reset_request = 1'b0;
        restart_locked_ready = 1'b0;
        tick();
        check(teardown_state == ST_CLEAN_LOCKED && !candidate_accept &&
               !candidate_reject && !active_session_snapshot_valid,
               "held rejected candidate must not reopen after CLEAN");
        candidate_valid = 1'b0;
        candidate_authorized = 1'b0;
        tick();
        pulse_candidate(SESSION_A, EPOCH_A, 1'b1);
        check(candidate_accept && teardown_state == ST_SESSION_OPEN,
               "fresh candidate after valid-low must reopen explicitly");
    endtask

    task automatic test_stale_ack_rejected;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_wait_fw();
        firmware_quiesced_ack = 1'b1;
        firmware_quiesced_ack_epoch = ~teardown_epoch;
        tick();
        check(teardown_state == ST_WAIT_FW_QUIESCE,
               "stale firmware acknowledgement must be rejected");
    endtask

    task automatic test_ack_reordering;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_reset_scrub();
        observe_local_reset();
        cxl_scrub_done = 1'b1;
        cxl_scrub_ack_epoch = teardown_epoch;
        tick();
        check(teardown_state == ST_RESET_SCRUB, "CXL-only ack must not advance");
        pf1_scrub_done = 1'b1;
        pf1_scrub_ack_epoch = teardown_epoch;
        tick();
        check(teardown_state == ST_RESET_SCRUB, "partial reordered acks must not advance");
        sys_scrub_done = 1'b1;
        sys_scrub_ack_epoch = teardown_epoch;
        tick();
        check(teardown_state == ST_RESTART_QUARANTINE,
               "all reordered matching acks must advance together");
    endtask

    task automatic test_fw_quiesce_timeout_sets_pre_reset_fault_without_reset_request;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_wait_fw();
        wait_for_state(ST_FAULT_PRE_RESET, 12);
        check(pre_reset_fault && !post_reset_fault && fault_phase == FAULT_PRE_RESET &&
               teardown_active && session_dependent_close,
               "firmware timeout must set distinguishable pre-reset fault");
        check(!rocket_local_reset_request && !private_scrub_request,
               "firmware timeout must not request reset or scrub");
    endtask

    task automatic test_axi_drain_timeout_sets_pre_reset_fault_without_reset_request;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_wait_drain();
        wait_for_state(ST_FAULT_PRE_RESET, 12);
        check(pre_reset_fault && fault_phase == FAULT_PRE_RESET && teardown_active,
               "AXI drain timeout must set pre-reset fault");
        check(!rocket_local_reset_request && !private_scrub_request,
               "AXI drain timeout must not request reset or scrub");
    endtask

    task automatic test_late_pre_reset_ack_cannot_advance_faulted_epoch;
        logic fault_epoch;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_wait_fw();
        wait_for_state(ST_FAULT_PRE_RESET, 12);
        fault_epoch = teardown_epoch;
        firmware_quiesced_ack = 1'b1;
        firmware_quiesced_ack_epoch = fault_epoch;
        rocket_initial_drain_done = 1'b1;
        rocket_initial_drain_ack_epoch = fault_epoch;
        tick();
        check(teardown_state == ST_FAULT_PRE_RESET && teardown_epoch == fault_epoch,
               "late pre-reset acknowledgements must not advance faulted epoch");
    endtask

    task automatic test_walker_timeout_sets_post_reset_fault_and_holds_reset_request;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_reset_scrub();
        repeat (3) begin
            tick();
            check(teardown_state == ST_RESET_SCRUB &&
                   !private_scrub_request && dut.walker_timer == 64'b0,
                   "walker timeout must not run before reset observation");
        end
        observe_local_reset();
        wait_for_state(ST_FAULT_POST_RESET, 12);
        check(post_reset_fault && !pre_reset_fault && fault_phase == FAULT_POST_RESET &&
               teardown_active && session_dependent_close,
               "walker timeout must set post-reset fault");
        check(rocket_local_reset_request, "walker timeout must hold local reset");
    endtask

    task automatic test_restart_timeout_enters_requiesce_before_reset_request;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_restart_quarantine();
        wait_for_state(ST_RESTART_REQUIESCE, 12);
        check(rocket_stop_new_axi && !rocket_local_reset_request,
               "restart timeout must stop and drain before reasserting reset");
    endtask

    task automatic test_restart_requiesce_reasserts_reset_only_after_zero_obligations;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_restart_quarantine();
        wait_for_state(ST_RESTART_REQUIESCE, 12);
        repeat (2) begin
            tick();
            check(!rocket_local_reset_request,
                   "live restart obligations must keep local reset released");
        end
        restart_drain_done = 1'b1;
        restart_drain_ack_epoch = teardown_epoch;
        tick();
        check(teardown_state == ST_FAULT_POST_RESET &&
               rocket_local_reset_request && !private_scrub_request,
               "second reset must not reuse the first reset's scrub authorization");
    endtask

    task automatic test_restart_drain_timeout_faults_pre_reset_and_never_asserts_local_reset;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_restart_quarantine();
        wait_for_state(ST_RESTART_REQUIESCE, 12);
        wait_for_state(ST_FAULT_PRE_RESET, 12);
        check(pre_reset_fault && !post_reset_fault &&
               fault_phase == FAULT_RESTART_DRAIN && !rocket_local_reset_request &&
               rocket_stop_new_axi && teardown_active,
               "restart-drain timeout must stay stopped without reset assertion");
        restart_drain_done = 1'b1;
        restart_drain_ack_epoch = teardown_epoch;
        repeat (2) tick();
        check(teardown_state == ST_FAULT_PRE_RESET && !rocket_local_reset_request &&
               rocket_stop_new_axi,
               "late restart drain proof must remain stopped and not assert reset");
    endtask

    task automatic test_pre_and_post_timeout_faults_are_sticky_and_distinguishable;
        reset_dut(1'b1, 1'b1);
        open_session();
        enter_wait_fw();
        wait_for_state(ST_FAULT_PRE_RESET, 12);
        session_reset_request = 1'b1;
        tick();
        session_reset_request = 1'b0;
        check(pre_reset_fault && fault_phase == FAULT_PRE_RESET &&
               teardown_state == ST_FAULT_PRE_RESET,
               "pre-reset fault must be sticky across software reset");

        reset_dut(1'b1, 1'b1);
        open_session();
        enter_reset_scrub();
        observe_local_reset();
        wait_for_state(ST_FAULT_POST_RESET, 12);
        session_reset_request = 1'b1;
        tick();
        session_reset_request = 1'b0;
        check(post_reset_fault && fault_phase == FAULT_POST_RESET &&
               teardown_state == ST_FAULT_POST_RESET && rocket_local_reset_request,
               "post-reset fault must be sticky and hold reset");
    endtask

    task automatic test_source_protocol_fault_is_authoritative_and_sticky;
        reset_dut(1'b1, 1'b1);
        open_session();
        source_protocol_fault = 1'b1;
        tick();
        check(protocol_fault && teardown_active &&
               !clean_for_new_session && session_dependent_close &&
               ((teardown_cause & CAUSE_PROTOCOL) != 6'b0) &&
               teardown_state == ST_START_SCRUB,
               "source protocol fault must enter authoritative CXL teardown");
        source_protocol_fault = 1'b0;
        tick();
        check(protocol_fault && teardown_active &&
              ((teardown_cause & CAUSE_PROTOCOL) != 6'b0),
               "source protocol fault must remain sticky until global reset");
    endtask

    // Compare against the prior unsplit 96-bit equation on its exact capture
    // edge throughout all teardown/reset/candidate races below.
    logic original_dirty_q;
    always @(posedge clk or negedge ip2hdm_reset_n) begin
        if (!ip2hdm_reset_n) original_dirty_q <= 1'b0;
        else original_dirty_q <=
            (candidate_session_id != active_session_id_snapshot) ||
            (candidate_session_epoch != active_session_epoch_snapshot);
    end
    always @(negedge clk) begin
        if (ip2hdm_reset_n)
            for (int i = 0; i < 7; i++)
                check(dut.close_dirty_compare[i] == original_dirty_q,
                      "grouped comparison changed original capture edge/value");
    end

    task automatic test_each_candidate_bit_closes_on_same_edge;
        for (int bit_index = 0; bit_index < 96; bit_index++) begin
            reset_dut(1'b1, 1'b1);
            open_session();
            candidate_valid = 1'b0;
            candidate_session_id = SESSION_A;
            candidate_session_epoch = EPOCH_A;
            if (bit_index < 64)
                candidate_session_id[bit_index] = ~candidate_session_id[bit_index];
            else
                candidate_session_epoch[bit_index - 64] =
                    ~candidate_session_epoch[bit_index - 64];
            // Match the held-source protocol: data arrives ahead of valid.
            repeat (3) tick();
            candidate_valid = 1'b1;
            tick();
            check(teardown_state == ST_START_SCRUB &&
                  (teardown_cause & CAUSE_DIRTY) != 0,
                  "single-bit mismatch did not close on the candidate edge");
        end
    endtask

    initial begin
        test_each_candidate_bit_closes_on_same_edge();
        test_clean_candidate_captures_snapshot();
        test_same_session_update_does_not_rewrite_snapshot();
        test_dirty_id_compared_before_snapshot_write();
        test_dirty_epoch_compared_before_snapshot_write();
        test_snapshot_retained_until_all_matching_acks();
        test_snapshot_zero_after_success_only();
        test_reset_beats_candidate_commit_same_cycle();
        test_reset_beats_lease_refresh_same_cycle();
        test_mse_fall_ignored_before_active_high_arm();
        test_bme_fall_ignored_before_active_high_arm();
        test_mse_fall_beats_candidate_same_cycle();
        test_bme_fall_beats_lease_refresh_same_cycle();
        test_all_simultaneous_causes_or_exact();
        test_expiry_beats_refresh_same_cycle();
        test_candidate_decision_beats_lease_refresh_same_cycle();
        test_repeated_triggers_do_not_retoggle_or_restart_timeout();
        test_timeout_beats_final_acks_same_cycle();
        test_final_acks_plus_trigger_complete_closed();
        test_stale_ack_rejected();
        test_ack_reordering();
        test_fw_quiesce_timeout_sets_pre_reset_fault_without_reset_request();
        test_axi_drain_timeout_sets_pre_reset_fault_without_reset_request();
        test_late_pre_reset_ack_cannot_advance_faulted_epoch();
        test_walker_timeout_sets_post_reset_fault_and_holds_reset_request();
        test_restart_timeout_enters_requiesce_before_reset_request();
        test_restart_requiesce_reasserts_reset_only_after_zero_obligations();
        test_restart_drain_timeout_faults_pre_reset_and_never_asserts_local_reset();
        test_pre_and_post_timeout_faults_are_sticky_and_distinguishable();
        test_source_protocol_fault_is_authoritative_and_sticky();
        $display("tb_cxltee_pf1_secure_teardown_boundary: PASS");
        $finish;
    end
endmodule
