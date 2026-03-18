#!/bin/bash
#===============================================================================
# quartus_functions.sh - Quartus FPGA build utility functions
#===============================================================================
# Source this file after common_functions.sh:
#   source "${SCRIPT_DIR}/lib/common_functions.sh"
#   source "${SCRIPT_DIR}/lib/quartus_functions.sh"
#===============================================================================

# Prevent multiple sourcing
[[ -n "${_QUARTUS_FUNCTIONS_LOADED:-}" ]] && return
_QUARTUS_FUNCTIONS_LOADED=1

#-------------------------------------------------------------------------------
# Quartus Environment Setup
#-------------------------------------------------------------------------------
# Default Quartus installation paths (can be overridden)
QUARTUS_VERSIONS=(
    "/opt/altera_pro/25.1/quartus"
    "/opt/intelFPGA_pro/24.2/quartus"
    "/opt/intelFPGA_pro/24.1/quartus"
    "/opt/intelFPGA_pro/23.4/quartus"
)

setup_quartus_env() {
    # Use QUARTUS_ROOTDIR if already set
    if [[ -n "${QUARTUS_ROOTDIR:-}" ]] && [[ -d "$QUARTUS_ROOTDIR" ]]; then
        export PATH="$QUARTUS_ROOTDIR/bin:$PATH"
        log_success "Using Quartus: $QUARTUS_ROOTDIR"
        return 0
    fi

    # Auto-detect Quartus installation
    for qpath in "${QUARTUS_VERSIONS[@]}"; do
        if [[ -d "$qpath" ]]; then
            export QUARTUS_ROOTDIR="$qpath"
            export PATH="$QUARTUS_ROOTDIR/bin:$PATH"
            log_success "Found Quartus: $QUARTUS_ROOTDIR"
            return 0
        fi
    done

    log_error "Quartus not found. Set QUARTUS_ROOTDIR environment variable."
    return 1
}

check_quartus() {
    if ! command -v quartus_sh &> /dev/null; then
        log_error "quartus_sh not found in PATH"
        log_info "Run: source lib/quartus_functions.sh && setup_quartus_env"
        return 1
    fi

    local version=$(quartus_sh --version 2>&1 | grep "Version" | head -1)
    log_success "Quartus: $version"
    return 0
}

#-------------------------------------------------------------------------------
# Quartus Progress Monitoring
#-------------------------------------------------------------------------------
quartus_step_status_pattern() {
    local step="$1"

    case "$step" in
        syn|synthesis)
            echo 'Initializing Synthesis|Analyzing source files|Quartus Prime Synthesis was|Error'
            ;;
        fit|fitter)
            echo 'Fitter .*beginning|Fitter .*ending|Router .*|Hyper-Retimer|Quartus Prime Fitter was|Error'
            ;;
        asm|assembler)
            echo 'Running Quartus Prime Assembler|Loading final database|Quartus Prime Assembler was|Error|Critical Warning'
            ;;
        sta|timing)
            echo 'Running Quartus Prime Timing Analyzer|Report Timing|Design Assistant Results|Quartus Prime Timing Analyzer was|Error'
            ;;
        *)
            echo 'successful|unsuccessful|Error|Warning'
            ;;
    esac
}

quartus_step_progress_hint() {
    local step="$1"
    local project="$2"
    local log_file="$3"
    local pattern
    pattern="$(quartus_step_status_pattern "$step")"

    local candidates=(
        "$log_file"
        "output_files/${project}.${step}.rpt"
        "output_files/${project}.flow.rpt"
    )

    local file
    for file in "${candidates[@]}"; do
        if [[ -f "$file" ]]; then
            local hint
            hint=$(grep -E "$pattern" "$file" 2>/dev/null | tail -1)
            if [[ -n "$hint" ]]; then
                echo "$hint"
                return 0
            fi
        fi
    done

    return 1
}

