import io,json,threading,time,unittest
from concurrent.futures import ThreadPoolExecutor
from scheduler import schedule


class SchedulerTests(unittest.TestCase):
    def test_executor_wait_is_included_in_interface_latency(self):
        def work(backend,uuid,records,index,phase,stop):
            start=time.monotonic_ns();time.sleep(.005)
            return dict(index=index,phase=phase,status='OK',start_ns=start,end_ns=time.monotonic_ns())
        journal=io.StringIO()
        with ThreadPoolExecutor(max_workers=1) as pool:
            result=schedule(pool,None,None,1,8,4,'measured',journal,threading.Event(),work,'OK')
        rows=[json.loads(x) for x in journal.getvalue().splitlines()]
        self.assertEqual(result['successful_operations'],8);self.assertEqual(result['max_interface_tasks'],4)
        self.assertTrue(any(r['executor_wait_ns']>5_000_000 for r in rows))
        for row in rows:
            self.assertEqual(row['interface_latency_ns'],row['executor_wait_ns']+row['end_ns']-row['start_ns']+row['completion_collection_wait_ns'])


if __name__=='__main__':unittest.main()
