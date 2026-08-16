#!/usr/bin/env bash
set -Eeuo pipefail

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd -- "${script_dir}/.." && pwd)"
design_dir="${repo_root}/hardware_test_design"
signoff_root="${design_dir}/signoff"
build_script="${script_dir}/build_cxltee_sof.sh"
revision="cxltyp2_ed"
timing_checker="${script_dir}/check_cxltee_ghash_timing.py"
structure_checker="${script_dir}/check_cxltee_secure_datapath_structure.py"

if (( $# == 0 )); then
    seeds=(1 17)
else
    seeds=("$@")
fi

mkdir -p -- "${signoff_root}"
staging_dir=""
archive_dir=""
previous_dir=""

safe_remove_transaction_dir() {
    local path=$1
    case "${path}" in
        "${signoff_root}"/.seed-*) rm -rf -- "${path}" ;;
        *)
            echo "ERROR: refusing to clean unsafe transaction path ${path}" >&2
            return 73
            ;;
    esac
}

cleanup_transaction() {
    local status=$?
    trap - EXIT
    set +e
    if [[ -n "${previous_dir}" && -e "${previous_dir}" ]]; then
        if [[ -n "${archive_dir}" && ! -e "${archive_dir}" ]]; then
            if ! mv -- "${previous_dir}" "${archive_dir}"; then
                echo "ERROR: failed to restore ${archive_dir}" >&2
                status=73
            fi
        elif [[ -n "${archive_dir}" && -e "${archive_dir}" ]]; then
            if ! safe_remove_transaction_dir "${previous_dir}"; then
                status=73
            fi
        else
            echo "ERROR: cannot restore transaction backup ${previous_dir}" >&2
            status=73
        fi
    fi
    if [[ -n "${staging_dir}" && -e "${staging_dir}" ]]; then
        safe_remove_transaction_dir "${staging_dir}"
    fi
    exit "${status}"
}
trap cleanup_transaction EXIT

required_artifacts=(
    "${revision}.syn.rpt"
    "${revision}.fit.rpt"
    "${revision}.fit.summary"
    "${revision}.sta.rpt"
    "${revision}.sta.summary"
    "${revision}.sta.unconstrained.rpt"
    "${revision}.sta.admission.rpt"
    "${revision}.sta.cxl-domain.rpt"
    "${revision}.sof"
)

