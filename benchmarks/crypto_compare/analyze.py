#!/usr/bin/env python3
"""Validate complete CPU/RTL samples and create publication vector figures."""
import argparse
import json
from collections import defaultdict
from pathlib import Path
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np

p = argparse.ArgumentParser()
p.add_argument('results', type=Path)
p.add_argument('--figures', type=Path, required=True)
a = p.parse_args()
cpu = [json.loads(line) for line in (a.results / 'cpu.jsonl').read_text().splitlines()]
rtl = [json.loads(line) for line in (a.results / 'rtl.jsonl').read_text().splitlines()]
assert len(cpu) == 720 and len(rtl) == 80
expected = {(n, aad, op) for n in (256, 1024, 4096, 16384, 65536) for aad in (0, 128) for op in ('encrypt', 'decrypt')}
cg, rg = defaultdict(list), defaultdict(list)
for row in cpu:
    assert row['verified'] and row['tag_and_cipher_tamper_rejected']
    assert row['wall_s'] >= .1 and row['iterations'] > 0
    cg[row['bytes'], row['aad_bytes'], row['operation']].append(row)
for row in rtl:
    assert row['verified']
    assert 0 < row['first_output_cycles'] <= row['tag_cycles'] <= row['done_cycles']
    if row['mutation']:
        assert row['authentication_rejected'] and row['operation'] == 'decrypt'
    else:
        assert not row['authentication_rejected']
        rg[row['bytes'], row['aad_bytes'], row['operation']].append(row)
assert set(cg) == set(rg) == expected
assert len([r for r in rtl if r['mutation'] == 1]) == 10
assert len([r for r in rtl if r['mutation'] == 2]) == 10
assert {(r['bytes'], r['aad_bytes'], r['mutation']) for r in rtl if r['mutation']} == {(n, aad, m) for n in (256,1024,4096,16384,65536) for aad in (0,128) for m in (1,2)}
summary = []
for key in sorted(expected):
    samples = cg[key]
    assert {(r['cohort'], r['sample']) for r in samples} == {(c, s) for c in range(3) for s in range(-2, 10)}
    assert len(samples) == 36 and len(rg[key]) == 3
    assert {r['repeat'] for r in rg[key]} == {0, 1, 2}
    assert len({r['done_cycles'] for r in rg[key]}) == 1
    measured = [r for r in samples if r['sample'] >= 0]
    ns = np.array([r['wall_s'] * 1e9 / r['iterations'] for r in measured])
    gbps = np.array([r['bytes'] * r['iterations'] / r['wall_s'] / 1e9 for r in measured])
    cycles = rg[key][0]['done_cycles']
    summary.append(dict(bytes=key[0], aad_bytes=key[1], operation=key[2], cpu_samples=30,
                        cpu_ns_median=float(np.median(ns)), cpu_ns_p10=float(np.percentile(ns,10)), cpu_ns_p90=float(np.percentile(ns,90)),
                        cpu_gbps_median=float(np.median(gbps)), rtl_cycles=cycles,
                        rtl_projection_325mhz_us=cycles/325,
                        rtl_projection_325mhz_gbps=key[0]*.325/cycles))
(a.results / 'summary.json').write_text(json.dumps({'status':'COMPONENT_MEASUREMENTS_VALIDATED', 'physical_fpga_measurement':False, 'cpu_measured_samples':600, 'cpu_warmups':120, 'rtl_positive_operations':60, 'rtl_negative_operations':20, 'rows':summary},indent=2)+'\n')
plt.rcParams.update({'font.family':'DejaVu Sans','font.size':8,'axes.labelsize':8,'axes.titlesize':9,'legend.fontsize':7,'pdf.fonttype':42,'ps.fonttype':42})
fig, axes = plt.subplots(1,2,figsize=(7.05,2.35),layout='constrained')
colors={'encrypt':'#0072B2','decrypt':'#D55E00'}
for op in ('encrypt','decrypt'):
    for aad in (0,128):
        rows=sorted([r for r in summary if r['operation']==op and r['aad_bytes']==aad],key=lambda r:r['bytes'])
        x=np.array([r['bytes'] for r in rows]);kw=dict(color=colors[op],marker='o' if aad==0 else 's',markersize=3,linestyle='-' if aad==0 else '--',linewidth=1.2,label=f'{op.capitalize()}, AAD {aad} B')
        y=np.array([r['cpu_ns_median'] for r in rows])/x
        axes[0].plot(x,y,**kw)
        axes[0].fill_between(x,np.array([r['cpu_ns_p10'] for r in rows])/x,np.array([r['cpu_ns_p90'] for r in rows])/x,color=colors[op],alpha=.10)
        axes[1].plot(x,[r['rtl_cycles']/r['bytes'] for r in rows],**kw)
for ax in axes:
    ax.set_xscale('log',base=2);ax.set_xticks([256,1024,4096,16384,65536],['256 B','1 KiB','4 KiB','16 KiB','64 KiB']);ax.set_xlabel('Payload per operation');ax.grid(axis='y',alpha=.25);ax.spines[['top','right']].set_visible(False);ax.set_ylim(bottom=0)
axes[0].set_title('(a) CPU measurement');axes[0].set_ylabel('ns / useful byte (lower is better)')
axes[1].set_title('(b) FPGA RTL simulation');axes[1].set_ylabel('Core cycles / useful byte')
axes[0].legend(frameon=False,ncol=1)
a.figures.mkdir(parents=True,exist_ok=True)
for ext in ('pdf','svg','png'):fig.savefig(a.figures/f'crypto-cpu-rtl.{ext}',dpi=220)
# Matplotlib SVG path lines may contain harmless trailing whitespace.
svg=a.figures/'crypto-cpu-rtl.svg'
svg.write_text('\n'.join(line.rstrip() for line in svg.read_text().splitlines())+'\n')
plt.close(fig)
lines=[r'\begin{tabular}{llrrr}',r'\toprule',r'Operation & AAD & CPU ($\mu$s) & RTL cycles & Est. ($\mu$s) \\',r'\midrule']
for row in summary:
    if row['bytes'] != 4096:continue
    lines.append(f"{row['operation'].capitalize()} & {row['aad_bytes']} B & {row['cpu_ns_median']/1000:.3f} & {row['rtl_cycles']:,} & {row['rtl_projection_325mhz_us']:.3f} "+r'\\')
lines += [r'\bottomrule',r'\end{tabular}']
(a.results / 'table.tex').write_text('\n'.join(lines)+'\n')
print(json.dumps({'validated':True,'four_kib':[r for r in summary if r['bytes']==4096]},indent=2))
