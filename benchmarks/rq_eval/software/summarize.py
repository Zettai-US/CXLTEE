#!/usr/bin/env python3
"""Validate complete software pairs and derive plots only from recorded samples."""
import argparse,csv,hashlib,json,statistics
from pathlib import Path
import numpy as np

PATHS=('software_direct','software_bounce')
PROMPTS=(512,2048,8192,32768,65536,131072)
NPROBES=(1,4,16,64,256)
POINTS=list(dict.fromkeys([(s,1) for s in (4096,65536,1048576,16777216)]+[(1048576,d) for d in (1,2,4,8)]))

def derive(root,partial=False):
    hashes={};rows=[];missing=[];platforms=set()
    def record(p):
        with p.open('rb') as f:hashes[str(p.relative_to(root))]=hashlib.file_digest(f,'sha256').hexdigest()
    def load(name):
        p=root/(name+'.json')
        if not p.exists():return None
        data=json.loads(p.read_text())
        if data.get('status')!='COMPLETE_REQUIRES_PAIR_COMPARISON':raise ValueError(f'{name}: incomplete/invalid run')
        assert data['fpga_involved'] is False
        platform=data['platform'];assert platform['cvm']=='tdx' and platform['confidential_compute']['CC State']=='ON'
        assert platform['confidential_compute']['CC GPUs Ready State']=='Ready'
        platforms.add((platform['guest_boot_id'],platform['gpu'],platform['gpu_admission_receipt_sha256']))
        record(p)
        return data
    def matched(names,quota):
        pair=[load(name) for name in names]
        if any(d is None for d in pair):missing.extend(names);return None
        a,b=pair
        for key in ('guest_boot_id','gpu','gpu_admission_receipt_sha256','cpu_affinity'):
            assert a['platform'][key]==b['platform'][key],(names,key)
        assert all(d['host_accounting']['total_qemu_vcpu_quota']==quota for d in pair)
        return pair
    for prompt in PROMPTS:
        names=[f'qwen-p{prompt}-{p}' for p in PATHS];pair=matched(names,4)
        if pair is None:continue
        if not all(d.get('warmup_prompt_tokens')==prompt and d.get('warmup_capacity_tokens')==prompt+128 for d in pair):
            if partial:missing.extend(names);continue
            raise ValueError('Qwen full-shape warmup not established: '+str(names))
        assert pair[0]['input_sha256']==pair[1]['input_sha256'] and pair[0]['token_sha256']==pair[1]['token_sha256']
        assert pair[0]['model_config_sha256']==pair[1]['model_config_sha256']
        if partial and any(not (root/(name+'.stages.json')).exists() for name in names):
            missing.extend(names);continue
        for name,mode,d in zip(names,PATHS,pair):
            assert d['prompt']==prompt and d['generate']==128 and d['batch']==1 and len(d['token_latency_ms'])==127
            assert hashlib.sha256(np.asarray(d['tokens'],dtype='<i8').tobytes()).hexdigest()==d['token_sha256']
            assert np.isclose(d['tokens_per_s'],128/d['total_s'])
            assert np.isclose(d['cpu_ms_per_token'],d['process_cpu_ms']/128)
            assert sum(x['wall_ns'] for x in d['transfer']['stages'].values())<=d['total_s']*1e9
            p=root/(name+'.stages.json');spans=json.loads(p.read_text());record(p)
            assert len(spans)==36*128
            for layer in range(36):
                selected=[s for s in spans if s['layer']==layer]
                assert [s['prefix'] for s in selected]==list(range(prompt,prompt+128))
                assert all(s['end_ns']>s['start_ns'] for s in selected)
            rows.append(dict(kind='qwen',point=prompt,path=mode,throughput=d['tokens_per_s'],latency_ms=d['ttft_ms'],cpu_ms=d['cpu_ms_per_token'],
                tpot_median_ms=statistics.median(d['token_latency_ms']),gpu_bytes=d['peak_gpu_allocated_bytes'],rss_bytes=d['process_peak_rss_bytes'],
                encrypted_bytes=d['transfer']['encrypted_kv_bytes'],tag_bytes=d['transfer']['tag_bytes'],pinned_bytes=d['transfer']['pinned_staging_bytes'],
                bounce_bytes=d['transfer']['extra_private_bounce_bytes'],stages=d['transfer']['stages'],total_s=d['total_s'],
                total_copy_bytes=d['transfer']['stages'].get('explicit_cpu_bounce_copy',{}).get('bytes',0)))
    for probe in NPROBES:
        names=[f'ann-n{probe}-{p}' for p in PATHS];pair=matched(names,4)
        if pair is None:continue
        if partial and any(not (root/(name+'.output.npy')).exists() for name in names):missing.extend(names);continue
        for key in ('index_sha256','query_sha256','output_sha256'):assert pair[0][key]==pair[1][key]
        for name,mode,d in zip(names,PATHS,pair):
            assert d['nprobe']==probe and d['query_count']==1024 and len(d['samples'])==32 and d['cpu_reference_distances_agree']
            output=np.load(root/(name+'.output.npy'));assert output.shape==(1024,10)
            assert hashlib.sha256(output.tobytes()).hexdigest()==d['output_sha256']
            record(root/(name+'.output.npy'))
            assert len({s['query_offset'] for s in d['samples']})==32
            assert all(s['end_ns']>s['start_ns'] and s['cpu_ns']>=0 for s in d['samples'])
            rows.append(dict(kind='ann',point=probe,path=mode,throughput=d['queries_per_s'],steady_throughput=d['steady_queries_per_s'],
                latency_ms=statistics.median((s['end_ns']-s['start_ns'])/1e6 for s in d['samples']),cpu_ms=d['cpu_ms_per_query'],
                recall=d['recall_at_10'],gpu_bytes=d['peak_gpu_allocated_bytes'],rss_bytes=d['peak_process_rss_bytes'],pinned_bytes=d['pinned_staging_bytes'],
                encrypted_bytes=d['encrypted_index_bytes'],tag_bytes=d['tag_bytes'],bounce_bytes=d['extra_bounce_bytes'],stages=d['stages'],
                total_copy_bytes=sum(s['extra_copy_bytes'] for s in d['samples'])))
    for size,depth in POINTS:
        names=[f'transfer-b{size}-d{depth}-{p}' for p in PATHS];pair=matched(names,8)
        if pair is None:continue
        if not all(d.get('collector_schema')==2 for d in pair):
            if partial:missing.extend(names);continue
            raise ValueError('Missing interface/queue timestamps: '+str(names))
        if partial and any(not (root/(name+'.operations.jsonl')).exists() for name in names):missing.extend(names);continue
        assert pair[0]['total_useful_bytes']==pair[1]['total_useful_bytes']
        for name,mode,d in zip(names,PATHS,pair):
            assert d['record_bytes']==4096 and d['parameters']['size']==size and d['parameters']['depth']==depth
            assert d['measured_seconds']>=30
            n=d['window']['requested_operations'];assert d['window']['successful_operations']==n and not d['window']['failed']
            lat=[];stage={};seen=set();useful=0;copied=0
            p=root/(name+'.operations.jsonl')
            with p.open() as f:
                for line in f:
                    s=json.loads(line)
                    assert s['status']=='SOFTWARE_CC_ROUNDTRIP_VERIFIED'
                    if s['phase']!='measured':continue
                    assert s['index'] not in seen;seen.add(s['index']);useful+=s['requested_useful_bytes'];copied+=s['extra_cpu_copy_bytes']
                    elapsed=s['interface_latency_ns'];assert elapsed>0
                    assert elapsed==s['executor_wait_ns']+s['end_ns']-s['start_ns']+s['completion_collection_wait_ns']
                    assert all(value>=0 for value in s['stages_ns'].values())
                    assert sum(s['stages_ns'].values())<=s['end_ns']-s['start_ns']
                    assert s['h2d_payload_bytes']==s['d2h_payload_bytes']==s['requested_useful_bytes']==size
                    assert s['k1_tag_bytes']==size//4096*16
                    assert s['extra_cpu_copy_bytes']==(size if mode==PATHS[1] else 0)
                    assert 1<=s['interface_requests_after_submit']<=depth
                    lat.append(elapsed/1e6)
                    for key,value in s['stages_ns'].items():stage[key]=stage.get(key,0)+value
                    for key in ('executor_wait','completion_collection_wait'):stage[key]=stage.get(key,0)+s[key+'_ns']
            assert seen==set(range(n)) and useful==d['total_useful_bytes']==n*size
            record(p)
            assert np.isclose(d['useful_GB_per_s'],useful/d['measured_seconds']/1e9)
            rows.append(dict(kind='transfer',size=size,depth=depth,path=mode,throughput=d['useful_GB_per_s'],latency_ms=statistics.median(lat),
                latency_p95_ms=float(np.percentile(lat,95)),cpu_ms=d['process_cpu_ms']/n,operations=n,
                gpu_bytes=d['gpu_allocated_payload_bytes'],pinned_bytes=d['pinned_allocated_bytes'],bounce_bytes=d['extra_bounce_allocated_bytes'],
                mean_latency_ms=float(np.mean(lat)),stages_mean_ms={k:v/n/1e6 for k,v in stage.items()},
                total_copy_bytes=copied,total_useful_bytes=useful,window_seconds=d['measured_seconds']))
    if missing and not partial:raise ValueError('Missing completed pairs: '+', '.join(missing))
    security=json.loads((root/'security.json').read_text()) if (root/'security.json').exists() else None
    if not partial or security is not None:
        assert len(platforms)==1,'Campaign changed GPU, VM boot, or admission identity'
        controls=[json.loads((root/(f'control-qwen-p512-{mode}.json')).read_text()) for mode in ('gpu_reference',)+PATHS]
        assert len({c['token_sha256'] for c in controls})==1
        assert all(c['generate']==8 and c['status']=='COMPLETE_REQUIRES_PAIR_COMPARISON' for c in controls)
        assert all((c['platform']['guest_boot_id'],c['platform']['gpu'],c['platform']['gpu_admission_receipt_sha256']) in platforms for c in controls)
        for mode in PATHS:
            full=json.loads((root/(f'qwen-p512-{mode}.json')).read_text())
            assert full['input_sha256']==controls[0]['input_sha256']
            assert full['tokens'][0][:8]==controls[0]['tokens'][0], 'Measured Qwen prefix differs from GPU-resident control'
        assert security and len(security['cases'])==8
        assert security['status']=='SOFTWARE_CASES_RECORDED_WITH_EXPLICIT_COVERAGE_LIMITS'
        assert [c['case_id'] for c in security['cases']]==['k1_tag','k2_tag','replay','stale_generation','cross_session','reset_during_write','revoke_pending_gpu','early_slot_reuse']
        sp=security['platform']
        assert (sp['guest_boot_id'],sp['gpu'],sp['gpu_admission_receipt_sha256']) in platforms
        assert sp['confidential_compute']['CC State']=='ON'
        assert security['cases'][1]['status']=='UNSUPPORTED'
        assert all(c.get('next_valid_request_completed') is True for c in security['cases'] if c['status']!='UNSUPPORTED')
        assert all(c.get('output_gate_checked') and c['valid_output_exposed'] is False and c['premature_slot_reuse'] is False for c in security['cases'] if c['status']!='UNSUPPORTED')
        for c in security['cases'][-2:]:
            if c['status']=='SOFTWARE_CASE_OBSERVED':
                assert c['gpu_pending_observed']
                assert c['stream_query_before_injection']==c['stream_query_after_injection']==600
                assert c['gpu_consumer']['kernel_output_matches_independent_reference']
            else:
                assert c['status']=='GPU_PENDING_NOT_OBSERVED_SOFTWARE_GATE_ONLY'
                assert c['gpu_pending_observed'] is False
        for p in root.glob('*.json'):record(p)
        for p in root.glob('*.stages.json'):record(p)
    return dict(scope='Software-only TD private memory and GPU CC-on; no FPGA or CXL result',rows=rows,security=security,
        completed_performance_runs=len(rows),requested_performance_runs=36,missing=missing,source_sha256=hashes,
        confidence='One measurement per configuration; no between-run confidence interval',path_order='direct then bounce; no randomized trial claim')