validated_security_hash=""
validated_sof_hash=""
validate_archive() {
    local candidate=$1
    local expected_seed=$2
    local artifact
    local metadata="${candidate}/metadata.txt"
    local manifest="${candidate}/sha256sum.txt"
    local -a hashes=()
    local -a metadata_seeds=()
    local -a sof_records=()

    if [[ ! -d "${candidate}" ]]; then
        echo "ERROR: missing sign-off archive ${candidate}" >&2
        return 66
    fi
    for artifact in "${required_artifacts[@]}" build.log metadata.txt sha256sum.txt; do
        if [[ ! -s "${candidate}/${artifact}" ]]; then
            echo "ERROR: sign-off archive omitted ${candidate}/${artifact}" >&2
            return 66
        fi
    done
    for artifact in "${required_artifacts[@]}" build.log metadata.txt; do
        if ! grep -qE "^[0-9a-f]{64}  ${artifact//./\\.}$" "${manifest}"; then
            echo "ERROR: sign-off manifest omits ${artifact}: ${manifest}" >&2
            return 65
        fi
    done
    (cd -- "${candidate}" && sha256sum -c sha256sum.txt)

    mapfile -t metadata_seeds < <(
        sed -n 's/^CXLTEE_FITTER_SEED=\([0-9][0-9]*\)$/\1/p' "${metadata}"
    )
    if (( ${#metadata_seeds[@]} != 1 )) \
        || [[ "${metadata_seeds[0]}" != "${expected_seed}" ]]; then
        echo "ERROR: archive metadata does not identify seed ${expected_seed}" >&2
        return 65
    fi
    mapfile -t hashes < <(
        sed -n 's/^CXLTEE_SECURITY_INPUT_HASH=\([0-9a-f]\{64\}\)$/\1/p' \
            "${metadata}"
    )
    if (( ${#hashes[@]} != 1 )); then
        echo "ERROR: seed ${expected_seed} has ambiguous security-input metadata" >&2
        return 65
    fi
    mapfile -t sof_records < <(
        grep -E '^CXLTEE_SOF=.+ SIZE=[1-9][0-9]* MTIME=.+$' "${metadata}" || true
    )
    if (( ${#sof_records[@]} != 1 )); then
        echo "ERROR: seed ${expected_seed} has invalid SOF metadata" >&2
        return 65
    fi

    python3 "${structure_checker}" --report-dir "${candidate}"
    python3 "${timing_checker}" \
        --repo-root "${repo_root}" \
        --report-dir "${candidate}" \
        --build-log "${candidate}/build.log" \
        --source "${candidate}/${revision}.syn.rpt"

    validated_security_hash="${hashes[0]}"
    validated_sof_hash="$(
        sha256sum "${candidate}/${revision}.sof" | cut -d' ' -f1
    )"
}

security_input_hash=""
declare -A seen_sof_hashes=()
seed_1_validated=0
seed_17_validated=0

if (( ${#seeds[@]} == 1 )) && [[ "${seeds[0]}" == 17 ]]; then
    seed_1_archive="${signoff_root}/seed-1"
    if [[ ! -d "${seed_1_archive}" ]]; then
        echo "ERROR: seed 17 requires validated seed-1 archive" >&2
        exit 66
    fi
    echo "CXLTEE_SIGNOFF_SEED=1 REVALIDATE"
    validate_archive "${seed_1_archive}" 1
    security_input_hash="${validated_security_hash}"
    seen_sof_hashes["${validated_sof_hash}"]=1
    seed_1_validated=1
fi

for seed in "${seeds[@]}"; do
    if [[ ! "${seed}" =~ ^[0-9]+$ ]]; then
        echo "ERROR: fitter seed must be a non-negative integer: ${seed}" >&2
        exit 64
    fi

    archive_dir="${signoff_root}/seed-${seed}"
    staging_dir="$(mktemp -d "${signoff_root}/.seed-${seed}.staging.XXXXXXXX")"
    build_log="${staging_dir}/build.log"

    echo "CXLTEE_SIGNOFF_SEED=${seed} START $(date -u +%Y-%m-%dT%H:%M:%SZ)"
    CXLTEE_FITTER_SEED="${seed}" \
        CXLTEE_BUILD_LOG="${build_log}" \
        CXLTEE_SIGNOFF_STAGING_DIR="${staging_dir}" \
        "${build_script}" 2>&1 | tee "${build_log}"

    metadata="${staging_dir}/metadata.txt"
    if ! grep -E \
        '^(CXLTEE_FITTER_SEED|CXLTEE_SECURITY_INPUT_HASH|CXLTEE_SOF=)' \
        "${build_log}" > "${metadata}"; then
        echo "ERROR: seed ${seed} build emitted no sign-off metadata" >&2
        exit 65
    fi

    (
        cd -- "${staging_dir}"
        sha256sum "${required_artifacts[@]}" build.log metadata.txt > sha256sum.txt
    )
    validate_archive "${staging_dir}" "${seed}"
    seed_security_hash="${validated_security_hash}"
    sof_hash="${validated_sof_hash}"

    if [[ -z "${security_input_hash}" ]]; then
        security_input_hash="${seed_security_hash}"
    elif [[ "${seed_security_hash}" != "${security_input_hash}" ]]; then
        echo "ERROR: seed ${seed} security-input hash differs from prior seeds" >&2
        exit 65
    fi
    if [[ -n "${seen_sof_hashes[${sof_hash}]:-}" ]]; then
        echo "ERROR: seed ${seed} SOF hash is identical to seed " \
            "${seen_sof_hashes[${sof_hash}]}" >&2
        exit 65
    fi
    seen_sof_hashes["${sof_hash}"]="${seed}"

    previous_dir=""
    if [[ -e "${archive_dir}" ]]; then
        previous_dir="${signoff_root}/.seed-${seed}.previous.$$"
        if [[ -e "${previous_dir}" ]]; then
            echo "ERROR: replacement backup path already exists: ${previous_dir}" >&2
            exit 73
        fi
        mv -- "${archive_dir}" "${previous_dir}"
    fi
    if [[ "${CXLTEE_TEST_FAIL_PUBLISH_AFTER_BACKUP:-0}" == 1 ]]; then
        echo "ERROR: injected publish failure after backup" >&2
        exit 73
    fi
    mv -- "${staging_dir}" "${archive_dir}"
    staging_dir=""
    if [[ -n "${previous_dir}" ]]; then
        safe_remove_transaction_dir "${previous_dir}"
        previous_dir=""
    fi

    if [[ "${seed}" == 1 ]]; then
        seed_1_validated=1
    elif [[ "${seed}" == 17 ]]; then
        seed_17_validated=1
    fi
    archive_dir=""
    echo "CXLTEE_SIGNOFF_SEED=${seed} PASS $(date -u +%Y-%m-%dT%H:%M:%SZ)"
done

if (( seed_1_validated == 1 && seed_17_validated == 1 )); then
    echo "CXLTEE_TWO_SEED_SIGNOFF=PASS seeds=1 17"
elif (( ${#seeds[@]} == 1 )); then
    echo "CXLTEE_SINGLE_SEED_SIGNOFF=PASS seed=${seeds[0]}"
else
    echo "CXLTEE_MULTI_SEED_SIGNOFF=PASS seeds=${seeds[*]}"
fi
