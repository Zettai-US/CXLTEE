// PF1 ownership teardown controller.  This block deliberately owns only the
// session lifecycle; consumers turn its phase requests into local actions.
module cxltee_pf1_secure_teardown_boundary #(
    parameter logic [63:0] CXL_CLOCK_HZ                 = 64'd400_000_000,
    parameter logic [63:0] LEASE_CYCLES                 = CXL_CLOCK_HZ,
    parameter logic [63:0] PRE_RESET_TIMEOUT_CYCLES     = 64'd400_000,
    parameter logic [63:0] WALKER_TIMEOUT_CYCLES        = 64'd400_000,
    parameter logic [63:0] RESTART_TIMEOUT_CYCLES       = 64'd400_000,
    parameter logic [63:0] RESTART_DRAIN_TIMEOUT_CYCLES = 64'd400_000
) (
    input  logic         clk,
    input  logic         ip2hdm_reset_n,

    input  logic         session_reset_request,
    input  logic         source_protocol_fault,
    output logic         session_reset_accepted,
    input  logic         pf1_memory_access_en,
    input  logic         pf1_bus_master_en,

    input  logic         candidate_valid,
    input  logic         candidate_authorized,
    input  logic [63:0]  candidate_session_id,
    input  logic [31:0]  candidate_session_epoch,
    output logic         candidate_accept,
    output logic         candidate_reject,
    output logic         active_session_snapshot_valid,
    output logic [63:0]  active_session_id_snapshot,
    output logic [31:0]  active_session_epoch_snapshot,

    input  logic         lease_refresh_valid,
    input  logic [63:0]  lease_refresh_session_id,
    input  logic [31:0]  lease_refresh_session_epoch,
    input  logic         policy_run,
    input  logic         attestation_authorized,
    input  logic         root_evidence_live,
    output logic         lease_refresh_accept,
    output logic         lease_refresh_reject,

    input  logic         firmware_quiesced_ack,
    input  logic         firmware_quiesced_ack_epoch,
    input  logic         rocket_initial_drain_done,
    input  logic         rocket_initial_drain_ack_epoch,
    input  logic         rocket_local_reset_observed,
    input  logic         rocket_local_reset_ack_epoch,
    input  logic         pf1_scrub_done,
    input  logic         pf1_scrub_ack_epoch,
    input  logic         sys_scrub_done,
    input  logic         sys_scrub_ack_epoch,
    input  logic         cxl_scrub_done,
    input  logic         cxl_scrub_ack_epoch,
    input  logic         restart_locked_ready,
    input  logic         restart_locked_ready_epoch,
    input  logic         restart_drain_done,
    input  logic         restart_drain_ack_epoch,

    output logic         fw_quiesce_request,
    output logic         rocket_stop_new_axi,
    output logic         rocket_local_reset_request,
    output logic         private_scrub_request,
    output logic         restart_release_request,
    output logic         teardown_active,
    output logic         teardown_event,
    output logic [6:0]   teardown_event_local,
    output logic [6:0]   teardown_active_local,
    output logic         clean_for_new_session,
    output logic         session_dependent_close,
    output logic         teardown_epoch,
    output logic [5:0]   teardown_cause,
    output logic         protocol_fault,
    output logic         pre_reset_fault,
    output logic         post_reset_fault,
    output logic [1:0]   fault_phase,
    output logic [3:0]   teardown_state,
    output logic [63:0]  teardown_count,
    output logic [63:0]  teardown_last_cycles
);

    localparam logic [3:0] ST_CLEAN_IDLE         = 4'd0;
    localparam logic [3:0] ST_SESSION_OPEN       = 4'd1;
    localparam logic [3:0] ST_START_SCRUB        = 4'd2;
    localparam logic [3:0] ST_WAIT_FW_QUIESCE    = 4'd3;
    localparam logic [3:0] ST_WAIT_ROCKET_DRAIN  = 4'd4;
    localparam logic [3:0] ST_RESET_SCRUB        = 4'd5;
    localparam logic [3:0] ST_RESTART_QUARANTINE = 4'd6;
    localparam logic [3:0] ST_CLEAN_LOCKED       = 4'd7;
    localparam logic [3:0] ST_FAULT_PRE_RESET    = 4'd8;
    localparam logic [3:0] ST_FAULT_POST_RESET   = 4'd9;
    localparam logic [3:0] ST_RESTART_REQUIESCE  = 4'd10;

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

    // These replicas are assigned on every existing FSM state write, using
    // that write's destination phase. They describe the current phase after
    // the edge, with no extra close or publication latency. Each close
    // consumer keeps an independent physical register.
    (* preserve, dont_merge,
       altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [6:0] phase_open_local_q, phase_locked_local_q;
    for (genvar phase_lane=0; phase_lane<7; phase_lane++) begin : g_phase_local
        assign teardown_active_local[phase_lane] =
            phase_locked_local_q[phase_lane] || protocol_fault;
    end

    (* ASYNC_REG = "TRUE" *) logic pf1_mse_sync_meta;
    (* ASYNC_REG = "TRUE" *) logic pf1_mse_sync;
    (* ASYNC_REG = "TRUE" *) logic pf1_bme_sync_meta;
    (* ASYNC_REG = "TRUE" *) logic pf1_bme_sync;
    logic pf1_mse_previous;
    logic pf1_bme_previous;
    logic pf1_mse_fall_armed;
    logic pf1_bme_fall_armed;

    // Independent comparison operands for the four local close consumers.
    // These follow the existing CXL snapshot on a private internal edge;
    // the proved usage mask preserves every public close/publication edge.
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [63:0] close_id_local_0;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [31:0] close_epoch_local_0;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [63:0] close_id_local_1;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [31:0] close_epoch_local_1;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [63:0] close_id_local_2;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [31:0] close_epoch_local_2;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [63:0] close_id_local_3;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [31:0] close_epoch_local_3;

    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [63:0] close_id_local_4;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [31:0] close_epoch_local_4;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [63:0] close_id_local_5;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [31:0] close_epoch_local_5;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [63:0] close_id_local_6;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic [31:0] close_epoch_local_6;

    logic candidate_differs;
    logic dirty_candidate;
    logic mse_fall;
    logic bme_fall;
    logic lease_expired;
    logic [5:0] cycle_causes;
    // Public CXL closure at the existing sampled teardown decision edge.
    // Preserve registered teardown_active/epoch semantics for other domains.
    assign teardown_event = (teardown_state == ST_SESSION_OPEN) &&
                            (cycle_causes != 6'b0);
    logic active_phase;
    logic matching_lease_refresh;
    // Two early comparisons preserve the original lease decision edge.
    // candidate_accept marks a just-loaded or just-revalidated snapshot.
    // Select that edge's candidate comparison while the active comparison
    // catches up; every other cause and policy/evidence check stays immediate.
    (* preserve, dont_merge,
       altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic lease_match_active_q, lease_match_candidate_q;
    wire lease_match_effective = candidate_accept ? lease_match_candidate_q :
                                                   lease_match_active_q;
    always_ff @(posedge clk or negedge ip2hdm_reset_n) begin
        if (!ip2hdm_reset_n) begin
            lease_match_active_q <= 1'b0;
            lease_match_candidate_q <= 1'b0;
        end else begin
            lease_match_active_q <=
                (lease_refresh_session_id == active_session_id_snapshot) &&
                (lease_refresh_session_epoch == active_session_epoch_snapshot);
            lease_match_candidate_q <=
                (lease_refresh_session_id == candidate_session_id) &&
                (lease_refresh_session_epoch == candidate_session_epoch);
        end
    end

    logic all_scrub_acks;
    logic local_reset_accepted;
    logic session_reset_consumed;
    logic candidate_consumed;
    logic lease_refresh_consumed;
    logic session_reset_pending;
    logic candidate_pending;
    logic lease_refresh_pending;
    logic teardown_locked;
    logic protocol_fault_latched;

    // These counters are intentionally named: focused verification observes
    // that causes cannot reload a running phase timer.
    // Reachable countdown values are 0..LEASE_CYCLES inclusive.
    localparam integer LEASE_COUNTER_WIDTH =
        (LEASE_CYCLES == 64'hffff_ffff_ffff_ffff) ? 64 :
        ((LEASE_CYCLES == 64'd0) ? 1 : $clog2(LEASE_CYCLES + 64'd1));
    logic [LEASE_COUNTER_WIDTH-1:0] lease_counter;
    (* preserve, dont_merge, altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF" *)
    logic lease_low_predict_q;
    // Existing registered accepts mark the same edge that reloads the counter.
    // Their mask compensates the decrement-only prediction without raw SYS
    // bundle inputs entering this new FF. A lease of one cycle expires on load.
    wire lease_low_effective = lease_low_predict_q &&
        ((LEASE_CYCLES <= 64'd1) ||
         !(candidate_accept || lease_refresh_accept));
    always_ff @(posedge clk or negedge ip2hdm_reset_n) begin
        if (!ip2hdm_reset_n) lease_low_predict_q <= 1'b0;
        else if (teardown_state == ST_SESSION_OPEN)
            lease_low_predict_q <= (lease_counter <= 64'd2);
        else
            lease_low_predict_q <= (lease_counter <= 64'd1);
    end
    logic [63:0] pre_reset_timer;
    logic [63:0] walker_timer;
    logic [63:0] restart_timer;
    logic [63:0] restart_drain_timer;
    logic [63:0] teardown_elapsed_cycles;
    logic [63:0] teardown_count_incremented;

    // Completion events are separated by the teardown phases. Prepare the
    // increment while the count is stable, keeping the 64-bit carry chain
    // out of the timeout/completion qualification path.
    always_ff @(posedge clk or negedge ip2hdm_reset_n) begin
        if (!ip2hdm_reset_n)
            teardown_count_incremented <= 64'd1;
        else
            teardown_count_incremented <= teardown_count + 64'd1;
    end

    initial begin
        if ((CXL_CLOCK_HZ == 0) || (LEASE_CYCLES != CXL_CLOCK_HZ))
            $error("LEASE_CYCLES must be the checked one-second CXL clock count");
        if ((PRE_RESET_TIMEOUT_CYCLES == 0) ||
            (WALKER_TIMEOUT_CYCLES == 0) ||
            (RESTART_TIMEOUT_CYCLES == 0) ||
            (RESTART_DRAIN_TIMEOUT_CYCLES == 0))
            $error("teardown timeout parameters must be nonzero");
    end

    // Keep the dirty-candidate reduction local to each close consumer.
    // All other causes remain immediate, including synchronized MSE/BME fall,
    // lease expiry, reset requests and protocol faults.
    // Precompute only the held candidate/snapshot comparison. The usage
    // relation must be proved against the actual source-retention/valid
    // protocol; all other close causes remain immediate on their old edge.
    (* preserve, dont_merge,
       altera_attribute = "-name ALLOW_REGISTER_RETIMING OFF; -name MAX_FANOUT 32" *)
    // Capture six independent 16-bit comparisons instead of reducing all
    // 96 bits before the held-bus capture. The final OR is combinational in
    // the destination domain: no handshake or close decision gains a cycle.
    logic [41:0] close_dirty_compare_q;
    wire [95:0] close_candidate_bits =
        {candidate_session_epoch, candidate_session_id};
    wire [95:0] close_snapshot_bits =
        {active_session_epoch_snapshot, active_session_id_snapshot};
    wire [6:0] close_dirty_compare;
    for (genvar consumer = 0; consumer < 7; consumer++) begin : g_close_compare
        assign close_dirty_compare[consumer] =
            |close_dirty_compare_q[consumer * 6 +: 6];
    end
    always_ff @(posedge clk or negedge ip2hdm_reset_n) begin
        if (!ip2hdm_reset_n)
            close_dirty_compare_q <= '0;
        else begin
            for (int consumer = 0; consumer < 7; consumer++)
                for (int group_index = 0; group_index < 6; group_index++)
                    close_dirty_compare_q[consumer * 6 + group_index] <=
                        (close_candidate_bits[group_index * 16 +: 16] !=
                         close_snapshot_bits[group_index * 16 +: 16]);
        end
    end

    // Retain the original cause expression for existing reference monitors.
    // Production local consumers use the equivalent OPEN-guarded term below.
    wire close_other_cause = session_reset_pending || mse_fall || bme_fall ||
                             lease_expired || source_protocol_fault ||
                             protocol_fault_latched;
    // Every user of this term is gated by the exact current OPEN replica.
    // Absorb the redundant OPEN decode from lease_expired under that guard.
    wire close_other_cause_when_open = session_reset_pending || mse_fall || bme_fall ||
        (active_session_snapshot_valid && lease_low_effective) ||
        source_protocol_fault || protocol_fault_latched;
    // In OPEN, clean_for_new_session is false. Preserve the invalid-snapshot
    // fail-closed branch while removing its redundant state decode.
    wire close_dirty_local_0 = candidate_pending &&
        (!active_session_snapshot_valid || close_dirty_compare[0]);
    assign teardown_event_local[0] = phase_open_local_q[0] &&
        (close_other_cause_when_open || close_dirty_local_0);
    // In OPEN, clean_for_new_session is false. Preserve the invalid-snapshot
    // fail-closed branch while removing its redundant state decode.
    wire close_dirty_local_1 = candidate_pending &&
        (!active_session_snapshot_valid || close_dirty_compare[1]);
    assign teardown_event_local[1] = phase_open_local_q[1] &&
        (close_other_cause_when_open || close_dirty_local_1);
    // In OPEN, clean_for_new_session is false. Preserve the invalid-snapshot
    // fail-closed branch while removing its redundant state decode.
    wire close_dirty_local_2 = candidate_pending &&
        (!active_session_snapshot_valid || close_dirty_compare[2]);
    assign teardown_event_local[2] = phase_open_local_q[2] &&
        (close_other_cause_when_open || close_dirty_local_2);
    // In OPEN, clean_for_new_session is false. Preserve the invalid-snapshot
    // fail-closed branch while removing its redundant state decode.
    wire close_dirty_local_3 = candidate_pending &&
        (!active_session_snapshot_valid || close_dirty_compare[3]);
    assign teardown_event_local[3] = phase_open_local_q[3] &&
        (close_other_cause_when_open || close_dirty_local_3);
    // In OPEN, clean_for_new_session is false. Preserve the invalid-snapshot
    // fail-closed branch while removing its redundant state decode.
    wire close_dirty_local_4 = candidate_pending &&
        (!active_session_snapshot_valid || close_dirty_compare[4]);
    assign teardown_event_local[4] = phase_open_local_q[4] &&
        (close_other_cause_when_open || close_dirty_local_4);
    // In OPEN, clean_for_new_session is false. Preserve the invalid-snapshot
    // fail-closed branch while removing its redundant state decode.
    wire close_dirty_local_5 = candidate_pending &&
        (!active_session_snapshot_valid || close_dirty_compare[5]);
    assign teardown_event_local[5] = phase_open_local_q[5] &&
        (close_other_cause_when_open || close_dirty_local_5);
    // In OPEN, clean_for_new_session is false. Preserve the invalid-snapshot
    // fail-closed branch while removing its redundant state decode.
    wire close_dirty_local_6 = candidate_pending &&
        (!active_session_snapshot_valid || close_dirty_compare[6]);
    assign teardown_event_local[6] = phase_open_local_q[6] &&
        (close_other_cause_when_open || close_dirty_local_6);

    // Clocked local replicas use the existing CXL snapshot, so every new
    // data-capture path is timed in the CXL domain. During the one-cycle
    // catch-up after a snapshot load, candidate_consumed masks comparison.
    // Inductive usage invariant: copies_equal || !snapshot_valid || consumed.
    always_ff @(posedge clk or negedge ip2hdm_reset_n) begin
        if (!ip2hdm_reset_n) begin
            close_id_local_0 <= 64'b0;
            close_epoch_local_0 <= 32'b0;
            close_id_local_1 <= 64'b0;
            close_epoch_local_1 <= 32'b0;
            close_id_local_2 <= 64'b0;
            close_epoch_local_2 <= 32'b0;
            close_id_local_3 <= 64'b0;
            close_epoch_local_3 <= 32'b0;
            close_id_local_4 <= 64'b0;
            close_epoch_local_4 <= 32'b0;
            close_id_local_5 <= 64'b0;
            close_epoch_local_5 <= 32'b0;
            close_id_local_6 <= 64'b0;
            close_epoch_local_6 <= 32'b0;
        end else begin
            close_id_local_0 <= active_session_id_snapshot;
            close_epoch_local_0 <= active_session_epoch_snapshot;
            close_id_local_1 <= active_session_id_snapshot;
            close_epoch_local_1 <= active_session_epoch_snapshot;
            close_id_local_2 <= active_session_id_snapshot;
            close_epoch_local_2 <= active_session_epoch_snapshot;
            close_id_local_3 <= active_session_id_snapshot;
            close_epoch_local_3 <= active_session_epoch_snapshot;
            close_id_local_4 <= active_session_id_snapshot;
            close_epoch_local_4 <= active_session_epoch_snapshot;
            close_id_local_5 <= active_session_id_snapshot;
            close_epoch_local_5 <= active_session_epoch_snapshot;
            close_id_local_6 <= active_session_id_snapshot;
            close_epoch_local_6 <= active_session_epoch_snapshot;
        end
    end

    always_comb begin
        session_reset_pending = session_reset_request &&
                                !session_reset_consumed;
        candidate_pending = candidate_valid && !candidate_consumed;
        lease_refresh_pending = lease_refresh_valid &&
                                !lease_refresh_consumed;
        // The actual held-source protocol gives this comparison one complete
        // CXL capture before candidate_pending can consume it. Reuse the
        // proved flag for the central decision as well as local close gates;
        // no synchronized cause or visible closure gains a clock edge.
        candidate_differs = active_session_snapshot_valid &&
                            close_dirty_compare[0];
        dirty_candidate = candidate_pending &&
            ((!clean_for_new_session && !active_session_snapshot_valid) ||
             candidate_differs);
        mse_fall = active_session_snapshot_valid && pf1_mse_fall_armed &&
                   pf1_mse_previous && !pf1_mse_sync;
        bme_fall = active_session_snapshot_valid && pf1_bme_fall_armed &&
                   pf1_bme_previous && !pf1_bme_sync;
        lease_expired = active_session_snapshot_valid &&
                        (teardown_state == ST_SESSION_OPEN) &&
                        lease_low_effective;
        cycle_causes = (session_reset_pending ? CAUSE_RESET : 6'b0) |
                       (mse_fall ? CAUSE_MSE : 6'b0) |
                       (bme_fall ? CAUSE_BME : 6'b0) |
                       (lease_expired ? CAUSE_LEASE : 6'b0) |
                       (dirty_candidate ? CAUSE_DIRTY : 6'b0) |
                       ((source_protocol_fault || protocol_fault_latched) ?
                        CAUSE_PROTOCOL : 6'b0);
        matching_lease_refresh = active_session_snapshot_valid &&
            lease_match_effective &&
            policy_run && attestation_authorized && root_evidence_live;
        all_scrub_acks = local_reset_accepted &&
            pf1_scrub_done && (pf1_scrub_ack_epoch == teardown_epoch) &&
            sys_scrub_done && (sys_scrub_ack_epoch == teardown_epoch) &&
            cxl_scrub_done && (cxl_scrub_ack_epoch == teardown_epoch);
        active_phase = (teardown_state == ST_START_SCRUB) ||
                       (teardown_state == ST_WAIT_FW_QUIESCE) ||
                       (teardown_state == ST_WAIT_ROCKET_DRAIN) ||
                       (teardown_state == ST_RESET_SCRUB) ||
                       (teardown_state == ST_RESTART_QUARANTINE) ||
                       (teardown_state == ST_RESTART_REQUIESCE);
        teardown_locked = active_phase ||
                          (teardown_state == ST_FAULT_PRE_RESET) ||
                          (teardown_state == ST_FAULT_POST_RESET);
    end

    always_comb begin
        fw_quiesce_request = (teardown_state == ST_START_SCRUB) ||
                             (teardown_state == ST_WAIT_FW_QUIESCE);
        rocket_stop_new_axi = (teardown_state == ST_WAIT_ROCKET_DRAIN) ||
                              (teardown_state == ST_RESET_SCRUB) ||
                              (teardown_state == ST_RESTART_REQUIESCE) ||
                              (teardown_state == ST_FAULT_PRE_RESET) ||
                              (teardown_state == ST_FAULT_POST_RESET);
        rocket_local_reset_request = (teardown_state == ST_RESET_SCRUB) ||
                                     (teardown_state == ST_FAULT_POST_RESET);
        private_scrub_request = local_reset_accepted &&
                                ((teardown_state == ST_RESET_SCRUB) ||
                                 (teardown_state == ST_FAULT_POST_RESET));
        restart_release_request = (teardown_state == ST_RESTART_QUARANTINE);
        protocol_fault = protocol_fault_latched || source_protocol_fault;
        teardown_active = teardown_locked || protocol_fault;
        clean_for_new_session = ((teardown_state == ST_CLEAN_IDLE) ||
                                 (teardown_state == ST_CLEAN_LOCKED)) &&
                                !protocol_fault;
        session_dependent_close = (teardown_state != ST_SESSION_OPEN) ||
                                  protocol_fault;
    end

    always_ff @(posedge clk or negedge ip2hdm_reset_n) begin
        if (!ip2hdm_reset_n) begin
            pf1_mse_sync_meta <= 1'b0;
            pf1_mse_sync <= 1'b0;
            pf1_bme_sync_meta <= 1'b0;
            pf1_bme_sync <= 1'b0;
        end else begin
            pf1_mse_sync_meta <= pf1_memory_access_en;
            pf1_mse_sync <= pf1_mse_sync_meta;
            pf1_bme_sync_meta <= pf1_bus_master_en;
            pf1_bme_sync <= pf1_bme_sync_meta;
        end
    end

    always_ff @(posedge clk or negedge ip2hdm_reset_n) begin
        if (!ip2hdm_reset_n) begin
            teardown_state <= ST_CLEAN_IDLE;
            phase_open_local_q <= 7'b0000000;
            phase_locked_local_q <= 7'b0000000;
            session_reset_accepted <= 1'b0;
            candidate_accept <= 1'b0;
            candidate_reject <= 1'b0;
            lease_refresh_accept <= 1'b0;
            lease_refresh_reject <= 1'b0;
            active_session_snapshot_valid <= 1'b0;
            active_session_id_snapshot <= 64'b0;
            active_session_epoch_snapshot <= 32'b0;
            teardown_epoch <= 1'b0;
            teardown_cause <= 6'b0;
            protocol_fault_latched <= 1'b0;
            pre_reset_fault <= 1'b0;
            post_reset_fault <= 1'b0;
            fault_phase <= FAULT_NONE;
            teardown_count <= 64'b0;
            teardown_last_cycles <= 64'b0;
            teardown_elapsed_cycles <= 64'b0;
            lease_counter <= 64'b0;
            pre_reset_timer <= 64'b0;
            walker_timer <= 64'b0;
            restart_timer <= 64'b0;
            restart_drain_timer <= 64'b0;
            local_reset_accepted <= 1'b0;
            session_reset_consumed <= 1'b0;
            candidate_consumed <= 1'b0;
            lease_refresh_consumed <= 1'b0;
            pf1_mse_previous <= 1'b0;
            pf1_bme_previous <= 1'b0;
            pf1_mse_fall_armed <= 1'b0;
            pf1_bme_fall_armed <= 1'b0;
        end else begin
            session_reset_accepted <= 1'b0;
            candidate_accept <= 1'b0;
            candidate_reject <= 1'b0;
            lease_refresh_accept <= 1'b0;
            lease_refresh_reject <= 1'b0;

            if (source_protocol_fault)
                protocol_fault_latched <= 1'b1;

            if (!session_reset_request)
                session_reset_consumed <= 1'b0;
            if (!candidate_valid)
                candidate_consumed <= 1'b0;
            if (!lease_refresh_valid)
                lease_refresh_consumed <= 1'b0;

            if (session_reset_pending)
                session_reset_consumed <= 1'b1;
            if (candidate_pending)
                candidate_consumed <= 1'b1;
            if (lease_refresh_pending)
                lease_refresh_consumed <= 1'b1;

            pf1_mse_previous <= pf1_mse_sync;
            pf1_bme_previous <= pf1_bme_sync;
            if (!active_session_snapshot_valid) begin
                pf1_mse_fall_armed <= 1'b0;
                pf1_bme_fall_armed <= 1'b0;
            end else begin
                if (pf1_mse_sync)
                    pf1_mse_fall_armed <= 1'b1;
                if (pf1_bme_sync)
                    pf1_bme_fall_armed <= 1'b1;
            end

            if (session_reset_pending)
                session_reset_accepted <= 1'b1;

            if (active_phase)
                teardown_elapsed_cycles <= teardown_elapsed_cycles + 64'd1;

            if (teardown_locked && (cycle_causes != 6'b0))
                teardown_cause <= teardown_cause | cycle_causes;
            // A source decision-protocol fault can arise before any session
            // exists.  There is then no owned state to scrub and no teardown
            // epoch to advance, but the terminal close still needs an
            // authoritative, sticky status cause.
            if (((teardown_state == ST_CLEAN_IDLE) ||
                 (teardown_state == ST_CLEAN_LOCKED)) && protocol_fault)
                teardown_cause <= teardown_cause | CAUSE_PROTOCOL;

            if (candidate_pending &&
                ((cycle_causes != 6'b0) || teardown_locked))
                candidate_reject <= 1'b1;
            if (lease_refresh_pending &&
                ((cycle_causes != 6'b0) || candidate_pending || teardown_locked ||
                 (teardown_state != ST_SESSION_OPEN)))
                lease_refresh_reject <= 1'b1;

            case (teardown_state)
                ST_CLEAN_IDLE, ST_CLEAN_LOCKED: begin
                    lease_counter <= 64'b0;
                    if (candidate_pending) begin
                        if ((cycle_causes == 6'b0) && candidate_authorized) begin
                            active_session_id_snapshot <= candidate_session_id;
                            active_session_epoch_snapshot <= candidate_session_epoch;
                            active_session_snapshot_valid <= 1'b1;
                            candidate_accept <= 1'b1;
                            lease_counter <= LEASE_CYCLES;
                            teardown_cause <= 6'b0;
                            teardown_state <= ST_SESSION_OPEN;
                            phase_open_local_q <= 7'b1111111;
                            phase_locked_local_q <= 7'b0000000;
                        end else begin
                            candidate_reject <= 1'b1;
                        end
                    end
                end

                ST_SESSION_OPEN: begin
                    if (lease_counter != 0)
                        lease_counter <= lease_counter - 64'd1;

                    if (cycle_causes != 6'b0) begin
                        teardown_cause <= cycle_causes;
                        teardown_epoch <= ~teardown_epoch;
                        teardown_elapsed_cycles <= 64'b0;
                        pre_reset_timer <= 64'b0;
                        walker_timer <= 64'b0;
                        restart_timer <= 64'b0;
                        restart_drain_timer <= 64'b0;
                        local_reset_accepted <= 1'b0;
                        teardown_state <= ST_START_SCRUB;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                        if (candidate_pending)
                            candidate_reject <= 1'b1;
                        if (lease_refresh_pending)
                            lease_refresh_reject <= 1'b1;
                    end else if (candidate_pending) begin
                        if (candidate_authorized && !candidate_differs) begin
                            candidate_accept <= 1'b1;
                            lease_counter <= LEASE_CYCLES;
                        end else begin
                            candidate_reject <= 1'b1;
                        end
                        if (lease_refresh_pending)
                            lease_refresh_reject <= 1'b1;
                    end else if (lease_refresh_pending) begin
                        if (matching_lease_refresh) begin
                            lease_refresh_accept <= 1'b1;
                            lease_counter <= LEASE_CYCLES;
                        end else begin
                            lease_refresh_reject <= 1'b1;
                        end
                    end
                end

                ST_START_SCRUB: begin
                    pre_reset_timer <= 64'b0;
                    teardown_state <= ST_WAIT_FW_QUIESCE;
                    phase_open_local_q <= 7'b0000000;
                    phase_locked_local_q <= 7'b1111111;
                end

                ST_WAIT_FW_QUIESCE: begin
                    if (pre_reset_timer >= PRE_RESET_TIMEOUT_CYCLES - 64'd1) begin
                        pre_reset_fault <= 1'b1;
                        fault_phase <= FAULT_PRE_RESET;
                        teardown_state <= ST_FAULT_PRE_RESET;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                    end else if (firmware_quiesced_ack &&
                                 (firmware_quiesced_ack_epoch == teardown_epoch)) begin
                        teardown_state <= ST_WAIT_ROCKET_DRAIN;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                        pre_reset_timer <= pre_reset_timer + 64'd1;
                    end else begin
                        pre_reset_timer <= pre_reset_timer + 64'd1;
                    end
                end

                ST_WAIT_ROCKET_DRAIN: begin
                    if (pre_reset_timer >= PRE_RESET_TIMEOUT_CYCLES - 64'd1) begin
                        pre_reset_fault <= 1'b1;
                        fault_phase <= FAULT_PRE_RESET;
                        teardown_state <= ST_FAULT_PRE_RESET;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                    end else if (rocket_initial_drain_done &&
                                 (rocket_initial_drain_ack_epoch == teardown_epoch)) begin
                        walker_timer <= 64'b0;
                        local_reset_accepted <= 1'b0;
                        teardown_state <= ST_RESET_SCRUB;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                    end else begin
                        pre_reset_timer <= pre_reset_timer + 64'd1;
                    end
                end

                ST_RESET_SCRUB: begin
                    if (!local_reset_accepted) begin
                        walker_timer <= 64'b0;
                        if (rocket_local_reset_observed &&
                            (rocket_local_reset_ack_epoch == teardown_epoch))
                            local_reset_accepted <= 1'b1;
                    end else if (walker_timer >=
                                 WALKER_TIMEOUT_CYCLES - 64'd1) begin
                        post_reset_fault <= 1'b1;
                        fault_phase <= FAULT_POST_RESET;
                        teardown_state <= ST_FAULT_POST_RESET;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                    end else if (all_scrub_acks) begin
                        local_reset_accepted <= 1'b0;
                        restart_timer <= 64'b0;
                        teardown_state <= ST_RESTART_QUARANTINE;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                    end else begin
                        walker_timer <= walker_timer + 64'd1;
                    end
                end

                ST_RESTART_QUARANTINE: begin
                    if (restart_timer >= RESTART_TIMEOUT_CYCLES - 64'd1) begin
                        restart_drain_timer <= 64'b0;
                        teardown_state <= ST_RESTART_REQUIESCE;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                    end else if (restart_locked_ready &&
                                 (restart_locked_ready_epoch == teardown_epoch)) begin
                        active_session_snapshot_valid <= 1'b0;
                        active_session_id_snapshot <= 64'b0;
                        active_session_epoch_snapshot <= 32'b0;
                        local_reset_accepted <= 1'b0;
                        lease_counter <= 64'b0;
                        teardown_count <= teardown_count_incremented;
                        teardown_last_cycles <= teardown_elapsed_cycles;
                        teardown_state <= ST_CLEAN_LOCKED;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b0000000;
                    end else begin
                        restart_timer <= restart_timer + 64'd1;
                    end
                end

                ST_RESTART_REQUIESCE: begin
                    if (restart_drain_timer >=
                        RESTART_DRAIN_TIMEOUT_CYCLES - 64'd1) begin
                        pre_reset_fault <= 1'b1;
                        fault_phase <= FAULT_RESTART_DRAIN;
                        teardown_state <= ST_FAULT_PRE_RESET;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                    end else if (restart_drain_done &&
                                 (restart_drain_ack_epoch == teardown_epoch)) begin
                        post_reset_fault <= 1'b1;
                        fault_phase <= FAULT_POST_RESET;
                        teardown_state <= ST_FAULT_POST_RESET;
                        phase_open_local_q <= 7'b0000000;
                        phase_locked_local_q <= 7'b1111111;
                    end else begin
                        restart_drain_timer <= restart_drain_timer + 64'd1;
                    end
                end

                ST_FAULT_PRE_RESET: begin
                    if (candidate_pending)
                        candidate_reject <= 1'b1;
                    if (lease_refresh_pending)
                        lease_refresh_reject <= 1'b1;
                end

                ST_FAULT_POST_RESET: begin
                    if (candidate_pending)
                        candidate_reject <= 1'b1;
                    if (lease_refresh_pending)
                        lease_refresh_reject <= 1'b1;
                end

                default: begin
                    pre_reset_fault <= 1'b1;
                    fault_phase <= FAULT_PRE_RESET;
                    teardown_state <= ST_FAULT_PRE_RESET;
                    phase_open_local_q <= 7'b0000000;
                    phase_locked_local_q <= 7'b1111111;
                end
            endcase
        end
    end

endmodule


// The production three-domain integration shell.  Both the real FPGA top and
// the Task 7 integration bench instantiate this module so CDC, source-bundle
// lifetime, and exact completion behavior cannot diverge between proof and
// synthesis.
module cxltee_pf1_teardown_integration #(
    parameter logic [63:0] CXL_CLOCK_HZ                 = 64'd400_000_000,
    parameter logic [63:0] LEASE_CYCLES                 = CXL_CLOCK_HZ,
    parameter logic [63:0] PRE_RESET_TIMEOUT_CYCLES     = 64'd400_000,
    parameter logic [63:0] WALKER_TIMEOUT_CYCLES        = 64'd400_000,
    parameter logic [63:0] RESTART_TIMEOUT_CYCLES       = 64'd400_000,
    parameter logic [63:0] RESTART_DRAIN_TIMEOUT_CYCLES = 64'd400_000
) (
    input  logic         cxl_clk,
    input  logic         cxl_reset_n,
    input  logic         sys_clk,
    input  logic         sys_reset_n,
    input  logic         pf1_clk,
    input  logic         pf1_reset_n,

    input  logic         session_reset_request_pf1,
    output logic         session_reset_accepted_pf1,
    output logic         session_reset_transport_ready_pf1,
    input  logic         pf1_memory_access_en,
    input  logic         pf1_bus_master_en,

    input  logic         candidate_request_sys,
    input  logic [63:0]  candidate_session_id_in_sys,
    input  logic [31:0]  candidate_session_epoch_in_sys,
    input  logic         candidate_policy_run_in_sys,
    input  logic         candidate_attestation_authorized_in_sys,
    input  logic         candidate_root_evidence_live_in_sys,
    input  logic         candidate_direction_in_sys,
    input  logic [15:0]  candidate_stream_id_in_sys,
    input  logic [63:0]  candidate_initial_sequence_in_sys,
    input  logic [255:0] candidate_k1_key_in_sys,
    input  logic [255:0] candidate_k2_key_in_sys,
    input  logic         lease_request_sys,
    input  logic         trusted_policy_run_sys,
    input  logic [63:0]  trusted_authorized_session_id_sys,
    input  logic         trusted_root_evidence_live_sys,
    input  logic         session_revoke_sys,

    input  logic         firmware_quiesced_ack_sys,
    input  logic         firmware_quiesced_ack_epoch_sys,
    input  logic         rocket_initial_drain_done_sys,
    input  logic         rocket_initial_drain_ack_epoch_sys,
    input  logic         rocket_local_reset_observed_sys,
    input  logic         rocket_local_reset_ack_epoch_sys,
    input  logic         restart_locked_ready_sys,
    input  logic         restart_locked_ready_epoch_sys,
    input  logic         restart_drain_done_sys,
    input  logic         restart_drain_ack_epoch_sys,
    input  logic         runtime_reload_request_sys,
    input  logic         runtime_reload_unlocked_sys,
    input  logic         runtime_reload_lock_rearmed_sys,

    input  logic         kim_scrub_done_pf1,
    input  logic         kim_scrub_ack_epoch_pf1,
    input  logic         pull_scrub_done_pf1,
    input  logic         pull_scrub_ack_epoch_pf1,
    input  logic         attest_m_flush_done_pf1,
    input  logic         attest_m_flush_ack_epoch_pf1,
    input  logic         security_scrub_done_sys,
    input  logic         security_scrub_ack_epoch_sys,
    input  logic         attest_s_flush_done_sys,
    input  logic         attest_s_flush_ack_epoch_sys,
    input  logic         writer0_lifecycle_done_cxl,
    input  logic         writer0_lifecycle_ack_epoch_cxl,
    input  logic         writer1_lifecycle_done_cxl,
    input  logic         writer1_lifecycle_ack_epoch_cxl,

    output logic         pf1_local_close,
    output logic         sys_local_close,
    output logic         cxl_local_close,
    output logic         pf1_status_known,
    output logic         teardown_active_pf1,
    output logic         teardown_epoch_pf1,
    output logic         teardown_active_sys,
    output logic         teardown_epoch_sys,
    output logic         fw_quiesce_request_sys,
    output logic         rocket_stop_new_axi_sys,
    output logic         rocket_local_reset_request_sys,
    output logic         private_scrub_request_sys,
    output logic         restart_release_request_sys,
    output logic         pre_reset_fault_sys,
    output logic         post_reset_fault_sys,
    output logic         runtime_reload_authorized_sys,
    output logic         candidate_source_clean,
    output logic         candidate_source_clean_epoch,
    output logic         lease_source_clean,
    output logic         lease_source_clean_epoch,
    output logic         candidate_protocol_fault,
    output logic         secure_session_source_idle_sys,
    output logic [3:0]   pf0_bulk_open_cxl,
    output logic         native_admission_open_cxl,
    output logic         native_lifecycle_close_cxl,

    output logic         secure_session_cdc_ready_sys,
    output logic         secure_session_cdc_accepted_sys,
    output logic         secure_session_valid_cxl,
    output logic         secure_session_update_cxl,
    output logic         secure_session_revoke_cxl,
    output logic [63:0]  secure_session_id_cxl,
    output logic [31:0]  secure_session_epoch_cxl,
    output logic         secure_session_direction_cxl,
    output logic [15:0]  secure_session_stream_id_cxl,
    output logic [63:0]  secure_session_initial_sequence_cxl,
    output logic [255:0] secure_session_k1_cxl,
    output logic [255:0] secure_session_k2_cxl,

    output logic         teardown_active_cxl,
    output logic         clean_for_new_session_cxl,
    output logic         session_dependent_close_cxl,
    output logic         teardown_epoch_cxl,
    output logic [5:0]   teardown_cause_cxl,
    output logic         protocol_fault_cxl,
    output logic         pre_reset_fault_cxl,
    output logic         post_reset_fault_cxl,
    output logic [1:0]   fault_phase_cxl,
    output logic [3:0]   teardown_state_cxl,
    output logic [63:0]  teardown_count_cxl,
    output logic [63:0]  teardown_last_cycles_cxl,
    output logic         active_session_snapshot_valid_cxl,
    output logic [63:0]  active_session_id_snapshot_cxl,
    output logic [31:0]  active_session_epoch_snapshot_cxl,
    output logic         pf1_done,
    output logic         pf1_ack_epoch,
    output logic         sys_done,
    output logic         sys_ack_epoch,
    output logic         cxl_done,
    output logic         cxl_ack_epoch
);
    logic session_reset_request_cxl_meta, session_reset_request_cxl;
    logic session_reset_accepted_cxl;
    logic session_reset_ack_cxl;
    (* ASYNC_REG = "TRUE" *) logic session_reset_ack_meta_pf1;
    (* ASYNC_REG = "TRUE" *) logic session_reset_ack_sync_pf1;


    logic teardown_active_pf1_meta, teardown_epoch_pf1_meta;
    logic [1:0] pf1_status_h1, pf1_status_h2, pf1_status_h3;
    logic [2:0] pf1_status_age;
    logic teardown_active_sys_meta, teardown_epoch_sys_meta;
    logic sys_snapshot_valid;
    logic [1:0] sys_status_h1, sys_status_h2, sys_status_h3;
    logic [2:0] sys_status_age;

    logic teardown_event_cxl;
    logic [6:0] teardown_event_local_cxl;
    logic [6:0] teardown_active_local_cxl;
    logic fw_quiesce_request_cxl;
    logic rocket_stop_new_axi_cxl;
    logic rocket_local_reset_request_cxl;
    logic private_scrub_request_cxl;
    logic restart_release_request_cxl;
    logic fw_quiesce_request_sys_meta;
    logic rocket_stop_new_axi_sys_meta;
    logic rocket_local_reset_request_sys_meta;
    logic private_scrub_request_sys_meta;
    logic restart_release_request_sys_meta;
    logic restart_release_request_raw_sys;
    logic pre_reset_fault_sys_meta, post_reset_fault_sys_meta;

    logic [63:0] candidate_session_id_sys;
    logic [31:0] candidate_session_epoch_sys;
    logic candidate_authorized_sys;
    logic candidate_policy_run_sys;
    logic candidate_attestation_authorized_sys;
    logic candidate_root_evidence_live_sys;
    logic candidate_direction_sys;
    logic [15:0] candidate_stream_id_sys;
    logic [63:0] candidate_initial_sequence_sys;
    logic [255:0] candidate_k1_key_sys, candidate_k2_key_sys;
    logic candidate_hold_valid_sys;
    logic candidate_boundary_accepted_sys;
    logic candidate_cdc_inflight_sys;
    logic candidate_commit_sys;
    logic candidate_valid_cxl_meta, candidate_valid_cxl;
    logic candidate_accept_cxl, candidate_reject_cxl;
    logic candidate_accept_toggle_cxl, candidate_reject_toggle_cxl;
    logic candidate_accept_meta_sys, candidate_accept_sync_sys;
    logic candidate_reject_meta_sys, candidate_reject_sync_sys;
    logic candidate_accept_seen_sys, candidate_reject_seen_sys;
    logic secure_session_cdc_src_accepted;

    logic accepted_session_valid_sys;
    logic [63:0] accepted_session_id_sys;
    logic [31:0] accepted_session_epoch_sys;

    logic lease_hold_valid_sys;
    logic [63:0] lease_session_id_sys;
    logic [31:0] lease_session_epoch_sys;
    logic lease_policy_run_sys;
    logic lease_attestation_authorized_sys;
    logic lease_root_evidence_live_sys;
    logic lease_valid_cxl_meta, lease_valid_cxl;
    logic lease_accept_cxl, lease_reject_cxl;
    logic lease_accept_toggle_cxl, lease_reject_toggle_cxl;
    logic lease_accept_meta_sys, lease_accept_sync_sys;
    logic lease_reject_meta_sys, lease_reject_sync_sys;
    logic lease_accept_seen_sys, lease_reject_seen_sys;

    logic source_protocol_fault_meta_cxl, source_protocol_fault_cxl;
    logic candidate_decision_reject_dominates;
    logic lease_decision_reject_dominates;

    logic pf1_done_cxl_meta, pf1_done_cxl;
    logic pf1_epoch_cxl_meta, pf1_epoch_cxl;
    logic session_src_flush_done_sys;
    logic session_src_flush_ack_epoch_sys;
    logic session_dst_flush_done_cxl;
    logic session_dst_flush_ack_epoch_cxl;
    logic sys_completion_captured;
    logic sys_completion_epoch;
    logic sys_completion_cxl_meta, sys_completion_cxl;
    logic sys_completion_epoch_cxl_meta, sys_completion_epoch_cxl;
    logic quarantine_entry_captured;
    logic quarantine_entry_epoch;
    logic runtime_reload_cycle_started;
    logic restart_locked_ready_gated_sys;
    logic restart_locked_ready_cxl_meta, restart_locked_ready_cxl;
    logic restart_locked_epoch_cxl_meta, restart_locked_epoch_cxl;
    logic firmware_quiesced_ack_cxl_meta, firmware_quiesced_ack_cxl;
    logic firmware_quiesced_epoch_cxl_meta, firmware_quiesced_epoch_cxl;
    logic rocket_drain_done_cxl_meta, rocket_drain_done_cxl;
    logic rocket_drain_epoch_cxl_meta, rocket_drain_epoch_cxl;
    logic rocket_reset_observed_cxl_meta, rocket_reset_observed_cxl;
    logic rocket_reset_epoch_cxl_meta, rocket_reset_epoch_cxl;
    logic restart_drain_done_cxl_meta, restart_drain_done_cxl;
    logic restart_drain_epoch_cxl_meta, restart_drain_epoch_cxl;
    logic security_base_done;

    wire candidate_fields_zero =
        candidate_session_id_sys == 64'b0 &&
        candidate_session_epoch_sys == 32'b0 &&
        !candidate_authorized_sys && !candidate_policy_run_sys &&
        !candidate_attestation_authorized_sys &&
        !candidate_root_evidence_live_sys && !candidate_direction_sys &&
        candidate_stream_id_sys == 16'b0 &&
        candidate_initial_sequence_sys == 64'b0 &&
        candidate_k1_key_sys == 256'b0 && candidate_k2_key_sys == 256'b0;
    wire lease_fields_zero = lease_session_id_sys == 64'b0 &&
        lease_session_epoch_sys == 32'b0 && !lease_policy_run_sys &&
        !lease_attestation_authorized_sys && !lease_root_evidence_live_sys;

    // Reset-closed actual-state invariant: !hold_valid implies every
    // retained payload field is zero. Keep all zeroization assignments.
    assign candidate_source_clean = !candidate_hold_valid_sys &&
        !candidate_boundary_accepted_sys && !candidate_cdc_inflight_sys &&
        !candidate_commit_sys;
    assign lease_source_clean = !lease_hold_valid_sys;
    assign secure_session_source_idle_sys = secure_session_cdc_ready_sys &&
        candidate_source_clean && lease_source_clean &&
        !candidate_protocol_fault && !sys_local_close;

    // A reset of either receiving domain is fail-closed until the held CXL
    // active+epoch pair has converged for two consecutive samples.
    (* ASYNC_REG = "TRUE" *)
    always_ff @(posedge pf1_clk or negedge pf1_reset_n) begin
        if (!pf1_reset_n) begin
            teardown_active_pf1_meta <= 1'b0;
            teardown_active_pf1 <= 1'b0;
            teardown_epoch_pf1_meta <= 1'b0;
            teardown_epoch_pf1 <= 1'b0;
            pf1_status_h1 <= '0; pf1_status_h2 <= '0; pf1_status_h3 <= '0;
            pf1_status_age <= '0;
        end else begin
            teardown_active_pf1_meta <= teardown_active_cxl;
            teardown_active_pf1 <= teardown_active_pf1_meta;
            teardown_epoch_pf1_meta <= teardown_epoch_cxl;
            teardown_epoch_pf1 <= teardown_epoch_pf1_meta;
            pf1_status_h1 <= {teardown_active_pf1,teardown_epoch_pf1};
            pf1_status_h2 <= pf1_status_h1; pf1_status_h3 <= pf1_status_h2;
            pf1_status_age <= {pf1_status_age[1:0],1'b1};
        end
    end
    assign pf1_status_known = pf1_reset_n && (&pf1_status_age) &&
        ({teardown_active_pf1,teardown_epoch_pf1} == pf1_status_h1) &&
        (pf1_status_h1 == pf1_status_h2) && (pf1_status_h2 == pf1_status_h3);

    (* ASYNC_REG = "TRUE" *)
    always_ff @(posedge sys_clk or negedge sys_reset_n) begin
        if (!sys_reset_n) begin
            teardown_active_sys_meta <= 1'b0;
            teardown_active_sys <= 1'b0;
            teardown_epoch_sys_meta <= 1'b0;
            teardown_epoch_sys <= 1'b0;
            sys_status_h1 <= '0; sys_status_h2 <= '0; sys_status_h3 <= '0;
            sys_status_age <= '0;
            fw_quiesce_request_sys_meta <= 1'b0;
            fw_quiesce_request_sys <= 1'b0;
            rocket_stop_new_axi_sys_meta <= 1'b0;
            rocket_stop_new_axi_sys <= 1'b0;
            rocket_local_reset_request_sys_meta <= 1'b0;
            rocket_local_reset_request_sys <= 1'b0;
            private_scrub_request_sys_meta <= 1'b0;
            private_scrub_request_sys <= 1'b0;
            restart_release_request_sys_meta <= 1'b0;
            restart_release_request_raw_sys <= 1'b0;
            pre_reset_fault_sys_meta <= 1'b0;
            pre_reset_fault_sys <= 1'b0;
            post_reset_fault_sys_meta <= 1'b0;
            post_reset_fault_sys <= 1'b0;
        end else begin
            teardown_active_sys_meta <= teardown_active_cxl;
            teardown_active_sys <= teardown_active_sys_meta;
            teardown_epoch_sys_meta <= teardown_epoch_cxl;
            teardown_epoch_sys <= teardown_epoch_sys_meta;
            sys_status_h1 <= {teardown_active_sys,teardown_epoch_sys};
            sys_status_h2 <= sys_status_h1; sys_status_h3 <= sys_status_h2;
            sys_status_age <= {sys_status_age[1:0],1'b1};
            fw_quiesce_request_sys_meta <= fw_quiesce_request_cxl;
            fw_quiesce_request_sys <= fw_quiesce_request_sys_meta;
            rocket_stop_new_axi_sys_meta <= rocket_stop_new_axi_cxl;
            rocket_stop_new_axi_sys <= rocket_stop_new_axi_sys_meta;
            rocket_local_reset_request_sys_meta <=
                rocket_local_reset_request_cxl;
            rocket_local_reset_request_sys <=
                rocket_local_reset_request_sys_meta;
            private_scrub_request_sys_meta <= private_scrub_request_cxl;
            private_scrub_request_sys <= private_scrub_request_sys_meta;
            restart_release_request_sys_meta <= restart_release_request_cxl;
            restart_release_request_raw_sys <=
                restart_release_request_sys_meta;
            pre_reset_fault_sys_meta <= pre_reset_fault_cxl;
            pre_reset_fault_sys <= pre_reset_fault_sys_meta;
            post_reset_fault_sys_meta <= post_reset_fault_cxl;
            post_reset_fault_sys <= post_reset_fault_sys_meta;
        end
    end

    assign sys_snapshot_valid = sys_reset_n && (&sys_status_age) &&
        ({teardown_active_sys,teardown_epoch_sys} == sys_status_h1) &&
        (sys_status_h1 == sys_status_h2) && (sys_status_h2 == sys_status_h3);

    assign pf1_local_close = !pf1_status_known || teardown_active_pf1 ||
                             (teardown_epoch_pf1 != pf1_ack_epoch);
    assign sys_local_close = !sys_snapshot_valid || teardown_active_sys ||
                            candidate_protocol_fault ||
                            (teardown_epoch_sys != sys_completion_epoch);
    assign cxl_local_close = teardown_active_cxl ||
                            (teardown_epoch_cxl != cxl_ack_epoch) || teardown_event_cxl;
    // Each bit retains the original close truth table and trigger edge.
    // Existing obligations drain in the unchanged downstream controllers.
    for (genvar close_lane = 0; close_lane < 4; close_lane++) begin : g_local_close
        assign pf0_bulk_open_cxl[close_lane] =
            !(teardown_active_local_cxl[close_lane] || (teardown_epoch_cxl != cxl_ack_epoch) ||
              teardown_event_local_cxl[close_lane]);
    end

    // Dedicated equivalent consumers prevent the original global close from
    // rejoining the native admission/revoke and wide CDC-clear timing cones.
    assign native_admission_open_cxl =
        !(teardown_active_local_cxl[4] || (teardown_epoch_cxl != cxl_ack_epoch) ||
          teardown_event_local_cxl[4]);
    assign native_lifecycle_close_cxl =
        teardown_active_local_cxl[5] || (teardown_epoch_cxl != cxl_ack_epoch) ||
        teardown_event_local_cxl[5];
    wire cxl_cdc_close_local =
        teardown_active_local_cxl[6] || (teardown_epoch_cxl != cxl_ack_epoch) ||
        teardown_event_local_cxl[6];

    // Source decisions cross as toggles.  The retained bundle does not move
    // or disappear while either the boundary or secure-session CDC owns it.
    (* ASYNC_REG = "TRUE" *)
    always_ff @(posedge cxl_clk or negedge cxl_reset_n) begin
        if (!cxl_reset_n) begin
            candidate_valid_cxl_meta <= 1'b0;
            candidate_valid_cxl <= 1'b0;
            lease_valid_cxl_meta <= 1'b0;
            lease_valid_cxl <= 1'b0;
            source_protocol_fault_meta_cxl <= 1'b0;
            source_protocol_fault_cxl <= 1'b0;
        end else begin
            candidate_valid_cxl_meta <= candidate_hold_valid_sys;
            candidate_valid_cxl <= candidate_valid_cxl_meta;
            lease_valid_cxl_meta <= lease_hold_valid_sys;
            lease_valid_cxl <= lease_valid_cxl_meta;
            source_protocol_fault_meta_cxl <= candidate_protocol_fault;
            source_protocol_fault_cxl <= source_protocol_fault_meta_cxl;
        end
    end

    always_ff @(posedge cxl_clk or negedge cxl_reset_n) begin
        if (!cxl_reset_n) begin
            candidate_accept_toggle_cxl <= 1'b0;
            candidate_reject_toggle_cxl <= 1'b0;
            lease_accept_toggle_cxl <= 1'b0;
            lease_reject_toggle_cxl <= 1'b0;
        end else begin
            if (candidate_accept_cxl)
                candidate_accept_toggle_cxl <= ~candidate_accept_toggle_cxl;
            if (candidate_reject_cxl)
                candidate_reject_toggle_cxl <= ~candidate_reject_toggle_cxl;
            if (lease_accept_cxl)
                lease_accept_toggle_cxl <= ~lease_accept_toggle_cxl;
            if (lease_reject_cxl)
                lease_reject_toggle_cxl <= ~lease_reject_toggle_cxl;
        end
    end

    (* ASYNC_REG = "TRUE" *)
    always_ff @(posedge sys_clk or negedge sys_reset_n) begin
        if (!sys_reset_n) begin
            candidate_accept_meta_sys <= 1'b0;
            candidate_accept_sync_sys <= 1'b0;
            candidate_reject_meta_sys <= 1'b0;
            candidate_reject_sync_sys <= 1'b0;
            lease_accept_meta_sys <= 1'b0;
            lease_accept_sync_sys <= 1'b0;
            lease_reject_meta_sys <= 1'b0;
            lease_reject_sync_sys <= 1'b0;
        end else begin
            candidate_accept_meta_sys <= candidate_accept_toggle_cxl;
            candidate_accept_sync_sys <= candidate_accept_meta_sys;
            candidate_reject_meta_sys <= candidate_reject_toggle_cxl;
            candidate_reject_sync_sys <= candidate_reject_meta_sys;
            lease_accept_meta_sys <= lease_accept_toggle_cxl;
            lease_accept_sync_sys <= lease_accept_meta_sys;
            lease_reject_meta_sys <= lease_reject_toggle_cxl;
            lease_reject_sync_sys <= lease_reject_meta_sys;
        end
    end

    assign candidate_decision_reject_dominates =
        (candidate_reject_sync_sys != candidate_reject_seen_sys);
    assign lease_decision_reject_dominates =
        (lease_reject_sync_sys != lease_reject_seen_sys);

    always_ff @(posedge sys_clk or negedge sys_reset_n) begin
        if (!sys_reset_n) begin
            candidate_hold_valid_sys <= 1'b0;
            candidate_session_id_sys <= '0;
            candidate_session_epoch_sys <= '0;
            candidate_authorized_sys <= 1'b0;
            candidate_policy_run_sys <= 1'b0;
            candidate_attestation_authorized_sys <= 1'b0;
            candidate_root_evidence_live_sys <= 1'b0;
            candidate_direction_sys <= 1'b0;
            candidate_stream_id_sys <= '0;
            candidate_initial_sequence_sys <= '0;
            candidate_k1_key_sys <= '0;
            candidate_k2_key_sys <= '0;
            candidate_boundary_accepted_sys <= 1'b0;
            candidate_cdc_inflight_sys <= 1'b0;
            candidate_commit_sys <= 1'b0;
            candidate_accept_seen_sys <= 1'b0;
            candidate_reject_seen_sys <= 1'b0;
            candidate_source_clean_epoch <= 1'b0;
            accepted_session_valid_sys <= 1'b0;
            accepted_session_id_sys <= '0;
            accepted_session_epoch_sys <= '0;
            lease_hold_valid_sys <= 1'b0;
            lease_session_id_sys <= '0;
            lease_session_epoch_sys <= '0;
            lease_policy_run_sys <= 1'b0;
            lease_attestation_authorized_sys <= 1'b0;
            lease_root_evidence_live_sys <= 1'b0;
            lease_accept_seen_sys <= 1'b0;
            lease_reject_seen_sys <= 1'b0;
            lease_source_clean_epoch <= 1'b0;
            candidate_protocol_fault <= 1'b0;
        end else begin
            candidate_commit_sys <= 1'b0;

            if (candidate_request_sys && !candidate_protocol_fault &&
                !candidate_hold_valid_sys &&
                !candidate_boundary_accepted_sys &&
                !candidate_cdc_inflight_sys) begin
                candidate_hold_valid_sys <= 1'b1;
                candidate_session_id_sys <= candidate_session_id_in_sys;
                candidate_session_epoch_sys <= candidate_session_epoch_in_sys;
                candidate_policy_run_sys <= candidate_policy_run_in_sys;
                candidate_attestation_authorized_sys <=
                    candidate_attestation_authorized_in_sys;
                candidate_root_evidence_live_sys <=
                    candidate_root_evidence_live_in_sys;
                candidate_direction_sys <= candidate_direction_in_sys;
                candidate_stream_id_sys <= candidate_stream_id_in_sys;
                candidate_initial_sequence_sys <=
                    candidate_initial_sequence_in_sys;
                candidate_k1_key_sys <= candidate_k1_key_in_sys;
                candidate_k2_key_sys <= candidate_k2_key_in_sys;
                candidate_authorized_sys <= candidate_policy_run_in_sys &&
                    candidate_attestation_authorized_in_sys &&
                    candidate_root_evidence_live_in_sys;
            end

            // Reject is checked first and suppresses accept/commit if both
            // decision toggles ever arrive together.
            if (candidate_decision_reject_dominates) begin
                if (candidate_accept_sync_sys != candidate_accept_seen_sys)
                    candidate_protocol_fault <= 1'b1;
                candidate_reject_seen_sys <= candidate_reject_sync_sys;
                candidate_accept_seen_sys <= candidate_accept_sync_sys;
                candidate_hold_valid_sys <= 1'b0;
                candidate_boundary_accepted_sys <= 1'b0;
                candidate_cdc_inflight_sys <= 1'b0;
                candidate_session_id_sys <= '0;
                candidate_session_epoch_sys <= '0;
                candidate_authorized_sys <= 1'b0;
                candidate_policy_run_sys <= 1'b0;
                candidate_attestation_authorized_sys <= 1'b0;
                candidate_root_evidence_live_sys <= 1'b0;
                candidate_direction_sys <= 1'b0;
                candidate_stream_id_sys <= '0;
                candidate_initial_sequence_sys <= '0;
                candidate_k1_key_sys <= '0;
                candidate_k2_key_sys <= '0;
                candidate_source_clean_epoch <= teardown_epoch_sys;
            end else if (candidate_accept_sync_sys !=
                         candidate_accept_seen_sys) begin
                candidate_accept_seen_sys <= candidate_accept_sync_sys;
                candidate_boundary_accepted_sys <= 1'b1;
            end

            if (candidate_boundary_accepted_sys && !sys_local_close &&
                !candidate_protocol_fault &&
                !candidate_cdc_inflight_sys &&
                secure_session_cdc_ready_sys) begin
                candidate_commit_sys <= 1'b1;
            end
            if (secure_session_cdc_src_accepted &&
                candidate_boundary_accepted_sys)
                candidate_cdc_inflight_sys <= 1'b1;
            // If teardown starts after boundary acceptance but before the CDC
            // accepted the source snapshot, no downstream owner exists: erase
            // the retained source bundle immediately.  If the CDC did accept
            // it, its matching flush acknowledgement is the cleanup proof;
            // src_ready is deliberately false throughout that flush.
            if (sys_local_close && candidate_boundary_accepted_sys &&
                !candidate_cdc_inflight_sys &&
                !secure_session_cdc_src_accepted) begin
                candidate_hold_valid_sys <= 1'b0;
                candidate_boundary_accepted_sys <= 1'b0;
                candidate_cdc_inflight_sys <= 1'b0;
                candidate_session_id_sys <= '0;
                candidate_session_epoch_sys <= '0;
                candidate_authorized_sys <= 1'b0;
                candidate_policy_run_sys <= 1'b0;
                candidate_attestation_authorized_sys <= 1'b0;
                candidate_root_evidence_live_sys <= 1'b0;
                candidate_direction_sys <= 1'b0;
                candidate_stream_id_sys <= '0;
                candidate_initial_sequence_sys <= '0;
                candidate_k1_key_sys <= '0;
                candidate_k2_key_sys <= '0;
                candidate_source_clean_epoch <= teardown_epoch_sys;
            end else if (sys_local_close &&
                (candidate_cdc_inflight_sys ||
                 (secure_session_cdc_src_accepted &&
                  candidate_boundary_accepted_sys)) &&
                session_src_flush_done_sys &&
                (session_src_flush_ack_epoch_sys == teardown_epoch_sys)) begin
                candidate_hold_valid_sys <= 1'b0;
                candidate_boundary_accepted_sys <= 1'b0;
                candidate_cdc_inflight_sys <= 1'b0;
                candidate_session_id_sys <= '0;
                candidate_session_epoch_sys <= '0;
                candidate_authorized_sys <= 1'b0;
                candidate_policy_run_sys <= 1'b0;
                candidate_attestation_authorized_sys <= 1'b0;
                candidate_root_evidence_live_sys <= 1'b0;
                candidate_direction_sys <= 1'b0;
                candidate_stream_id_sys <= '0;
                candidate_initial_sequence_sys <= '0;
                candidate_k1_key_sys <= '0;
                candidate_k2_key_sys <= '0;
                candidate_source_clean_epoch <= teardown_epoch_sys;
            end else if (candidate_cdc_inflight_sys && !sys_local_close &&
                secure_session_cdc_ready_sys) begin
                candidate_hold_valid_sys <= 1'b0;
                candidate_boundary_accepted_sys <= 1'b0;
                candidate_cdc_inflight_sys <= 1'b0;
                candidate_session_id_sys <= '0;
                candidate_session_epoch_sys <= '0;
                candidate_authorized_sys <= 1'b0;
                candidate_policy_run_sys <= 1'b0;
                candidate_attestation_authorized_sys <= 1'b0;
                candidate_root_evidence_live_sys <= 1'b0;
                candidate_direction_sys <= 1'b0;
                candidate_stream_id_sys <= '0;
                candidate_initial_sequence_sys <= '0;
                candidate_k1_key_sys <= '0;
                candidate_k2_key_sys <= '0;
                candidate_source_clean_epoch <= teardown_epoch_sys;
                accepted_session_valid_sys <= 1'b1;
                accepted_session_id_sys <= candidate_session_id_sys;
                accepted_session_epoch_sys <= candidate_session_epoch_sys;
            end

            if (lease_request_sys && !candidate_protocol_fault &&
                !lease_hold_valid_sys) begin
                lease_hold_valid_sys <= 1'b1;
                lease_session_id_sys <= accepted_session_id_sys;
                lease_session_epoch_sys <= accepted_session_epoch_sys;
                lease_policy_run_sys <= trusted_policy_run_sys &&
                    accepted_session_valid_sys;
                lease_attestation_authorized_sys <=
                    accepted_session_valid_sys &&
                    trusted_authorized_session_id_sys != 64'b0 &&
                    trusted_authorized_session_id_sys ==
                        accepted_session_id_sys;
                lease_root_evidence_live_sys <=
                    trusted_root_evidence_live_sys;
            end
            if (lease_decision_reject_dominates ||
                (lease_accept_sync_sys != lease_accept_seen_sys)) begin
                if (lease_decision_reject_dominates &&
                    lease_accept_sync_sys != lease_accept_seen_sys)
                    candidate_protocol_fault <= 1'b1;
                lease_reject_seen_sys <= lease_reject_sync_sys;
                lease_accept_seen_sys <= lease_accept_sync_sys;
                lease_hold_valid_sys <= 1'b0;
                lease_session_id_sys <= '0;
                lease_session_epoch_sys <= '0;
                lease_policy_run_sys <= 1'b0;
                lease_attestation_authorized_sys <= 1'b0;
                lease_root_evidence_live_sys <= 1'b0;
                lease_source_clean_epoch <= teardown_epoch_sys;
            end

            if (sys_local_close) begin
                accepted_session_valid_sys <= 1'b0;
                accepted_session_id_sys <= '0;
                accepted_session_epoch_sys <= '0;
            end
            if (candidate_source_clean && sys_local_close)
                candidate_source_clean_epoch <= teardown_epoch_sys;
            if (lease_source_clean && sys_local_close)
                lease_source_clean_epoch <= teardown_epoch_sys;
        end
    end

    // SESSION_RESET uses a four-phase held-level handshake.  The CXL ack
    // remains asserted until the synchronized request returns low.  PF1 does
    // not re-arm writes after an independent reset until both ack synchronizer
    // stages have observed low for three clocks, so a stale high ack can never
    // be reinterpreted as a new transaction.
    (* ASYNC_REG = "TRUE" *)
    always_ff @(posedge cxl_clk or negedge cxl_reset_n) begin
        if (!cxl_reset_n) begin
            session_reset_request_cxl_meta <= 1'b0;
            session_reset_request_cxl <= 1'b0;
        end else begin
            session_reset_request_cxl_meta <= session_reset_request_pf1;
            session_reset_request_cxl <= session_reset_request_cxl_meta;
        end
    end
    always_ff @(posedge cxl_clk or negedge cxl_reset_n) begin
        if (!cxl_reset_n)
            session_reset_ack_cxl <= 1'b0;
        else if (!session_reset_request_cxl)
            session_reset_ack_cxl <= 1'b0;
        else if (session_reset_accepted_cxl)
            session_reset_ack_cxl <= 1'b1;
    end
    logic session_reset_ack_ready_held_pf1,session_reset_ack_h1_pf1,session_reset_ack_h2_pf1,session_reset_ack_h3_pf1;
    logic [2:0]session_reset_ack_age_pf1;
    wire session_reset_ack_low_qualified_pf1=(&session_reset_ack_age_pf1)&&!session_reset_ack_sync_pf1&&!session_reset_ack_h1_pf1&&!session_reset_ack_h2_pf1&&!session_reset_ack_h3_pf1;
    assign session_reset_transport_ready_pf1=pf1_reset_n&&(session_reset_ack_ready_held_pf1||session_reset_ack_low_qualified_pf1);
    always_ff @(posedge pf1_clk or negedge pf1_reset_n) begin
      if(!pf1_reset_n)begin
        session_reset_ack_meta_pf1<=0;session_reset_ack_sync_pf1<=0;session_reset_ack_ready_held_pf1<=0;session_reset_ack_h1_pf1<=0;session_reset_ack_h2_pf1<=0;session_reset_ack_h3_pf1<=0;session_reset_ack_age_pf1<=0;session_reset_accepted_pf1<=0;
      end else begin
        session_reset_ack_meta_pf1<=session_reset_ack_cxl;session_reset_ack_sync_pf1<=session_reset_ack_meta_pf1;
        session_reset_ack_h1_pf1<=session_reset_ack_sync_pf1;session_reset_ack_h2_pf1<=session_reset_ack_h1_pf1;session_reset_ack_h3_pf1<=session_reset_ack_h2_pf1;session_reset_ack_age_pf1<={session_reset_ack_age_pf1[1:0],1'b1};
        session_reset_ack_ready_held_pf1<=session_reset_transport_ready_pf1&&!session_reset_ack_sync_pf1;
        session_reset_accepted_pf1<=session_reset_transport_ready_pf1&&session_reset_ack_sync_pf1&&session_reset_request_pf1;
      end
    end

    assign pf1_done = kim_scrub_done_pf1 &&
        (kim_scrub_ack_epoch_pf1 == teardown_epoch_pf1) &&
        pull_scrub_done_pf1 &&
        (pull_scrub_ack_epoch_pf1 == teardown_epoch_pf1) &&
        attest_m_flush_done_pf1 &&
        (attest_m_flush_ack_epoch_pf1 == teardown_epoch_pf1);
    assign pf1_ack_epoch = pf1_done ? teardown_epoch_pf1 :
                                      ~teardown_epoch_pf1;

    assign security_base_done = security_scrub_done_sys &&
        (security_scrub_ack_epoch_sys == teardown_epoch_sys) &&
        session_src_flush_done_sys &&
        (session_src_flush_ack_epoch_sys == teardown_epoch_sys) &&
        attest_s_flush_done_sys &&
        (attest_s_flush_ack_epoch_sys == teardown_epoch_sys) &&
        candidate_source_clean &&
        (candidate_source_clean_epoch == teardown_epoch_sys) &&
        lease_source_clean &&
        (lease_source_clean_epoch == teardown_epoch_sys);

    always_ff @(posedge sys_clk or negedge sys_reset_n) begin
        if (!sys_reset_n) begin
            sys_completion_captured <= 1'b0;
            sys_completion_epoch <= 1'b0;
            quarantine_entry_captured <= 1'b0;
            quarantine_entry_epoch <= 1'b0;
            runtime_reload_cycle_started <= 1'b0;
        end else begin
            if (!sys_snapshot_valid ||
                teardown_epoch_sys != sys_completion_epoch) begin
                sys_completion_captured <= 1'b0;
                quarantine_entry_captured <= 1'b0;
                runtime_reload_cycle_started <= 1'b0;
            end
            if (sys_local_close && security_base_done) begin
                sys_completion_captured <= 1'b1;
                sys_completion_epoch <= teardown_epoch_sys;
            end
            if (sys_completion_captured &&
                restart_release_request_raw_sys) begin
                quarantine_entry_captured <= 1'b1;
                quarantine_entry_epoch <= teardown_epoch_sys;
            end
            if (runtime_reload_authorized_sys &&
                runtime_reload_unlocked_sys)
                runtime_reload_cycle_started <= 1'b1;
        end
    end

    assign runtime_reload_authorized_sys = runtime_reload_request_sys &&
        sys_completion_captured &&
        (sys_completion_epoch == teardown_epoch_sys) &&
        quarantine_entry_captured &&
        (quarantine_entry_epoch == teardown_epoch_sys);
    // Enter the boundary's quarantine phase while Rocket reset remains held.
    // The executable RAM can then consume the current-epoch unlock while its
    // hardware local-reset guard is still asserted.  Only the observed unlock
    // releases Rocket into Stage 0/Stage 1 quarantine.
    assign restart_release_request_sys = restart_release_request_raw_sys &&
        runtime_reload_cycle_started;
    assign sys_done = sys_completion_captured &&
        (sys_completion_epoch == teardown_epoch_sys) &&
        candidate_source_clean &&
        (candidate_source_clean_epoch == teardown_epoch_sys) &&
        lease_source_clean &&
        (lease_source_clean_epoch == teardown_epoch_sys) &&
        quarantine_entry_captured &&
        (quarantine_entry_epoch == teardown_epoch_sys) &&
        runtime_reload_cycle_started && !runtime_reload_unlocked_sys &&
        runtime_reload_lock_rearmed_sys;
    assign sys_ack_epoch = sys_done ? teardown_epoch_sys :
                                     ~teardown_epoch_sys;

    assign cxl_done = session_dst_flush_done_cxl &&
        (session_dst_flush_ack_epoch_cxl == teardown_epoch_cxl) &&
        writer0_lifecycle_done_cxl &&
        (writer0_lifecycle_ack_epoch_cxl == teardown_epoch_cxl) &&
        writer1_lifecycle_done_cxl &&
        (writer1_lifecycle_ack_epoch_cxl == teardown_epoch_cxl);
    assign cxl_ack_epoch = cxl_done ? teardown_epoch_cxl :
                                     ~teardown_epoch_cxl;

    (* ASYNC_REG = "TRUE" *)
    always_ff @(posedge cxl_clk or negedge cxl_reset_n) begin
        if (!cxl_reset_n) begin
            pf1_done_cxl_meta <= 1'b0;
            pf1_done_cxl <= 1'b0;
            pf1_epoch_cxl_meta <= 1'b0;
            pf1_epoch_cxl <= 1'b0;
        end else begin
            pf1_done_cxl_meta <= pf1_done;
            pf1_done_cxl <= pf1_done_cxl_meta;
            pf1_epoch_cxl_meta <= pf1_ack_epoch;
            pf1_epoch_cxl <= pf1_epoch_cxl_meta;
        end
    end

    assign restart_locked_ready_gated_sys = restart_locked_ready_sys &&
        (restart_locked_ready_epoch_sys == teardown_epoch_sys) && sys_done;

    // Every system proof consumed by the CXL owner is level-held and crossed
    // through an explicit synchronizer.  Epoch accompanies the held proof and
    // is compared only after the synchronized level is observed.
    (* ASYNC_REG = "TRUE" *)
    always_ff @(posedge cxl_clk or negedge cxl_reset_n) begin
        if (!cxl_reset_n) begin
            sys_completion_cxl_meta <= 1'b0;
            sys_completion_cxl <= 1'b0;
            sys_completion_epoch_cxl_meta <= 1'b0;
            sys_completion_epoch_cxl <= 1'b0;
            firmware_quiesced_ack_cxl_meta <= 1'b0;
            firmware_quiesced_ack_cxl <= 1'b0;
            firmware_quiesced_epoch_cxl_meta <= 1'b0;
            firmware_quiesced_epoch_cxl <= 1'b0;
            rocket_drain_done_cxl_meta <= 1'b0;
            rocket_drain_done_cxl <= 1'b0;
            rocket_drain_epoch_cxl_meta <= 1'b0;
            rocket_drain_epoch_cxl <= 1'b0;
            rocket_reset_observed_cxl_meta <= 1'b0;
            rocket_reset_observed_cxl <= 1'b0;
            rocket_reset_epoch_cxl_meta <= 1'b0;
            rocket_reset_epoch_cxl <= 1'b0;
            restart_locked_ready_cxl_meta <= 1'b0;
            restart_locked_ready_cxl <= 1'b0;
            restart_locked_epoch_cxl_meta <= 1'b0;
            restart_locked_epoch_cxl <= 1'b0;
            restart_drain_done_cxl_meta <= 1'b0;
            restart_drain_done_cxl <= 1'b0;
            restart_drain_epoch_cxl_meta <= 1'b0;
            restart_drain_epoch_cxl <= 1'b0;
        end else begin
            sys_completion_cxl_meta <= sys_completion_captured;
            sys_completion_cxl <= sys_completion_cxl_meta;
            sys_completion_epoch_cxl_meta <= sys_completion_epoch;
            sys_completion_epoch_cxl <= sys_completion_epoch_cxl_meta;
            firmware_quiesced_ack_cxl_meta <= firmware_quiesced_ack_sys;
            firmware_quiesced_ack_cxl <= firmware_quiesced_ack_cxl_meta;
            firmware_quiesced_epoch_cxl_meta <=
                firmware_quiesced_ack_epoch_sys;
            firmware_quiesced_epoch_cxl <=
                firmware_quiesced_epoch_cxl_meta;
            rocket_drain_done_cxl_meta <= rocket_initial_drain_done_sys;
            rocket_drain_done_cxl <= rocket_drain_done_cxl_meta;
            rocket_drain_epoch_cxl_meta <=
                rocket_initial_drain_ack_epoch_sys;
            rocket_drain_epoch_cxl <= rocket_drain_epoch_cxl_meta;
            rocket_reset_observed_cxl_meta <=
                rocket_local_reset_observed_sys;
            rocket_reset_observed_cxl <= rocket_reset_observed_cxl_meta;
            rocket_reset_epoch_cxl_meta <=
                rocket_local_reset_ack_epoch_sys;
            rocket_reset_epoch_cxl <= rocket_reset_epoch_cxl_meta;
            restart_locked_ready_cxl_meta <=
                restart_locked_ready_gated_sys;
            restart_locked_ready_cxl <= restart_locked_ready_cxl_meta;
            restart_locked_epoch_cxl_meta <= restart_locked_ready_epoch_sys;
            restart_locked_epoch_cxl <= restart_locked_epoch_cxl_meta;
            restart_drain_done_cxl_meta <= restart_drain_done_sys;
            restart_drain_done_cxl <= restart_drain_done_cxl_meta;
            restart_drain_epoch_cxl_meta <= restart_drain_ack_epoch_sys;
            restart_drain_epoch_cxl <= restart_drain_epoch_cxl_meta;
        end
    end

    secure_session_cdc u_task7_secure_session_cdc (
        .src_clk(sys_clk), .src_rst_n(sys_reset_n),
        .src_commit(candidate_commit_sys), .src_revoke(session_revoke_sys),
        .src_ready(secure_session_cdc_ready_sys),
        .src_accepted(secure_session_cdc_src_accepted),
        .session_id_src(candidate_session_id_sys),
        .epoch_src(candidate_session_epoch_sys),
        .direction_src(candidate_direction_sys),
        .stream_id_src(candidate_stream_id_sys),
        .initial_sequence_src(candidate_initial_sequence_sys),
        .k1_key_src(candidate_k1_key_sys), .k2_key_src(candidate_k2_key_sys),
        .src_flush_active(sys_local_close),
        .src_flush_epoch(teardown_epoch_sys),
        .src_flush_done(session_src_flush_done_sys),
        .src_flush_ack_epoch(session_src_flush_ack_epoch_sys),
        .dst_clk(cxl_clk), .dst_rst_n(cxl_reset_n),
        .dst_flush_active(cxl_cdc_close_local),
        .dst_flush_epoch(teardown_epoch_cxl),
        .dst_flush_done(session_dst_flush_done_cxl),
        .dst_flush_ack_epoch(session_dst_flush_ack_epoch_cxl),
        .session_valid_dst(secure_session_valid_cxl),
        .session_update_dst(secure_session_update_cxl),
        .session_revoke_dst(secure_session_revoke_cxl),
        .session_id_dst(secure_session_id_cxl),
        .epoch_dst(secure_session_epoch_cxl),
        .direction_dst(secure_session_direction_cxl),
        .stream_id_dst(secure_session_stream_id_cxl),
        .initial_sequence_dst(secure_session_initial_sequence_cxl),
        .k1_key_dst(secure_session_k1_cxl),
        .k2_key_dst(secure_session_k2_cxl)
    );
    assign secure_session_cdc_accepted_sys =
        secure_session_cdc_src_accepted;

    (* preserve, dont_merge *)
    cxltee_pf1_secure_teardown_boundary #(
        .CXL_CLOCK_HZ(CXL_CLOCK_HZ), .LEASE_CYCLES(LEASE_CYCLES),
        .PRE_RESET_TIMEOUT_CYCLES(PRE_RESET_TIMEOUT_CYCLES),
        .WALKER_TIMEOUT_CYCLES(WALKER_TIMEOUT_CYCLES),
        .RESTART_TIMEOUT_CYCLES(RESTART_TIMEOUT_CYCLES),
        .RESTART_DRAIN_TIMEOUT_CYCLES(RESTART_DRAIN_TIMEOUT_CYCLES)
    ) u_pf1_secure_teardown_boundary (
        .clk(cxl_clk), .ip2hdm_reset_n(cxl_reset_n),
        .session_reset_request(session_reset_request_cxl),
        .source_protocol_fault(source_protocol_fault_cxl),
        .session_reset_accepted(session_reset_accepted_cxl),
        .pf1_memory_access_en(pf1_memory_access_en),
        .pf1_bus_master_en(pf1_bus_master_en),
        .candidate_valid(candidate_valid_cxl),
        .candidate_authorized(candidate_authorized_sys),
        .candidate_session_id(candidate_session_id_sys),
        .candidate_session_epoch(candidate_session_epoch_sys),
        .candidate_accept(candidate_accept_cxl),
        .candidate_reject(candidate_reject_cxl),
        .active_session_snapshot_valid(active_session_snapshot_valid_cxl),
        .active_session_id_snapshot(active_session_id_snapshot_cxl),
        .active_session_epoch_snapshot(active_session_epoch_snapshot_cxl),
        .lease_refresh_valid(lease_valid_cxl),
        .lease_refresh_session_id(lease_session_id_sys),
        .lease_refresh_session_epoch(lease_session_epoch_sys),
        .policy_run(lease_policy_run_sys),
        .attestation_authorized(lease_attestation_authorized_sys),
        .root_evidence_live(lease_root_evidence_live_sys),
        .lease_refresh_accept(lease_accept_cxl),
        .lease_refresh_reject(lease_reject_cxl),
        .firmware_quiesced_ack(firmware_quiesced_ack_cxl),
        .firmware_quiesced_ack_epoch(firmware_quiesced_epoch_cxl),
        .rocket_initial_drain_done(rocket_drain_done_cxl),
        .rocket_initial_drain_ack_epoch(rocket_drain_epoch_cxl),
        .rocket_local_reset_observed(rocket_reset_observed_cxl),
        .rocket_local_reset_ack_epoch(rocket_reset_epoch_cxl),
        .pf1_scrub_done(pf1_done_cxl),
        .pf1_scrub_ack_epoch(pf1_epoch_cxl),
        .sys_scrub_done(sys_completion_cxl),
        .sys_scrub_ack_epoch(sys_completion_epoch_cxl),
        .cxl_scrub_done(cxl_done), .cxl_scrub_ack_epoch(cxl_ack_epoch),
        .restart_locked_ready(restart_locked_ready_cxl),
        .restart_locked_ready_epoch(restart_locked_epoch_cxl),
        .restart_drain_done(restart_drain_done_cxl),
        .restart_drain_ack_epoch(restart_drain_epoch_cxl),
        .fw_quiesce_request(fw_quiesce_request_cxl),
        .rocket_stop_new_axi(rocket_stop_new_axi_cxl),
        .rocket_local_reset_request(rocket_local_reset_request_cxl),
        .private_scrub_request(private_scrub_request_cxl),
        .restart_release_request(restart_release_request_cxl),
        .teardown_active(teardown_active_cxl),
        .teardown_event(teardown_event_cxl),
        .teardown_event_local(teardown_event_local_cxl),
        .teardown_active_local(teardown_active_local_cxl),
        .clean_for_new_session(clean_for_new_session_cxl),
        .session_dependent_close(session_dependent_close_cxl),
        .teardown_epoch(teardown_epoch_cxl),
        .teardown_cause(teardown_cause_cxl),
        .protocol_fault(protocol_fault_cxl),
        .pre_reset_fault(pre_reset_fault_cxl),
        .post_reset_fault(post_reset_fault_cxl),
        .fault_phase(fault_phase_cxl),
        .teardown_state(teardown_state_cxl),
        .teardown_count(teardown_count_cxl),
        .teardown_last_cycles(teardown_last_cycles_cxl)
    );
endmodule