def plots(data,dest,style_dir):
    import sys
    sys.path.insert(0,str(style_dir));from figstyle import style,TEXT,RUST,TEAL
    style();import matplotlib.pyplot as plt
    from matplotlib.ticker import FuncFormatter
    colors={'software_direct':TEAL,'software_bounce':RUST};labels={'software_direct':'CPU direct + vendor CC','software_bounce':'CPU bounce + vendor CC'}
    rows=data['rows'];dest.mkdir(parents=True,exist_ok=True)
    def draw(ax,subset,xkey,ykey,xlabel,ylabel,log=True,log_y=False):
        for mode in PATHS:
            points=sorted([r for r in subset if r['path']==mode],key=lambda x:x[xkey])
            ax.plot([r[xkey] for r in points],[r[ykey] for r in points],label=labels[mode],color=colors[mode],
                    marker='o' if mode==PATHS[0] else 's',markersize=3,linewidth=1,linestyle='-' if mode==PATHS[0] else '--',
                    markerfacecolor=colors[mode] if mode==PATHS[0] else 'white')
        if log:ax.set_xscale('log',base=2)
        ax.set_xlabel(xlabel);ax.set_ylabel(ylabel)
        values=[r[ykey] for r in subset]
        if log_y and values:
            assert min(values)>0
            ax.set_yscale('log');ax.set_ylim(min(values)/1.3,max(values)*1.3)
            ax.yaxis.set_major_formatter(FuncFormatter(lambda value,position:f'{value:g}'))
        else:ax.set_ylim(0,1.15*max(values,default=1))
        ax.minorticks_off()
    def finish(fig,name):
        handles,ls=fig.axes[0].get_legend_handles_labels();fig.legend(handles,ls,loc='upper center',ncol=2,bbox_to_anchor=(.5,1.01))
        fig.tight_layout(rect=(0,0,1,.94));fig.savefig(dest/(name+'.pdf'));fig.savefig(dest/(name+'.png'),dpi=220);plt.close(fig)
    fig,axes=plt.subplots(2,3,figsize=(TEXT,3.35))
    for i,kind in enumerate(('qwen','ann')):
        for j,(metric,label) in enumerate((('throughput','Tokens/s' if kind=='qwen' else 'Queries/s'),('latency_ms','TTFT (ms)' if kind=='qwen' else 'Median batch latency (ms)'),('cpu_ms','CPU ms/token' if kind=='qwen' else 'CPU ms/query'))):
            ax=axes[i,j];draw(ax,[r for r in rows if r['kind']==kind],'point',metric,'Prompt tokens' if kind=='qwen' else 'nprobe',label,log_y=kind=='qwen')
            ticks=PROMPTS if kind=='qwen' else NPROBES;ax.set_xticks(ticks,('512','2K','8K','32K','64K','128K') if kind=='qwen' else list(map(str,ticks)))
            if kind=='qwen' and j==0:
                waiting=[p for p in PROMPTS if not any(r['kind']=='qwen' and r['point']==p for r in rows)]
                if waiting:ax.text(.98,.96,'Pending: '+', '.join(f'{p//1024}K' for p in waiting),transform=ax.transAxes,ha='right',va='top',fontsize=6,color='#666666')
    finish(fig,'rq1-software')
    fig,axes=plt.subplots(2,3,figsize=(TEXT,3.35))
    for i in range(2):
        subset=[r for r in rows if r['kind']=='transfer' and (r['depth']==1 if i==0 else r['size']==1048576)]
        for j,(metric,label) in enumerate((('throughput','Useful GB/s'),('latency_ms','Median latency (ms)'),('cpu_ms','CPU ms/transfer'))):
            ax=axes[i,j];draw(ax,subset,'size' if i==0 else 'depth',metric,'Transfer bytes' if i==0 else 'Outstanding interface requests',label,i==0,log_y=i==0)
            ax.set_xticks((4096,65536,1048576,16777216) if i==0 else (1,2,4,8),('4 KiB','64 KiB','1 MiB','16 MiB') if i==0 else ('1','2','4','8'))
    finish(fig,'rq3-software')
    fig,axes=plt.subplots(1,2,figsize=(TEXT,2.35))
    palettes=['#176B87','#3F879C','#BC4B30','#CDB894','#7A8994','#BAC4CC','#E2D9CF','#666666']
    for panel,(kind,point) in enumerate((('transfer',1048576),('qwen',8192))):
        selected=[r for r in rows if r['kind']==kind and (r['size']==point and r['depth']==1 if kind=='transfer' else r['point']==point)]
        if len(selected)!=2:continue
        if kind=='transfer':
            names=['k1_seal','k1_open','extra_cpu_copy','vendor_api','gpu_drain','other']
            names_labels=['K1 seal','K1 auth/open','Copy / publish','Vendor APIs','GPU drain','Check / scheduler']
            values=[]
            for r in selected:
                s=dict(r['stages_mean_ms']);s['vendor_api']=s['h2d_api']+s['d2h_api']
                s['other']=max(0,r['mean_latency_ms']-sum(s[k] for k in names[:-1]));values.append(s)
        else:
            names=['k1_seal','k1_authenticate_decrypt','explicit_cpu_bounce_copy','vendor_h2d_and_drain','kv_export_and_drain','other']
            names_labels=['K1 seal','K1 auth/open','Explicit copy','H2D + drain','KV export + drain','Model / other']
            values=[{k:v['wall_ns']/128/1e6 for k,v in r['stages'].items()}|{'other':max(0,(r['total_s']*1e9-sum(v['wall_ns'] for v in r['stages'].values()))/128/1e6)} for r in selected]
        ax=axes[panel];bottom=np.zeros(2)
        for i,(name,label) in enumerate(zip(names,names_labels)):
            v=[r.get(name,0) for r in values]
            ax.bar([0,1],v,bottom=bottom,label=label,color=palettes[i],width=.55,
                   hatch=['','///','..','xx','\\\\','++'][i],edgecolor='#444444',linewidth=.35)
            bottom+=v
        ax.set_xticks([0,1],[r['path'].replace('software_','') for r in selected]);ax.set_ylabel('Mean ms/transfer' if kind=='transfer' else 'Mean ms/output token')
        ax.set_title('1 MiB, depth 1' if kind=='transfer' else 'Qwen, 8K prompt');ax.legend(loc='upper center',bbox_to_anchor=(.5,-.15),ncol=2,fontsize=6)
    fig.tight_layout();fig.savefig(dest/'rq2-software.pdf');fig.savefig(dest/'rq2-software.png',dpi=220);plt.close(fig)


