#!/usr/bin/env bash
set -Eeuo pipefail

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd -- "${script_dir}/.." && pwd)"
design_dir="${repo_root}/hardware_test_design"
project="cxltyp2_ed"
revision="cxltyp2_ed"
quartus_bin_dir="${QUARTUS_BIN_DIR:-/opt/altera_pro/25.1/quartus/bin}"
lock_file="${TMPDIR:-/tmp}/cxltee-${project}.lock"
qsf="${design_dir}/${revision}.qsf"
sof="${design_dir}/output_files/${revision}.sof"
sta_report="${design_dir}/output_files/${revision}.sta.rpt"
fitter_seed="${CXLTEE_FITTER_SEED:-1}"
resume_from_synth="${CXLTEE_RESUME_FROM_SYNTH:-0}"
resume_from_plan="${CXLTEE_RESUME_FROM_FITTER_PLAN:-0}"
signoff_staging_dir="${CXLTEE_SIGNOFF_STAGING_DIR:?CXLTEE_SIGNOFF_STAGING_DIR is required}"

for resume_value in "${resume_from_synth}" "${resume_from_plan}"; do
    if [[ "${resume_value}" != 0 && "${resume_value}" != 1 ]]; then
        echo "ERROR: CXLTEE resume controls must be 0 or 1" >&2
        exit 64
    fi
done
if [[ "${resume_from_synth}" == 1 && "${resume_from_plan}" == 1 ]]; then
    echo "ERROR: select only one CXLTEE resume checkpoint" >&2
    exit 64
fi

if [[ ! -d "${signoff_staging_dir}" ]]; then
    echo "ERROR: sign-off staging directory does not exist: ${signoff_staging_dir}" >&2
    exit 66
fi

security_input_hash() {
    (
        cd "${repo_root}"
        {
            python3 "${repo_root}/scripts/check_cxltee_ghash_timing.py" --list-inputs \
                --repo-root "${repo_root}"
            printf '%s\n' \
                scripts/build_cxltee_sof.sh \
                scripts/check_secure_boot_wiring.py \
                scripts/check_stage1_tcm.py \
                scripts/check_secure_local_memory.py \
                scripts/check_secure_ram_inference.py \
                scripts/run_cxltee_security_rtl_tests.py \
                scripts/run_mc_reqfifo_input_register_test.py \
                scripts/check_secure_session_control.py \
                scripts/check_cxltee_rocket_mmio.py \
                scripts/check_cxltee_fitted_security_hierarchy.py \
                scripts/check_cxltee_secure_datapath_structure.py \
                scripts/check_cxltee_ghash_timing.py \
                scripts/update_cxltee_rocket_qsf.py \
                scripts/check_two_slice_32g_contract.py
        } | sort -u | xargs sha256sum | sha256sum | cut -d' ' -f1
    )
}

exec 9>"${lock_file}"
if ! flock -n 9; then
    echo "ERROR: another ${project} Quartus build holds ${lock_file}" >&2
    exit 75
fi

for tool in quartus_ipgenerate quartus_syn quartus_fit quartus_sta quartus_asm; do
    if [[ ! -x "${quartus_bin_dir}/${tool}" ]]; then
        echo "ERROR: missing Quartus tool ${quartus_bin_dir}/${tool}" >&2
        exit 69
    fi
done

