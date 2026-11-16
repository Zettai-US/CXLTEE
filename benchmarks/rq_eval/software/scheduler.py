"""Bounded asynchronous interface with explicit enqueue/service/completion ticks."""
from concurrent.futures import wait,FIRST_COMPLETED
import json,time


def schedule(executor,backend,uuid,records,count,depth,phase,journal,stop,run,success_status):
    pending={};index=completed=maximum=0
    start=time.monotonic_ns();cpu=time.process_time_ns()
    def collect(future,metadata):
        request,submitted,occupancy=metadata
        row=future.result();observed=time.monotonic_ns()
        row.update(interface_submit_ns=submitted,collector_completion_ns=observed,
                   interface_requests_after_submit=occupancy,
                   interface_requests_remaining_when_collected=len(pending))
        if 'start_ns' in row and 'end_ns' in row:
            assert submitted<=row['start_ns']<=row['end_ns']<=observed
            row.update(executor_wait_ns=row['start_ns']-submitted,
                       interface_latency_ns=observed-submitted,
                       completion_collection_wait_ns=observed-row['end_ns'])
        journal.write(json.dumps(row,separators=(',',':'))+'\n');journal.flush()
        return row['status']==success_status
    try:
        while pending or (index<count and not stop.is_set()):
            while len(pending)<depth and index<count and not stop.is_set():
                submitted=time.monotonic_ns()
                future=executor.submit(run,backend,uuid,records,index,phase,stop)
                pending[future]=(index,submitted,len(pending)+1);index+=1;maximum=max(maximum,len(pending))
            if not pending:break
            done,_=wait(pending,return_when=FIRST_COMPLETED)
            for future in done:
                metadata=pending.pop(future);completed+=collect(future,metadata)
    except BaseException:
        stop.set()
        # Already issued GPU work must drain; do not cancel or resubmit it.
        for future,metadata in list(pending.items()):
            pending.pop(future)
            try:collect(future,metadata)
            except BaseException:pass
        raise
    return dict(start_ns=start,end_ns=time.monotonic_ns(),process_cpu_ns=time.process_time_ns()-cpu,
                requested_operations=count,submitted_tasks=index,successful_operations=completed,
                max_interface_tasks=maximum,failed=stop.is_set())
