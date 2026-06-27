#!/usr/bin/env python3
"""Build PCIe TEE overhead summaries and optional stacked charts."""

from __future__ import annotations

import argparse
import csv
import os
import sys
from typing import Iterable


SUMMARY_FIELDS = [
    "size_bytes",
    "baremetal_encrypt_ms",
    "baremetal_decrypt_ms",
    "baremetal_host_stage_copy_ms",
    "baremetal_raw_h2d_ms",
    "baremetal_raw_d2h_ms",
    "baremetal_total_secure_pipeline_ms",
    "tdx_encrypt_ms",
    "tdx_decrypt_ms",
    "tdx_host_stage_copy_ms",
    "tdx_raw_h2d_ms",
    "tdx_raw_d2h_ms",
    "tdx_total_secure_pipeline_ms",
    "inferred_h2d_bounce_ms",
    "inferred_d2h_bounce_ms",
    "has_inferred_bounce",
    "inference_clamped",
]

INTEGER_FIELDS = {"size_bytes", "mismatch"}
FLOAT_SUFFIXES = ("_ms", "_gbps")
PAIR_METADATA_FIELDS = [
    "gpu_name",
    "gpu_bus_id",
    "driver_version",
    "pcie_link_gen",
    "pcie_link_width",
]
TIMING_FIELDS = [
    "encrypt_ms",
    "decrypt_ms",
    "host_stage_copy_ms",
    "raw_h2d_ms",
    "raw_d2h_ms",
    "total_secure_pipeline_ms",
]


def _coerce_value(field: str, value: str) -> object:
    if value == "":
        return value
    if field in INTEGER_FIELDS:
        return int(value)
    if field.endswith(FLOAT_SUFFIXES):
        return float(value)
    return value


def load_rows(path: str) -> list[dict]:
    """Read benchmark CSV rows and coerce numeric fields."""
    with open(path, newline="") as f:
        reader = csv.DictReader(f)
        return [
            {field: _coerce_value(field, value) for field, value in row.items()}
            for row in reader
        ]


def _index_by_size(rows: Iterable[dict], path: str) -> dict[int, dict]:
    indexed = {}
    for row in rows:
        size = row["size_bytes"]
        if size in indexed:
            raise ValueError(f"duplicate size_bytes={size} in {path}")
        indexed[size] = row
    return indexed


def _summary_value(row: dict | None, field: str, env: str, path: str) -> float:
    if row is None:
        return 0.0
    value = row.get(field)
    if value in (None, ""):
        size = row.get("size_bytes", "unknown")
        raise ValueError(
            f"missing required field {field} for size_bytes={size} "
            f"env={env} path={path}"
        )
    return float(value)


def _add_prefixed_timings(summary: dict, prefix: str, row: dict | None, path: str) -> None:
    for field in TIMING_FIELDS:
        summary[f"{prefix}_{field}"] = _summary_value(row, field, prefix, path)


def _metadata_warnings(size: int, bare_row: dict, tdx_row: dict) -> list[str]:
    warnings = []
    for field in PAIR_METADATA_FIELDS:
        bare_value = bare_row.get(field, "")
        tdx_value = tdx_row.get(field, "")
        if bare_value != tdx_value:
            warnings.append(
                f"size_bytes={size}: paired {field} differs "
                f"(baremetal={bare_value!r}, tdx={tdx_value!r})"
            )
    return warnings


def build_summary(baremetal_csv: str, tdx_csv: str | None) -> tuple[list[dict], list[str]]:
    """Return paired summary rows and non-fatal validation warnings."""
    bare_rows = _index_by_size(load_rows(baremetal_csv), baremetal_csv)
    tdx_rows = _index_by_size(load_rows(tdx_csv), tdx_csv) if tdx_csv is not None else {}
    summary_rows = []
    warnings = []
    tdx_only_sizes = sorted(set(tdx_rows) - set(bare_rows))
    if tdx_only_sizes:
        sizes = ", ".join(str(size) for size in tdx_only_sizes)
        warnings.append(
            f"TDX-only sizes not present in baremetal CSV: {sizes} "
            f"(tdx path={tdx_csv})"
        )

    for size in sorted(bare_rows):
        bare_row = bare_rows[size]
        tdx_row = tdx_rows.get(size)
        summary = {"size_bytes": size}
        _add_prefixed_timings(summary, "baremetal", bare_row, baremetal_csv)
        _add_prefixed_timings(summary, "tdx", tdx_row, tdx_csv or "<none>")

        if tdx_row is None:
            summary.update(
                {
                    "inferred_h2d_bounce_ms": 0.0,
                    "inferred_d2h_bounce_ms": 0.0,
                    "has_inferred_bounce": False,
                    "inference_clamped": False,
                }
            )
        else:
            h2d_delta = tdx_row["raw_h2d_ms"] - bare_row["raw_h2d_ms"]
            d2h_delta = tdx_row["raw_d2h_ms"] - bare_row["raw_d2h_ms"]
            inference_clamped = False
            if h2d_delta < 0.0:
                warnings.append(
                    f"size_bytes={size}: negative inferred H2D bounce "
                    f"({h2d_delta:.6f} ms); clamped to 0.0"
                )
                inference_clamped = True
            if d2h_delta < 0.0:
                warnings.append(
                    f"size_bytes={size}: negative inferred D2H bounce "
                    f"({d2h_delta:.6f} ms); clamped to 0.0"
                )
                inference_clamped = True
            warnings.extend(_metadata_warnings(size, bare_row, tdx_row))
            summary.update(
                {
                    "inferred_h2d_bounce_ms": round(max(0.0, h2d_delta), 6),
                    "inferred_d2h_bounce_ms": round(max(0.0, d2h_delta), 6),
                    "has_inferred_bounce": True,
                    "inference_clamped": inference_clamped,
                }
            )

        summary_rows.append({field: summary[field] for field in SUMMARY_FIELDS})

    return summary_rows, warnings


