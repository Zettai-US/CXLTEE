#!/usr/bin/env python3
"""Coordinate native ANN timing, independent memory observation and correctness."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import select
import signal
import statistics
import subprocess
import sys
import time
import numpy as np

HERE=Path(__file__).resolve().parent

def receive(stream,timeout=600):
    if not select.select([stream],[],[],timeout)[0]:raise TimeoutError('ANN protocol timeout')
    line=stream.readline()
    if not line:raise RuntimeError('ANN child exited before a result')
    return json.loads(line)

def read_matrix(path,dtype):
    shape=np.fromfile(path,dtype='<u8',count=2)
    return np.memmap(path,dtype=dtype,offset=16,shape=tuple(shape),mode='r')

def validate_arrays(ids,distances,base,queries,truth,reference=None):
    """Use base vectors, not the GPU or index output, as a distance oracle."""
    if ids.shape!=(1024,10) or distances.shape!=ids.shape:raise ValueError('Wrong result shape')
    if not ((ids>=0)&(ids<len(base))).all():raise ValueError('Invalid neighbor ID')
    if any(len(set(row))!=10 for row in ids.tolist()):raise ValueError('Duplicate neighbors')
    actual=np.sum((np.asarray(base[ids],dtype=np.float64)-np.asarray(queries,dtype=np.float64)[:,None,:])**2,axis=2)
    if not np.isfinite(distances).all() or not np.allclose(actual,distances,rtol=0,atol=.25):
        raise ValueError('Reported distance disagrees with source vectors')
    if (np.diff(distances,axis=1)<-.25).any():raise ValueError('Unsorted neighbors')
    if reference is not None and not np.allclose(distances,reference,rtol=0,atol=.5):
        raise ValueError('GPU/CXL result differs from CPU IVF candidate-set distances')
    hits=sum(len(set(a)&set(b)) for a,b in zip(ids.tolist(),truth.tolist()))
    return {'recall_at_10':hits/(1024*10),'hits':hits,'denominator':10240,
            'source_vector_distances_verified':True,
            'cpu_reference_distance_equivalent':reference is not None,
            'ties':'Neighbor IDs may differ only where independently checked top-k distances tie.'}

def main():
    p=argparse.ArgumentParser()
    p.add_argument('--root',type=Path,default=HERE)
    p.add_argument('--mode',required=True)
    for name in ['nprobe','batch','cores','observer-cpu']:p.add_argument('--'+name,type=int,required=True)
    p.add_argument('--cpu-set',required=True);p.add_argument('--output',type=Path,required=True)
    p.add_argument('--reference',type=Path)
    a=p.parse_args();root=a.root.resolve();output=a.output.resolve();output.parent.mkdir(parents=True,exist_ok=True)
    if output.exists():raise FileExistsError(output)
    affinity=[int(v) for v in a.cpu_set.split(',')]
    assert len(affinity)==a.cores and a.observer_cpu not in affinity
    env=dict(os.environ,OMP_NUM_THREADS=str(a.cores),OMP_WAIT_POLICY='PASSIVE',
             GOMP_SPINCOUNT='0',KMP_BLOCKTIME='0',OPENBLAS_NUM_THREADS='1')
    argv=['taskset','-c',a.cpu_set,str(root/'bench-build/ann_bench'),'case',str(root/'data'),
          str(root/'sift.ivf'),a.mode,str(a.nprobe),str(a.batch),str(a.cores),str(output.with_suffix(''))]
    result={'status':'STARTING','schema_version':1,'samples':[],
            'security':'CC OFF host IVF-Flat; no FPGA crypto',
            'affinity':affinity,'vm_vcpus':None,'cpu_wait_policy':'passive; CUDA blocking synchronization',
            'source_hashes':{f.name:hashlib.sha256(f.read_bytes()).hexdigest() for f in root.glob('*.py')},
            'binary_sha256':hashlib.sha256((root/'bench-build/ann_bench').read_bytes()).hexdigest()}
    def save():output.write_text(json.dumps(result,indent=2)+'\n')
    child=observer=None
    try:
        with output.with_suffix('.stderr').open('w') as err:
            child=subprocess.Popen(argv,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=err,text=True,bufsize=1,env=env)
            ready=receive(child.stdout);assert ready['event']=='ready'
            assert sorted(os.sched_getaffinity(child.pid))==affinity
            result['configuration']=ready
            observer=subprocess.Popen([sys.executable,str(root/'resource_metrics.py'),'--pid',str(child.pid),
                '--observer-cpu',str(a.observer_cpu),'--interval','.2'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True,bufsize=1)
            def observe(command):
                observer.stdin.write(command+'\n');observer.stdin.flush();r=receive(observer.stdout,15)
                if 'error' in r:raise RuntimeError(r['error'])
                return r
            result['status']='RUNNING';save()
            for repetition in [-1,0,1,2]:
                observe('start');child.stdin.write('run\n');child.stdin.flush()
                sample=receive(child.stdout);sample['memory']=observe('stop')
                assert sample['event']=='sample' and sample['repeat']==repetition
                sample['warmup']=repetition==-1
                sample['process_cpu_s']=sample['cpu_user_s']+sample['cpu_system_s']
                sample['queries_per_s']=1024/sample['wall_s']
                sample['cpu_ms_per_query']=1000*sample['process_cpu_s']/1024
                sample['batch_latency_p50_ms']=statistics.median(sample['query_batches_ms'])
                sample['batch_latency_p95_ms']=float(np.percentile(sample['query_batches_ms'],95))
                result['samples'].append(sample);save()
            observe('quit');observer.wait(timeout=10)
            child.stdin.write('quit\n');child.stdin.flush();assert child.wait(timeout=30)==0
        base=read_matrix(root/'data/base.f32','<f4');queries=read_matrix(root/'data/queries.f32','<f4')
        truth=read_matrix(root/'data/truth.i64','<i8')
        reference=None
        if a.reference:
            prior=json.loads(a.reference.read_text());assert prior['status']=='CORRECTNESS_VERIFIED'
            assert all(prior['configuration'][key]==ready[key] for key in ['nprobe','batch','cores'])
            reference=np.fromfile(str(a.reference.with_suffix(''))+'-0.distances',dtype='<f4').reshape(1024,10)
        hashes=set()
        for sample in result['samples']:
            prefix=str(output.with_suffix(''))+'-'+str(sample['repeat'])
            ids=np.fromfile(prefix+'.ids',dtype='<i8').reshape(1024,10)
            distances=np.fromfile(prefix+'.distances',dtype='<f4').reshape(1024,10)
            sample['validation']=validate_arrays(ids,distances,base,queries,truth,reference)
            sample['ids_sha256']=hashlib.sha256(ids.tobytes()).hexdigest();hashes.add(sample['ids_sha256'])
            sample['distances_sha256']=hashlib.sha256(distances.tobytes()).hexdigest()
            if a.mode in ['cxl_bounce','cxl_direct','dram_offload']:
                assert sample['index_payload_h2d_bytes']==sample['candidates_scanned']*128*4
                assert sample['explicit_cpu_index_copy_bytes']==(sample['index_payload_h2d_bytes'] if a.mode=='cxl_bounce' else 0)
            if 'cxl' in a.mode:assert ready['physical_pfn_samples']>0 and ready['cxl_mapping_bytes']>=512000000
        assert len(hashes)==1,'Non-repeatable ANN output'
        result['status']='CORRECTNESS_VERIFIED';save();return 0
    except BaseException as error:
        result.update(status='FAILED',error=type(error).__name__+': '+str(error));save();raise
    finally:
        for proc in [child,observer]:
            if proc and proc.poll() is None:
                proc.terminate()
                try:proc.wait(timeout=10)
                except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=10)

if __name__=='__main__':raise SystemExit(main())