monitor_quartus_step() {
    local pid="$1"
    local step="$2"
    local project="$3"
    local step_desc="$4"
    local log_file="$5"
    local interval="${QUARTUS_HEARTBEAT_SECONDS:-60}"

    if ! [[ "$interval" =~ ^[0-9]+$ ]] || [[ "$interval" -le 0 ]]; then
        return 0
    fi

    while kill -0 "$pid" 2>/dev/null; do
        local slept=0
        while [[ "$slept" -lt "$interval" ]]; do
            sleep 1
            if ! kill -0 "$pid" 2>/dev/null; then
                return 0
            fi
            slept=$((slept + 1))
        done

        local etime=""
        local cpu=""
        local mem=""
        read -r etime cpu mem < <(ps -p "$pid" -o etime=,%cpu=,%mem= 2>/dev/null | awk '{$1=$1; print}')

        local log_age=""
        if [[ -f "$log_file" ]]; then
            local mtime=""
            mtime=$(stat -c %Y "$log_file" 2>/dev/null || true)
            if [[ -n "$mtime" ]]; then
                log_age="$(( $(date +%s) - mtime ))s since log update"
            fi
        fi

        local hint=""
        hint=$(quartus_step_progress_hint "$step" "$project" "$log_file" || true)

        local msg="${step_desc} still running"
        if [[ -n "$etime" ]]; then
            msg="${msg} (elapsed ${etime}"
            [[ -n "$cpu" ]] && msg="${msg}, cpu ${cpu}%"
            [[ -n "$mem" ]] && msg="${msg}, mem ${mem}%"
            msg="${msg})"
        fi
        [[ -n "$log_age" ]] && msg="${msg}; ${log_age}"
        [[ -n "$hint" ]] && msg="${msg}; last status: ${hint}"

        log_info "$msg"
    done
}

#-------------------------------------------------------------------------------
# QSF File Generation
#-------------------------------------------------------------------------------
# Generate a Quartus Settings File
# Usage: generate_qsf project_name device top_module output_file source_files...
generate_qsf() {
    local project="$1"
    local device="$2"
    local top_module="$3"
    local output_file="$4"
    shift 4
    local source_files=("$@")

    cat > "$output_file" << EOF
#===============================================================================
# Quartus Project Settings: ${project}
# Generated: $(date)
#===============================================================================

# Project settings
set_global_assignment -name FAMILY "Agilex"
set_global_assignment -name DEVICE ${device}
set_global_assignment -name TOP_LEVEL_ENTITY ${top_module}
set_global_assignment -name PROJECT_OUTPUT_DIRECTORY output_files
set_global_assignment -name MIN_CORE_JUNCTION_TEMP "-40"
set_global_assignment -name MAX_CORE_JUNCTION_TEMP 100

# Synthesis settings
set_global_assignment -name OPTIMIZATION_MODE "AGGRESSIVE PERFORMANCE"
set_global_assignment -name ALLOW_REGISTER_RETIMING ON
set_global_assignment -name ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM
set_global_assignment -name PHYSICAL_SYNTHESIS_EFFORT EXTRA

# Source files
EOF

    for src in "${source_files[@]}"; do
        local ext="${src##*.}"
        case "$ext" in
            sv)  echo "set_global_assignment -name SYSTEMVERILOG_FILE $src" >> "$output_file" ;;
            v)   echo "set_global_assignment -name VERILOG_FILE $src" >> "$output_file" ;;
            vhd) echo "set_global_assignment -name VHDL_FILE $src" >> "$output_file" ;;
            sdc) echo "set_global_assignment -name SDC_FILE $src" >> "$output_file" ;;
            qip) echo "set_global_assignment -name QIP_FILE $src" >> "$output_file" ;;
            *)   log_warn "Unknown file type: $src" ;;
        esac
    done

    log_success "Generated QSF: $output_file"
}

