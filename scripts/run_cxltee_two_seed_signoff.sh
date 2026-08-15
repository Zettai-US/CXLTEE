#!/usr/bin/env bash
set -Eeuo pipefail

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd -- "${script_dir}/.." && pwd)"
design_dir="${repo_root}/hardware_test_design"
output_dir="${design_dir}/output_files"
signoff_root="${design_dir}/signoff"
build_script="${script_dir}/build_cxltee_sof.sh"
revision="cxltyp2_ed"

if (( $# == 0 )); then
    seeds=(1 17)
else
    seeds=("$@")
fi

for seed in "${seeds[@]}"; do
    if [[ ! "${seed}" =~ ^[0-9]+$ ]]; then
        echo "ERROR: fitter seed must be a non-negative integer: ${seed}" >&2
        exit 64
    fi

    archive_dir="${signoff_root}/seed-${seed}"
    build_log="${archive_dir}/build.log"
    mkdir -p -- "${archive_dir}"

    echo "CXLTEE_SIGNOFF_SEED=${seed} START $(date -u +%Y-%m-%dT%H:%M:%SZ)"
    CXLTEE_FITTER_SEED="${seed}" CXLTEE_BUILD_LOG="${build_log}" \
        "${build_script}" 2>&1 | tee "${build_log}"

    required_artifacts=(
        "${revision}.fit.rpt"
        "${revision}.fit.summary"
        "${revision}.sta.rpt"
        "${revision}.sta.summary"
        "${revision}.sof"
    )
    for artifact in "${required_artifacts[@]}"; do
        source_path="${output_dir}/${artifact}"
        if [[ ! -s "${source_path}" ]]; then
            echo "ERROR: passing seed ${seed} omitted ${source_path}" >&2
            exit 66
        fi
        cp -- "${source_path}" "${archive_dir}/${artifact}"
    done

    metadata="${archive_dir}/metadata.txt"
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

    (
        cd -- "${archive_dir}"
        sha256sum "${required_artifacts[@]}" build.log metadata.txt > sha256sum.txt
    )
    echo "CXLTEE_SIGNOFF_SEED=${seed} PASS $(date -u +%Y-%m-%dT%H:%M:%SZ)"
done

echo "CXLTEE_TWO_SEED_SIGNOFF=PASS seeds=${seeds[*]}"
