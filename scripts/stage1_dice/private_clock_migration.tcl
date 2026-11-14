# Explicit migration of the four held SYS->CXL bundles. Never learn a new
# baseline from the observed fitted clocks: only this reviewed pair is valid.
proc cxltee_private_clock_migration {original actual period} {
    set old {u_cxl_ip|intel_rtile_cxl_top_0|inst_cxl_type2_top|cxl_t2ip_sip_top|gen_clkrst|cxl_memexp_sip_clkgen|rnr_ial_sip_clkgen_pll_refclk}
    set new {u_private_clock|u_core_pll|pll|pll_outclk0}
    set labels {candidate_sid_epoch candidate_authorized lease secure_session_payload}
    if {[lsort [dict keys $original]] ne [lsort $labels] ||
        [lsort [dict keys $actual]] ne [lsort $labels]} {
        error "PRIVATE_MIGRATION_BUNDLE_SET_CHANGED"
    }
    if {abs(double($period)-10.0)>0.001} {error "PRIVATE_MIGRATION_NOT_100MHZ"}
    foreach label $labels {
        if {[dict get $original $label source_clock] ne $old ||
            [dict get $actual $label source_clock] ne $new} {
            error "PRIVATE_MIGRATION_UNEXPECTED_CLOCK $label"
        }
        foreach field {source_patterns sources targets target_clock budget_ns} {
            if {[dict get $original $label $field] ne [dict get $actual $label $field]} {
                error "PRIVATE_MIGRATION_CHANGED_BOUNDARY $label $field"
            }
        }
        dict set original $label source_clock $new
    }
    return $original
}
