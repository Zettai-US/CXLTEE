source scripts/stage1_dice/private_clock_migration.tcl
set f [open scripts/stage1_dice/target-membership.tcldict]
set old [dict get [read $f] repair]
close $f
set actual $old
foreach label [dict keys $old] {
 dict set actual $label source_clock {u_private_clock|u_core_pll|pll|pll_outclk0}
}
set migrated [cxltee_private_clock_migration $old $actual 10.0]
foreach label [dict keys $old] {
 if {[dict get $migrated $label source_clock] ne [dict get $actual $label source_clock]} {error "POSITIVE_FAILED"}
}
set count 0
foreach field {source_clock target_clock source_patterns sources targets budget_ns} {
 set bad $actual;dict set bad candidate_sid_epoch $field corrupted
 if {![catch {cxltee_private_clock_migration $old $bad 10.0}]} {error "MUTATION_ACCEPTED $field"}
 incr count
}
if {![catch {cxltee_private_clock_migration $old $actual 6.4}]} {error WRONG_RATE_ACCEPTED}
if {![catch {cxltee_private_clock_migration $old [dict remove $actual lease] 10.0}]} {error MISSING_BUNDLE_ACCEPTED}
puts "PRIVATE_MIGRATION_POSITIVE_AND_8_NEGATIVES_PASS"
