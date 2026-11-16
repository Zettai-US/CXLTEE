#!/usr/bin/env python3
"""SIFT1M IVF1024-Flat: Faiss CPU coarse routing, PyTorch GPU exact rerank.

Encrypted posting lists live in TD RAM. Both paths use the same index,
queries, exact GPU implementation and stock CC driver. This is explicitly a
software application implementation, not a measurement of Faiss GPU or FPGA.
"""
import argparse,ctypes as C,gc,hashlib,os,resource,time
from pathlib import Path
from crypto import Store
from platform_check import inventory,save
p=argparse.ArgumentParser();p.add_argument('--index',type=Path,required=True);p.add_argument('--data',type=Path,required=True)
p.add_argument('--nprobe',type=int,choices=[1,4,16,64,256],required=True)
p.add_argument('--mode',choices=['software_direct','software_bounce'],required=True);p.add_argument('--out',type=Path,required=True)
a=p.parse_args();assert not a.out.exists();os.sched_setaffinity(0,{0,1,2,3})
for k,v in {'OMP_NUM_THREADS':'4','MKL_NUM_THREADS':'4','OPENBLAS_NUM_THREADS':'4','OMP_WAIT_POLICY':'PASSIVE','KMP_BLOCKTIME':'0','GOMP_SPINCOUNT':'0'}.items():os.environ[k]=v
r=dict(status='PREFLIGHT',rq='RQ1 software analog',path=a.mode,nprobe=a.nprobe,batch=32,k=10,fpga_involved=False,
       implementation='Faiss CPU coarse quantizer + PyTorch GPU IVF exact rerank; identical both paths',samples=[])
