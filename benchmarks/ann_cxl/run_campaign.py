#!/usr/bin/env python3
"""Run ANN only under the shared board lock, restoring the scoped GPU service."""
import fcntl,hashlib,json,os,random,signal,subprocess,sys,time
from pathlib import Path
import numpy as np
from shared_host import PREFIX,call,unit,unused_dax,run_child,check_kernel,cpu_plan
from inspect_fpga_gpu_source import inspect_topology
from run_case import read_matrix

HERE=Path(__file__).resolve().parent
MODES=['cpu_dram','cpu_cxl','gpu_native','dram_offload','cxl_bounce','cxl_direct']
def configurations():
    return list(dict.fromkeys([(16,32,4)]+[(p,32,4) for p in (1,4,16,64,256)]
                             +[(16,b,4) for b in (1,8,32,128)]+[(16,32,c) for c in (1,4,16)]))
def main():
    output=HERE/'results';output.mkdir(exist_ok=False)
    state={'status':'PREFLIGHT','cases':[],'planned_configurations':configurations(),
           'modes':MODES,'security':'CC OFF native host; physical CXL IVF vectors; no FPGA crypto',
           'vm_vcpu_measurement':False,'repeats':3,'warmups':1,
           'source_hashes':{p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in HERE.iterdir()
                            if p.is_file() and (p.suffix in ['.py','.cpp'] or p.name=='CMakeLists.txt')}}
    def save():
        state['updated_utc']=time.strftime('%Y-%m-%dT%H:%M:%SZ',time.gmtime())
        p=output/'state.tmp';p.write_text(json.dumps(state,indent=2)+'\n');p.replace(output/'state.json')
    def interrupt(sig,frame):raise KeyboardInterrupt('Campaign interrupted')
    signal.signal(signal.SIGTERM,interrupt);signal.signal(signal.SIGINT,interrupt)
    save();paused=False
    lock=open('/run/lock/cxltee-llm-kv.lock','a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
    try:
        prep=json.loads((HERE/'index-state.json').read_text());assert prep['status']=='INDEX_READY_NOT_GPU_TESTED'
        state['preparation']=prep;state['dataset']=json.loads((HERE/'data/manifest.json').read_text())
        for name,key in [('sift.ivf','index_sha256'),('bench-build/ann_bench','binary_sha256'),
                         ('ann_bench.cpp','measurement_source_sha256'),('CMakeLists.txt','cmake_sha256')]:
            with (HERE/name).open('rb') as stream:
                assert hashlib.file_digest(stream,'sha256').hexdigest()==prep[key], 'Prepared input changed: '+name
        for name,metadata in state['dataset']['files'].items():
            with (HERE/'data'/name).open('rb') as stream:
                assert hashlib.file_digest(stream,'sha256').hexdigest()==metadata['sha256'], 'Dataset changed: '+name
        unused_dax();state['topology']=inspect_topology(Path('/sys'),'dax6.0','0000:3b:00.0')
        state['boot_id']=Path('/proc/sys/kernel/random/boot_id').read_text().strip()
        state['cpu_plan']=cpu_plan([1,4,16])
        state['gpu']=call(['nvidia-smi','--query-gpu=name,uuid,driver_version,memory.total','--format=csv,noheader'])
        state['cc']=call(['nvidia-smi','conf-compute','-q']);assert 'CC State                   : OFF' in state['cc']
        state['kernel']=call(['uname','-a']);state['timer_before']=unit('nvclc-eval.timer');state['service_before']=unit('nvclc-eval.service')
        assert state['timer_before']['Triggers']=='nvclc-eval.service'
        assert '/home/jcsu/Dev/nvclc/experiments/e2e/eval_tick.sh' in state['service_before']['ExecStart']
        save();paused=True;call(PREFIX+['stop','nvclc-eval.timer']);call(PREFIX+['stop','--no-block','nvclc-eval.service'])
        for _ in range(120):
            service=unit('nvclc-eval.service')
            if service['ActiveState'] in ['inactive','failed'] and service['MainPID']=='0':break
            time.sleep(1)
        else:raise RuntimeError('Scoped GPU job did not stop')
        assert not call(['nvidia-smi','--query-compute-apps=pid','--format=csv,noheader']).strip(),'Unrelated GPU user remains'
        (output/'kernel-before.log').write_text(call(['dmesg','--color=never']))
        # Independently recompute published GT distances and compare full exact search.
        base=read_matrix(HERE/'data/base.f32','<f4');q=read_matrix(HERE/'data/queries.f32','<f4');gt=read_matrix(HERE/'data/truth.i64','<i8')
        exact=np.fromfile(HERE/'data/exact16.distances',dtype='<f4').reshape(16,10)
        gt_d=np.sum((np.asarray(base[gt[:16]],dtype=np.float64)-np.asarray(q[:16],dtype=np.float64)[:,None,:])**2,axis=2)
        assert np.allclose(exact,gt_d,atol=.5,rtol=0),'Published ground truth differs from exact 1M-vector search'
        state['exact_ground_truth_queries_verified']=16;del base,q,gt
        for nprobe,batch,cores in configurations():
            modes=MODES[1:].copy();random.Random(20261114+nprobe+batch+cores).shuffle(modes)
            reference=None;pair={}
            for mode in ['cpu_dram']+modes:
                name=f'p{nprobe}-b{batch}-c{cores}-{mode}';out=output/(name+'.json')
                item=dict(nprobe=nprobe,batch=batch,host_cpu_budget=cores,mode=mode,status='RUNNING',result=out.name)
                state['cases'].append(item);state['status']='RUNNING';save()
                argv=[str(HERE/'data-venv/bin/python'),str(HERE/'run_case.py'),'--root',str(HERE),
                      '--mode',mode,'--nprobe',str(nprobe),'--batch',str(batch),'--cores',str(cores),
                      '--observer-cpu',str(state['cpu_plan']['observer_cpu']),
                      '--cpu-set',','.join(map(str,state['cpu_plan']['affinities'][str(cores)])),'--output',str(out)]
                if reference:argv+=['--reference',str(reference)]
                with (output/(name+'.log')).open('w') as f:
                    result=run_child(['numactl','--membind=0']+argv,f,1800)
                assert result.returncode==0,name+' failed; see raw log'
                d=json.loads(out.read_text());assert d['status']=='CORRECTNESS_VERIFIED'
                assert d['affinity']==state['cpu_plan']['affinities'][str(cores)]
                pair[mode]=d
                if mode=='cpu_dram':reference=out
                check_kernel(output,'latest');assert Path('/proc/sys/kernel/random/boot_id').read_text().strip()==state['boot_id']
                item.update(status='CORRECTNESS_VERIFIED');save()
            for a,b in zip(pair['cxl_bounce']['samples'],pair['cxl_direct']['samples']):
                assert a['index_payload_h2d_bytes']==b['index_payload_h2d_bytes']
                assert a['ids_sha256']==b['ids_sha256'],'Bounce/direct outputs differ'
        state['status']='CASES_COMPLETE';save()
    except BaseException as error:
        state.update(status='FAILED',error=type(error).__name__+': '+str(error));save()
    finally:
        if paused:
            try:
                unused_dax()
                if state['timer_before']['ActiveState']=='active':call(PREFIX+['start','nvclc-eval.timer'])
                elif state['service_before']['ActiveState'] in ['active','activating']:call(PREFIX+['start','--no-block','nvclc-eval.service'])
                state['restored_timer']=unit('nvclc-eval.timer');state['restored_service']=unit('nvclc-eval.service')
                if state['timer_before']['ActiveState']=='active':
                    assert state['restored_timer']['ActiveState']=='active', 'GPU workload timer did not restore'
                elif state['service_before']['ActiveState'] in ['active','activating']:
                    assert state['restored_service']['ActiveState']!='failed', 'GPU workload service failed to restore'
                state['dax_after']=json.loads(call(['daxctl','list','-D']))
                if state['status']=='CASES_COMPLETE':state['status']='COMPLETE_AND_WORKLOAD_RESTORED'
            except BaseException as error:state.update(status='RECOVERY_REQUIRED',restoration_error=str(error))
        save()
    return 0 if state['status']=='COMPLETE_AND_WORKLOAD_RESTORED' else 1

if __name__=='__main__':raise SystemExit(main())
