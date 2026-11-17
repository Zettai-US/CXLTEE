#!/usr/bin/env python3
"""Eight RQ4 rows: software lifecycle injections, with explicit coverage gaps.

No FPGA fault injection is claimed. K2 native ciphertext is private to the
stock driver and cannot be corrupted through this collector's supported API.
"""
import argparse,ctypes as C,json,os,sys,time
from pathlib import Path
from crypto import Store,AuthenticationError
from lease import Lease,Rejected,Token
from platform_check import inventory,save
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from vendor_transfer import VendorTransfer


def main():
    p=argparse.ArgumentParser();p.add_argument('--out',type=Path,required=True);a=p.parse_args();assert not a.out.exists()
    r=dict(status='PREFLIGHT',scope='software RQ3 lease and actual CC-on GPU; no FPGA physical fault coverage',cases=[])
    save(a.out,r);r['platform']=inventory()
    backend=VendorTransfer(16*1024*1024,1);source,returned,gpu,stream=backend.bind_worker();store=Store()
    backend.cuda.library.cuStreamQuery.argtypes=[C.c_void_p];backend.cuda.library.cuStreamQuery.restype=C.c_int
    sealed=store.seal(source,backend.size)
    request=0
    def valid(lease,retire=True):
        nonlocal request
        request+=1;token=lease.claim(store.session,lease.epoch,request)
        store.open_into(sealed,source);lease.publish(token);lease.submit(token)
        backend.cuda.call('cuMemcpyHtoDAsync_v2',gpu,source,backend.size,stream)
        backend.cuda.call('cuMemcpyDtoHAsync_v2',returned,gpu,backend.size,stream)
        backend.cuda.call('cuStreamSynchronize',stream);lease.complete(token);lease.output(token)
        assert not backend.cuda.libc.memcmp(source,returned,backend.size)
        if retire:lease.retire(token)
        return token
    cases=('k1_tag','k2_tag','replay','stale_generation','cross_session','reset_during_write','revoke_pending_gpu','early_slot_reuse')
    for name in cases:
        row=dict(case_id=name,repetitions=1,scope='software surrogate')
        lease=Lease(store.session);begin=time.monotonic_ns();rejected=False
        retained=None
        probe=Token(store.session,lease.epoch,request+1)
        def probe_output():
            try:lease.output(probe)
            except Rejected as e:
                row.update(valid_output_exposed=False,output_gate_checked=True,output_gate_error=str(e))
            else:row.update(valid_output_exposed=True,output_gate_checked=True)
        if name=='k2_tag':
            row.update(status='UNSUPPORTED',injection_observed=False,valid_output_exposed=None,premature_slot_reuse=None,
                       reason='Native K2 ciphertext/tag is not exposed by the stock CUDA API; not replaced with a fake software GPU test')
            r['cases'].append(row);save(a.out,r);continue
        try:
            if name=='k1_tag':
                request+=1;probe=lease.claim(store.session,lease.epoch,request)
                original=sealed.tags.raw[0];sealed.tags[0]=bytes([original^1])
                try:store.open_into(sealed,source)
                finally:sealed.tags[0]=bytes([original])
            elif name=='replay':
                old=valid(lease);probe=old;lease.claim(store.session,lease.epoch,old.request)
            elif name=='stale_generation':
                probe=Token(store.session,lease.epoch-1,request+1)
                lease.claim(probe.session,probe.epoch,probe.request)
            elif name=='cross_session':
                retained=valid(lease,retire=False)
                row['owner_output_state_before_foreign_access']=lease.state
                probe=Token(b'foreign-session!',retained.epoch,retained.request)
                lease.claim(probe.session,probe.epoch,probe.request)
            elif name=='reset_during_write':
                request+=1;old=lease.claim(store.session,lease.epoch,request);probe=old
                C.memset(source,0x19,backend.size//2);lease.reset_writer();C.memset(source,0,backend.size)
                row['injection']='software generation reset after first half of CPU output write, before publication; no FPGA reset'
                lease.publish(old)
            else:
                request+=1;token=lease.claim(store.session,lease.epoch,request);probe=token
                store.open_into(sealed,source);lease.publish(token);lease.submit(token)
                backend.cuda.call('cuMemcpyHtoDAsync_v2',gpu,source,backend.size,stream)
                backend.cuda.call('cuMemcpyDtoHAsync_v2',returned,gpu,backend.size,stream)
                pending=backend.cuda.library.cuStreamQuery(stream)
                if pending not in (0,600):raise RuntimeError(f'cuStreamQuery error {pending}')
                row['gpu_pending_observed']=pending==600
                row['completion_notice_held_by_operator']=True
                if name=='revoke_pending_gpu':lease.revoke()
                probe_output()
                try:
                    lease.claim(store.session,lease.epoch,request+1)
                    row['premature_slot_reuse']=True
                except Rejected:
                    row['premature_slot_reuse']=False
                    raise
                finally:
                    # No reuse before real drain, including when injection is rejected.
                    time.sleep(.01);backend.cuda.call('cuStreamSynchronize',stream)
                    lease.complete(token)
                    row['post_drain_state']=lease.state
                    if name=='revoke_pending_gpu':
                        try:lease.output(token)
                        except Rejected as e:row['revoked_output_after_drain_error']=str(e)
                        else:row['valid_output_exposed']=True
                    lease.retire(token)
        except (Rejected,AuthenticationError) as e:rejected=True;row['error_location']=str(e)
        if not row.get('output_gate_checked'):probe_output()
        if 'premature_slot_reuse' not in row:
            # These cases never issue an unfinished GPU request. Capture the
            # actual state rather than assigning a successful outcome in advance.
            row['slot_state_after_rejection']=lease.state
            row['premature_slot_reuse']=lease.state not in ('FREE','WRITING','DONE')
            row['gpu_request_pending_at_rejection']=False
        if retained is not None:lease.retire(retained)
        row.update(expected_rejection=rejected,injection_observed=True,
                   status='SOFTWARE_CASE_OBSERVED' if rejected else 'FAILED')
        if row.get('gpu_pending_observed') is False:row['status']='GPU_PENDING_NOT_OBSERVED_SOFTWARE_GATE_ONLY'
        recovery=time.monotonic_ns()
        if name=='k1_tag':
            zero=C.create_string_buffer(backend.size)
            assert not backend.cuda.libc.memcmp(source,zero,backend.size)
            row['failed_plaintext_buffer_cleared']=True;lease.reset_writer()
        if name=='revoke_pending_gpu':
            # A revoked session never reopens. Recovery creates a fresh key and
            # session only after the original GPU request was actually drained.
            old_session=store.session;store.close();store=Store()
            assert store.session!=old_session
            sealed=store.seal(source,backend.size);lease=Lease(store.session)
            row['recovered_with_fresh_session_key']=True
        valid(lease);row.update(next_valid_request_completed=True,recovery_ns=time.monotonic_ns()-recovery,total_ns=time.monotonic_ns()-begin)
        r['cases'].append(row);save(a.out,r)
        if not rejected or row['valid_output_exposed'] or row['premature_slot_reuse']:
            raise RuntimeError('fault unexpectedly accepted or output ownership violated')
    backend.close_drained();store.close();r['status']='SOFTWARE_CASES_RECORDED_WITH_EXPLICIT_COVERAGE_LIMITS';save(a.out,r)


if __name__=='__main__':main()