build_start_utc="$(date -u +%Y-%m-%dT%H:%M:%SZ)"
build_start_marker="$(mktemp "${TMPDIR:-/tmp}/cxltee-${project}-start.XXXXXX")"
timing_report_script="$(mktemp "${TMPDIR:-/tmp}/cxltee-${project}-timing.XXXXXX.tcl")"
printf '%s\n' \
    "report_ucp -panel_name {CXLTEE Unconstrained Paths} -file {${design_dir}/output_files/${revision}.sta.unconstrained.rpt}" \
    "set cxltee_admission_file {${design_dir}/output_files/${revision}.sta.admission.rpt}" \
    'set cxltee_admission_sources [get_registers -nowarn {*inst_devmem_requests|*req_state*}]' \
    'set cxltee_admission_targets [get_registers -nowarn {*inst_devmem_requests|fifo_requests_to_mc_top|valid*}]' \
    'set cxltee_admission_source_count [get_collection_size $cxltee_admission_sources]' \
    'set cxltee_admission_target_count [get_collection_size $cxltee_admission_targets]' \
    'if {$cxltee_admission_source_count < 1 || $cxltee_admission_target_count < 1} { error {CXLTEE admission endpoint collection is empty} }' \
    'set cxltee_admission_paths [get_timing_paths -setup -from $cxltee_admission_sources -to $cxltee_admission_targets -npaths 1]' \
    'set cxltee_admission_direct_count [get_collection_size $cxltee_admission_paths]' \
    'set cxltee_admission_fh [open $cxltee_admission_file w]' \
    'puts $cxltee_admission_fh "CXLTEE_ADMISSION_SOURCE_COUNT=$cxltee_admission_source_count"' \
    'puts $cxltee_admission_fh "CXLTEE_ADMISSION_TARGET_COUNT=$cxltee_admission_target_count"' \
    'puts $cxltee_admission_fh "CXLTEE_ADMISSION_DIRECT_PATHS=$cxltee_admission_direct_count"' \
    'close $cxltee_admission_fh' \
    'report_timing -setup -from $cxltee_admission_sources -to $cxltee_admission_targets -npaths 1 -detail full_path -panel_name {CXLTEE Admission Direct Paths} -file $cxltee_admission_file -append' \
    "set cxltee_cxl_file {${design_dir}/output_files/${revision}.sta.cxl-domain.rpt}" \
    'set cxltee_cxl_clock [get_clocks -nowarn {u_cxl_ip|intel_rtile_cxl_top_0|inst_cxl_type2_top|cxl_ip|rtile_cxl_ip.coreclkout_hip}]' \
    'set cxltee_cxl_clock_count [get_collection_size $cxltee_cxl_clock]' \
    'if {$cxltee_cxl_clock_count != 1} { error "CXLTEE CXL core clock count is $cxltee_cxl_clock_count, expected 1" }' \
    'set cxltee_cxl_fh [open $cxltee_cxl_file w]' \
    'puts $cxltee_cxl_fh "CXLTEE_CXL_CLOCK_COUNT=$cxltee_cxl_clock_count"' \
    'puts $cxltee_cxl_fh {CXLTEE_CXL_DOMAIN_NPATHS=250}' \
    'close $cxltee_cxl_fh' \
    'report_timing -setup -from_clock $cxltee_cxl_clock -to_clock $cxltee_cxl_clock -npaths 250 -detail full_path -panel_name {CXLTEE CXL Domain Worst 250} -file $cxltee_cxl_file -append' \
    > "${timing_report_script}"
cleanup_build_marker() {
    rm -f -- "${build_start_marker}" "${timing_report_script}"
}
trap cleanup_build_marker EXIT
sof_existed_before=0
sof_hash_before=""
sof_mtime_before=""
if [[ -e "${sof}" ]]; then
    sof_existed_before=1
    sof_hash_before="$(sha256sum "${sof}" | cut -d' ' -f1)"
    sof_mtime_before="$(stat -c '%y' "${sof}")"
fi

cd "${repo_root}"
if [[ "${resume_from_synth}" == 0 && "${resume_from_plan}" == 0 ]]; then
    make -C "${repo_root}/firmware" all
    make -C "${repo_root}/firmware" stage1-host-test runtime-host-test \
        runtime-layout-test stage1-runtime-image-test
    python3 firmware/tools/check_runtime_elf.py firmware/runtime.elf
    python3 scripts/check_secure_boot_wiring.py
    python3 scripts/check_stage1_tcm.py
    python3 scripts/check_secure_local_memory.py
    python3 scripts/run_cxltee_security_rtl_tests.py
    python3 scripts/run_mc_reqfifo_input_register_test.py
    python3 scripts/check_secure_session_control.py
    python3 scripts/check_cxltee_rocket_mmio.py
    python3 scripts/update_cxltee_rocket_qsf.py --check
    python3 scripts/check_two_slice_32g_contract.py
