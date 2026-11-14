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
        key = (case["prompt"], case["generate"], case["batch"])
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
    rows = []
    for (prompt, generate, batch), modes in sorted(groups.items()):
        if not {"cxl_bounce", "cxl_direct"} <= modes.keys():
            continue
        bounce, direct = modes["cxl_bounce"], modes["cxl_direct"]
        row = dict(prompt=prompt, generate=generate, batch=batch)
        for mode in ("cxl_bounce", "cxl_direct"):
            row.update({mode + "_" + key: value for key, value in modes[mode].items()})
        row["direct_throughput_gain_pct"] = 100 * (
            direct["output_tokens_per_s"] / bounce["output_tokens_per_s"] - 1
        )
        row["direct_tpot_reduction_pct"] = 100 * (
            1 - direct["tpot_median_ms"] / bounce["tpot_median_ms"]
        )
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
            writer = csv.DictWriter(stream, fieldnames=rows[0].keys(), lineterminator="\n")
            writer.writeheader()
            writer.writerows(rows)


if __name__ == "__main__":
    main()
