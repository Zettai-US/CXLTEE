#!/usr/bin/env python3
"""Freeze the paper's matched CC-on matrix and perform read-only capacity checks.

This creates specifications, never observations. It does not launch the old
CC-off runners or claim that the physical native-record backend is available.
"""
import argparse
import hashlib
import json
from pathlib import Path

PATHS = ("optimized_cc_on", "full_cxltee_cc_on")
PROMPTS = (512, 2048, 8192, 32768, 65536, 131072)
NPROBES = (1, 4, 16, 64, 256)
STAGES = (
    "input_encryption", "submission", "fpga_authentication", "k2_encryption",
    "ddr_write", "output_publication", "gpu_completion", "resource_reclamation",
)
FAULTS = (
    ("k1_tag", "Corrupt the K1 input tag", "FPGA authentication"),
    ("k2_tag", "Corrupt the K2 output tag before GPU consumption", "GPU authentication"),
    ("replay", "Replay a consumed record", "freshness/ownership check"),
    ("stale_generation", "Submit a prior session or generation", "session/generation check"),
    ("cross_session", "Session A requests session B output", "session ownership check"),
    ("reset_during_write", "Reset during output writing", "publication/lifetime control"),
    ("revoke_pending_gpu", "Revoke with an outstanding GPU request", "revoke/drain control"),
    ("early_slot_reuse", "Delay GPU completion and attempt early slot reuse", "slot retirement"),
)


def make_plan():
    runs = []

    def add(pair, rq, workload, vcpus, **parameters):
        for path in PATHS:
            runs.append(dict(run_id=f"{pair}-{path}", pair_id=pair, rq=rq,
                             workload=workload, path=path, vcpu_quota=vcpus,
                             parameters=parameters.copy(), status="NOT_RUN"))

    for prompt in PROMPTS:
        add(f"qwen-p{prompt}", "RQ1", "qwen", 4, prompt_tokens=prompt,
            generated_tokens=128, batch=1, kv_dtype="bfloat16",
            model="Qwen/Qwen3-4B-Instruct-2507",
            revision="cdbee75f17c01a7cc42f958dc650907174af0554")
    for nprobe in NPROBES:
        add(f"ann-n{nprobe}", "RQ1", "ann", 4, nprobe=nprobe,
            batch=32, dataset="SIFT1M", index="IVF1024-Flat", k=10)
    # One shared point belongs to both sweep plots and is executed only once.
    points = dict.fromkeys([(size, 1) for size in (4096, 65536, 1 << 20, 16 << 20)]
                           + [(1 << 20, depth) for depth in (1, 2, 4, 8)])
    for size, depth in points:
        sweeps = (["transfer_bytes"] if depth == 1 else [])
        if size == 1 << 20:
            sweeps.append("submission_depth")
        add(f"transfer-b{size}-d{depth}", "RQ3", "transfer", 8,
            transfer_bytes=size, submission_depth=depth, record_bytes=4096,
            minimum_measurement_seconds=30, warmup_required=True,
            equal_total_payload_per_pair=True, sweeps=sweeps)
    return {
        "schema_version": 1,
        "kind": "experiment_specification_not_measurement",
        "performance_runs": runs,
        "counts": {"RQ1": 22, "RQ2_additional": 0, "RQ3": 14,
                   "performance_configurations": len(runs), "RQ4_fault_cases": 8},
        "matching": ["hardware", "kernel", "driver", "model_or_index", "input_hash",
                     "input_origin", "cpu_quota", "numa_placement", "gpu_cc_on",
                     "kv_dtype", "completion_policy", "trust_profile"],
        "trust_profile": "operator-approved lab TD identity and VM clock; not Intel production attestation",
        "metrics": {
            "qwen": ["output_tokens_per_s_including_prefill", "ttft_ns", "per_token_latency_ns",
                     "cpu_ms_per_output_token", "gpu_peak_allocated_bytes",
                     "gpu_peak_reserved_bytes", "staging_allocated_bytes", "staging_copy_bytes",
                     "cxl_resident_bytes", "output_token_ids_sha256", "output_agreement"],
            "ann": ["queries_per_s", "per_batch_latency_ns", "recall_at_10", "cpu_ms_per_query",
                    "gpu_peak_allocated_bytes", "staging_allocated_bytes", "staging_copy_bytes",
                    "distance_check", "same_query_set_sha256"],
            "transfer": ["useful_GB_per_s", "per_transfer_latency_ns", "cpu_ns",
                         "useful_bytes", "actual_bytes_by_boundary", "queue_occupancy",
                         "stage_blocking_ns", "authenticated_output_agreement"],
        },
        "accounting": {
            "start": "before required input encryption and data transfer",
            "end": "verified application output; include required synchronous reclamation",
            "cpu": "process-tree user plus system CPU, with guest and host-helper CPU reported separately",
            "rq3_window": "choose a common operation count from the faster path's warmup with margin; both continuous measured windows must last >=30 s; drain the same submitted payload",
            "rq3_window_too_short": "mark the attempt invalid and increase the common count for both paths; never selectively extend one path's bytes",
            "rq3_goodput": "common verified payload bytes / elapsed from first submission through last completion; retain all operation samples and boundary state",
            "rq3_depth": "interface-level submitted requests not yet completed; a transfer contains 4-KiB records",
            "staging": "report allocation and cumulative copy traffic separately",
            "input_origin": "record actual source; include GPU-to-TD KV export and K1 production when required",
        },
        "rq2": {"additional_runs": 0, "stages": list(STAGES),
                "required_event_fields": ["operation_id", "stage", "clock_domain", "start_tick",
                                          "end_tick", "wait_ticks", "copy_bytes", "calibration_id"],
                "rules": ["keep raw ticks and calibration uncertainty",
                          "do not subtract timestamps from different uncalibrated domains",
                          "plot overlapping spans as a timeline; do not sum them as end-to-end latency",
                          "mark absent software/FPGA stages not applicable, never measured zero",
                          "reuse existing copy ablation; time accounting is not causal ablation"]},
        "fault_cases": [dict(case_id=key, injection=action, expected_location=where,
                             repetitions=1, status="NOT_RUN") for key, action, where in FAULTS],
        "fault_fields": ["injection_observed", "expected_rejection", "actual_error_location",
                         "valid_output_exposed", "premature_slot_reuse", "next_valid_request_completed",
                         "recovery_ns", "raw_evidence"],
        "publication_rules": ["CC-off and simulated results cannot fill these runs",
                              "capacity/unsupported/timeouts remain explicit outcomes, not zero throughput",
                              "one fault injection is not fault timing coverage",
                              "reuse existing fitted resource/clock reports; no automatic synthesis"],
    }