else
    if [[ "${resume_from_plan}" == 1 ]]; then
        echo "CXLTEE_RESUME_FROM_FITTER_PLAN=1: reusing the committed fitter-plan checkpoint"
    else
        echo "CXLTEE_RESUME_FROM_SYNTH=1: reusing the completed synthesis checkpoint"
    fi
    python3 scripts/check_secure_boot_wiring.py
    python3 scripts/update_cxltee_rocket_qsf.py --check
    python3 scripts/check_two_slice_32g_contract.py
    syn_summary="${design_dir}/output_files/${revision}.syn.summary"
    flat_syn_state="${design_dir}/qdb/_compiler/${revision}/_flat/25.1.0/synthesized/1/state.meta"
    root_syn_state="${design_dir}/qdb/_compiler/${revision}/root_partition/25.1.0/synthesized/1/state.meta"
    if [[ ! -s "${syn_summary}" ]] || ! grep -Eq '^Synthesis Status : Successful' "${syn_summary}"; then
        echo "ERROR: no successful synthesis checkpoint summary: ${syn_summary}" >&2
        exit 66
    fi
    for checkpoint in "${flat_syn_state}" "${root_syn_state}"; do
        if [[ ! -s "${checkpoint}" ]]; then
            echo "ERROR: missing synthesized Quartus checkpoint: ${checkpoint}" >&2
            exit 66
        fi
    done
    if [[ "${resume_from_plan}" == 1 ]]; then
        flat_plan_state="${design_dir}/qdb/_compiler/${revision}/_flat/25.1.0/planned/1/state.meta"
        root_plan_state="${design_dir}/qdb/_compiler/${revision}/root_partition/25.1.0/planned/1/state.meta"
        auto_fab_plan_state="${design_dir}/qdb/_compiler/${revision}/auto_fab_0/25.1.0/planned/1/state.meta"
        for checkpoint in "${flat_plan_state}" "${root_plan_state}" "${auto_fab_plan_state}"; do
            if [[ ! -s "${checkpoint}" ]] || ! grep -Eq '"validity"[[:space:]]*:[[:space:]]*"LEGAL_STATE"' "${checkpoint}"; then
                echo "ERROR: missing legal fitter-plan checkpoint: ${checkpoint}" >&2
                exit 66
            fi
        done
    fi
    if ! cmp -s "${qsf}" "${qsf}.backup"; then
        echo "ERROR: QSF differs from the settings snapshot used by the completed synthesis" >&2
        exit 78
    fi
    python3 scripts/check_secure_ram_inference.py \
        "${design_dir}/output_files/${revision}.syn.rpt"
fi

qsf_hash_before="$(sha256sum "${qsf}" | cut -d' ' -f1)"
security_hash_before=""
preserve_qsf() {
    local status=$?
    local qsf_hash_after
    local security_hash_after

    trap - EXIT
    qsf_hash_after="$(sha256sum "${qsf}" | cut -d' ' -f1)"
    security_hash_after=""
    if [[ "${qsf_hash_after}" != "${qsf_hash_before}" ]]; then
        echo "ERROR: Quartus modified ${qsf}; refusing to trust the build" >&2
        if [[ ${status} -eq 0 ]]; then
            status=78
        fi
    fi
    if [[ -n "${security_hash_before}" ]]; then
        security_hash_after="$(security_input_hash)"
    fi
    if [[ -n "${security_hash_before}" && "${security_hash_after}" != "${security_hash_before}" ]]; then
        echo "ERROR: CXLTEE security inputs changed during the build; refusing to trust the artifact" >&2
        if [[ ${status} -eq 0 ]]; then
            status=78
        fi
    fi
    cleanup_build_marker
    exit "${status}"
}
trap preserve_qsf EXIT

run_stage() {
    local stage=$1
    shift
    echo "CXLTEE_BUILD_STAGE=${stage} START $(date -u +%Y-%m-%dT%H:%M:%SZ)"
    "$@"
    echo "CXLTEE_BUILD_STAGE=${stage} PASS $(date -u +%Y-%m-%dT%H:%M:%SZ)"
}

cd "${design_dir}"
if [[ "${resume_from_synth}" == 0 && "${resume_from_plan}" == 0 ]]; then
    run_stage ipgenerate \
        "${quartus_bin_dir}/quartus_ipgenerate" \
        "${project}" -c "${revision}" --run_default_mode_op
    security_hash_before="$(security_input_hash)"
    run_stage synthesis \
        "${quartus_bin_dir}/quartus_syn" \
        --read_settings_files=on --write_settings_files=off \
        "${project}" -c "${revision}"
    python3 "${repo_root}/scripts/check_secure_ram_inference.py" \
        "${design_dir}/output_files/${revision}.syn.rpt"
else
    security_hash_before="$(security_input_hash)"
    if [[ "${resume_from_plan}" == 1 ]]; then
        echo "CXLTEE_BUILD_STAGE=fitter-plan-checkpoint PASS $(date -u +%Y-%m-%dT%H:%M:%SZ)"
    else
        echo "CXLTEE_BUILD_STAGE=synthesis-checkpoint PASS $(date -u +%Y-%m-%dT%H:%M:%SZ)"
    fi
