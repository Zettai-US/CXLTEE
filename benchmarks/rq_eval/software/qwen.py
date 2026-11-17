#!/usr/bin/env python3
"""RQ1 software analog. Timings include real encrypted KV export/reload."""
import argparse,hashlib,json,os,resource,time
from pathlib import Path
from platform_check import inventory,save
p=argparse.ArgumentParser();p.add_argument('--model',required=True);p.add_argument('--prompt',type=int,required=True)
p.add_argument('--generate',type=int,default=128);p.add_argument('--mode',choices=['software_direct','software_bounce','gpu_reference'],required=True)
p.add_argument('--out',type=Path,required=True);p.add_argument('--cpu-set',default='0,1,2,3')
a=p.parse_args();assert not a.out.exists()
os.sched_setaffinity(0,{int(x) for x in a.cpu_set.split(',')})
for k,v in {'OMP_NUM_THREADS':'4','MKL_NUM_THREADS':'4','OPENBLAS_NUM_THREADS':'4',
            'OMP_WAIT_POLICY':'PASSIVE','KMP_BLOCKTIME':'0','GOMP_SPINCOUNT':'0'}.items():os.environ[k]=v
r=dict(status='PREFLIGHT',rq='RQ1 software analog',path=a.mode,prompt=a.prompt,generate=a.generate,batch=1,fpga_involved=False)
save(a.out,r)
try:
    r['platform']=inventory();save(a.out,r)
    import torch
    from transformers import AutoModelForCausalLM,AutoTokenizer
    from kv_cache import EncryptedKV
    from transformers.cache_utils import DynamicCache
    class Reference(DynamicCache):
        updates=[]
        def evidence(self):return {'path':'gpu_reference','correctness_control_only':True}
        def close(self):torch.cuda.synchronize();self.layers=[]
    def make_cache(capacity):
        return Reference(config=model.config) if a.mode=='gpu_reference' else EncryptedKV(model.config,capacity,a.mode)
    # Primary context wait policy is fixed before torch initializes CUDA.
    import ctypes as C
    cuda=C.CDLL('libcuda.so.1');assert cuda.cuInit(0)==0
    assert cuda.cuDevicePrimaryCtxSetFlags_v2(0,4)==0
    torch.set_num_threads(4);torch.set_num_interop_threads(1);torch.manual_seed(271828)
    torch.backends.cuda.matmul.allow_tf32=False
    model=AutoModelForCausalLM.from_pretrained(a.model,local_files_only=True,dtype=torch.bfloat16,attn_implementation='sdpa').to('cuda').eval()
    tok=AutoTokenizer.from_pretrained(a.model,local_files_only=True)
    base=tok.encode('Explain the following technical report clearly. A computer system stores previous attention keys and values to continue generating text. Compare memory placement, transfer cost, and response latency. ',add_special_tokens=False)
    prompt=(base*((a.prompt+len(base)-1)//len(base)))[:a.prompt]
    cpu_input=torch.tensor([prompt],dtype=torch.long,pin_memory=True)
    r.update(input_sha256=hashlib.sha256(cpu_input.numpy().tobytes()).hexdigest(),model_config_sha256=hashlib.sha256((Path(a.model)/'config.json').read_bytes()).hexdigest(),
        warmup_prompt_tokens=a.prompt,warmup_capacity_tokens=a.prompt+a.generate,
        warmup_scope='One full-shape prefill through the same path, then a fresh measured cache/key; not a cold-start measurement',status='WARMUP')
    save(a.out,r)
    with torch.inference_mode():
        warm_start=time.monotonic_ns();warm=make_cache(a.prompt+a.generate)
        model(input_ids=cpu_input.to('cuda'),past_key_values=warm,use_cache=True,logits_to_keep=1)
        warm.close();del warm;torch.cuda.synchronize()
        r['warmup_seconds']=(time.monotonic_ns()-warm_start)/1e9
        cache=make_cache(a.prompt+a.generate)
        torch.cuda.reset_peak_memory_stats();r['status']='MEASURING';save(a.out,r)
        cpu_start=time.process_time_ns();start=time.monotonic_ns();tokens=[];steps=[]
        inputs=cpu_input.to('cuda',non_blocking=True)
        out=model(input_ids=inputs,past_key_values=cache,use_cache=True,logits_to_keep=1)
        next_token=out.logits[:,-1,:].argmax(-1,keepdim=True);tokens.append(next_token);del out
        torch.cuda.synchronize();first=time.monotonic_ns()
        for _ in range(a.generate-1):
            t=time.monotonic_ns();out=model(input_ids=next_token,past_key_values=cache,use_cache=True,logits_to_keep=1)
            next_token=out.logits[:,-1,:].argmax(-1,keepdim=True);tokens.append(next_token);del out
            torch.cuda.synchronize();steps.append(time.monotonic_ns()-t)
        output=torch.cat(tokens,dim=1).cpu().numpy();end=time.monotonic_ns();cpu_end=time.process_time_ns()
        r.update(status='COMPLETE_REQUIRES_PAIR_COMPARISON',ttft_ms=(first-start)/1e6,token_latency_ms=[x/1e6 for x in steps],
            total_s=(end-start)/1e9,tokens_per_s=a.generate*1e9/(end-start),decode_tokens_per_s=(a.generate-1)*1e9/(end-first),
            cpu_ms_per_token=(cpu_end-cpu_start)/1e6/a.generate,process_cpu_ms=(cpu_end-cpu_start)/1e6,
            peak_gpu_allocated_bytes=torch.cuda.max_memory_allocated(),peak_gpu_reserved_bytes=torch.cuda.max_memory_reserved(),
            process_peak_rss_bytes=resource.getrusage(resource.RUSAGE_SELF).ru_maxrss*1024,
            token_sha256=hashlib.sha256(output.tobytes()).hexdigest(),tokens=output.tolist(),transfer=cache.evidence())
        save(a.out,r);save(a.out.with_suffix('.stages.json'),cache.updates);cache.close()
except BaseException as e:
    r.update(status='FAILED',error=repr(e));save(a.out,r);raise