# Append source files to existing QSF
append_to_qsf() {
    local qsf_file="$1"
    local section_name="$2"
    shift 2
    local source_files=("$@")

    backup_file "$qsf_file"

    echo "" >> "$qsf_file"
    echo "# ${section_name} - Added $(date)" >> "$qsf_file"

    for src in "${source_files[@]}"; do
        local ext="${src##*.}"
        case "$ext" in
            sv)  echo "set_global_assignment -name SYSTEMVERILOG_FILE $src" >> "$qsf_file" ;;
            v)   echo "set_global_assignment -name VERILOG_FILE $src" >> "$qsf_file" ;;
            *)   log_warn "Unknown file type: $src" ;;
        esac
    done

    log_success "Appended ${#source_files[@]} files to $qsf_file"
}

#-------------------------------------------------------------------------------
# SDC (Timing Constraints) Generation
#-------------------------------------------------------------------------------
# Generate basic SDC timing constraints
# Usage: generate_sdc output_file sys_clk_mhz cxl_clk_mhz
generate_sdc() {
    local output_file="$1"
    local sys_clk_mhz="${2:-100}"
    local cxl_clk_mhz="${3:-250}"

    local sys_period=$(echo "scale=2; 1000 / $sys_clk_mhz" | bc)
    local cxl_period=$(echo "scale=2; 1000 / $cxl_clk_mhz" | bc)

    cat > "$output_file" << EOF
#===============================================================================
# Timing Constraints
# Generated: $(date)
#===============================================================================

# System Clock - ${sys_clk_mhz}MHz
create_clock -name sys_clk -period ${sys_period} [get_ports sys_clk]

# CXL Clock - ${cxl_clk_mhz}MHz
create_clock -name cxl_clk -period ${cxl_period} [get_ports cxl_clk]

# Clock groups (async crossing)
set_clock_groups -asynchronous \\
    -group [get_clocks sys_clk] \\
    -group [get_clocks cxl_clk]

# I/O delays
set_input_delay -clock cxl_clk -max 1.0 [get_ports m_axi_*]
set_output_delay -clock cxl_clk -max 1.0 [get_ports m_axi_*]

# False paths for reset
set_false_path -from [get_ports *rst*]
set_false_path -from [get_ports *reset*]
EOF

    log_success "Generated SDC: $output_file (sys=${sys_clk_mhz}MHz, cxl=${cxl_clk_mhz}MHz)"
}

#-------------------------------------------------------------------------------
# Quartus Compilation Steps
#-------------------------------------------------------------------------------
# Run a single Quartus step with logging
# Usage: run_quartus_step step_name project_name [extra_args...]
run_quartus_step() {
    local step="$1"
    local project="$2"
    shift 2
    local extra_args=("$@")

    local step_cmd=""
    local step_desc=""

    case "$step" in
        syn|synthesis)
            step_cmd="quartus_syn"
            step_desc="Analysis & Synthesis"
            ;;
        fit|fitter)
            step_cmd="quartus_fit"
            step_desc="Fitter"
            ;;
        asm|assembler)
            step_cmd="quartus_asm"
            step_desc="Assembler"
            ;;
        sta|timing)
            step_cmd="quartus_sta"
            step_desc="Timing Analysis"
            ;;
        *)
            log_error "Unknown Quartus step: $step"
            return 1
            ;;
    esac

    log_step "$step_desc..."

    local log_file="output_files/${project}.${step}.log"
    ensure_dir "output_files"

    # Build command args (no --write_settings_files=off; DDM needs settings)
    local cmd_args=()
    if [[ "$step" == "sta" || "$step" == "timing" ]]; then
        cmd_args=("$project" -c "$project" --mode=finalize)
    else
        cmd_args=("$project" -c "$project")
    fi

    # Run command, logging to file. Use process substitution instead of pipe
    # to avoid broken-pipe kills when the session drops (set -e + tee issue).
    local had_errexit=0
    [[ $- == *e* ]] && had_errexit=1
    set +e

    $step_cmd "${cmd_args[@]}" "${extra_args[@]}" > >(tee "$log_file") 2>&1 &
    local step_pid=$!

    monitor_quartus_step "$step_pid" "$step" "$project" "$step_desc" "$log_file"

    wait "$step_pid"
    local rc=$?

    [[ $had_errexit -eq 1 ]] && set -e

    if [[ $rc -eq 0 ]]; then
        log_success "$step_desc complete"
        return 0
    else
        log_error "$step_desc failed (exit $rc) - see $log_file"
        return 1
    fi
}

