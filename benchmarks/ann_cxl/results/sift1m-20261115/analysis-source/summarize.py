#!/usr/bin/env python3
"""Validate the completed ANN sweep and export a paper-ready six-panel figure."""
import argparse,csv,hashlib,json,math,statistics,sys
from pathlib import Path
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np

MODES=['cpu_dram','cpu_cxl','gpu_native','dram_offload','cxl_bounce','cxl_direct']
LABELS=['CPU / DRAM','CPU / CXL','GPU-resident IVF','DRAM → GPU','CXL → staging → GPU','CXL → GPU']
COLORS=['#999999','#808080','#176B87','#B3B3B3','#666666','#BC4B30']
MARKERS=['x','+','D','v','s','o']
LINESTYLES=['--',':','-','-.','--','-']
HATCHES=['','////','','....','xxxx','']
def summarize(root):
    state=json.loads((root/'state.json').read_text())
    if state['status']!='COMPLETE_AND_WORKLOAD_RESTORED':raise ValueError('ANN sweep not complete/restored')
    planned={(p,32,4) for p in (1,4,16,64,256)}|{(16,b,4) for b in (1,8,32,128)}|{(16,32,c) for c in (1,4,16)}
    assert {tuple(c) for c in state['planned_configurations']}==planned
    assert state['dataset']['files']['base.f32']['shape']==[1000000,128]
    assert state['dataset']['files']['queries.f32']['shape']==[1024,128]
    expected={(p,b,c,m) for p,b,c in state['planned_configurations'] for m in MODES}
    seen=set();rows=[];raw={};hashes={}
    for case in state['cases']:
        key=(case['nprobe'],case['batch'],case['host_cpu_budget'],case['mode'])
        assert key not in seen and case['status']=='CORRECTNESS_VERIFIED';seen.add(key)
        path=root/case['result'];d=json.loads(path.read_text());assert d['status']=='CORRECTNESS_VERIFIED'
        assert d['binary_sha256']==state['preparation']['binary_sha256']
        assert all(state['source_hashes'][name]==digest for name,digest in d['source_hashes'].items())
        assert d['affinity']==state['cpu_plan']['affinities'][str(key[2])]
        assert [s['repeat'] for s in d['samples']]==[-1,0,1,2]
        config=d['configuration'];assert (config['nprobe'],config['batch'],config['cores'],config['mode'])==key
        if 'cxl' in key[3]:assert config['physical_pfn_samples']>0 and config['cxl_mapping_bytes']>=512000000
        if key[3]!='cxl_bounce':assert config['pinned_staging_bytes']==0
        for s in d['samples']:
            assert s['validation']['source_vector_distances_verified']
            assert s['memory']['status']=='COMPLETE' and s['memory']['samples']>=2
            assert s['memory']['observer_affinity']==[state['cpu_plan']['observer_cpu']]
            assert math.isclose(s['queries_per_s'],1024/s['wall_s'])
            assert math.isclose(s['cpu_ms_per_query'],1000*(s['cpu_user_s']+s['cpu_system_s'])/1024)
            assert 0<=s['validation']['recall_at_10']<=1
            assert s['validation']['recall_at_10']==s['validation']['hits']/10240
            if key[3]!='cpu_dram':assert s['validation']['cpu_reference_distance_equivalent']
            if key[3] in ['dram_offload','cxl_bounce','cxl_direct']:
                assert s['index_payload_h2d_bytes']==s['candidates_scanned']*128*4
                assert s['explicit_cpu_index_copy_bytes']==(s['index_payload_h2d_bytes'] if key[3]=='cxl_bounce' else 0)
                assert s['explicit_query_h2d_bytes']==1024*128*4
                assert s['explicit_result_d2h_bytes']==1024*10*12
            for suffix,field in [('ids','ids_sha256'),('distances','distances_sha256')]:
                binary=root/(path.stem+'-'+str(s['repeat'])+'.'+suffix)
                assert hashlib.sha256(binary.read_bytes()).hexdigest()==s[field]
        measured=[s for s in d['samples'] if not s['warmup']];assert len(measured)==3
        med=lambda fn:statistics.median(fn(s) for s in measured)
        row=dict(nprobe=key[0],batch=key[1],host_cpu_budget=key[2],mode=key[3],
            queries_per_s=med(lambda s:s['queries_per_s']),cpu_ms_per_query=med(lambda s:s['cpu_ms_per_query']),
            recall_at_10=med(lambda s:s['validation']['recall_at_10']),batch_p95_ms=med(lambda s:s['batch_latency_p95_ms']),
            sampled_peak_pss_mib=med(lambda s:s['memory']['sampled_peak']['pss_bytes']/2**20),
            gpu_tracked_allocations_after_search_mib=med(lambda s:(s['faiss_gpu_allocated_after_search_bytes']+s['gpu_owned_buffer_bytes'])/2**20),
            pinned_staging_mib=config['pinned_staging_bytes']/2**20,
            cxl_mapping_mib=config['cxl_mapping_bytes']/2**20,
            index_h2d_bytes_per_query=med(lambda s:s['index_payload_h2d_bytes']/1024))
        rows.append(row);raw[key]=measured;hashes[path.name]=hashlib.sha256(path.read_bytes()).hexdigest()
    assert seen==expected and len(seen)==60,'Missing/extra ANN configurations'
    for p,b,c in state['planned_configurations']:
        a=raw[p,b,c,'cxl_bounce'];d=raw[p,b,c,'cxl_direct']
        assert all(x['ids_sha256']==y['ids_sha256'] and x['index_payload_h2d_bytes']==y['index_payload_h2d_bytes'] for x,y in zip(a,d))
    return state,rows,raw,hashes

