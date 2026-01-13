#!/bin/bash
#===============================================================================
# vcs_functions.sh - Synopsys VCS simulation utility functions
#===============================================================================
# Source this file after common_functions.sh:
#   source "${SCRIPT_DIR}/lib/common_functions.sh"
#   source "${SCRIPT_DIR}/lib/vcs_functions.sh"
#===============================================================================

# Prevent multiple sourcing
[[ -n "${_VCS_FUNCTIONS_LOADED:-}" ]] && return
_VCS_FUNCTIONS_LOADED=1

#-------------------------------------------------------------------------------
# VCS Environment Setup
#-------------------------------------------------------------------------------
# Default VCS installation paths
VCS_VERSIONS=(
    "/opt/synopsys/vcs/W-2024.09"
    "/opt/synopsys/vcs/U-2023.03"
    "/opt/synopsys/vcs"
)

setup_vcs_env() {
    # Use VCS_HOME if already set
    if [[ -n "${VCS_HOME:-}" ]] && [[ -d "$VCS_HOME" ]]; then
        export PATH="${VCS_HOME}/bin:$PATH"
        export UVM_HOME="${VCS_HOME}/etc/uvm-1.2"
        export VCS_LIC_EXPIRE_WARNING=0
        log_success "Using VCS: $VCS_HOME"
        return 0
    fi

    # Auto-detect VCS installation
    for vpath in "${VCS_VERSIONS[@]}"; do
        if [[ -d "$vpath" ]]; then
            export VCS_HOME="$vpath"
            export PATH="${VCS_HOME}/bin:$PATH"
            export UVM_HOME="${VCS_HOME}/etc/uvm-1.2"
            export VCS_LIC_EXPIRE_WARNING=0
            log_success "Found VCS: $VCS_HOME"
            return 0
        fi
    done

    log_error "VCS not found. Set VCS_HOME environment variable."
    return 1
}

check_vcs() {
    if ! command -v vcs &> /dev/null; then
        log_error "VCS not found in PATH"
        log_info "Run: source lib/vcs_functions.sh && setup_vcs_env"
        return 1
    fi

    log_success "VCS found: $(which vcs)"
    return 0
}

#-------------------------------------------------------------------------------
# VCS Compilation
#-------------------------------------------------------------------------------
# Standard VCS flags for SystemVerilog simulation
get_vcs_base_flags() {
    echo "-full64 -sverilog -timescale=1ps/1ps +libext+.v+.sv+.vh -lca +v2k"
}

# Build VCS simulation executable
# Usage: vcs_compile top_module output_simv [file_list] [extra_flags...]
vcs_compile() {
    local top_module="$1"
    local output_simv="$2"
    local file_list="${3:-}"
    shift 3
    local extra_flags=("$@")

    local base_flags=$(get_vcs_base_flags)

    log_step "Compiling VCS simulation: $top_module -> $output_simv"

    local cmd="vcs $base_flags"
    cmd+=" -debug_access+all"
    cmd+=" +define+SIMULATION"

    # Add file list if provided
    if [[ -n "$file_list" ]] && [[ -f "$file_list" ]]; then
        cmd+=" -f $file_list"
    fi

    # Add extra flags
    for flag in "${extra_flags[@]}"; do
        cmd+=" $flag"
    done

    cmd+=" -top $top_module"
    cmd+=" -o $output_simv"

    log_debug "VCS command: $cmd"

    if eval "$cmd"; then
        log_success "VCS compilation successful: $output_simv"
        return 0
    else
        log_error "VCS compilation failed"
        return 1
    fi
}

# Compile with VIP (Verification IP) support
# Usage: vcs_compile_vip top_module output_simv file_list vip_dir [extra_flags...]
vcs_compile_vip() {
    local top_module="$1"
    local output_simv="$2"
    local file_list="$3"
    local vip_dir="$4"
    shift 4
    local extra_flags=("$@")

    local vip_flags=(
        "+incdir+${vip_dir}"
        "+incdir+${vip_dir}/src"
        "+incdir+${vip_dir}/include"
        "-ntb_opts uvm-1.2"
        "+UVM_VERBOSITY=UVM_MEDIUM"
    )

    vcs_compile "$top_module" "$output_simv" "$file_list" "${vip_flags[@]}" "${extra_flags[@]}"
}

