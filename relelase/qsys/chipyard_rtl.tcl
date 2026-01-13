# chipyard_rtl.tcl - Include Chipyard-generated RTL files
# Auto-generated for IA780iTEERocketConfig

# Get the project directory
set script_dir [file dirname [info script]]
set rtl_dir [file normalize "$script_dir/rv64/gen-collateral"]

# Check if RTL directory exists
if {![file exists $rtl_dir]} {
    post_message -type error "Chipyard RTL not found at: $rtl_dir"
    post_message -type info "Run: ./scripts/build_chipyard_rtl.sh IA780iTEERocketConfig"
    return
}

# Simulation-only files to exclude (DPI-C, non-synthesizable, testbench)
set sim_only_patterns {
    "TestHarness.sv"
    "*TestDriver*"
    "*SimDRAM*"
    "*SimUART*"
    "*SimJTAG*"
    "*SimTSI*"
    "*ClockSourceAtFreqMHz*"
    "*EICG_wrapper*"
    "*_UNIQUIFIED*"
}

proc is_sim_only {filename patterns} {
    set basename [file tail $filename]
    foreach pattern $patterns {
        if {[string match $pattern $basename]} {
            return 1
        }
    }
    return 0
}

# Add all SystemVerilog files (excluding simulation-only)
set sv_files [glob -nocomplain "$rtl_dir/*.sv"]
set file_count 0
set skipped_count 0

foreach sv_file $sv_files {
    if {[is_sim_only $sv_file $sim_only_patterns]} {
        incr skipped_count
        continue
    }
    set_global_assignment -name SYSTEMVERILOG_FILE $sv_file
    incr file_count
}

# Add synthesizable Verilog files
set v_files [glob -nocomplain "$rtl_dir/*.v"]

foreach v_file $v_files {
    set basename [file tail $v_file]

    # Include plusarg_reader (has SYNTHESIS ifdef)
    if {[string match "plusarg_reader.v" $basename]} {
        set_global_assignment -name VERILOG_FILE $v_file
        incr file_count
        continue
    }

    # Include memory macro files (*.mems.v) - contains *_ext modules
    if {[string match "*.mems.v" $basename]} {
        set_global_assignment -name VERILOG_FILE $v_file
        incr file_count
        continue
    }

    # Skip other .v files (simulation-only)
    incr skipped_count
}

post_message -type info "Added $file_count Chipyard RTL files (skipped $skipped_count simulation-only files)"