def main():
    p=argparse.ArgumentParser();p.add_argument('results',type=Path);p.add_argument('--output',type=Path,required=True)
    p.add_argument('--paper-tools',type=Path,help='Use the current manuscript font/theme helper without editing the paper')
    a=p.parse_args()
    state,rows,raw,hashes=summarize(a.results);a.output.mkdir(parents=True,exist_ok=True)
    with (a.output/'ann-comparison.csv').open('w') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
    lookup={(r['nprobe'],r['batch'],r['host_cpu_budget'],r['mode']):r for r in rows}
    plt.rcParams.update({'font.family':'DejaVu Sans','font.size':7,'axes.labelsize':7,'axes.titlesize':7.5,'legend.fontsize':7,'pdf.fonttype':42})
    if a.paper_tools:
        sys.path.insert(0,str(a.paper_tools.resolve()))
        import figstyle
        figstyle.style()
    fig,axes=plt.subplots(2,3,figsize=(7,3.7),layout='constrained')
    specs=[('(a) Search quality',list((v,32,4) for v in [1,4,16,64,256]),'Recall@10','Queries/s','queries_per_s'),
           ('(b) Query batch',list((16,v,4) for v in [1,8,32,128]),'Query batch','Queries/s','queries_per_s'),
           ('(c) CPU budget',list((16,32,v) for v in [1,4,16]),'Host physical cores','CPU ms/query','cpu_ms_per_query')]
    for col,(title,configs,xlabel,ylabel,metric) in enumerate(specs):
        ax=axes[0,col]
        for mode,label,color,marker,linestyle in zip(MODES,LABELS,COLORS,MARKERS,LINESTYLES):
            selected=[lookup[*cfg,mode] for cfg in configs]
            x=[r['recall_at_10'] for r in selected] if col==0 else range(len(configs))
            vals=np.array([[s[metric] for s in raw[*cfg,mode]] for cfg in configs]);median=np.median(vals,axis=1)
            ax.errorbar(x,median,yerr=[median-vals.min(axis=1),vals.max(axis=1)-median],color=color,marker=marker,
                        markerfacecolor=color if mode in ['gpu_native','cxl_direct'] else 'white',
                        linestyle=linestyle,markersize=3,linewidth=1,capsize=1.5,label=label)
        if col==0:ax.set_xlim(0,1.02)
        else:ax.set_xticks(range(len(configs)),[str(cfg[col]) for cfg in configs])
        ax.set_yscale('log')
        ax.set(title=title,xlabel=xlabel,ylabel=ylabel)
    for col,(title,metric,ylabel) in enumerate([
        ('(d) Process memory','sampled_peak_pss_mib','Peak process PSS (MiB)'),
        ('(e) GPU allocations','gpu_tracked_allocations_after_search_mib','Tracked GPU memory (MiB)'),
        ('(f) Explicit host staging','pinned_staging_mib','Pinned index staging (MiB)')]):
        ax=axes[1,col]
        bars=ax.bar(range(6),[lookup[16,32,4,m][metric] for m in MODES],color=COLORS,width=.65,
                    edgecolor='#262626',linewidth=.4)
        for bar,hatch in zip(bars,HATCHES):bar.set_hatch(hatch)
        top=max(bar.get_height() for bar in bars)
        for bar in bars:
            value=bar.get_height()
            label=f'{value:.1f}' if col==2 and value else f'{value:.0f}'
            ax.text(bar.get_x()+bar.get_width()/2,value+top*.018,label,ha='center',va='bottom',fontsize=6)
        ax.set_xticks(range(6),['CPU\nDRAM','CPU\nCXL','GPU\nIVF','DRAM\nGPU','CXL\nbounce','CXL\ndirect'],fontsize=6)
        ax.set_title(title,loc='left');ax.set_ylabel(ylabel);ax.set_ylim(bottom=0)
    for ax in axes.flat:ax.grid(axis='y',alpha=.18);ax.spines[['top','right']].set_visible(False)
    handles,labels=axes[0,0].get_legend_handles_labels();fig.legend(handles,labels,loc='outside upper center',ncol=3,frameon=False)
    for ext in ['pdf','png']:fig.savefig(a.output/('ann-cpu-gpu-summary.'+ext),dpi=250)
    plt.close(fig)
    (a.output/'evidence.json').write_text(json.dumps(dict(status='COMPLETE_RESULTS_VALIDATED',qualified_cases=60,source_results_sha256=hashes,
        source_state_sha256=hashlib.sha256((a.results/'state.json').read_bytes()).hexdigest(),
        analysis_source_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
        measurement_binary_sha256=state['preparation']['binary_sha256'],
        security=state['security'],vm_vcpus=False,visual_review=False,manuscript_updated=False,
        description='Medians of three repetitions. Top-row whiskers are observed min/max. Memory is median sampled peak PSS, tracked live GPU allocations after search, and exact index staging separately; never summed.',
        scope='SIFT1M IVF1024 Flat; 1024 fixed queries; CPU coarse quantizer in all paths. GPU offload uses serial per-query candidate upload and Faiss bfKnn. GPU-resident control uses native IVF scanning. Index build and allocation excluded.',
        cpu_policy='OpenMP passive, OpenBLAS one thread, CUDA blocking synchronization.',rows=rows),indent=2)+'\n')
    cpu=lookup[16,32,4,'cpu_dram'];gpu=lookup[16,32,4,'gpu_native']
    bounce=lookup[16,32,4,'cxl_bounce'];direct=lookup[16,32,4,'cxl_direct']
    ratios=[lookup[*cfg,'cxl_direct']['queries_per_s']/lookup[*cfg,'cxl_bounce']['queries_per_s']
            for cfg in {key[:3] for key in lookup}]
    macros={
        'AnnCpuQps':f'{cpu["queries_per_s"]:,.0f}',
        'AnnGpuQps':f'{gpu["queries_per_s"]:,.0f}',
        'AnnBounceQps':f'{bounce["queries_per_s"]:,.0f}',
        'AnnDirectQps':f'{direct["queries_per_s"]:,.0f}',
        'AnnSpeedup':f'{direct["queries_per_s"]/bounce["queries_per_s"]:.2f}',
        'AnnMinSpeedup':f'{min(ratios):.2f}',
        'AnnMaxSpeedup':f'{max(ratios):.2f}',
        'AnnCpuReduction':f'{100*(1-direct["cpu_ms_per_query"]/bounce["cpu_ms_per_query"]):.1f}',
        'AnnBounceCpu':f'{bounce["cpu_ms_per_query"]:.3f}',
        'AnnDirectCpu':f'{direct["cpu_ms_per_query"]:.3f}',
        'AnnStagingMiB':f'{bounce["pinned_staging_mib"]:.2f}',
        'AnnOffloadGpuMiB':f'{direct["gpu_tracked_allocations_after_search_mib"]:.2f}',
        'AnnResidentGpuMiB':f'{gpu["gpu_tracked_allocations_after_search_mib"]:.2f}',
        'AnnCpuRecall':f'{cpu["recall_at_10"]:.4f}',
        'AnnOffloadRecall':f'{direct["recall_at_10"]:.4f}',
    }
    (a.output/'metrics.tex').write_text('% Generated only from the validated 60-case ANN sweep.\n'+
        ''.join('\\newcommand{\\'+name+'}{'+value+'}\n' for name,value in macros.items()))
    # Generate prose only after every measured case and raw hash has passed.
    text=r'''\subsection{Vector search with CPU and GPU offload}\label{sec:ann}
We use public SIFT1M (one million 128-dimensional vectors), one shared
Faiss 1.16.0 IVF1024-Flat index and 1,024 fixed held-out queries.
Ten configurations sweep nprobe 1/4/16/64/256, batch 1/8/32/128, and
one/four/sixteen host cores in complete slices, yielding sixty cases.
Each has one warmup and three measured repetitions. Recall@10 is set
intersection with published ground truth; all returned distances are
independently recomputed from source vectors. GPU/CXL top-k distances must
match the CPU IVF reference, allowing tied IDs. Exact full-database search
checks the published truth for sixteen queries.

CPU DRAM/CXL scans, native GPU-resident IVF, and DRAM/CXL offload share the
CPU coarse assignment. The controlled offload implementation uploads
candidate lists and invokes Faiss GPU fine search serially per query;
the resident GPU uses its optimized IVF scan. This implementation difference
must not be attributed to staging. Timing includes coarse search, transfers,
GPU work and result return, excluding index construction and allocation.
OpenMP waits passively; CUDA uses blocking synchronization. GPU CC is off,
cores are not VM vCPUs, and the index vectors are plaintext.

\begin{figure*}[t]
\centering
\includegraphics[width=\textwidth]{figures/ann-cpu-gpu-summary.pdf}
\caption{SIFT1M IVF-Flat: medians of three measurements; top-row whiskers are
observed min/max. (a) Batch 32, four cores; nprobe changes recall and work.
(b) nprobe 16, four cores. (c) nprobe 16, batch 32.
(d--f) nprobe 16, batch 32, four cores. GPU memory is tracked live allocation
after search, not whole-device peak. PSS may include DAX; these memory
counters overlap and must not be summed. All top-row vertical axes are logarithmic.}
\label{fig:ann}
\Description{Six panels compare native CPU and GPU vector search with
DRAM and physical CXL candidate offload, showing recall, throughput,
CPU cost, process memory, GPU allocations and explicit host staging.}
\end{figure*}

'''
    text+=(f'At nprobe 16, batch 32 and four cores, CPU DRAM and resident GPU '
           f'recall are {cpu["recall_at_10"]:.4f} and {gpu["recall_at_10"]:.4f}; '
           f'their measured throughputs are {cpu["queries_per_s"]:.1f} and '
           f'{gpu["queries_per_s"]:.1f} queries/s. The direct/bounce CXL throughput '
           f'ratio is {direct["queries_per_s"]/bounce["queries_per_s"]:.2f}'
           r'$\times$; process CPU costs are '
           f'{direct["cpu_ms_per_query"]:.3f} and {bounce["cpu_ms_per_query"]:.3f} ms/query, '
           f'respectively. Candidate staging is {bounce["pinned_staging_mib"]:.2f} MiB '
           'for bounce and zero for direct. This dataset fits GPU memory; these '
           'measurements do not establish an out-of-core capacity advantage, '
           'an optimized streaming ANN limit or a confidential gateway speedup.\n')
    (a.output/'paper-section.tex').write_text(text)

if __name__=='__main__':main()
