# Additive bounds to actual first CXL capture registers of held SYS payloads.
# Original clocks, uncertainty and timing exceptions remain unchanged.
# Empty, unknown, asynchronous-control, clock and foreign-domain bindings fail.
proc cxltee_bound_direct_held_bus {label source_patterns} {
 set src [get_registers -nowarn $source_patterns]
 if {[get_collection_size $src]==0} {error "DIRECT_HELD_EMPTY_SOURCE $label"}
 set core [get_clocks -nowarn {*coreclkout_hip}]
 if {[get_collection_size $core]!=1} {error "DIRECT_HELD_CORE_CLOCK_COUNT $label"}
 foreach_in_collection c $core {set core_name [get_clock_info -name $c];set period [get_clock_info -period $c]}
 # Deliberate fabric clock change 2026-11-06 (r34): QHIP_PLDCLK_FREQ 400->350 MHz per closure decision.
# Budgets stay period-relative (0.8x); only the expectation check and label update.
 if {abs(double($period)-2.857)>0.001} {error "DIRECT_HELD_ORIGINAL350MHZ_REQUIRED $label"}
 set src_clocks [get_clocks -of_objects $src]
 if {[get_collection_size $src_clocks]!=1} {error "DIRECT_HELD_AMBIGUOUS_SOURCE_CLOCK $label"}
 foreach_in_collection c $src_clocks {set src_clock_name [get_clock_info -name $c]}
 if {$src_clock_name eq $core_name} {error "DIRECT_HELD_UNEXPECTED_SOURCE_DOMAIN $label"}
 if {[get_collection_size [get_fanouts -clock -stop_at_clocks $src]]!=0} {error "DIRECT_HELD_UNREVIEWED_CLOCK_CONSUMER $label"}
 if {[get_collection_size [get_fanouts -asynch -stop_at_clocks $src]]!=0} {error "DIRECT_HELD_UNREVIEWED_ASYNC_CONSUMER $label"}
 set all [get_fanouts -stop_at_clocks $src]
 if {[get_collection_size $all]>200000} {error "DIRECT_HELD_FIRST_KEEPER_BOUND_EXCEEDED $label"}
 set names {};set same_domain_count 0
 foreach_in_collection n $all {
  if {[get_node_info -type $n] ne "reg"} {error "DIRECT_HELD_NONREGISTER_CONSUMER $label [get_node_info -name $n]"}
  set clocks [get_clocks -of_objects $n]
  if {[get_collection_size $clocks]!=1} {error "DIRECT_HELD_AMBIGUOUS_TARGET_CLOCK $label [get_node_info -name $n]"}
  foreach_in_collection c $clocks {set name [get_clock_info -name $c]}
  if {$name eq $core_name} {lappend names [get_node_info -name $n]} elseif {$name eq $src_clock_name} {incr same_domain_count} else {error "DIRECT_HELD_FOREIGN_TARGET_DOMAIN $label [get_node_info -name $n] $name"}
 }
 set names [lsort -unique $names]
 if {[llength $names]==0} {error "DIRECT_HELD_EMPTY_CXL_CAPTURE $label"}
 set dst [get_registers -nowarn $names]
 if {[get_collection_size $dst]!=[llength $names]} {error "DIRECT_HELD_EXACT_TARGET_REBIND_FAILED $label"}
 set_max_skew -from $src -to $dst -get_skew_value_from_clock_period min_clock_period -skew_value_multiplier 0.8
 set_data_delay -from $src -to $dst -get_value_from_clock_period dst_clock_period -value_multiplier 0.8
 # The prior 350MHz fit missed candidate bundle skew by 33ps. Give placement
 # and routing 0.05 period of additional margin without changing RTL, capture
 # membership, the original 0.8-period safety bound, or data-delay coverage.
 # The tool may report only this tighter overlapping skew constraint.
 if {$label eq "candidate_sid_epoch"} {
  set_max_skew -from $src -to $dst -get_skew_value_from_clock_period min_clock_period -skew_value_multiplier 0.75
  post_message -type info "CXLTEE_CANDIDATE_SKEW_TARGET sources=[get_collection_size $src] targets=[get_collection_size $dst] safety_budget_ns=[format {%.3f} [expr {0.8*double($period)}]] target_budget_ns=[format {%.3f} [expr {0.75*double($period)}]]"
 }
 post_message -type info "CXLTEE_DIRECT_HELD_BOUND $label from=[get_collection_size $src] to=[get_collection_size $dst] same_domain=$same_domain_count budget_ns=[format {%.3f} [expr {0.8*double($period)}]]"
 if {[info exists ::cxltee_direct_held_receipt]} {dict set ::cxltee_direct_held_receipt $label [dict create source_patterns $source_patterns sources [get_collection_size $src] targets $names same_domain_first_captures $same_domain_count source_clock $src_clock_name target_clock $core_name budget_ns [format {%.3f} [expr {0.8*double($period)}]]]}
 if {[info exists ::cxltee_direct_held_receipt] && $label eq "candidate_sid_epoch"} {
  dict set ::cxltee_direct_held_receipt $label skew_target_ns [format {%.3f} [expr {0.75*double($period)}]]
 }
}
cxltee_bound_direct_held_bus candidate_sid_epoch {*u_pf1_teardown_integration|candidate_session_id_sys* *u_pf1_teardown_integration|candidate_session_epoch_sys*}
cxltee_bound_direct_held_bus candidate_authorized {*u_pf1_teardown_integration|candidate_authorized_sys*}
cxltee_bound_direct_held_bus lease {*u_pf1_teardown_integration|lease_session_id_sys* *u_pf1_teardown_integration|lease_session_epoch_sys* *u_pf1_teardown_integration|lease_policy_run_sys* *u_pf1_teardown_integration|lease_attestation_authorized_sys* *u_pf1_teardown_integration|lease_root_evidence_live_sys*}
cxltee_bound_direct_held_bus secure_session_payload {*u_pf1_teardown_integration|u_task7_secure_session_cdc|revoke_hold* *u_pf1_teardown_integration|u_task7_secure_session_cdc|session_id_hold* *u_pf1_teardown_integration|u_task7_secure_session_cdc|epoch_hold* *u_pf1_teardown_integration|u_task7_secure_session_cdc|direction_hold* *u_pf1_teardown_integration|u_task7_secure_session_cdc|stream_id_hold* *u_pf1_teardown_integration|u_task7_secure_session_cdc|initial_sequence_hold* *u_pf1_teardown_integration|u_task7_secure_session_cdc|k1_key_hold* *u_pf1_teardown_integration|u_task7_secure_session_cdc|k2_key_hold*}
