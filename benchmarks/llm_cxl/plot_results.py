#!/usr/bin/env python3
"""Export paper figures from complete, correctness-qualified CPU/length slices."""
import argparse
import hashlib
import json
from pathlib import Path

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np

from summarize import summarize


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
               'Prompt tokens (4-core host budget)', ['512', '2K', '8K', '32K'])]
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
               ('Sampled peak process PSS (MiB)', lambda s: s['memory_footprint']['sampled_peak']['pss_bytes']/2**20)]
    for row, (values, make_key, xlabel, labels) in enumerate(slices):
        for col, (ylabel, extract) in enumerate(metrics):
            ax = axes[row, col]
            for mode, label, color, marker, line in [
                ('cxl_bounce', 'CXL + DRAM staging', '#b34532', 's', '--'),
                ('cxl_direct', 'Direct registered CXL', '#1765a3', 'o', '-')]:
                samples = np.array([[extract(s) for s in raw[make_key(x), mode]] for x in values])
                med = np.median(samples, axis=1)
                bounds = np.array([med-samples.min(axis=1), samples.max(axis=1)-med])
                ax.errorbar(range(len(values)), med, yerr=bounds, color=color, marker=marker,
                            linestyle=line, markersize=3.5, linewidth=1.1, capsize=2, label=label)
            ax.set_xticks(range(len(values)), labels)
            ax.set_xlabel(xlabel); ax.set_ylabel(ylabel)
            ax.set_ylim(bottom=0); ax.grid(axis='y', alpha=.2)
            ax.spines[['top', 'right']].set_visible(False)
            ax.text(.02, .96, chr(97+row*3+col)+')', transform=ax.transAxes, va='top')
    handles, labels = axes[0,0].get_legend_handles_labels()
    fig.legend(handles, labels, loc='outside upper center', ncol=2, frameon=False)
    args.output.mkdir(parents=True, exist_ok=True)
    for suffix in ('pdf', 'png'):
        fig.savefig(args.output/('qwen-bounce-cpu-memory.'+suffix), dpi=220)
    plt.close(fig)
    (args.output/'figure-evidence.json').write_text(json.dumps({
        'campaign_status': state['status'], 'qualified_pairs_used': len(required),
        'sources_sha256': sources, 'security': state['security'],
        'vm_vcpu_measurement': False, 'generation_tokens': 128, 'batch': 1,
        'statistic': 'median of 3 measured repetitions; error bars are observed min/max, not confidence intervals',
        'memory': 'process PSS sampled every 200 ms; CXL mapping and GPU memory are separate counters',
        'scope': 'two complete slices from the larger matrix; does not claim the entire matrix completed'
    }, indent=2)+'\n')


if __name__ == '__main__':
    main()
