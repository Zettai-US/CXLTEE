#!/usr/bin/env python3
"""Validate complete software pairs and derive plots only from recorded samples."""
import argparse,hashlib,json,statistics
from pathlib import Path
import numpy as np

PATHS=('software_direct','software_bounce')
PROMPTS=(512,2048,8192,32768,65536,131072)
NPROBES=(1,4,16,64,256)
POINTS=list(dict.fromkeys([(s,1) for s in (4096,65536,1048576,16777216)]+[(1048576,d) for d in (1,2,4,8)]))

def derive(root,partial=False):
    hashes={};rows=[];missing=[]
    def load(name):
        p=root/(name+'.json')
        if not p.exists():return None
        data=json.loads(p.read_text())
        if data.get('status')!='COMPLETE_REQUIRES_PAIR_COMPARISON':raise ValueError(f'{name}: incomplete/invalid run')
        assert data['fpga_involved'] is False
        platform=data['platform'];assert platform['cvm']=='tdx' and platform['confidential_compute']['CC State']=='ON'
        assert platform['confidential_compute']['CC GPUs Ready State']=='Ready'
        hashes[p.name]=hashlib.sha256(p.read_bytes()).hexdigest()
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
        assert pair[0]['input_sha256']==pair[1]['input_sha256'] and pair[0]['token_sha256']==pair[1]['token_sha256']
        for mode,d in zip(PATHS,pair):
            assert d['prompt']==prompt and d['generate']==128 and d['batch']==1 and len(d['token_latency_ms'])==127
            assert hashlib.sha256(np.asarray(d['tokens'],dtype='<i8').tobytes()).hexdigest()==d['token_sha256']
            assert np.isclose(d['tokens_per_s'],128/d['total_s'])
            rows.append(dict(kind='qwen',point=prompt,path=mode,throughput=d['tokens_per_s'],latency_ms=d['ttft_ms'],cpu_ms=d['cpu_ms_per_token'],
                tpot_median_ms=statistics.median(d['token_latency_ms']),gpu_bytes=d['peak_gpu_allocated_bytes'],
                encrypted_bytes=d['transfer']['encrypted_kv_bytes'],pinned_bytes=d['transfer']['pinned_staging_bytes'],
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
            rows.append(dict(kind='ann',point=probe,path=mode,throughput=d['queries_per_s'],steady_throughput=d['steady_queries_per_s'],
                latency_ms=statistics.median((s['end_ns']-s['start_ns'])/1e6 for s in d['samples']),cpu_ms=d['cpu_ms_per_query'],
                recall=d['recall_at_10'],gpu_bytes=d['peak_gpu_allocated_bytes'],pinned_bytes=d['pinned_staging_bytes'],
                encrypted_bytes=d['encrypted_index_bytes'],bounce_bytes=d['extra_bounce_bytes'],stages=d['stages'],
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
                    lat.append(elapsed/1e6)
                    for key,value in s['stages_ns'].items():stage[key]=stage.get(key,0)+value
                    for key in ('executor_wait','completion_collection_wait'):stage[key]=stage.get(key,0)+s[key+'_ns']
            assert seen==set(range(n)) and useful==d['total_useful_bytes']==n*size
            with p.open('rb') as f:hashes[p.name]=hashlib.file_digest(f,'sha256').hexdigest()
            rows.append(dict(kind='transfer',size=size,depth=depth,path=mode,throughput=d['useful_GB_per_s'],latency_ms=statistics.median(lat),
                latency_p95_ms=float(np.percentile(lat,95)),cpu_ms=d['process_cpu_ms']/n,operations=n,
                gpu_bytes=d['gpu_allocated_payload_bytes'],pinned_bytes=d['pinned_allocated_bytes'],bounce_bytes=d['extra_bounce_allocated_bytes'],
                mean_latency_ms=float(np.mean(lat)),stages_mean_ms={k:v/n/1e6 for k,v in stage.items()},
                total_copy_bytes=copied,total_useful_bytes=useful,window_seconds=d['measured_seconds']))
    if missing and not partial:raise ValueError('Missing completed pairs: '+', '.join(missing))
    security=json.loads((root/'security.json').read_text()) if (root/'security.json').exists() else None
    if not partial:
        assert security and len(security['cases'])==8
        assert security['cases'][1]['status']=='UNSUPPORTED'
        assert all(c.get('next_valid_request_completed') is True for c in security['cases'] if c['status']!='UNSUPPORTED')
    return dict(scope='Software-only TD private memory and GPU CC-on; no FPGA or CXL result',rows=rows,security=security,
        completed_performance_runs=len(rows),requested_performance_runs=36,missing=missing,source_sha256=hashes,
        confidence='One measurement per configuration; no between-run confidence interval',path_order='direct then bounce; no randomized trial claim')


def plots(data,dest,style_dir):
    import sys
    sys.path.insert(0,str(style_dir));from figstyle import style,TEXT,RUST,TEAL
    style();import matplotlib.pyplot as plt
    colors={'software_direct':TEAL,'software_bounce':RUST};labels={'software_direct':'CPU direct + vendor CC','software_bounce':'CPU bounce + vendor CC'}
    rows=data['rows'];dest.mkdir(parents=True,exist_ok=True)
    def draw(ax,subset,xkey,ykey,xlabel,ylabel,log=True):
        for mode in PATHS:
            points=sorted([r for r in subset if r['path']==mode],key=lambda x:x[xkey])
            ax.plot([r[xkey] for r in points],[r[ykey] for r in points],label=labels[mode],color=colors[mode],
                    marker='o' if mode==PATHS[0] else 's',markersize=3,linewidth=1,linestyle='-' if mode==PATHS[0] else '--',
                    markerfacecolor=colors[mode] if mode==PATHS[0] else 'white')
        if log:ax.set_xscale('log',base=2)
        ax.set_xlabel(xlabel);ax.set_ylabel(ylabel)
        ax.set_ylim(0,1.15*max((r[ykey] for r in subset),default=1));ax.minorticks_off()
    def finish(fig,name):
        handles,ls=fig.axes[0].get_legend_handles_labels();fig.legend(handles,ls,loc='upper center',ncol=2,bbox_to_anchor=(.5,1.01))
        fig.tight_layout(rect=(0,0,1,.94));fig.savefig(dest/(name+'.pdf'));fig.savefig(dest/(name+'.png'),dpi=220);plt.close(fig)
    fig,axes=plt.subplots(2,3,figsize=(TEXT,3.35))
    for i,kind in enumerate(('qwen','ann')):
        for j,(metric,label) in enumerate((('throughput','Tokens/s' if kind=='qwen' else 'Queries/s'),('latency_ms','TTFT (ms)' if kind=='qwen' else 'Median batch latency (ms)'),('cpu_ms','CPU ms/token' if kind=='qwen' else 'CPU ms/query'))):
            ax=axes[i,j];draw(ax,[r for r in rows if r['kind']==kind],'point',metric,'Prompt tokens' if kind=='qwen' else 'nprobe',label)
            ticks=PROMPTS if kind=='qwen' else NPROBES;ax.set_xticks(ticks,('512','2K','8K','32K','64K','128K') if kind=='qwen' else list(map(str,ticks)))
    finish(fig,'rq1-software')
    fig,axes=plt.subplots(2,3,figsize=(TEXT,3.35))
    for i in range(2):
        subset=[r for r in rows if r['kind']=='transfer' and (r['depth']==1 if i==0 else r['size']==1048576)]
        for j,(metric,label) in enumerate((('throughput','Useful GB/s'),('latency_ms','Median latency (ms)'),('cpu_ms','CPU ms/transfer'))):
            ax=axes[i,j];draw(ax,subset,'size' if i==0 else 'depth',metric,'Transfer bytes' if i==0 else 'Outstanding interface requests',label,i==0)
            ax.set_xticks((4096,65536,1048576,16777216) if i==0 else (1,2,4,8),('4 KiB','64 KiB','1 MiB','16 MiB') if i==0 else ('1','2','4','8'))
    finish(fig,'rq3-software')
    fig,axes=plt.subplots(1,2,figsize=(TEXT,2.35))
    palettes=['#176B87','#3F879C','#BC4B30','#CDB894','#7A8994','#BAC4CC','#E2D9CF','#666666']
    for panel,(kind,point) in enumerate((('transfer',1048576),('qwen',8192))):
        selected=[r for r in rows if r['kind']==kind and (r['size']==point and r['depth']==1 if kind=='transfer' else r['point']==point)]
        if len(selected)!=2:continue
        if kind=='transfer':
            names=['k1_seal','k1_open','extra_cpu_copy','vendor_api','gpu_drain','other']
            names_labels=['K1 seal','K1 auth/open','Explicit copy','Vendor APIs','GPU drain','Check / scheduler']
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
            v=[r.get(name,0) for r in values];ax.bar([0,1],v,bottom=bottom,label=label,color=palettes[i],width=.55);bottom+=v
        ax.set_xticks([0,1],[r['path'].replace('software_','') for r in selected]);ax.set_ylabel('Mean ms/transfer' if kind=='transfer' else 'Mean ms/output token')
        ax.set_title('1 MiB, depth 1' if kind=='transfer' else 'Qwen, 8K prompt');ax.legend(loc='upper center',bbox_to_anchor=(.5,-.15),ncol=2,fontsize=6)
    fig.tight_layout();fig.savefig(dest/'rq2-software.pdf');fig.savefig(dest/'rq2-software.png',dpi=220);plt.close(fig)


def main():
    p=argparse.ArgumentParser();p.add_argument('--results',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
    p.add_argument('--style-dir',type=Path,required=True);p.add_argument('--allow-partial',action='store_true');a=p.parse_args()
    d=derive(a.results,a.allow_partial);a.out.mkdir(parents=True,exist_ok=True);(a.out/'summary.json').write_text(json.dumps(d,indent=2)+'\n');plots(d,a.out,a.style_dir)
    print(d['scope']);print('completed:',d['completed_performance_runs'],'/ 36')

if __name__=='__main__':main()
