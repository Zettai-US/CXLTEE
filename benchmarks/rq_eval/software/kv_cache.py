"""Real GPU KV -> K1 ciphertext in TD RAM -> authenticated vendor CC copy.

Both paths use the stock driver's K2. The optional extra CPU copy is the only
path difference. This does not eliminate the vendor driver's internal staging.
"""
import ctypes as C
from pathlib import Path
import time
import torch
from transformers.cache_utils import Cache, DynamicLayer
from crypto import Store


class Copies:
    def __init__(self):
        libraries=list(Path(torch.__file__).resolve().parents[1].glob('nvidia/**/libcudart.so.*'))
        if not libraries: raise RuntimeError('CUDA runtime library absent')
        self.lib=C.CDLL(str(sorted(libraries)[0]))
        self.lib.cudaMemcpy2DAsync.argtypes=[C.c_void_p,C.c_size_t,C.c_void_p,C.c_size_t,
                                           C.c_size_t,C.c_size_t,C.c_int,C.c_void_p]
        self.lib.cudaStreamSynchronize.argtypes=[C.c_void_p]
        self.lib.cudaGetErrorString.argtypes=[C.c_int];self.lib.cudaGetErrorString.restype=C.c_char_p
    def call(self,name,*args):
        rc=getattr(self.lib,name)(*args)
        if rc: raise RuntimeError(f'{name}: {rc} {self.lib.cudaGetErrorString(rc).decode()}')
    def copy(self,dst,dpitch,src,spitch,width,rows,kind):
        self.call('cudaMemcpy2DAsync',dst,dpitch,src,spitch,width,rows,kind,torch.cuda.current_stream().cuda_stream)
    def sync(self): self.call('cudaStreamSynchronize',torch.cuda.current_stream().cuda_stream)


class Layer(DynamicLayer):
    def __init__(self,owner,index):
        super().__init__();self.owner=owner;self.index=index;self.length=0;self.segments=[[],[]]
        self.dtype=torch.bfloat16;self.device=torch.device('cuda');self.is_initialized=True
    def get_seq_length(self):return self.length
    def update(self,key,value,*args,**kwargs):
        o=self.owner;q=key.shape[-2];end=self.length+q
        if end>o.capacity:raise RuntimeError('KV capacity exceeded')
        pitch=o.capacity*o.head_dim*2;rows=o.heads;offset=self.length*o.head_dim*2;width=q*o.head_dim*2
        stats={'layer':self.index,'prefix':end,'appended':q,'start_ns':time.monotonic_ns()}
        for j,src in enumerate((key.contiguous(),value.contiguous())):
            ptr=o.pinned[j].data_ptr()
            t=time.monotonic_ns();o.cuda.copy(ptr+offset,pitch,src.data_ptr(),width,width,rows,2);o.cuda.sync()
            o.add('kv_export_and_drain',t,width*rows)
            t=time.monotonic_ns();sealed=o.store.seal(ptr+offset,width,rows,pitch);o.add('k1_seal',t,width*rows)
            self.segments[j].append((offset,sealed));o.cipher_bytes+=width*rows;o.tag_bytes+=len(sealed.tags)
            t=time.monotonic_ns()
            destination=o.bounce[j].data_ptr() if o.mode=='software_bounce' else ptr
            for off,record in self.segments[j]:o.store.open_into(record,destination+off,pitch)
            o.add('k1_authenticate_decrypt',t,end*o.head_dim*2*rows)
            if o.mode=='software_bounce':
                t=time.monotonic_ns()
                for row in range(rows):C.memmove(ptr+row*pitch,destination+row*pitch,end*o.head_dim*2)
                o.add('explicit_cpu_bounce_copy',t,end*o.head_dim*2*rows)
            t=time.monotonic_ns()
            o.cuda.copy(o.scratch[j].data_ptr(),pitch,ptr,pitch,end*o.head_dim*2,rows,1)
            # Drain prevents reuse of pinned storage until CC encryption/copy completes.
            o.cuda.sync();o.add('vendor_h2d_and_drain',t,end*o.head_dim*2*rows)
        stats['end_ns']=time.monotonic_ns();o.updates.append(stats);self.length=end
        return o.scratch[0,:,:,:end,:],o.scratch[1,:,:,:end,:]


class EncryptedKV(Cache):
    def __init__(self,config,capacity,mode):
        assert mode in ('software_direct','software_bounce')
        self.capacity=capacity;self.mode=mode;self.heads=config.num_key_value_heads;self.head_dim=config.head_dim
        self.store=Store();self.cuda=Copies();self.stats={};self.updates=[];self.cipher_bytes=self.tag_bytes=0
        shape=(2,1,self.heads,capacity,self.head_dim)
        self.pinned=torch.empty(shape,dtype=torch.bfloat16,pin_memory=True)
        self.bounce=torch.empty(shape,dtype=torch.bfloat16) if mode=='software_bounce' else None
        self.scratch=torch.empty(shape,dtype=torch.bfloat16,device='cuda')
        super().__init__(layers=[Layer(self,i) for i in range(config.num_hidden_layers)])
    def add(self,name,start,nbytes):
        row=self.stats.setdefault(name,{'wall_ns':0,'bytes':0,'calls':0})
        row['wall_ns']+=time.monotonic_ns()-start;row['bytes']+=nbytes;row['calls']+=1
    def evidence(self):
        return dict(path=self.mode,fpga_involved=False,cxl_storage=False,k1='AES-256-GCM CPU/OpenSSL, 4096-byte records',
            k2='stock NVIDIA confidential-compute driver; internal timestamps/bytes unavailable',
            encrypted_kv_bytes=self.cipher_bytes,tag_bytes=self.tag_bytes,
            pinned_staging_bytes=self.pinned.numel()*2,
            extra_private_bounce_bytes=self.bounce.numel()*2 if self.bounce is not None else 0,
            gpu_kv_scratch_bytes=self.scratch.numel()*2,stages=self.stats,
            physical_pcie_bytes=None,driver_internal_staging_bytes=None,
            timing_clock='TD CLOCK_MONOTONIC; synchronous API intervals, no cross-device timestamp summation',
            cache_policy='per-layer synchronous encrypted offload, same both paths')
    def close(self):
        self.cuda.sync();self.store.close();self.layers=[];self.pinned=self.bounce=self.scratch=None
