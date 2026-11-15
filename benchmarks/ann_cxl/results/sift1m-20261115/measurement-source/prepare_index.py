#!/usr/bin/env python3
"""Finish CPU-only data/index preparation after the isolated library build."""
import hashlib,json,subprocess,time
from pathlib import Path
HERE=Path(__file__).resolve().parent
state={'status':'WAITING_FOR_ENVIRONMENT','gpu_execution':False}
def save():
    state['updated_utc']=time.strftime('%Y-%m-%dT%H:%M:%SZ',time.gmtime())
    p=HERE/'index-state.tmp';p.write_text(json.dumps(state,indent=2)+'\n');p.replace(HERE/'index-state.json')
def run(stage,args):
    state['status']=stage;save()
    with (HERE/(stage.lower()+'.log')).open('w') as f:subprocess.run(args,stdout=f,stderr=subprocess.STDOUT,check=True)
save()
try:
    while True:
        p=HERE/'prepare-state.json'
        if p.exists():
            s=json.loads(p.read_text())
            if s['status']=='ENVIRONMENT_READY':break
            if s['status']=='PREPARATION_FAILED':raise RuntimeError(s['error'])
        time.sleep(30)
    run('CONFIGURE_BENCH',['cmake','-S',str(HERE),'-B',str(HERE/'bench-build'),'-G','Ninja',
         '-DCMAKE_CXX_COMPILER=/usr/bin/g++-14','-DCUDAToolkit_ROOT=/usr/local/cuda-13.0'])
    run('BUILD_BENCH',['cmake','--build',str(HERE/'bench-build'),'-j','2'])
    run('EXPORT_DATA',[str(HERE/'data-venv/bin/python'),str(HERE/'prepare_data.py')])
    run('TRAIN_INDEX',[str(HERE/'bench-build/ann_bench'),'prepare',str(HERE/'data'),str(HERE/'sift.ivf')])
    # CPU correctness only, on the spare preparation cores. Its timings are
    # deliberately excluded from the controlled performance campaign.
    run('CPU_CORRECTNESS_PREFLIGHT',[str(HERE/'data-venv/bin/python'),str(HERE/'run_case.py'),
        '--root',str(HERE),'--mode','cpu_dram','--nprobe','16','--batch','32',
        '--cores','2','--cpu-set','32,33','--observer-cpu','34',
        '--output',str(HERE/'cpu-preflight/result.json')])
    with (HERE/'sift.ivf').open('rb') as f:sha=hashlib.file_digest(f,'sha256').hexdigest()
    state.update(status='INDEX_READY_NOT_GPU_TESTED',index_sha256=sha,
        measurement_source_sha256=hashlib.sha256((HERE/'ann_bench.cpp').read_bytes()).hexdigest(),
        cmake_sha256=hashlib.sha256((HERE/'CMakeLists.txt').read_bytes()).hexdigest(),
        cpu_correctness_preflight='cpu-preflight/result.json; not a published performance case',
        binary_sha256=hashlib.sha256((HERE/'bench-build/ann_bench').read_bytes()).hexdigest())
    save()
except BaseException as e:
    state.update(status='FAILED',error=type(e).__name__+': '+str(e));save();raise
