#!/bin/bash
#===============================================================================
# common_functions.sh - Shared utility functions for all scripts
#===============================================================================
# Source this file in other scripts:
#   SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
#   source "${SCRIPT_DIR}/lib/common_functions.sh"
#===============================================================================

# Prevent multiple sourcing
[[ -n "${_COMMON_FUNCTIONS_LOADED:-}" ]] && return
_COMMON_FUNCTIONS_LOADED=1

#-------------------------------------------------------------------------------
# Color Definitions
#-------------------------------------------------------------------------------
export RED='\033[0;31m'
export GREEN='\033[0;32m'
export YELLOW='\033[1;33m'
export BLUE='\033[0;34m'
export CYAN='\033[0;36m'
export BOLD='\033[1m'
export NC='\033[0m'  # No Color

#-------------------------------------------------------------------------------
# Logging Functions
#-------------------------------------------------------------------------------
log_info()    { echo -e "${BLUE}[INFO]${NC} $1"; }
log_success() { echo -e "${GREEN}[OK]${NC} $1"; }
log_warn()    { echo -e "${YELLOW}[WARN]${NC} $1"; }
log_error()   { echo -e "${RED}[ERROR]${NC} $1"; }
log_step()    { echo -e "${CYAN}[STEP]${NC} $1"; }
log_debug()   { [[ -n "${DEBUG:-}" ]] && echo -e "${BOLD}[DEBUG]${NC} $1"; }

#-------------------------------------------------------------------------------
# Banner/Header Functions
#-------------------------------------------------------------------------------
print_banner() {
    local title="$1"
    local width=${2:-60}
    local line=$(printf '=%.0s' $(seq 1 $width))
    echo ""
    echo -e "${BOLD}${line}${NC}"
    echo -e "${BOLD} ${title}${NC}"
    echo -e "${BOLD}${line}${NC}"
    echo ""
}

print_section() {
    local title="$1"
    echo ""
    echo -e "${CYAN}--- ${title} ---${NC}"
}

#-------------------------------------------------------------------------------
# Path Resolution
#-------------------------------------------------------------------------------
# Get the repository root (assumes scripts are in $REPO_ROOT/scripts/)
get_repo_root() {
    local script_dir="$(cd "$(dirname "${BASH_SOURCE[1]}")" && pwd)"
    # Handle both scripts/ and scripts/lib/ locations
    if [[ "$(basename "$script_dir")" == "lib" ]]; then
        echo "$(dirname "$(dirname "$script_dir")")"
    else
        echo "$(dirname "$script_dir")"
    fi
}

# Resolve path relative to repo root
resolve_path() {
    local relative_path="$1"
    local repo_root="${2:-$(get_repo_root)}"
    echo "${repo_root}/${relative_path}"
}

#-------------------------------------------------------------------------------
# Command/Tool Availability Checks
#-------------------------------------------------------------------------------
check_command() {
    local cmd="$1"
    local install_hint="${2:-}"

    if ! command -v "$cmd" &> /dev/null; then
        log_error "Required command '$cmd' not found"
        [[ -n "$install_hint" ]] && log_info "Install hint: $install_hint"
        return 1
    fi
    return 0
}

check_commands() {
    local missing=0
    for cmd in "$@"; do
        if ! check_command "$cmd"; then
            ((missing++))
        fi
    done
    return $missing
}

check_java() {
    if ! check_command "java"; then
        log_error "Java is required but not installed"
        log_info "Install: sudo apt install openjdk-11-jdk"
        return 1
    fi

    local java_version=$(java -version 2>&1 | head -1 | cut -d'"' -f2 | cut -d'.' -f1)
    if [[ "$java_version" -lt 11 ]]; then
        log_error "Java 11+ required, found version $java_version"
        return 1
    fi

    log_success "Java $java_version found"
    return 0
}

#-------------------------------------------------------------------------------
# File/Directory Operations
#-------------------------------------------------------------------------------
check_file_exists() {
    local file="$1"
    local description="${2:-File}"

    if [[ ! -f "$file" ]]; then
        log_error "$description not found: $file"
        return 1
    fi
    return 0
}

check_dir_exists() {
    local dir="$1"
    local description="${2:-Directory}"

    if [[ ! -d "$dir" ]]; then
        log_error "$description not found: $dir"
        return 1
    fi
    return 0
}

ensure_dir() {
    local dir="$1"
    if [[ ! -d "$dir" ]]; then
        mkdir -p "$dir" || { log_error "Failed to create directory: $dir"; return 1; }
    fi
    return 0
}

backup_file() {
    local file="$1"
    local backup_suffix="${2:-.backup.$(date +%Y%m%d_%H%M%S)}"

    if [[ -f "$file" ]]; then
        cp "$file" "${file}${backup_suffix}"
        log_info "Backed up: $file -> ${file}${backup_suffix}"
    fi
}

#-------------------------------------------------------------------------------
# Verification Helpers
#-------------------------------------------------------------------------------
verify_files_exist() {
    local base_dir="$1"
    shift
    local files=("$@")
    local missing=0

    for file in "${files[@]}"; do
        if [[ ! -f "${base_dir}/${file}" ]]; then
            log_error "Missing: ${file}"
            ((missing++))
        else
            log_success "Found: ${file}"
        fi
    done

    return $missing
}

#-------------------------------------------------------------------------------
# Error Handling
#-------------------------------------------------------------------------------
die() {
    log_error "$1"
    exit "${2:-1}"
}

# Run command and exit on failure
run_or_die() {
    "$@" || die "Command failed: $*"
}

#-------------------------------------------------------------------------------
# User Interaction
#-------------------------------------------------------------------------------
confirm() {
    local prompt="${1:-Continue?}"
    local default="${2:-n}"

    if [[ "$default" == "y" ]]; then
        read -p "$prompt [Y/n] " response
        [[ -z "$response" || "$response" =~ ^[Yy] ]]
    else
        read -p "$prompt [y/N] " response
        [[ "$response" =~ ^[Yy] ]]
    fi
}

#-------------------------------------------------------------------------------
# Timing Helpers
#-------------------------------------------------------------------------------
timer_start() {
    _TIMER_START=$(date +%s)
}

timer_elapsed() {
    local end=$(date +%s)
    local elapsed=$((end - ${_TIMER_START:-$end}))
    printf "%02d:%02d:%02d" $((elapsed/3600)) $((elapsed%3600/60)) $((elapsed%60))
}

#-------------------------------------------------------------------------------
# Export all functions for subshells
#-------------------------------------------------------------------------------
export -f log_info log_success log_warn log_error log_step log_debug
export -f print_banner print_section
export -f get_repo_root resolve_path
export -f check_command check_commands check_java
export -f check_file_exists check_dir_exists ensure_dir backup_file
export -f verify_files_exist
export -f die run_or_die confirm
export -f timer_start timer_elapsed