def paper_text(data,dest):
    assert data['security']
    dest.mkdir(parents=True,exist_ok=True)
    rows=data['rows']
    def pairs(kind):
        group={}
        for r in rows:
            if r['kind']==kind:group.setdefault(r.get('point',(r.get('size'),r.get('depth'))),{})[r['path']]=r
        return list(group.values())
    def ratios(kind,key):return [p[PATHS[0]][key]/p[PATHS[1]][key] for p in pairs(kind)]
    q=ratios('qwen','throughput');ac=ratios('ann','throughput')
    cpu=ratios('qwen','cpu_ms');ann=[r for r in rows if r['kind']=='ann']
    last_prompt=max(r['point'] for r in rows if r['kind']=='qwen')
    longest={r['path']:r for r in rows if r['kind']=='qwen' and r['point']==last_prompt}
    qcount=sum(r['kind']=='qwen' for r in rows)
    pending=[p for p in PROMPTS if not any(r['kind']=='qwen' and r['point']==p for r in rows)]
    status='\\relax\n'
    if pending:
        status=(r'\noindent\textbf{Interim measurements.} '+f'{data["completed_performance_runs"]} of 36 software performance runs are validated. '+
                'Qwen '+', '.join(f'{p:,}' for p in pending)+'-token points are still running and are omitted from the curves.\n\n')
    (dest/'campaign-status.tex').write_text(status.rstrip()+'\n')
    text=(r'\paragraph{Observed results.} '+
        f'The {qcount} completed Qwen and {len(ann)} ANN runs have matching outputs within each pair. '+
        f'The observed direct/bounce throughput ratio spans {min(q):.3f}--{max(q):.3f}'+r'$\times$ for Qwen and '+
        f'{min(ac):.3f}--{max(ac):.3f}'+r'$\times$ for ANN. '+
        f'Qwen direct/bounce guest CPU cost ratios span {min(cpu):.3f}--{max(cpu):.3f}'+r'$\times$. '+
        f'At {last_prompt:,} prompt tokens, median inter-token latencies are {longest[PATHS[0]]["tpot_median_ms"]:.1f} and {longest[PATHS[1]]["tpot_median_ms"]:.1f} ms, respectively. '+
        f'ANN Recall@10 ranges from {min(r["recall"] for r in ann):.3f} to {max(r["recall"] for r in ann):.3f} across nprobe, '
        'with identical recall and search outputs for each matched pair. These are software-copy observations on one machine, '
        'not statistical bounds or an FPGA acceleration result.\n\n')
    slower=[(p[PATHS[0]]['point'],p[PATHS[0]]['throughput']/p[PATHS[1]]['throughput'])
            for p in pairs('qwen') if p[PATHS[0]]['throughput']<p[PATHS[1]]['throughput']]
    if slower:
        point,ratio=min(slower,key=lambda item:item[1])
        text+=f'At {point:,} prompt tokens, direct throughput is {(1-ratio)*100:.1f}\\% lower than bounce. This single fixed-order campaign does not isolate the cause.\n\n'
    if pending:
        text+=r'\textbf{Measurement in progress:} '+', '.join(f'{p:,}' for p in pending)+'-token Qwen points remain pending. The figure contains only completed paired runs; no unmeasured point is estimated.\n\n'
    text+=r'''\begin{table}[t]
\centering\small
\caption{RQ1 memory observations (GiB); overlapping columns must not be
added. RSS is the larger whole-process peak and GPU the larger timed
PyTorch peak of each pair. K1 counts ciphertext payload (tags are retained
separately). Pinned input is common; extra storage is bounce-only.
Driver-private staging is unobservable.}
\label{tab:software-memory}
\begin{tabular}{@{}lrrrrr@{}}
\toprule
Point & K1 & RSS & GPU & Pinned & Extra \\
\midrule
'''
    for kind,point,label in [('qwen',512,'Qwen 512'),('qwen',8192,'Qwen 8K'),('qwen',last_prompt,f'Qwen {last_prompt//1024}K'),('ann',256,'ANN 256')]:
        rr=[r for r in rows if r['kind']==kind and r['point']==point];b=next(r for r in rr if r['path']==PATHS[1])
        text+=f'{label} & {b["encrypted_bytes"]/2**30:.3f} & {max(r["rss_bytes"] for r in rr)/2**30:.3f} & {max(r["gpu_bytes"] for r in rr)/2**30:.3f} & {b["pinned_bytes"]/2**30:.3f} & {b["bounce_bytes"]/2**30:.3f}'+r' \\'+'\n'
    text+=r'\bottomrule\end{tabular}\end{table}'+'\n'
    (dest/'rq1-results.tex').write_text(text)
    tr=[r for r in rows if r['kind']=='transfer']
    large={r['path']:r for r in tr if r['size']==16777216 and r['depth']==1}
    depth=[]
    for mode in PATHS:
        a=next(r for r in tr if r['size']==1048576 and r['depth']==1 and r['path']==mode)
        b=next(r for r in tr if r['size']==1048576 and r['depth']==8 and r['path']==mode)
        depth.append(b['throughput']/a['throughput'])
    text=(r'\paragraph{Observed sensitivity.} '+
        f'At 16 MiB/depth one, direct and bounce deliver {large[PATHS[0]]["throughput"]:.3f} and {large[PATHS[1]]["throughput"]:.3f} GB/s of verified useful payload. '
        f'Increasing 1-MiB interface depth from one to eight changes throughput by {depth[0]:.3f}'+r'$\times$ and '+f'{depth[1]:.3f}'+r'$\times$, respectively. '+
        f'The fourteen accepted windows last {min(r["window_seconds"] for r in tr):.1f}--{max(r["window_seconds"] for r in tr):.1f} seconds. '
        'Latency includes executor waiting and completion collection. Earlier service-only traces and short windows are retained as invalid attempts; '
        'only complete interface traces enter this figure. More outstanding requests can overlap work but also add waiting; '
        'these measurements do not imply additional FPGA engines.\n')
    (dest/'rq3-results.tex').write_text(text)
    names={'k1_tag':'K1 tag','k2_tag':'Native K2 tag','replay':'Consumed replay','stale_generation':'Old generation',
           'cross_session':'Cross-session','reset_during_write':'CPU writer reset','revoke_pending_gpu':'Revoke pending GPU','early_slot_reuse':'Early slot reuse'}
    boundaries={'k1_tag':'K1 auth','replay':'replay check','stale_generation':'epoch check',
                'cross_session':'session check','reset_during_write':'stale publish',
                'revoke_pending_gpu':'revoke gate','early_slot_reuse':'slot gate'}
    table=r'''\begin{table}[t]
\centering\small
\caption{RQ4 software cases. Rejection is a software-path
outcome, not FPGA fault coverage. GPU-dependent cases require a pending
request observation. Recovery is the next legal request, including its
authenticated GPU roundtrip. No accepted case exposed valid output or reused
an undrained slot.}
\label{tab:software-faults}
\begin{tabular}{@{}llr@{}}
\toprule
Injection & Outcome / boundary & Recovery (ms) \\
\midrule
'''
    for c in data['security']['cases']:
        if c['status']=='UNSUPPORTED':status='Unsupported';recovery='---'
        else:
            assert c['expected_rejection'] and c['valid_output_exposed'] is False and c['premature_slot_reuse'] is False
            status='Gate only' if c['status']=='GPU_PENDING_NOT_OBSERVED_SOFTWARE_GATE_ONLY' else 'Reject: '+boundaries[c['case_id']]
            recovery=f'{c["recovery_ns"]/1e6:.2f}'
        # Preserve the manuscript's choice to omit the unexecuted native case
        # from the table; the coverage paragraph below still reports it.
        prefix='% ' if c['status']=='UNSUPPORTED' else ''
        table+=prefix+f'{names[c["case_id"]]} & {status} & {recovery}'+r' \\'+'\n'
    table+=r'\bottomrule\end{tabular}\end{table}'+'\n'
    observed=sum(c['status']=='SOFTWARE_CASE_OBSERVED' for c in data['security']['cases'])
    gates=sum(c['status']=='GPU_PENDING_NOT_OBSERVED_SOFTWARE_GATE_ONLY' for c in data['security']['cases'])
    table+=f'Of eight requested cases, {observed} have an observed software injection and one native K2 injection is unsupported. '
    if gates:
        table+=f'The remaining {gates} attempts observed only software gating because GPU work had already completed; they do not establish pending-GPU coverage. Each software injection was attempted once.\n'
    else:
        table+='Two initial attempts did not observe pending GPU work and are archived separately. Only these two cases were repeated with a bounded GPU consumer and queries bracketing the injection; each supported row reports one qualified observation.\n'
    (dest/'security-table.tex').write_text(table)


def main():
    p=argparse.ArgumentParser();p.add_argument('--results',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
    p.add_argument('--style-dir',type=Path,required=True);p.add_argument('--allow-partial',action='store_true')
    p.add_argument('--paper-dir',type=Path);a=p.parse_args()
    d=derive(a.results,a.allow_partial);a.out.mkdir(parents=True,exist_ok=True);(a.out/'summary.json').write_text(json.dumps(d,indent=2)+'\n');plots(d,a.out,a.style_dir)
    fields=['kind','point','size','depth','path','throughput','latency_ms','latency_p95_ms','cpu_ms','gpu_bytes','rss_bytes','pinned_bytes','bounce_bytes','encrypted_bytes','tag_bytes','recall','tpot_median_ms','total_copy_bytes','total_useful_bytes','operations','window_seconds']
    with (a.out/'software-results.csv').open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=fields,extrasaction='ignore',lineterminator='\n');writer.writeheader();writer.writerows(d['rows'])
    if a.paper_dir:paper_text(d,a.paper_dir)
    print(d['scope']);print('completed:',d['completed_performance_runs'],'/ 36')

if __name__=='__main__':main()
