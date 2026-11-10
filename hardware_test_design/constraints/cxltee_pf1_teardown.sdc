#-----------------------------------------------------------
# CXLTEE secure-teardown held multi-bit bundle constraints
#-----------------------------------------------------------
# The associated one-bit request/toggle is synchronized conventionally.  The
# source payload remains stable until acknowledgement, so every payload bit is
# bounded by both data delay and bus skew rather than false-pathed.
proc apply_cxltee_held_cdc_bundle {bundle_name from_node_list to_node_list} {
set num_from_node_list [get_collection_size $from_node_list]
set num_to_node_list [get_collection_size $to_node_list]
if { $num_from_node_list == 0 || $num_to_node_list == 0 } {
post_message -type error "CXLTEE_HELD_CDC_EMPTY bundle=$bundle_name from=$num_from_node_list to=$num_to_node_list"
error "CXLTEE_HELD_CDC_EMPTY $bundle_name"
}
set_data_delay -from $from_node_list -to $to_node_list -get_value_from_clock_period dst_clock_period -value_multiplier 0.8 ; # CXLTEE_HELD_CDC_DATA_DELAY
set_max_skew -from $from_node_list -to $to_node_list -get_skew_value_from_clock_period min_clock_period -skew_value_multiplier 0.8 ; # CXLTEE_HELD_CDC_MAX_SKEW
}

apply_cxltee_held_cdc_bundle candidate [get_registers -nowarn {*u_pf1_teardown_integration|candidate_*_sys*}] [get_registers -nowarn {*u_pf1_secure_teardown_boundary|active_session_*_snapshot*}]
apply_cxltee_held_cdc_bundle lease [get_registers -nowarn {*u_pf1_teardown_integration|lease_*_sys*}] [get_registers -nowarn {*u_pf1_secure_teardown_boundary|lease_counter*}]
apply_cxltee_held_cdc_bundle teardown [get_registers -nowarn {*u_pf1_secure_teardown_boundary|teardown_state* *u_pf1_secure_teardown_boundary|protocol_fault_latched *u_pf1_secure_teardown_boundary|teardown_epoch*}] [get_registers -nowarn {*u_pf1_teardown_integration|teardown_active_*_meta* *u_pf1_teardown_integration|teardown_epoch_*_meta*}]
apply_cxltee_held_cdc_bundle status [get_registers -nowarn {*u_pf1_teardown_status_cdc|status_hold_src*}] [get_registers -nowarn {*u_pf1_teardown_status_cdc|status_published_dst*}]

# MSE/BME are ordinary two-flop single-bit synchronizers.  RTL marks all four
# stages ASYNC_REG; only the asynchronous input-to-meta-stage path is waived.
proc apply_cxltee_async_first_stage {sync_name first_stage_nodes} {
if { [get_collection_size $first_stage_nodes] == 0 } {
post_message -type error "CXLTEE_ASYNC_FIRST_STAGE_EMPTY sync=$sync_name"
error "CXLTEE_ASYNC_FIRST_STAGE_EMPTY $sync_name"
}
set_false_path -to $first_stage_nodes
}

apply_cxltee_async_first_stage pf1_mse_sync_meta [get_registers -nowarn {*u_pf1_secure_teardown_boundary|pf1_mse_sync_meta}]
apply_cxltee_async_first_stage pf1_bme_sync_meta [get_registers -nowarn {*u_pf1_secure_teardown_boundary|pf1_bme_sync_meta}]

# Public boot diagnostic status is a held bundle, not a bitwise sample.
apply_cxltee_held_cdc_bundle boot_diagnostic [get_registers -nowarn {*u_pf1_boot_diagnostic_cdc|status_hold_src*}] [get_registers -nowarn {*u_pf1_boot_diagnostic_cdc|status_published_dst*}]
