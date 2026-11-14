#!/usr/bin/env python3
"""Summarize only correctness-qualified, measured CXL KV pairs."""

import argparse
import csv
import json
import statistics
from pathlib import Path


def summarize(root):
    state = json.loads((root / "state.json").read_text())
    groups = {}
    for case in state["cases"]:
        if case["status"] != "PAIRED_OUTPUT_VERIFIED":
            continue
        data = json.loads((root / case["result"]).read_text())
        samples = [s for s in data["samples"] if not s["warmup"]]
        if not samples:
            raise ValueError("Qualified case has no measured samples: " + case["result"])
        if {s["token_sha256"] for s in samples} != {case["token_sha256"]}:
            raise ValueError("Qualified state disagrees with raw token hashes")
        budget = case.get("host_cpu_budget", -1)
        if 'cpu_wait_policy' in state and data['cpu_configuration']['wait_policy_profile'] != state['cpu_wait_policy']:
            raise ValueError('Mixed CPU waiting policies in one campaign')
        key = (case["prompt"], case["generate"], case["batch"], budget)
        if case["mode"] in groups.get(key, {}):
            raise ValueError("Duplicate qualified mode/configuration")
        groups.setdefault(key, {})[case["mode"]] = {
            metric: statistics.median(s[metric] for s in samples)
            for metric in (
                "ttft_ms",
                "tpot_median_ms",
                "tpot_p95_ms",
                "output_tokens_per_s",
                "decode_tokens_per_s",
                "peak_allocated_gpu_bytes",
                "process_cpu_s",
            )
        }
        groups[key][case["mode"]]["measured_repeats"] = len(samples)
        groups[key][case["mode"]]["cpu_copy_bytes"] = samples[0]["transfers"][
            "explicit_cpu_copy_bytes"
        ]
        metrics = groups[key][case["mode"]]
        metrics["token_sha256"] = case["token_sha256"]
        if data.get("schema_version", 1) >= 2:
            if len(data["cpu_configuration"]["affinity"]) != budget:
                raise ValueError("CPU budget disagrees with actual affinity")
            for metric in ("cpu_user_s", "cpu_system_s", "cpu_s_per_output_token",
                           "cpu_core_equivalents", "cpu_budget_utilization_pct",
                           "peak_reserved_gpu_bytes", "total_s"):
                metrics[metric] = statistics.median(s[metric] for s in samples)
            for metric in ("rss_bytes", "pss_bytes", "private_bytes", "locked_bytes",
                           "virtual_bytes"):
                metrics["sampled_peak_" + metric] = statistics.median(
                    s["memory_footprint"]["sampled_peak"][metric] for s in samples)
            metrics["observer_cpu_s"] = statistics.median(
                s["memory_footprint"]["observer_cpu_s"] for s in samples)
            # DynamicCache is only a correctness control and has no explicit pool.
            if case["mode"] != "gpu_reference":
                for metric in ("explicit_cpu_copy_cpu_s", "explicit_cpu_copy_wall_s",
                               "pinned_host_staging_bytes", "gpu_scratch_bytes",
                               "resident_gpu_kv_bytes", "logical_kv_capacity_bytes",
                               "cuda_h2d_payload_bytes", "cuda_d2h_payload_bytes"):
                    metrics[metric] = statistics.median(s["transfers"][metric] for s in samples)
                pool = samples[0]["transfers"]["pool"]
                metrics["cxl_mapping_bytes"] = pool.get("mapping_bytes", 0)
                metrics["pinned_dram_pool_bytes"] = pool.get("bytes", 0) if pool["kind"] == "pinned_dram" else 0
            metrics["model_gpu_allocated_bytes"] = data["model_gpu_allocated_bytes"]
    rows = []
    for (prompt, generate, batch, budget), modes in sorted(groups.items()):
        if not {"cxl_bounce", "cxl_direct"} <= modes.keys():
            continue
        bounce, direct = modes["cxl_bounce"], modes["cxl_direct"]
        if bounce["token_sha256"] != direct["token_sha256"]:
            raise ValueError("Bounce/direct output hashes disagree")
        row = dict(prompt=prompt, generate=generate, batch=batch,
                   host_cpu_budget=budget if budget >= 0 else None, vm_vcpus=None,
                   cpu_wait_policy=state.get('cpu_wait_policy','inherit'))
        for mode in ("cxl_bounce", "cxl_direct"):
            row.update({mode + "_" + key: value for key, value in modes[mode].items()})
        row["direct_throughput_gain_pct"] = 100 * (
            direct["output_tokens_per_s"] / bounce["output_tokens_per_s"] - 1
        )
        row["direct_tpot_reduction_pct"] = 100 * (
            1 - direct["tpot_median_ms"] / bounce["tpot_median_ms"]
        )
        if "cpu_s_per_output_token" in bounce:
            row["direct_cpu_per_token_reduction_pct"] = 100 * (
                1 - direct["cpu_s_per_output_token"] / bounce["cpu_s_per_output_token"])
            row["direct_pinned_staging_saved_bytes"] = (
                bounce["pinned_host_staging_bytes"] - direct["pinned_host_staging_bytes"])
        rows.append(row)
    return state, rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("results", type=Path)
    parser.add_argument("--csv", type=Path)
    args = parser.parse_args()
    state, rows = summarize(args.results)
    print(
        json.dumps(
            {
                "campaign_status": state["status"],
                "security": state["security"],
                "qualified_pairs": len(rows),
                "pairs": rows,
            },
            indent=2,
        )
    )
    if args.csv and rows:
        with args.csv.open("w") as stream:
            fields = list(dict.fromkeys(key for row in rows for key in row))
            writer = csv.DictWriter(stream, fieldnames=fields, lineterminator="\n")
            writer.writeheader()
            writer.writerows(rows)


if __name__ == "__main__":
    main()
