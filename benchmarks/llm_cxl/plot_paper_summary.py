#!/usr/bin/env python3
"""Six-panel paper summary from complete, matched Qwen experiment slices."""
import argparse
import hashlib
import json
from pathlib import Path
import statistics

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.lines import Line2D
import numpy as np


def required_configurations():
    return ({(p, g, 1, 4) for p in (512, 2048, 8192, 32768) for g in (128, 512)}
            | {(512, 128, 1, c) for c in (1, 2, 4, 8, 16)}
            | {(p, 128, b, 4) for p in (512, 2048) for b in (1, 4, 8)})


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('results', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    state = json.loads((args.results/'state.json').read_text())
    required = required_configurations()
    raw, hashes, tokens = {}, {}, {}
    for case in state['cases']:
        key = (case['prompt'], case['generate'], case['batch'], case['host_cpu_budget'])
        if key not in required or case['status'] != 'PAIRED_OUTPUT_VERIFIED':
            continue
        path = args.results/case['result']
        data = json.loads(path.read_text())
        samples = [s for s in data['samples'] if not s['warmup']]
        if len(samples) != 3 or {s['token_sha256'] for s in samples} != {case['token_sha256']}:
            raise ValueError('Invalid measured repetitions or token pairing')
        if (key, case['mode']) in raw:
            raise ValueError('Duplicate configuration/mode')
        raw[key, case['mode']] = samples
        tokens.setdefault(key, set()).add(case['token_sha256'])
        hashes[case['result']] = hashlib.sha256(path.read_bytes()).hexdigest()
    for key in required:
        if any((key, mode) not in raw for mode in ('gpu','dram_direct','cxl_bounce','cxl_direct')):
            raise ValueError('Incomplete four-mode configuration: '+str(key))
        if len(tokens[key]) != 1:
            raise ValueError('Outputs differ from matched GPU control')

    plt.rcParams.update({'font.family':'DejaVu Sans', 'font.size':7,
                         'axes.labelsize':7, 'axes.titlesize':7.5,
                         'legend.fontsize':6.5, 'pdf.fonttype':42, 'ps.fonttype':42})
    fig, axes = plt.subplots(2, 3, figsize=(7.0, 3.9), layout='constrained')
    styles = [('cxl_bounce','CXL + DRAM staging','#b34532','s'),
              ('cxl_direct','Direct registered CXL','#1765a3','o')]
    throughput = lambda s: s['output_tokens_per_s']
    cpu = lambda s: 1000*s['cpu_s_per_output_token']
    pss = lambda s: s['memory_footprint']['sampled_peak']['pss_bytes']/2**20
    staging = lambda s: s['transfers']['pinned_host_staging_bytes']/2**20

    def panel(ax, title, values, labels, xlabel, ylabel, series, metric, legendloc='upper right'):
        peak = 0
        for suffix, linestyle, make_key in series:
            for mode, label, color, marker in styles:
                data = np.array([[metric(s) for s in raw[make_key(v),mode]] for v in values])
                median = np.median(data, axis=1)
                bounds = np.array([median-data.min(axis=1),data.max(axis=1)-median])
                peak = max(peak, data.max())
                ax.errorbar(range(len(values)), median, yerr=bounds, color=color,
                            marker=marker, markersize=3, markerfacecolor='none',
                            linestyle=linestyle, linewidth=1.0, capsize=1.5,
                            label=label+' '+suffix)
        ax.set_title(title, loc='left')
        ax.set_xticks(range(len(values)),labels)
        ax.set_xlabel(xlabel); ax.set_ylabel(ylabel)
        ax.set_ylim(0, peak*1.18)
        ax.grid(axis='y',alpha=.18)
        ax.spines[['top','right']].set_visible(False)
        if len(series)>1:
            ax.legend([Line2D([],[],color='#333333',linestyle=ls) for _,ls,_ in series],
                      [name for name,_,_ in series],loc=legendloc,frameon=False,
                      handlelength=1.6,labelspacing=.25)

    prompts=[512,2048,8192,32768]; plabels=['512','2K','8K','32K']
    panel(axes[0,0],'(a) Request length',prompts,plabels,'Prompt tokens','Output tokens/s',
          [('128 generated','-',lambda p:(p,128,1,4)),
           ('512 generated',':',lambda p:(p,512,1,4))],throughput)
    panel(axes[0,1],'(b) CPU budget',[1,2,4,8,16],['1','2','4','8','16'],
          'Host physical cores','Output tokens/s',
          [('', '-',lambda c:(512,128,1,c))],throughput)
    panel(axes[0,2],'(c) Batch size',[1,4,8],['1','4','8'],'Batch size','Aggregate output tokens/s',
          [('512 prompt','-',lambda b:(512,128,b,4)),
           ('2K prompt',':',lambda b:(2048,128,b,4))],throughput,legendloc='upper left')
    panel(axes[1,0],'(d) Process CPU cost',[1,2,4,8,16],['1','2','4','8','16'],
          'Host physical cores','CPU ms/output token',
          [('', '-',lambda c:(512,128,1,c))],cpu)
    panel(axes[1,1],'(e) Process memory',prompts,plabels,'Prompt tokens','Peak process PSS (MiB)',
          [('', '-',lambda p:(p,128,1,4))],pss)
    panel(axes[1,2],'(f) Explicit host staging',prompts,plabels,'Prompt tokens','Pinned staging (MiB)',
          [('', '-',lambda p:(p,128,1,4))],staging)
    handles=[Line2D([],[],color=color,marker=marker,markerfacecolor='none',linewidth=1.1)
             for _,_,color,marker in styles]
    fig.legend(handles,[label for _,label,_,_ in styles],loc='outside upper center',
               ncol=2,frameon=False,fontsize=8)
    args.output.mkdir(parents=True,exist_ok=True)
    for suffix in ('pdf','png'):
        fig.savefig(args.output/('qwen-cxl-summary.'+suffix),dpi=250)
    plt.close(fig)

    med=lambda key,mode,field:statistics.median(field(s) for s in raw[key,mode])
    metrics={
      'QwenLengthSpeedupEightK':med((8192,128,1,4),'cxl_direct',throughput)/med((8192,128,1,4),'cxl_bounce',throughput),
      'QwenLengthSpeedupThirtyTwoK':med((32768,128,1,4),'cxl_direct',throughput)/med((32768,128,1,4),'cxl_bounce',throughput),
      'QwenBatchEightBounce':med((512,128,8,4),'cxl_bounce',throughput),
      'QwenBatchEightDirect':med((512,128,8,4),'cxl_direct',throughput),
      'QwenCpuOneBounce':med((512,128,1,1),'cxl_bounce',cpu),
      'QwenCpuSixteenBounce':med((512,128,1,16),'cxl_bounce',cpu),
      'QwenCpuSixteenDirect':med((512,128,1,16),'cxl_direct',cpu),
      'QwenStagingThirtyTwoK':med((32768,128,1,4),'cxl_bounce',staging),
    }
    (args.output/'metrics.tex').write_text('% Generated from qualified raw measurements.\n'+''.join(
        '\\newcommand{\\'+name+'}{'+format(value,'.2f' if 'Speedup' in name else '.1f')+'}\n'
        for name,value in metrics.items()))
    (args.output/'summary-evidence.json').write_text(json.dumps({
        'campaign_status':state['status'],'configurations':sorted(required),
        'qualified_configurations':len(required),'qualified_cases':len(hashes),
        'source_results_sha256':hashes,'plot_source_sha256':hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
        'statistics':'Median of 3 measured repetitions; whiskers observed min/max, not confidence intervals.',
        'security':state['security'],'vm_vcpu_measurement':False,
        'cpu_cost':'Process CPU including OpenMP waiting; excludes observer and whole-host CPU. Passive-policy control still pending.',
        'memory':'PSS sampled every 200 ms, may include DAX; exact staging separately counted. No sum of overlapping counters.',
        'scope':'16 complete configurations selected by predetermined slices, not the entire matrix. Four modes verified per configuration; two CXL paths plotted.',
        'metrics':metrics},indent=2)+'\n')


if __name__=='__main__':main()
