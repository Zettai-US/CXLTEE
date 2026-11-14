#!/usr/bin/env bash
# Transactionally bind only the IA-780I security function (PF1) to vfio-pci.

set -euo pipefail

script_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
sysfs_root=${CXLTEE_SYSFS_ROOT:-/sys}
dev_root=${CXLTEE_DEV_ROOT:-/dev}
expected_bytes=${CXLTEE_EXPECTED_BYTES:-0x800000000}
default_pf1=${CXLTEE_DEFAULT_PF1:-0000:15:00.1}
preflight_override=${CXLTEE_PREFLIGHT:-}

usage() {
    cat <<USAGE
Usage: scripts/bind_cxl_secured_vfio.sh [PF1_BDF]

Default PF1: ${default_pf1}

PF0 (.0) must remain bound to cxl_type2_accel with one committed devdax
range. This transaction binds only sibling PF1 (.1) to vfio-pci, verifies
the split before and after the mutation, and restores PF1 on any failure.

vfio-pci must be loaded with disable_idle_d3=1: this card's PF1 rejects
idle D3hot transitions. If already loaded without this option, stop its
users and reload it during a maintenance window. This script never unloads
modules or changes another device's driver. The option applies to all VFIO
PCI devices and must be set when loading the module, not through sysfs.
USAGE
}

die() {
    echo "FAIL: $*" >&2
    return 1
}

run_root() {
    if [[ ${EUID} -eq 0 ]]; then
        "$@"
    else
        sudo "$@"
    fi
}

write_sysfs() {
    local value=$1
    local path=$2
    printf '%s\n' "$value" | run_root tee "$path" >/dev/null
}

driver_name() {
    local dev=$1
    if [[ -L ${dev}/driver ]]; then
        basename "$(readlink "${dev}/driver")"
    fi
}

run_preflight() {
    local require_vfio=${1:-0}
    local command
    local -a args
    args=(
        --pf1 "$pf1"
        --expected-bytes "$expected_bytes"
        --sysfs-root "$sysfs_root"
        --dev-root "$dev_root"
    )
    if [[ $require_vfio == 1 ]]; then
        args+=(--require-pf1-vfio)
    fi
    if [[ -n $preflight_override ]]; then
        command=$preflight_override
        "$command" "${args[@]}"
    else
        python3 "${script_dir}/check_cxl_pf_split_state.py" "${args[@]}"
    fi
}

transaction_started=0
prior_driver=
prior_override=

rollback_pf1() {
    local current
    echo "ROLLBACK: restoring PF1 ${pf1}" >&2
    current=$(driver_name "$pf1_dev")
    if [[ -n $current && $current != "$prior_driver" ]]; then
        write_sysfs "$pf1" "${pf1_dev}/driver/unbind" || true
    fi
    write_sysfs "$prior_override" "${pf1_dev}/driver_override" || true
    current=$(driver_name "$pf1_dev")
    if [[ -n $prior_driver && $current != "$prior_driver" ]]; then
        write_sysfs "$pf1" "${sysfs_root}/bus/pci/drivers/${prior_driver}/bind" || true
    fi
}

on_exit() {
    local rc=$?
    trap - EXIT ERR
    if [[ $rc -ne 0 && $transaction_started -eq 1 ]]; then
        rollback_pf1
    fi
    exit "$rc"
}
trap on_exit EXIT

if [[ ${1:-} == "-h" || ${1:-} == "--help" ]]; then
    usage
    transaction_started=0
    exit 0
fi
if [[ $# -gt 1 ]]; then
    die "accepts zero or one PF1 BDF, got $# arguments"
    exit 2
fi

pf1=${1:-$default_pf1}
if [[ ! $pf1 =~ ^[[:xdigit:]]{4}:[[:xdigit:]]{2}:[[:xdigit:]]{2}\.1$ ]]; then
    die "PF1 BDF must end in function .1 (dddd:bb:ss.1), got ${pf1}"
    exit 2
fi
pf1=${pf1,,}
pf1_dev=${sysfs_root}/bus/pci/devices/${pf1}

# The first proof is deliberately before modprobe or any sysfs write.
initial_state=$(run_preflight 0)
[[ -d $pf1_dev ]] || die "PF1 does not exist: ${pf1_dev}"
# Linux copies this parameter into vfio_pci_core at module initialization.
# A sysfs parameter write after loading does not establish the required policy.
idle_d3_param=${sysfs_root}/module/vfio_pci/parameters/disable_idle_d3
if [[ -d ${sysfs_root}/module/vfio_pci ]]; then
    [[ -r $idle_d3_param && $(<"$idle_d3_param") == Y ]] ||
        die "reload idle vfio-pci with disable_idle_d3=1 before binding PF1; no device changed"
fi
prior_driver=$(driver_name "$pf1_dev")
[[ -r ${pf1_dev}/driver_override ]] || die "PF1 driver_override is unreadable"
prior_override=$(<"${pf1_dev}/driver_override")
if [[ $prior_override == "(null)" ]]; then
    prior_override=
fi
transaction_started=1

run_root modprobe vfio-pci disable_idle_d3=1
[[ -r $idle_d3_param && $(<"$idle_d3_param") == Y ]] ||
    die "vfio-pci did not load with the required idle power policy"
write_sysfs vfio-pci "${pf1_dev}/driver_override"
current_driver=$(driver_name "$pf1_dev")
if [[ -n $current_driver && $current_driver != vfio-pci ]]; then
    write_sysfs "$pf1" "${pf1_dev}/driver/unbind"
fi
write_sysfs "$pf1" "${sysfs_root}/bus/pci/drivers_probe"

current_driver=$(driver_name "$pf1_dev")
[[ $current_driver == vfio-pci ]] || die "PF1 ${pf1} did not bind to vfio-pci"
final_state=$(run_preflight 1)

transaction_started=0
trap - EXIT
printf '%s\n' "$final_state"
echo "OK: PF0 remains host-owned; PF1 ${pf1} is bound to vfio-pci"
if command -v lspci >/dev/null 2>&1; then
    lspci -nnk -s "${pf1#0000:}"
fi