def write_summary_csv(summary: list[dict], output_path: str) -> None:
    """Write pcie_tee_overhead_summary.csv."""
    with open(output_path, "w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=SUMMARY_FIELDS)
        writer.writeheader()
        writer.writerows(summary)


def _size_label(size_bytes: int) -> str:
    mib = size_bytes / (1024 * 1024)
    if mib >= 1:
        return f"{mib:g} MiB"
    kib = size_bytes / 1024
    if kib >= 1:
        return f"{kib:g} KiB"
    return f"{size_bytes} B"


def write_stacked_chart(summary: list[dict], output_prefix: str) -> list[str]:
    """Write PNG/PDF charts when matplotlib is installed."""
    try:
        import matplotlib.pyplot as plt
    except ImportError:
        return []

    labels = [_size_label(row["size_bytes"]) for row in summary]
    x_positions = list(range(len(summary)))
    width = 0.36
    series = [
        ("Encrypt", "#4e79a7"),
        ("Host stage", "#f28e2b"),
        ("Raw H2D+D2H", "#59a14f"),
        ("Inferred bounce", "#e15759"),
        ("Decrypt", "#b07aa1"),
    ]

    fig_width = max(8.0, len(summary) * 1.2)
    fig, ax = plt.subplots(figsize=(fig_width, 5.0))
    for env, offset in (("baremetal", -width / 2), ("tdx", width / 2)):
        bottoms = [0.0 for _ in summary]
        raw_transfer = []
        inferred_bounce = []
        for row in summary:
            raw_ms = row[f"{env}_raw_h2d_ms"] + row[f"{env}_raw_d2h_ms"]
            bounce_ms = (
                row["inferred_h2d_bounce_ms"] + row["inferred_d2h_bounce_ms"]
                if env == "tdx"
                else 0.0
            )
            raw_transfer.append(max(0.0, raw_ms - bounce_ms))
            inferred_bounce.append(bounce_ms)
        stacks = [
            [row[f"{env}_encrypt_ms"] for row in summary],
            [row[f"{env}_host_stage_copy_ms"] for row in summary],
            raw_transfer,
            inferred_bounce,
            [row[f"{env}_decrypt_ms"] for row in summary],
        ]
        positions = [x + offset for x in x_positions]
        for (name, color), values in zip(series, stacks):
            label = name if env == "baremetal" else None
            ax.bar(positions, values, width, bottom=bottoms, label=label, color=color)
            bottoms = [bottom + value for bottom, value in zip(bottoms, values)]

    ax.set_ylabel("Time (ms)")
    ax.set_xlabel("Transfer size")
    ax.set_title("PCIe TEE secure pipeline overhead")
    ax.set_xticks(x_positions)
    ax.set_xticklabels(labels, rotation=30, ha="right")
    ax.legend(loc="upper left", ncols=2)
    ax.grid(axis="y", alpha=0.25)

    for x in x_positions:
        ax.text(x - width / 2, 0, "Bare", ha="center", va="top", fontsize=8)
        ax.text(x + width / 2, 0, "TDX", ha="center", va="top", fontsize=8)

    plt.tight_layout()
    written = []
    for extension in ("png", "pdf"):
        path = f"{output_prefix}.{extension}"
        fig.savefig(path)
        written.append(path)
    plt.close(fig)
    return written


def _parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Summarize PCIe TEE overhead benchmark CSVs."
    )
    parser.add_argument("--baremetal", required=True, help="Baremetal benchmark CSV")
    parser.add_argument("--tdx", help="TDX benchmark CSV")
    parser.add_argument("--out-dir", required=True, help="Output directory")
    parser.add_argument("--no-plot", action="store_true", help="Skip chart generation")
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = _parse_args(sys.argv[1:] if argv is None else argv)
    try:
        summary, warnings = build_summary(args.baremetal, args.tdx)
        os.makedirs(args.out_dir, exist_ok=True)
        summary_path = os.path.join(args.out_dir, "pcie_tee_overhead_summary.csv")
        write_summary_csv(summary, summary_path)
    except (OSError, ValueError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2

    for warning in warnings:
        print(f"warning: {warning}", file=sys.stderr)

    if not args.no_plot:
        prefix = os.path.join(args.out_dir, "pcie_tee_overhead_stacked")
        if not write_stacked_chart(summary, prefix):
            print("matplotlib unavailable; wrote summary CSV only")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
