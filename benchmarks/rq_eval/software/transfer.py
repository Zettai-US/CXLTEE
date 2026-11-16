#!/usr/bin/env python3
"""RQ3 software analog; explicit CPU K1 and vendor CC-on K2, raw samples."""
import argparse,ctypes as C,json,os,sys,threading,time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from crypto import Store
from lease import Lease
from platform_check import inventory,save
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from vendor_transfer import VendorTransfer
from scheduler import schedule


class Backend(VendorTransfer):
    def __init__(self,size,depth,mode):
        super().__init__(size,depth);self.mode=mode
    def state(self):
        slot=self.bind_worker()
        if not hasattr(self.local,'crypto'):
            self.local.crypto=Store()
            self.local.lease=Lease(self.local.crypto.session)
            self.local.request=0
            self.local.input=C.create_string_buffer(bytes([0x63])*self.size)
            self.local.bounce=C.create_string_buffer(self.size) if self.mode=='software_bounce' else None
        return slot,self.local.crypto,self.local.input,self.local.bounce


def run_one(backend,uuid,records,index,phase,stop):
    if stop.is_set():return dict(index=index,phase=phase,status='NOT_SUBMITTED_AFTER_FAILURE')
    start=time.monotonic_ns();cpu=time.thread_time_ns()
    try:
        (source,returned,gpu,stream),store,plain,bounce=backend.state()
        lease=backend.local.lease;backend.local.request+=1
        token=lease.claim(store.session,lease.epoch,backend.local.request)
        ticks=[time.monotonic_ns()]
        sealed=store.seal(C.addressof(plain),backend.size);ticks.append(time.monotonic_ns())
        store.open_into(sealed,C.addressof(bounce) if bounce is not None else source)
        ticks.append(time.monotonic_ns())
        if bounce is not None:C.memmove(source,bounce,backend.size)
        lease.publish(token);lease.submit(token)
        ticks.append(time.monotonic_ns())
        backend.cuda.call('cuMemcpyHtoDAsync_v2',gpu,source,backend.size,stream);ticks.append(time.monotonic_ns())
        backend.cuda.call('cuMemcpyDtoHAsync_v2',returned,gpu,backend.size,stream);ticks.append(time.monotonic_ns())
        backend.cuda.call('cuStreamSynchronize',stream);ticks.append(time.monotonic_ns())
        lease.complete(token);lease.output(token)
        if backend.cuda.libc.memcmp(plain,returned,backend.size):raise ValueError('full authenticated roundtrip mismatch')
        ticks.append(time.monotonic_ns());lease.retire(token);del sealed
        return dict(index=index,phase=phase,status='SOFTWARE_CC_ROUNDTRIP_VERIFIED',start_ns=start,end_ns=time.monotonic_ns(),
            caller_thread_cpu_ns=time.thread_time_ns()-cpu,requested_useful_bytes=backend.size,
            stages_ns=dict(zip(('k1_seal','k1_open','extra_cpu_copy','h2d_api','d2h_api','gpu_drain','compare'),
                              [b-a for a,b in zip(ticks,ticks[1:])])),
            h2d_payload_bytes=backend.size,d2h_payload_bytes=backend.size,k1_tag_bytes=records*16,
            extra_cpu_copy_bytes=backend.size if bounce is not None else 0,
            physical_bus_bytes=None,driver_internal_copy_bytes=None)
    except Exception as e:
        stop.set();return dict(index=index,phase=phase,status='FAILED_NO_RETRY',error=repr(e),start_ns=start,end_ns=time.monotonic_ns())


def main():
    p=argparse.ArgumentParser();p.add_argument('--size',type=int,choices=[4096,65536,1048576,16777216],required=True)
    p.add_argument('--depth',type=int,choices=[1,2,4,8],required=True);p.add_argument('--operations',type=int,required=True)
    p.add_argument('--mode',choices=['software_direct','software_bounce'],required=True);p.add_argument('--out',type=Path,required=True)
    p.add_argument('--calibration',action='store_true');a=p.parse_args();a.out.mkdir()
    os.sched_setaffinity(0,set(range(8)));assert a.operations>0
    r=dict(status='PREFLIGHT',rq='RQ3 software analog',fpga_involved=False,collector_schema=2,parameters=vars(a)|{'out':str(a.out)},
        record_bytes=4096,cpu_scope='guest process user+system including worker threads and journal; host QEMU separately',
        input='TD-private common fixed public bytes 0x63; fresh K1 nonce per operation',
        timing='TD CLOCK_MONOTONIC API spans; no FPGA or separately observable K2 stages')
    save(a.out/'state.json',r)
    try:
        r['platform']=inventory();backend=Backend(a.size,a.depth,a.mode)
        r.update(pinned_allocated_bytes=2*a.size*a.depth,extra_bounce_allocated_bytes=a.size*a.depth if a.mode=='software_bounce' else 0,
                 gpu_allocated_payload_bytes=a.size*a.depth,status='WARMUP');save(a.out/'state.json',r)
        stop=threading.Event()
        with ThreadPoolExecutor(max_workers=a.depth) as executor,(a.out/'operations.jsonl').open('x') as f:
            def run(n,phase):return schedule(executor,backend,backend.uuid,a.size//4096,n,a.depth,phase,f,stop,
                run=run_one,success_status='SOFTWARE_CC_ROUNDTRIP_VERIFIED')
            r['warmup']=run(max(8,a.depth*2),'warmup');assert not stop.is_set()
            r['status']='MEASURING';save(a.out/'state.json',r)
            r['window']=window=run(a.operations,'calibration' if a.calibration else 'measured')
        if window['failed']:raise RuntimeError('transfer failure; no further GPU commands')
        backend.close_drained()
        seconds=(window['end_ns']-window['start_ns'])/1e9
        r.update(status='CALIBRATION_ONLY' if a.calibration else 'COMPLETE_REQUIRES_PAIR_COMPARISON' if seconds>=30 else 'WINDOW_TOO_SHORT',
                 useful_GB_per_s=a.operations*a.size/seconds/1e9,process_cpu_ms=window['process_cpu_ns']/1e6,
                 measured_seconds=seconds,total_useful_bytes=a.operations*a.size)
        save(a.out/'state.json',r)
    except BaseException as e:r.update(status='FAILED',error=repr(e));save(a.out/'state.json',r);raise


if __name__=='__main__':main()