fi
if [[ "${resume_from_plan}" == 1 ]]; then
    for fitter_stage in place route retime fastforward finalize; do
        run_stage "fitter-${fitter_stage}" \
            "${quartus_bin_dir}/quartus_fit" \
            --read_settings_files=on --write_settings_files=off \
            --"${fitter_stage}" \
            "${project}" -c "${revision}"
    done
    echo "CXLTEE_BUILD_STAGE=fitter PASS $(date -u +%Y-%m-%dT%H:%M:%SZ)"
else
    run_stage fitter \
        "${quartus_bin_dir}/quartus_fit" \
        --read_settings_files=on --write_settings_files=off \
        --seed="${fitter_seed}" \
        "${project}" -c "${revision}"
fi
python3 "${repo_root}/scripts/check_cxltee_fitted_security_hierarchy.py"
run_stage timing \
    "${quartus_bin_dir}/quartus_sta" \
    "${project}" -c "${revision}" --mode=finalize \
    --report_script="${timing_report_script}"
python3 "${repo_root}/scripts/check_cxltee_secure_datapath_structure.py" \
    --report-dir "${design_dir}/output_files"
python3 "${repo_root}/scripts/check_cxltee_ghash_timing.py" \
    --build-log "${CXLTEE_BUILD_LOG:?CXLTEE_BUILD_LOG is required}"
# CXLTEE STA gate (2026-08-28): a -0.303 ns coreclkout_hip build was flashed
# and produced nondeterministic HDM corruption on hardware. Refuse to
# assemble an SOF when the overall worst-case setup slack is negative.
sta_summary="${design_dir}/output_files/${revision}.sta.summary"
python3 - "${sta_summary}" <<'PY'
import re
import sys

path = sys.argv[1]
text = open(path, encoding="utf-8").read()
match = re.search(r"Worst-case setup slack is (-?[0-9]+\.[0-9]+)", text)
if not match:
    print(f"ERROR: could not parse worst-case setup slack from {path}")
    sys.exit(1)
slack = float(match.group(1))
if slack < 0:
    print(
        f"ERROR: timing NOT met: worst-case setup slack {slack} ns"
        " — refusing to assemble the SOF"
    )
    sys.exit(1)
print(f"CXLTEE STA gate PASS: worst-case setup slack {slack} ns")
PY
run_stage assembler \
    "${quartus_bin_dir}/quartus_asm" \
    --read_settings_files=on --write_settings_files=off \
    "${project}" -c "${revision}"

if [[ ! -s "${sof}" ]]; then
    echo "ERROR: assembler did not produce ${sof}" >&2
    exit 66
fi

sof_hash_after="$(sha256sum "${sof}" | cut -d' ' -f1)"
artifact_status=0
if [[ ${sof_existed_before} -eq 1 \
      && "${sof_hash_after}" == "${sof_hash_before}" ]]; then
    echo "ERROR: assembler left unchanged pre-existing SOF content: ${sof}" >&2
    artifact_status=66
fi
if [[ ! "${sof}" -nt "${sta_report}" ]]; then
    echo "ERROR: SOF is not newer than final STA report: ${sta_report}" >&2
    artifact_status=66
fi
if [[ ! "${sof}" -nt "${build_start_marker}" ]]; then
    echo "ERROR: SOF is not newer than build start ${build_start_utc}" >&2
    artifact_status=66
fi
if [[ ${artifact_status} -ne 0 ]]; then
    exit "${artifact_status}"
fi

cd "${repo_root}"
python3 scripts/check_two_slice_32g_contract.py

gated_artifacts=(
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
for artifact in "${gated_artifacts[@]}"; do
    source_path="${design_dir}/output_files/${artifact}"
    if [[ ! -s "${source_path}" ]]; then
        echo "ERROR: gated build omitted ${source_path}" >&2
        exit 66
    fi
    cp -- "${source_path}" "${signoff_staging_dir}/${artifact}"
done

printf 'CXLTEE_SOF_PREEXISTED=%s OLD_HASH=%s OLD_MTIME=%s\n' \
    "${sof_existed_before}" "${sof_hash_before:-none}" "${sof_mtime_before:-none}"
printf 'CXLTEE_FITTER_SEED=%s\n' "${fitter_seed}"
printf 'CXLTEE_SECURITY_INPUT_HASH=%s\n' "${security_hash_before}"
sha256sum "${sof}"
stat -c 'CXLTEE_SOF=%n SIZE=%s MTIME=%y' "${sof}"
