#!/usr/bin/env python3
"""Export deterministic SIFT1M queries and published ground truth, not synthetic data."""
import hashlib
import json
from pathlib import Path
import struct
import h5py
import numpy as np

HERE=Path(__file__).resolve().parent
data=HERE/'data'
manifest={'dataset':'SIFT1M','url':'https://ann-benchmarks.com/sift-128-euclidean.hdf5',
          'query_selection_seed':20261114,'train_selection_seed':731,'files':{}}
def write(name,rows,dtype):
    path=data/name
    with path.open('wb') as f:
        f.write(struct.pack('<QQ',*rows.shape))
        for start in range(0,len(rows),16384):
            f.write(np.asarray(rows[start:start+16384],dtype=dtype).tobytes())
    with path.open('rb') as f:sha=hashlib.file_digest(f,'sha256').hexdigest()
    manifest['files'][name]={'shape':list(rows.shape),'dtype':dtype,'sha256':sha}

with h5py.File(data/'sift-128-euclidean.hdf5','r') as f:
    assert f['train'].shape==(1000000,128) and f['test'].shape==(10000,128)
    query_ids=np.sort(np.random.default_rng(20261114).choice(10000,1024,replace=False))
    train_ids=np.sort(np.random.default_rng(731).choice(1000000,100000,replace=False))
    write('base.f32',f['train'],'<f4')
    write('queries.f32',f['test'][query_ids],'<f4')
    write('truth.i64',f['neighbors'][query_ids,:10],'<i8')
    # Contiguous full read avoids pathological h5py point-selection cost.
    base=np.memmap(data/'base.f32',dtype='<f4',offset=16,shape=(1000000,128),mode='r')
    write('training.f32',base[train_ids],'<f4')
    manifest['query_ids']=query_ids.tolist()
    manifest['hdf5_attributes']={k:str(v) for k,v in f.attrs.items()}
(data/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
print('SIFT1M exported: one million vectors, 1024 fixed queries, published top-10 ground truth')