# Run full Quartus compilation flow
# Usage: run_quartus_flow project_name [skip_sta]
run_quartus_flow() {
    local project="$1"
    local skip_sta="${2:-false}"

    timer_start

    log_info "Starting Quartus compilation flow for: $project"

    # Clean stale databases before compilation (preserve qdb for IP reuse)
    log_info "Cleaning stale databases..."
    rm -rf db incremental_db tmp-clearbox

    # Step 1: Synthesis
    run_quartus_step syn "$project" || return 1

    # Step 2: Fitter (Hyper-Retimer Fast Forward handled by FLOW_ENABLE_HYPER_RETIMER_FAST_FORWARD in constraints TCL)
    run_quartus_step fit "$project" || return 1

    # Step 3: Timing Analysis (before assembler, matching Quartus flow)
    if [[ "$skip_sta" != "true" ]]; then
        run_quartus_step sta "$project" || log_warn "Timing analysis had issues"
    fi

    # Step 4: Assembler (generates SOF)
    run_quartus_step asm "$project" || return 1

    # Check for output file
    local sof_file="output_files/${project}.sof"
    if [[ -f "$sof_file" ]]; then
        log_success "Build complete! SOF file: $sof_file"
        ls -lh "$sof_file"
    else
        log_error "SOF file not generated"
        return 1
    fi

    log_info "Total build time: $(timer_elapsed)"
    return 0
}

#-------------------------------------------------------------------------------
# Quartus Project Utilities
#-------------------------------------------------------------------------------
# Check if project file exists
check_project() {
    local project="$1"
    local project_dir="${2:-.}"

    if [[ ! -f "${project_dir}/${project}.qpf" ]]; then
        log_error "Project file not found: ${project_dir}/${project}.qpf"
        return 1
    fi

    if [[ ! -f "${project_dir}/${project}.qsf" ]]; then
        log_error "Settings file not found: ${project_dir}/${project}.qsf"
        return 1
    fi

    log_success "Project found: $project"
    return 0
}

# Get device from QSF file
get_project_device() {
    local qsf_file="$1"
    grep "^set_global_assignment -name DEVICE " "$qsf_file" | awk '{print $NF}'
}

# Clean Quartus build artifacts
clean_quartus() {
    local project_dir="${1:-.}"

    log_info "Cleaning Quartus artifacts in: $project_dir"

    cd "$project_dir" || return 1

    rm -rf db incremental_db output_files simulation tmp-clearbox
    rm -f *.qws *.rpt *.summary *.smsg *.pin *.jdi
    rm -f *.done *.qarlog *.qmsg

    log_success "Clean complete"
}

#-------------------------------------------------------------------------------
# FPGA Programming
#-------------------------------------------------------------------------------
program_fpga() {
    local sof_file="$1"

    if [[ ! -f "$sof_file" ]]; then
        log_error "SOF file not found: $sof_file"
        return 1
    fi

    log_info "Detecting JTAG cables..."
    quartus_pgm -l

    if confirm "Proceed with programming?"; then
        log_info "Programming $sof_file..."
        if quartus_pgm -m jtag -o "p;$sof_file"; then
            log_success "Programming complete!"
            log_info "Wait 5-10 seconds for link training..."
            return 0
        else
            log_error "Programming failed"
            return 1
        fi
    else
        log_info "Programming cancelled"
        return 0
    fi
}

#-------------------------------------------------------------------------------
# Export functions
#-------------------------------------------------------------------------------
export -f setup_quartus_env check_quartus
export -f generate_qsf append_to_qsf generate_sdc
export -f run_quartus_step run_quartus_flow
export -f check_project get_project_device clean_quartus
export -f program_fpga
