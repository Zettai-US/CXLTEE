#!/usr/bin/env bash
set -uo pipefail

repo_root="${1:-/home/5iri/ia780i_type2_vortex}"
log_file="${2:-${repo_root}/hardware_test_design/quartus_cxltee_detached.log}"
status_file="${3:-${repo_root}/hardware_test_design/quartus_cxltee_detached.status}"

record_status() {
    local state=$1
    local result=${2:-}

    {
        printf 'state=%s\n' "${state}"
        printf 'pid=%s\n' "$$"
        printf 'updated_utc=%s\n' "$(date -u +%Y-%m-%dT%H:%M:%SZ)"
        if [[ -n "${result}" ]]; then
            printf 'exit_code=%s\n' "${result}"
        fi
        printf 'log=%s\n' "${log_file}"
    } > "${status_file}.tmp"
    mv -f "${status_file}.tmp" "${status_file}"
}

record_status running
cd "${repo_root}" || {
    result=$?
    record_status failed "${result}"
    exit "${result}"
}

fitter_seed="${CXLTEE_FITTER_SEED:-1}"
bash ./scripts/run_cxltee_two_seed_signoff.sh "${fitter_seed}" \
    >> "${log_file}" 2>&1
result=$?
if [[ ${result} -eq 0 ]]; then
    record_status passed "${result}"
else
    record_status failed "${result}"
fi
exit "${result}"
