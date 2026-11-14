#!/usr/bin/env python3
"""Export paper figures from complete, correctness-qualified CPU/length slices."""
import argparse
import csv
import hashlib
import json
from pathlib import Path

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np

from summarize import summarize


def export_footprint(output, raw):
    """Keep device allocations separate from overlapping OS/allocator totals."""
    fields = {
        'sampled_peak_rss_mib': lambda s: s['memory_footprint']['sampled_peak']['rss_bytes'],
        'sampled_peak_pss_mib': lambda s: s['memory_footprint']['sampled_peak']['pss_bytes'],
        'logical_kv_capacity_mib': lambda s: s['transfers']['logical_kv_capacity_bytes'],
        'cxl_mapping_mib': lambda s: s['transfers']['pool']['mapping_bytes'],
        'pinned_staging_mib': lambda s: s['transfers']['pinned_host_staging_bytes'],
        'gpu_scratch_mib': lambda s: s['transfers']['gpu_scratch_bytes'],
        'gpu_peak_allocated_mib': lambda s: s['peak_allocated_gpu_bytes'],
        'gpu_peak_reserved_mib': lambda s: s['peak_reserved_gpu_bytes'],
    }
    rows = []
    for (key, mode), samples in sorted(raw.items()):
        row = dict(prompt=key[0], generate=key[1], batch=key[2],
                   host_cpu_budget=key[3], mode=mode)
        row.update({name: float(np.median([extract(s) for s in samples]))/2**20
                    for name, extract in fields.items()})
        rows.append(row)
    with (output/'qwen-memory-footprint.csv').open('w') as stream:
        writer = csv.DictWriter(stream, fieldnames=list(rows[0]), lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)

    fig, axes = plt.subplots(2, 2, figsize=(7.0, 4.1), layout='constrained')
    metrics = [
        ('Peak process PSS (MiB)', fields['sampled_peak_pss_mib']),
        ('CXL mapping (MiB)', fields['cxl_mapping_mib']),
        ('Pinned staging (MiB)', fields['pinned_staging_mib']),
        ('GPU peak allocated (MiB)', fields['gpu_peak_allocated_mib']),
    ]
    prompts = [512, 2048, 8192, 32768]
    for index, (ax, (ylabel, extract)) in enumerate(zip(axes.flat, metrics)):
        peak = 0
        for mode, label, color, marker, line in [
            ('cxl_bounce', 'CXL + DRAM staging', '#b34532', 's', '--'),
            ('cxl_direct', 'Direct registered CXL', '#1765a3', 'o', '-')]:
            values = np.array([[extract(s)/2**20 for s in raw[(p, 128, 1, 4), mode]]
                               for p in prompts])
            med = np.median(values, axis=1)
            peak = max(peak, values.max())
            bounds = np.array([med-values.min(axis=1), values.max(axis=1)-med])
            ax.errorbar(range(4), med, yerr=bounds, color=color, marker=marker,
                        linestyle=line, markersize=5 if mode=='cxl_bounce' else 3,
                        markerfacecolor='none', linewidth=1.1, capsize=2, label=label)
        ax.set_xticks(range(4), ['512', '2K', '8K', '32K'])
        ax.set_xlabel('Prompt length (tokens)')
        ax.set_ylabel(ylabel)
        ax.set_ylim(0, peak*1.15)
        ax.grid(axis='y', alpha=.2)
        ax.spines[['top', 'right']].set_visible(False)
        ax.text(.02, .96, chr(97+index)+')', transform=ax.transAxes, va='top')
    handles, labels = axes[0,0].get_legend_handles_labels()
    fig.legend(handles, labels, loc='outside upper center', ncol=2, frameon=False)
    for suffix in ('pdf', 'png'):
        fig.savefig(output/('qwen-memory-footprint.'+suffix), dpi=220)
    plt.close(fig)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('results', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    state, rows = summarize(args.results)
    pairs = {(r['prompt'], r['generate'], r['batch'], r['host_cpu_budget']) for r in rows}
    slices = [([1, 2, 4, 8, 16], lambda x: (512, 128, 1, x),
               'Host physical-core budget', ['1', '2', '4', '8', '16']),
              ([512, 2048, 8192, 32768], lambda x: (x, 128, 1, 4),
               'Prompt length (tokens)', ['512', '2K', '8K', '32K'])]
    required = {make_key(x) for xs, make_key, _, _ in slices for x in xs}
    if not required <= pairs:
        raise SystemExit('Figure slices incomplete; missing qualified pairs: ' + str(sorted(required-pairs)))
    raw = {}
    sources = {}
    for case in state['cases']:
        if case['status'] != 'PAIRED_OUTPUT_VERIFIED':
            continue
        key = (case['prompt'], case['generate'], case['batch'], case.get('host_cpu_budget'))
        if key not in required or case['mode'] not in ('cxl_bounce', 'cxl_direct'):
            continue
        path = args.results/case['result']
        data = json.loads(path.read_text())
        measured = [s for s in data['samples'] if not s['warmup']]
        if len(measured) != 3:
            raise ValueError('Expected three measured repetitions')
        raw[key, case['mode']] = measured
        sources[case['result']] = hashlib.sha256(path.read_bytes()).hexdigest()
    plt.rcParams.update({'font.family': 'DejaVu Sans', 'font.size': 8,
                         'axes.labelsize': 8, 'legend.fontsize': 8,
                         'pdf.fonttype': 42, 'ps.fonttype': 42})
    fig, axes = plt.subplots(2, 3, figsize=(7.0, 3.85), layout='constrained')
    metrics = [('Output tokens/s', lambda s: s['output_tokens_per_s']),
               ('CPU ms/output token', lambda s: 1000*s['cpu_s_per_output_token']),
               ('Peak process PSS (MiB)', lambda s: s['memory_footprint']['sampled_peak']['pss_bytes']/2**20)]
    for row, (values, make_key, xlabel, labels) in enumerate(slices):
        for col, (ylabel, extract) in enumerate(metrics):
            ax = axes[row, col]
            peak = 0
            for mode, label, color, marker, line in [
                ('cxl_bounce', 'CXL + DRAM staging', '#b34532', 's', '--'),
                ('cxl_direct', 'Direct registered CXL', '#1765a3', 'o', '-')]:
                samples = np.array([[extract(s) for s in raw[make_key(x), mode]] for x in values])
                med = np.median(samples, axis=1)
                peak = max(peak, samples.max())
                bounds = np.array([med-samples.min(axis=1), samples.max(axis=1)-med])
                ax.errorbar(range(len(values)), med, yerr=bounds, color=color, marker=marker,
                            linestyle=line, markersize=3.5, linewidth=1.1, capsize=2, label=label)
            ax.set_xticks(range(len(values)), labels)
            ax.set_xlabel(xlabel); ax.set_ylabel(ylabel)
            ax.set_ylim(0, peak*1.15); ax.grid(axis='y', alpha=.2)
            ax.spines[['top', 'right']].set_visible(False)
            ax.text(.02, .96, chr(97+row*3+col)+')', transform=ax.transAxes, va='top')
    handles, labels = axes[0,0].get_legend_handles_labels()
    fig.legend(handles, labels, loc='outside upper center', ncol=2, frameon=False)
    args.output.mkdir(parents=True, exist_ok=True)
    for suffix in ('pdf', 'png'):
        fig.savefig(args.output/('qwen-bounce-cpu-memory.'+suffix), dpi=220)
    plt.close(fig)
    export_footprint(args.output, raw)
    (args.output/'figure-evidence.json').write_text(json.dumps({
        'campaign_status': state['status'], 'qualified_pairs_used': len(required),
        'sources_sha256': sources, 'security': state['security'],
        'vm_vcpu_measurement': False, 'generation_tokens': 128, 'batch': 1,
        'statistic': 'median of 3 measured repetitions; error bars are observed min/max, not confidence intervals',
        'cpu_cost': 'Inference process CPU, including worker waiting; not pure copy cost or total host CPU overhead. Active/passive waiting controls are separate experiments.',
        'performance_figure': 'Top: prompt 512, host cores 1/2/4/8/16. Bottom: 4-core host budget, prompt 512/2K/8K/32K. Both batch 1 and 128 generated tokens.',
        'memory': 'Process RSS/PSS sampled every 200 ms; exact CXL/staging/scratch allocations and GPU allocator peaks reported separately. Counters overlap and must not be summed. PSS is not a host-DRAM-only measurement.',
        'footprint_figure': '4-core host budget, batch 1, 128 generated tokens; 4 complete prompt-length pairs. Overlapping curves mean identical allocation sizes.',
        'footprint_csv': 'Separate memory counters in MiB, medians over 3 measured repetitions, for all 8 qualified pairs in the two figure slices.',
        'scope': 'two complete slices from the larger matrix; does not claim the entire matrix completed'
    }, indent=2)+'\n')


if __name__ == '__main__':
    main()
