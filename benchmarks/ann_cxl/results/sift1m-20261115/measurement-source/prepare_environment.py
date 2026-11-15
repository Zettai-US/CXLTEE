#!/usr/bin/env python3
"""Build an isolated CPU/GPU Faiss and fetch the public SIFT1M dataset."""
import hashlib
import json
from pathlib import Path
import subprocess
import time

HERE=Path(__file__).resolve().parent
COMMIT='6ccfd5f9be2283ebc037564bb45c6ba63b71e96a'
DATA_URL='https://ann-benchmarks.com/sift-128-euclidean.hdf5'
state={'status':'PREPARING','gpu_execution':False,'stages':[]}
def save():
    state['updated_utc']=time.strftime('%Y-%m-%dT%H:%M:%SZ',time.gmtime())
    p=HERE/'prepare-state.tmp';p.write_text(json.dumps(state,indent=2)+'\n');p.replace(HERE/'prepare-state.json')
def run(name,argv):
    state['stage']=name;save()
    with (HERE/(name+'.log')).open('w') as stream:
        subprocess.run(argv,stdout=stream,stderr=subprocess.STDOUT,check=True)
    state['stages'].append({'name':name,'exit_code':0});save()
try:
    src=HERE/'faiss'
    if not src.exists():
        run('clone',['git','clone','--depth','1','--branch','v1.16.0','https://github.com/facebookresearch/faiss.git',str(src)])
    assert subprocess.check_output(['git','-C',str(src),'rev-parse','HEAD'],text=True).strip()==COMMIT
    state['faiss_commit']=COMMIT;save()
    run('configure',['cmake','-S',str(src),'-B',str(HERE/'faiss-build'),'-G','Ninja',
        '-DCMAKE_BUILD_TYPE=Release','-DCMAKE_CXX_COMPILER=/usr/bin/g++-14',
        '-DCMAKE_CUDA_COMPILER=/usr/local/cuda-13.0/bin/nvcc',
        '-DCMAKE_CUDA_HOST_COMPILER=/usr/bin/g++-14',
        '-DCUDAToolkit_ROOT=/usr/local/cuda-13.0','-DCMAKE_CUDA_ARCHITECTURES=120',
        '-DFAISS_ENABLE_GPU=ON','-DFAISS_ENABLE_PYTHON=OFF','-DFAISS_ENABLE_CUVS=OFF',
        '-DFAISS_ENABLE_SVS=OFF','-DFAISS_ENABLE_EXTRAS=OFF','-DBUILD_TESTING=OFF',
        '-DFAISS_OPT_LEVEL=avx2','-DFAISS_ENABLE_MKL=OFF','-DBLA_VENDOR=OpenBLAS',
        '-DBUILD_SHARED_LIBS=ON'])
    run('build',['cmake','--build',str(HERE/'faiss-build'),'--target','faiss_avx2','-j','2'])
    run('venv',['python3','-m','venv',str(HERE/'data-venv')])
    run('data-dependencies',[str(HERE/'data-venv/bin/pip'),'install','numpy==2.4.6','h5py==3.15.1'])
    data=HERE/'data';data.mkdir(exist_ok=True)
    path=data/'sift-128-euclidean.hdf5'
    if not path.exists():
        run('download',['curl','--fail','--location','--retry','2','--max-time','900',
            '--output',str(path)+'.partial',DATA_URL])
        Path(str(path)+'.partial').replace(path)
    if path.stat().st_size!=525128288:raise ValueError('Unexpected SIFT1M archive length')
    with path.open('rb') as f:digest=hashlib.file_digest(f,'sha256').hexdigest()
    state.update(status='ENVIRONMENT_READY',dataset_url=DATA_URL,dataset_sha256=digest)
    save()
except BaseException as error:
    state.update(status='PREPARATION_FAILED',error=type(error).__name__+': '+str(error));save();raise
