# Held-data CDC bounds for the actual IOPMP and observational status mailboxes.
# Additive physical requirements only: no clock, uncertainty or timing cuts.
# The 0.8 clock-period budgets match the existing AVMM CDC convention.
proc cxltee_bound_held_bus {label source_pattern destination_pattern constrain_skew} {
    set cxltee_sources [get_registers -nowarn $source_pattern]
    set cxltee_destinations [get_registers -nowarn $destination_pattern]
    set cxltee_source_count [get_collection_size $cxltee_sources]
    set cxltee_destination_count [get_collection_size $cxltee_destinations]
    if {$cxltee_source_count == 0 || $cxltee_destination_count == 0} {
        error "CXLTEE_CDC_BOUND_EMPTY $label from=$cxltee_source_count to=$cxltee_destination_count"
    }
    if {$constrain_skew} {
        set_max_skew -from $cxltee_sources -to $cxltee_destinations -get_skew_value_from_clock_period min_clock_period -skew_value_multiplier 0.8
    }
    set_data_delay -from $cxltee_sources -to $cxltee_destinations -get_value_from_clock_period dst_clock_period -value_multiplier 0.8
    post_message -type info "CXLTEE_CDC_BOUND $label from=$cxltee_source_count to=$cxltee_destination_count"
}
cxltee_bound_held_bus iopmp_allow_read {*u_iopmp_policy_cdc|allow_read_hold*} {*u_iopmp_policy_cdc|dst_allow_read*} 0
cxltee_bound_held_bus iopmp_allow_write {*u_iopmp_policy_cdc|allow_write_hold*} {*u_iopmp_policy_cdc|dst_allow_write*} 0
cxltee_bound_held_bus iopmp_base {*u_iopmp_policy_cdc|base_hold*} {*u_iopmp_policy_cdc|dst_base*} 1
cxltee_bound_held_bus iopmp_enable {*u_iopmp_policy_cdc|entry_enable_hold*} {*u_iopmp_policy_cdc|dst_entry_enable*} 0
cxltee_bound_held_bus iopmp_index {*u_iopmp_policy_cdc|index_hold*} {*u_iopmp_policy_cdc|dst_cfg_index*} 1
cxltee_bound_held_bus iopmp_limit {*u_iopmp_policy_cdc|limit_hold*} {*u_iopmp_policy_cdc|dst_limit*} 1
cxltee_bound_held_bus iopmp_sources {*u_iopmp_policy_cdc|source_mask_hold*} {*u_iopmp_policy_cdc|dst_source_mask*} 1
cxltee_bound_held_bus status_bundle {*u_pf1_teardown_status_cdc|status_hold_src*} {*u_pf1_teardown_status_cdc|status_published_dst*} 1
# event_lock_hold is the remaining IOPMP event-kind payload, used by pulse logic.
cxltee_bound_held_bus iopmp_event_lock {*u_iopmp_policy_cdc|event_lock_hold*} {*u_iopmp_policy_cdc|dst_lock*} 0
cxltee_bound_held_bus iopmp_event_write {*u_iopmp_policy_cdc|event_lock_hold*} {*u_iopmp_policy_cdc|dst_cfg_write*} 0

# R23: candidate SID/epoch are held until the destination handshake completes.
# Each of seven consumers captures six 16-bit comparison flags. All 42
# first-capture registers retain the same data-delay and skew bounds.
# Additive bounds: do not alter original clocks, uncertainty or timing cuts.
cxltee_bound_held_bus r23_close_compare {*u_pf1_teardown_integration|candidate_session_id_sys* *u_pf1_teardown_integration|candidate_session_epoch_sys*} {*u_pf1_teardown_integration|u_pf1_secure_teardown_boundary|close_dirty_compare_q*} 1
