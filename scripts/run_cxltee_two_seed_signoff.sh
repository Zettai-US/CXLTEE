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
cleanup_staging() {
    if [[ -n "${staging_dir}" && -d "${staging_dir}" ]]; then
        case "${staging_dir}" in
            "${signoff_root}"/.seed-*) rm -rf -- "${staging_dir}" ;;
            *) echo "ERROR: refusing to clean unsafe staging path ${staging_dir}" >&2 ;;
        esac
    fi
}
trap cleanup_staging EXIT

security_input_hash=""
declare -A seen_sof_hashes=()
required_artifacts=(
    "${revision}.syn.rpt"
    "${revision}.fit.rpt"
    "${revision}.fit.summary"
    "${revision}.sta.rpt"
    "${revision}.sta.summary"
    "${revision}.sta.unconstrained.rpt"
    "${revision}.sof"
)

for seed in "${seeds[@]}"; do
    if [[ ! "${seed}" =~ ^[0-9]+$ ]]; then
        echo "ERROR: fitter seed must be a non-negative integer: ${seed}" >&2
        exit 64
    fi

    archive_dir="${signoff_root}/seed-${seed}"
    staging_dir="$(mktemp -d "${signoff_root}/.seed-${seed}.XXXXXXXX")"
    build_log="${staging_dir}/build.log"

    echo "CXLTEE_SIGNOFF_SEED=${seed} START $(date -u +%Y-%m-%dT%H:%M:%SZ)"
    CXLTEE_FITTER_SEED="${seed}" \
        CXLTEE_BUILD_LOG="${build_log}" \
        CXLTEE_SIGNOFF_STAGING_DIR="${staging_dir}" \
        "${build_script}" 2>&1 | tee "${build_log}"

    for artifact in "${required_artifacts[@]}"; do
        staged_path="${staging_dir}/${artifact}"
        if [[ ! -s "${staged_path}" ]]; then
            echo "ERROR: passing seed ${seed} omitted ${staged_path}" >&2
            exit 66
        fi
    done

    metadata="${staging_dir}/metadata.txt"
    if ! grep -E \
        '^(CXLTEE_FITTER_SEED|CXLTEE_SECURITY_INPUT_HASH|CXLTEE_SOF=)' \
        "${build_log}" > "${metadata}"; then
        echo "ERROR: seed ${seed} build emitted no sign-off metadata" >&2
        exit 65
    fi
    if ! grep -q "^CXLTEE_FITTER_SEED=${seed}$" "${metadata}"; then
        echo "ERROR: seed ${seed} metadata does not identify the requested seed" >&2
        exit 65
    fi
    if ! grep -q '^CXLTEE_SECURITY_INPUT_HASH=[0-9a-f]\{64\}$' "${metadata}"; then
        echo "ERROR: seed ${seed} metadata lacks a valid security-input hash" >&2
        exit 65
    fi

    mapfile -t seed_security_hashes < <(
        sed -n 's/^CXLTEE_SECURITY_INPUT_HASH=\([0-9a-f]\{64\}\)$/\1/p' \
            "${metadata}"
    )
    if (( ${#seed_security_hashes[@]} != 1 )); then
        echo "ERROR: seed ${seed} emitted ambiguous security-input metadata" >&2
        exit 65
    fi
    seed_security_hash="${seed_security_hashes[0]}"
    if [[ -z "${security_input_hash}" ]]; then
        security_input_hash="${seed_security_hash}"
    elif [[ "${seed_security_hash}" != "${security_input_hash}" ]]; then
        echo "ERROR: seed ${seed} security-input hash differs from prior seeds" >&2
        exit 65
    fi

    python3 "${structure_checker}" --report-dir "${staging_dir}"
    python3 "${timing_checker}" \
        --repo-root "${repo_root}" \
        --report-dir "${staging_dir}" \
        --build-log "${build_log}" \
        --source "${staging_dir}/${revision}.syn.rpt"

    sof_hash="$(sha256sum "${staging_dir}/${revision}.sof" | cut -d' ' -f1)"
    if [[ -n "${seen_sof_hashes[${sof_hash}]:-}" ]]; then
        echo "ERROR: seed ${seed} SOF hash is identical to seed " \
            "${seen_sof_hashes[${sof_hash}]}" >&2
        exit 65
    fi
    seen_sof_hashes["${sof_hash}"]="${seed}"

    (
        cd -- "${staging_dir}"
        sha256sum "${required_artifacts[@]}" build.log metadata.txt > sha256sum.txt
        sha256sum -c sha256sum.txt
    )

    previous_dir=""
    if [[ -e "${archive_dir}" ]]; then
        previous_dir="${signoff_root}/.seed-${seed}.previous.$$"
        if [[ -e "${previous_dir}" ]]; then
            echo "ERROR: replacement backup path already exists: ${previous_dir}" >&2
            exit 73
        fi
        mv -- "${archive_dir}" "${previous_dir}"
    fi
    if ! mv -- "${staging_dir}" "${archive_dir}"; then
        if [[ -n "${previous_dir}" ]]; then
            mv -- "${previous_dir}" "${archive_dir}"
        fi
        exit 73
    fi
    staging_dir=""
    if [[ -n "${previous_dir}" ]]; then
        rm -rf -- "${previous_dir}"
    fi
    echo "CXLTEE_SIGNOFF_SEED=${seed} PASS $(date -u +%Y-%m-%dT%H:%M:%SZ)"
done

echo "CXLTEE_TWO_SEED_SIGNOFF=PASS seeds=${seeds[*]}"
