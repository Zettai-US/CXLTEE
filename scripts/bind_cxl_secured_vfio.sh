#!/usr/bin/env bash
# Bind the IA-780I CXL-Secured endpoint functions to vfio-pci for TDX passthrough.

set -euo pipefail

usage() {
    cat <<'USAGE'
Usage: scripts/bind_cxl_secured_vfio.sh [BDF ...]

Default BDFs: 0000:3b:00.0 0000:3b:00.1

The script only binds Intel 8086:0ddb endpoint functions. It sets
driver_override=vfio-pci, unbinds any current non-vfio driver, reprobes, and
prints the final driver and IOMMU group.
USAGE
}

run_root() {
    if [[ ${EUID} -eq 0 ]]; then
        "$@"
    else
        sudo "$@"
    fi
}

if [[ ${1:-} == "-h" || ${1:-} == "--help" ]]; then
    usage
    exit 0
fi

if [[ $# -gt 0 ]]; then
    bdfs=("$@")
else
    bdfs=(0000:3b:00.0 0000:3b:00.1)
fi

run_root modprobe vfio-pci

for bdf in "${bdfs[@]}"; do
    dev="/sys/bus/pci/devices/${bdf}"
    if [[ ! -d ${dev} ]]; then
        echo "FAIL: ${bdf} does not exist under /sys/bus/pci/devices" >&2
        exit 1
    fi

    vendor=$(<"${dev}/vendor")
    device=$(<"${dev}/device")
    if [[ ${vendor} != "0x8086" || ${device} != "0x0ddb" ]]; then
        echo "FAIL: refusing to bind ${bdf}; expected 8086:0ddb, got ${vendor}:${device}" >&2
        exit 1
    fi

    echo vfio-pci | run_root tee "${dev}/driver_override" >/dev/null

    if [[ -L "${dev}/driver" ]]; then
        current=$(basename "$(readlink "${dev}/driver")")
        if [[ ${current} != "vfio-pci" ]]; then
            echo "${bdf}" | run_root tee "${dev}/driver/unbind" >/dev/null
        fi
    fi

    echo "${bdf}" | run_root tee /sys/bus/pci/drivers_probe >/dev/null

    if [[ ! -L "${dev}/driver" || $(basename "$(readlink "${dev}/driver")") != "vfio-pci" ]]; then
        echo "FAIL: ${bdf} did not bind to vfio-pci" >&2
        exit 1
    fi

    group=$(basename "$(readlink "${dev}/iommu_group")")
    echo "OK: ${bdf} bound to vfio-pci, iommu_group=${group}"
done

if command -v lspci >/dev/null 2>&1; then
    for bdf in "${bdfs[@]}"; do
        lspci -nnk -s "${bdf#0000:}"
    done
fi