#-------------------------------------------------------------------------------
# VCS Simulation Execution
#-------------------------------------------------------------------------------
# Run VCS simulation
# Usage: vcs_run simv_path [timeout_seconds] [extra_args...]
vcs_run() {
    local simv_path="$1"
    local timeout_sec="${2:-0}"
    shift 2
    local extra_args=("$@")

    if [[ ! -x "$simv_path" ]]; then
        log_error "Simulation executable not found: $simv_path"
        return 1
    fi

    log_step "Running simulation: $simv_path"

    local cmd="$simv_path"
    for arg in "${extra_args[@]}"; do
        cmd+=" $arg"
    done

    if [[ "$timeout_sec" -gt 0 ]]; then
        log_info "Timeout: ${timeout_sec}s"
        if timeout "$timeout_sec" $cmd; then
            log_success "Simulation passed"
            return 0
        else
            local exit_code=$?
            if [[ $exit_code -eq 124 ]]; then
                log_error "Simulation timed out after ${timeout_sec}s"
            else
                log_error "Simulation failed with exit code: $exit_code"
            fi
            return $exit_code
        fi
    else
        if $cmd; then
            log_success "Simulation passed"
            return 0
        else
            log_error "Simulation failed"
            return 1
        fi
    fi
}

# Run with waveform dumping
# Usage: vcs_run_with_waves simv_path wave_file [format] [extra_args...]
vcs_run_with_waves() {
    local simv_path="$1"
    local wave_file="$2"
    local format="${3:-fsdb}"  # fsdb, vpd, vcd
    shift 3
    local extra_args=("$@")

    local wave_args=()
    case "$format" in
        fsdb)
            wave_args=("+fsdbfile+${wave_file}.fsdb")
            ;;
        vpd)
            wave_args=("+vpdfile+${wave_file}.vpd")
            ;;
        vcd)
            wave_args=("+vcdfile+${wave_file}.vcd")
            ;;
    esac

    log_info "Waveform output: ${wave_file}.${format}"
    vcs_run "$simv_path" 0 "${wave_args[@]}" "${extra_args[@]}"
}

#-------------------------------------------------------------------------------
# VCS Clean
#-------------------------------------------------------------------------------
vcs_clean() {
    local build_dir="${1:-.}"

    log_info "Cleaning VCS artifacts in: $build_dir"

    cd "$build_dir" || return 1

    rm -rf simv simv.daidir csrc
    rm -rf *.vpd *.fsdb *.vcd
    rm -rf vc_hdrs.h ucli.key
    rm -rf DVEfiles inter.vpd
    rm -rf .vlogansetup.args .vlogansetup.env
    rm -f *.log transcript

    log_success "VCS clean complete"
}

#-------------------------------------------------------------------------------
# File List Generation
#-------------------------------------------------------------------------------
# Generate a VCS file list from directory
# Usage: generate_vcs_filelist output_file rtl_dir [patterns...]
generate_vcs_filelist() {
    local output_file="$1"
    local rtl_dir="$2"
    shift 2
    local patterns=("${@:-*.sv *.v}")

    log_info "Generating file list: $output_file"

    > "$output_file"

    # Add include directories
    echo "+incdir+${rtl_dir}" >> "$output_file"

    # Add source files
    for pattern in "${patterns[@]}"; do
        find "$rtl_dir" -name "$pattern" -type f | sort >> "$output_file"
    done

    local count=$(wc -l < "$output_file")
    log_success "Generated file list with $count entries"
}

#-------------------------------------------------------------------------------
# Test Wrapper
#-------------------------------------------------------------------------------
# Unified compile-and-run test
# Usage: vcs_test test_name top_module file_list [timeout]
vcs_test() {
    local test_name="$1"
    local top_module="$2"
    local file_list="$3"
    local timeout="${4:-300}"

    local build_dir="build_${test_name}"
    local simv_path="${build_dir}/simv"
    local log_file="${build_dir}/${test_name}.log"

    ensure_dir "$build_dir"
    cd "$build_dir" || return 1

    print_banner "VCS Test: $test_name"

    timer_start

    # Compile
    if ! vcs_compile "$top_module" "simv" "../$file_list"; then
        log_error "Compilation failed for test: $test_name"
        return 1
    fi

    # Run
    if ! vcs_run "./simv" "$timeout" 2>&1 | tee "$log_file"; then
        log_error "Test failed: $test_name"
        return 1
    fi

    log_success "Test passed: $test_name ($(timer_elapsed))"
    cd ..
    return 0
}

#-------------------------------------------------------------------------------
# Export functions
#-------------------------------------------------------------------------------
export -f setup_vcs_env check_vcs
export -f get_vcs_base_flags vcs_compile vcs_compile_vip
export -f vcs_run vcs_run_with_waves
export -f vcs_clean
export -f generate_vcs_filelist
export -f vcs_test