save(a.out,r)
try:
    r['platform']=inventory()
    import faiss,numpy as np,torch
    torch.set_num_threads(4);torch.set_num_interop_threads(1);faiss.omp_set_num_threads(4)
    torch.backends.cuda.matmul.allow_tf32=False
    cuda=C.CDLL('libcuda.so.1');assert cuda.cuInit(0)==0;assert cuda.cuDevicePrimaryCtxSetFlags_v2(0,4)==0
    index=faiss.read_index(str(a.index));assert index.nlist==1024 and index.d==128 and index.ntotal==1000000
    def read(name,dtype):
        with (a.data/name).open('rb') as f:
            shape=np.fromfile(f,dtype='<u8',count=2);return np.fromfile(f,dtype=dtype).reshape(tuple(shape))
    queries=read('queries.f32','<f4');truth=read('truth.i64','<i8')
    assert queries.shape==(1024,128) and truth.shape==(1024,10)
    index.nprobe=a.nprobe;ref_d,ref_i=index.search(queries,10)
    coarse=faiss.clone_index(index.quantizer)
    r.update(query_sha256=hashlib.sha256(queries.tobytes()).hexdigest(),faiss_version=faiss.__version__)
    with a.index.open('rb') as f:r['index_sha256']=hashlib.file_digest(f,'sha256').hexdigest()
    store=Store();sealed=[];lengths=[];stages={}
    def add(name,t,nbytes=0):
        s=stages.setdefault(name,dict(wall_ns=0,bytes=0,calls=0));s['wall_ns']+=time.monotonic_ns()-t;s['bytes']+=nbytes;s['calls']+=1
    ingress_start=time.monotonic_ns();ingress_cpu=time.process_time_ns()
    for li in range(1024):
        n=index.invlists.list_size(li);assert n>0
        vectors=faiss.rev_swig_ptr(index.invlists.get_codes(li),n*512)
        ids=faiss.rev_swig_ptr(index.invlists.get_ids(li),n)
        packed=np.concatenate([vectors,ids.view(np.uint8)])
        sealed.append(store.seal(packed.ctypes.data,packed.nbytes));lengths.append(n)
    ingestion_ns=time.monotonic_ns()-ingress_start;ingestion_cpu_ns=time.process_time_ns()-ingress_cpu
    del index,vectors,ids,packed;gc.collect()
    capacity=sum(lengths)*520
    pinned=torch.empty(capacity,dtype=torch.uint8,pin_memory=True)
    bounce=torch.empty(capacity,dtype=torch.uint8) if a.mode=='software_bounce' else None
    arena=torch.empty(capacity,dtype=torch.uint8,device='cuda')
    query_pinned=torch.empty((32,128),dtype=torch.float32,pin_memory=True)
    query_gpu=torch.empty((32,128),dtype=torch.float32,device='cuda')
    def batch(q):
        start=time.monotonic_ns();cpu=time.process_time_ns()
        t=time.monotonic_ns();query_object=store.seal(q.ctypes.data,q.nbytes);add('query_k1_seal',t,q.nbytes)
        t=time.monotonic_ns();store.open_into(query_object,query_pinned.data_ptr());add('query_k1_open',t,q.nbytes)
        t=time.monotonic_ns();_,probes=coarse.search(query_pinned.numpy(),a.nprobe);add('coarse_cpu_routing',t)
        chosen=np.unique(probes);offsets={};offset=0
        t=time.monotonic_ns()
        for li in chosen:
            obj=sealed[int(li)];offsets[int(li)]=offset
            store.open_into(obj,(bounce if bounce is not None else pinned).data_ptr()+offset);offset+=obj.width
        add('index_k1_open',t,offset)
        if bounce is not None:
            t=time.monotonic_ns();C.memmove(pinned.data_ptr(),bounce.data_ptr(),offset);add('explicit_cpu_bounce_copy',t,offset)
        t=time.monotonic_ns();arena[:offset].copy_(pinned[:offset],non_blocking=True);query_gpu.copy_(query_pinned,non_blocking=True)
        torch.cuda.synchronize();add('vendor_h2d_and_drain',t,offset+q.nbytes)
        t=time.monotonic_ns();outs=[];dists=[]
        for qi in range(len(q)):
            vectors=[];ids=[]
            for li in probes[qi]:
                li=int(li);off=offsets[li];n=lengths[li]
                vectors.append(arena[off:off+n*512].view(torch.float32).reshape(n,128))
                ids.append(arena[off+n*512:off+n*520].view(torch.int64))
            v=torch.cat(vectors);ix=torch.cat(ids);query=query_gpu[qi]
            distance=(v*v).sum(1)-2*(v@query)+(query*query).sum()
            d,pos=torch.topk(distance,10,largest=False,sorted=True);dists.append(d);outs.append(ix[pos])
        torch.cuda.synchronize();add('gpu_exact_search_and_drain',t)
        t=time.monotonic_ns();out=torch.stack(outs).cpu().numpy();distance=torch.stack(dists).cpu().numpy();add('output_readback',t,out.nbytes+distance.nbytes)
        return out,distance,dict(start_ns=start,end_ns=time.monotonic_ns(),cpu_ns=time.process_time_ns()-cpu,selected_lists=len(chosen),h2d_payload_bytes=offset+q.nbytes,extra_copy_bytes=offset if bounce is not None else 0)
    r['status']='WARMUP';save(a.out,r);batch(queries[:32]);stages.clear()
    torch.cuda.reset_peak_memory_stats();r['status']='MEASURING';save(a.out,r)
    outputs=[];distances=[];start=time.monotonic_ns();cpu=time.process_time_ns()
    for off in range(0,len(queries),32):
        out,d,row=batch(queries[off:off+32]);outputs.append(out);distances.append(d);row['query_offset']=off;r['samples'].append(row);save(a.out,r)
    end=time.monotonic_ns();cpu_ns=time.process_time_ns()-cpu
    output=np.concatenate(outputs);distance=np.concatenate(distances)
    recall=np.mean([len(set(x)&set(y))/10 for x,y in zip(output,truth)])
    agreement=np.mean([len(set(x)&set(y))/10 for x,y in zip(output,ref_i)])
    assert np.all(np.isfinite(distance)) and np.allclose(distance,ref_d,rtol=2e-4,atol=1),'GPU distances differ from identical IVF CPU reference'
    r.update(status='COMPLETE_REQUIRES_PAIR_COMPARISON',query_count=len(queries),
        queries_per_s=len(queries)*1e9/(end-start+ingestion_ns),steady_queries_per_s=len(queries)*1e9/(end-start),
        ingestion_once_ns=ingestion_ns,ingestion_once_cpu_ns=ingestion_cpu_ns,
        cpu_ms_per_query=(cpu_ns+ingestion_cpu_ns)/1e6/len(queries),steady_cpu_ms_per_query=cpu_ns/1e6/len(queries),
        recall_at_10=float(recall),cpu_reference_top10_overlap=float(agreement),cpu_reference_distances_agree=True,
        output_sha256=hashlib.sha256(output.tobytes()).hexdigest(),stages=stages,
        encrypted_index_bytes=capacity,tag_bytes=sum(len(x.tags) for x in sealed),
        pinned_staging_bytes=capacity+query_pinned.numel()*4,extra_bounce_bytes=capacity if bounce is not None else 0,
        peak_gpu_allocated_bytes=torch.cuda.max_memory_allocated(),peak_gpu_reserved_bytes=torch.cuda.max_memory_reserved(),
        peak_process_rss_bytes=resource.getrusage(resource.RUSAGE_SELF).ru_maxrss*1024,
        driver_internal_staging_bytes=None,physical_pcie_bytes=None)
    save(a.out,r);np.save(a.out.with_suffix('.output.npy'),output);store.close()
except BaseException as e:r.update(status='FAILED',error=repr(e));save(a.out,r);raise