def capacity_check(config, cxl_bytes, prompt, generation=128):
    """BF16 fully resident KV lower bound; no ciphertext or reservation overhead."""
    for field in ("num_hidden_layers", "num_key_value_heads", "head_dim", "max_position_embeddings"):
        if not isinstance(config.get(field), int) or config[field] <= 0:
            raise ValueError(f"missing positive model configuration field: {field}")
    if cxl_bytes <= 0 or prompt <= 0 or generation <= 0:
        raise ValueError("capacity and token counts must be positive")
    total = prompt + generation
    kv_bytes = total * config["num_hidden_layers"] * config["num_key_value_heads"] * config["head_dim"] * 2 * 2
    reasons = []
    if total > config["max_position_embeddings"]:
        reasons.append("MODEL_CONTEXT_LIMIT")
    if kv_bytes > cxl_bytes:
        reasons.append("CXL_CAPACITY_EXCEEDED_BEFORE_CRYPTO_OVERHEAD")
    return dict(prompt_tokens=prompt, generated_tokens=generation, sequence_capacity_tokens=total,
                kv_lower_bound_bytes=kv_bytes, kv_lower_bound_GiB=kv_bytes / (1 << 30),
                available_cxl_bytes=cxl_bytes, reasons=reasons,
                status="INELIGIBLE" if reasons else "LOWER_BOUND_FITS_NOT_PHYSICALLY_QUALIFIED",
                includes_crypto_metadata=False, includes_live_ingress_and_output_slots=False,
                assumes_full_kv_residency=True)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--output", type=Path, required=True)
    p.add_argument("--model-config", type=Path)
    p.add_argument("--cxl-bytes", type=int)
    a = p.parse_args()
    if bool(a.model_config) != bool(a.cxl_bytes):
        p.error("--model-config and --cxl-bytes must be supplied together")
    result = make_plan()
    if a.model_config:
        raw = a.model_config.read_bytes()
        config = json.loads(raw)
        result["capacity_preflight"] = {
            "model_config_sha256": hashlib.sha256(raw).hexdigest(),
            "source_config": str(a.model_config),
            "physical_execution": False,
            "cases": [capacity_check(config, a.cxl_bytes, prompt) for prompt in PROMPTS],
        }
    a.output.parent.mkdir(parents=True, exist_ok=True)
    # Refuse to replace observations or a previously frozen campaign.
    with a.output.open("x") as f:
        json.dump(result, f, indent=2)
        f.write("\n")
    print(json.dumps(result["counts"]))


if __name__ == "__main__":
    main()
