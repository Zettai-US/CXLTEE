#!/usr/bin/env bash
# Transaction tests for the PF1-only VFIO binder. No real sysfs is touched.

set -euo pipefail

repo=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
binder=${repo}/scripts/bind_cxl_secured_vfio.sh
pf0=0000:15:00.0
pf1=0000:15:00.1
tests=0

fail() {
    echo "not ok - $*" >&2
    exit 1
}

new_fixture() {
    fixture=$(mktemp -d)
    sys=${fixture}/sys
    dev=${fixture}/dev
    bin=${fixture}/bin
    log=${fixture}/writes.log
    count=${fixture}/preflight.count
    mkdir -p "${sys}/bus/pci/devices" \
             "${sys}/bus/pci/drivers/cxl_type2_accel" \
             "${sys}/bus/pci/drivers/cxl_secured" \
             "${sys}/bus/pci/drivers/vfio-pci" \
             "${sys}/devices/pci0000:00/${pf0}" \
             "${sys}/devices/pci0000:00/${pf1}" \
             "${dev}" "${bin}"
    ln -s "../../../devices/pci0000:00/${pf0}" "${sys}/bus/pci/devices/${pf0}"
    ln -s "../../../devices/pci0000:00/${pf1}" "${sys}/bus/pci/devices/${pf1}"
    ln -s "../../../bus/pci/drivers/cxl_type2_accel" \
        "${sys}/devices/pci0000:00/${pf0}/driver"
    ln -s "../../../bus/pci/drivers/cxl_secured" \
        "${sys}/devices/pci0000:00/${pf1}/driver"
    printf 'old-override\n' >"${sys}/devices/pci0000:00/${pf1}/driver_override"
    : >"${sys}/bus/pci/drivers_probe"
    : >"${log}"

    cat >"${bin}/modprobe" <<'SHIM'
#!/usr/bin/env bash
[[ $1 == vfio-pci ]] || exit 88
SHIM
    cat >"${bin}/lspci" <<'SHIM'
#!/usr/bin/env bash
exit 0
SHIM
    cat >"${bin}/tee" <<'SHIM'
#!/usr/bin/env bash
set -euo pipefail
value=$(IFS= read -r line || true; printf '%s' "${line:-}")
path=${!#}
printf '%s=%s\n' "$path" "$value" >>"${TEST_WRITE_LOG}"
printf '%s\n' "$value" >"$path"
case "$path" in
    */driver/unbind)
        dev=${path%/driver/unbind}
        rm -f "${dev}/driver"
        ;;
    */bus/pci/drivers_probe)
        dev="${TEST_SYSFS_ROOT}/bus/pci/devices/${value}"
        rm -f "${dev}/driver"
        ln -s "../../../bus/pci/drivers/vfio-pci" "${dev}/driver"
        ;;
    */bus/pci/drivers/*/bind)
        driver=${path%/bind}
        dev="${TEST_SYSFS_ROOT}/bus/pci/devices/${value}"
        rm -f "${dev}/driver"
        ln -s "${driver}" "${dev}/driver"
        ;;
esac
printf '%s\n' "$value"
SHIM
    cat >"${bin}/preflight" <<'SHIM'
#!/usr/bin/env bash
set -euo pipefail
printf '%s\n' "$*" >>"${TEST_PREFLIGHT_ARGS}"
count=0
[[ -f ${TEST_PREFLIGHT_COUNT} ]] && count=$(<"${TEST_PREFLIGHT_COUNT}")
count=$((count + 1))
printf '%s\n' "$count" >"${TEST_PREFLIGHT_COUNT}"
if [[ ${TEST_PREFLIGHT_MODE} == fail-first ]]; then
    echo 'FAIL: injected initial preflight failure' >&2
    exit 1
fi
if [[ ${TEST_PREFLIGHT_MODE} == fail-second && $count -eq 2 ]]; then
    echo 'FAIL: injected post-bind preflight failure' >&2
    exit 1
fi
printf '{}\n'
SHIM
    chmod +x "${bin}"/*
    preflight_args=${fixture}/preflight.args
    : >"${preflight_args}"
}

run_binder() {
    local mode=$1
    shift
    env PATH="${bin}:$PATH" \
        CXLTEE_SYSFS_ROOT="${sys}" \
        CXLTEE_DEV_ROOT="${dev}" \
        CXLTEE_PREFLIGHT="${bin}/preflight" \
        TEST_SYSFS_ROOT="${sys}" \
        TEST_WRITE_LOG="${log}" \
        TEST_PREFLIGHT_ARGS="${preflight_args}" \
        TEST_PREFLIGHT_COUNT="${count}" \
        TEST_PREFLIGHT_MODE="${mode}" \
        bash "${binder}" "$@"
}

case_preflight_failure_has_no_mutation() {
    new_fixture
    if run_binder fail-first "${pf1}" >/dev/null 2>&1; then
        fail "initial preflight failure was accepted"
    fi
    [[ ! -s $log ]] || fail "initial preflight failure performed sysfs writes"
    rm -rf "${fixture}"
}

case_success_mutates_pf1_only() {
    new_fixture
    run_binder success "${pf1}" >/dev/null
    grep -Fq "${sys}/bus/pci/devices/${pf1}/driver_override=vfio-pci" "$log" ||
        fail "success did not set PF1 override"
    grep -Fq "${sys}/bus/pci/devices/${pf1}/driver/unbind=${pf1}" "$log" ||
        fail "success did not unbind PF1"
    if grep -Fq "${pf0}" "$log"; then
        fail "success mutated PF0"
    fi
    [[ $(basename "$(readlink "${sys}/bus/pci/devices/${pf1}/driver")") == vfio-pci ]] ||
        fail "PF1 did not finish on vfio-pci"
    [[ $(wc -l <"${preflight_args}") -eq 2 ]] || fail "preflight was not run twice"
    grep -Fq -- '--require-pf1-vfio' "$preflight_args" || fail "postflight did not require VFIO"
    rm -rf "${fixture}"
}

case_postflight_failure_rolls_back_pf1() {
    new_fixture
    if run_binder fail-second "${pf1}" >/dev/null 2>&1; then
        fail "post-bind preflight failure was accepted"
    fi
    [[ $(basename "$(readlink "${sys}/bus/pci/devices/${pf1}/driver")") == cxl_secured ]] ||
        fail "rollback did not restore PF1 driver"
    [[ $(<"${sys}/bus/pci/devices/${pf1}/driver_override") == old-override ]] ||
        fail "rollback did not restore PF1 driver_override"
    grep -Fq "${sys}/bus/pci/drivers/cxl_secured/bind=${pf1}" "$log" ||
        fail "rollback did not explicitly rebind the prior PF1 driver"
    if grep -Fq "${pf0}" "$log"; then
        fail "rollback mutated PF0"
    fi
    rm -rf "${fixture}"
}

case_default_is_pf1_only() {
    new_fixture
    run_binder success >/dev/null
    grep -Fq -- "--pf1 ${pf1}" "$preflight_args" || fail "default did not select PF1"
    if grep -Fq "${pf0}" "$log"; then
        fail "default invocation mutated PF0"
    fi
    rm -rf "${fixture}"
}

case_rejects_pf0_and_multiple_arguments() {
    new_fixture
    if run_binder success "${pf0}" >/dev/null 2>&1; then
        fail "binder accepted PF0"
    fi
    [[ ! -s $log ]] || fail "PF0 rejection performed writes"
    if run_binder success "${pf1}" "0000:16:00.1" >/dev/null 2>&1; then
        fail "binder accepted multiple BDFs"
    fi
    [[ ! -s $log ]] || fail "multiple-BDF rejection performed writes"
    rm -rf "${fixture}"
}

for case_fn in \
    case_preflight_failure_has_no_mutation \
    case_success_mutates_pf1_only \
    case_postflight_failure_rolls_back_pf1 \
    case_default_is_pf1_only \
    case_rejects_pf0_and_multiple_arguments
do
    "$case_fn"
    tests=$((tests + 1))
    echo "ok ${tests} - ${case_fn}"
done

echo "1..${tests}"
