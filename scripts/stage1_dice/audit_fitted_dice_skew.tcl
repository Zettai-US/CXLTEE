# Read-only fitted-netlist audit. Run with quartus_sta -t from the project directory.
package require ::quartus::sta
set base [file dirname [file normalize [info script]]]
if {![info exists ::env(CLOSURE_AUDIT_DIR)]} {error "CLOSURE_AUDIT_DIR_REQUIRED"}
set out [file normalize $::env(CLOSURE_AUDIT_DIR)]
file mkdir $out
set baseline_mode [expr {[info exists ::env(CLOSURE_BASELINE_CONTROL)] && $::env(CLOSURE_BASELINE_CONTROL) eq "1"}]
project_open -revision cxltyp2_ed_native_mmio cxltyp2_ed
create_timing_netlist
set ::cxltee_direct_held_receipt [dict create]
read_sdc
set f [open [file join $base target-membership.tcldict]]
set original [dict get [read $f] repair]
close $f
# Explicit RTL transformation: each old full-width comparison first capture
# becomes six parallel 16-bit captures. Every other first-capture name and
# every source clock, destination clock and bound must remain identical.
set prefix {u_pf1_teardown_integration|u_pf1_secure_teardown_boundary|close_dirty_compare_q}
set expected_old {}
for {set i 0} {$i < 7} {incr i} {lappend expected_old [format {%s[%d]} $prefix $i]}
set retained {}
set removed {}
foreach target [dict get $original candidate_sid_epoch targets] {
    if {[lsearch -exact $expected_old $target] >= 0} {
        lappend removed $target
    } else {
        lappend retained $target
    }
}
if {[lsort $removed] ne [lsort $expected_old]} {error "ORIGINAL_COMPARE_MEMBERSHIP_NOT_EXACT"}
for {set i 0} {$i < 42} {incr i} {lappend retained [format {%s[%d]} $prefix $i]}
dict set original candidate_sid_epoch targets [lsort $retained]
puts "CLOSURE_EXPLICIT_COMPARE_TRANSFORMATION 7 full-width captures -> 42 16-bit captures; same edge and bounds"
set actual $::cxltee_direct_held_receipt
# Optional, explicit source-clock migration; all endpoints and bounds remain exact.
if {[info exists ::env(CLOSURE_PRIVATE_CLOCK_MIGRATION)]} {
    if {$::env(CLOSURE_PRIVATE_CLOCK_MIGRATION) ne "1" || $baseline_mode} {
        error "INVALID_PRIVATE_CLOCK_MIGRATION_MODE"
    }
    source [file join $base private_clock_migration.tcl]
    set migrated_clock [get_clocks -nowarn {u_private_clock|u_core_pll|pll|pll_outclk0}]
    if {[get_collection_size $migrated_clock] != 1} {error "PRIVATE_MIGRATION_CLOCK_MISSING"}
    foreach_in_collection c $migrated_clock {set migrated_period [get_clock_info -period $c]}
    set original [cxltee_private_clock_migration $original $actual $migrated_period]
    puts "CLOSURE_EXPLICIT_PRIVATE_CLOCK_MIGRATION 100MHz; endpoints and bounds unchanged"
}
set f [open [file join $out membership.tcldict] w]
puts $f $actual
close $f
set f [open [file join $out baseline-membership.tcldict] w]
puts $f $original
close $f
if {[lsort [dict keys $actual]] ne [lsort [dict keys $original]]} {
    error "HELD_BUNDLE_COVERAGE_CHANGED"
}
foreach label [dict keys $original] {
    # These fields define the constrained SYS-to-CXL held bundle. Source-domain
    # consumers are not members of that bundle and may change with fitter
    # replication. read_sdc has already rejected foreign/ambiguous clocks.
    foreach field {source_patterns sources targets source_clock target_clock budget_ns} {
        if {[dict get $actual $label $field] ne [dict get $original $label $field]} {
            error "HELD_BUNDLE_BINDING_CHANGED $label $field"
        }
    }
    set same_names {}
    set src [get_registers -nowarn [dict get $actual $label source_patterns]]
    foreach_in_collection n [get_fanouts -stop_at_clocks $src] {
        set clocks [get_clocks -of_objects $n]
        if {[get_collection_size $clocks] != 1} {error "AMBIGUOUS_AUDIT_CLOCK $label"}
        foreach_in_collection c $clocks {set cn [get_clock_info -name $c]}
        if {$cn eq [dict get $actual $label source_clock]} {
            lappend same_names [get_node_info -name $n]
        } elseif {$cn ne [dict get $actual $label target_clock]} {
            error "FOREIGN_AUDIT_CLOCK $label $cn"
        }
    }
    if {[llength $same_names] != [dict get $actual $label same_domain_first_captures]} {
        error "SOURCE_DOMAIN_COUNT_INCONSISTENT $label"
    }
    set f [open [file join $out ${label}-source-domain-consumers.txt] w]
    puts $f [join [lsort $same_names] \n]
    close $f
    puts "CLOSURE_SOURCE_DOMAIN_COUNT $label baseline=[dict get $original $label same_domain_first_captures] actual=[llength $same_names] (not cross-domain constraint targets)"
    puts "CLOSURE_COVERAGE_PASS $label sources=[dict get $actual $label sources] targets=[llength [dict get $actual $label targets]]"
}
if {[dict get $actual candidate_sid_epoch skew_target_ns] ne "2.143"} {
    error "CANDIDATE_SKEW_TARGET_CHANGED"
}
set corners {}
foreach_in_collection c [get_available_operating_conditions] {lappend corners $c}
if {[llength $corners] != 5} {error "EXPECTED_FIVE_CORNERS"}
set f [open [file join $out max-skew.tsv] w]
puts $f "corner\tpath_count\tworst_slack_ns"
set worst 1e9
set index 0
foreach c $corners {
    set_operating_conditions $c
    update_timing_netlist
    set name [get_operating_conditions_info -display_name $c]
    set result [report_max_skew -npaths 1 -detail full_path -file [file join $out skew-corner-${index}.rpt]]
    if {[llength $result] != 2 || [lindex $result 0] <= 0} {
        error "EMPTY_OR_INVALID_SKEW_RESULT $name $result"
    }
    set worst [expr {min($worst,double([lindex $result 1]))}]
    puts $f "$name\t[lindex $result 0]\t[lindex $result 1]"
    flush $f
    puts "CLOSURE_CORNER $name result=$result"
    flush stdout
    incr index
}
close $f
report_ucp -file [file join $out unconstrained.rpt]
delete_timing_netlist
project_close
if {$baseline_mode} {
    if {abs($worst - (-0.064)) > 0.002} {error "BASELINE_NEGATIVE_CONTROL_MISMATCH $worst"}
    puts "CLOSURE_BASELINE_REPRODUCED $worst"
} else {
    if {$worst < 0} {error "MAX_SKEW_TIMING_FAILED $worst"}
    puts "CLOSURE_FITTED_SKEW_PASS $worst"
}
