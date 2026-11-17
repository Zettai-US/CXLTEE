import unittest
from concurrent.futures import ThreadPoolExecutor
from lease import Lease,Rejected,Token


class LeaseTests(unittest.TestCase):
    def test_competing_reservations_cannot_alias_output(self):
        lease=Lease(b'A')
        def claim(n):
            try:return lease.claim(b'A',1,n)
            except Rejected:return None
        with ThreadPoolExecutor(max_workers=8) as pool:tokens=list(pool.map(claim,range(8)))
        self.assertEqual(sum(x is not None for x in tokens),1)

    def test_revoke_requires_drain_before_reuse_and_suppresses_output(self):
        lease=Lease(b'A');token=lease.claim(b'A',1,1);lease.publish(token);lease.submit(token);lease.revoke()
        with self.assertRaises(Rejected):lease.retire(token)
        with self.assertRaises(Rejected):lease.claim(b'A',1,2)
        lease.complete(token)
        with self.assertRaises(Rejected):lease.output(token)
        lease.retire(token)
        with self.assertRaises(Rejected):lease.claim(b'A',1,2)

    def test_reset_invalidates_late_publication(self):
        lease=Lease(b'A');old=lease.claim(b'A',1,1);lease.reset_writer();new=lease.claim(b'A',2,2)
        with self.assertRaises(Rejected):lease.publish(old)
        lease.publish(new);self.assertEqual(lease.state,'READY')

    def test_replay_and_cross_session(self):
        lease=Lease(b'A');token=lease.claim(b'A',1,1);lease.publish(token);lease.submit(token);lease.complete(token);lease.retire(token)
        with self.assertRaises(Rejected):lease.claim(b'A',1,1)
        with self.assertRaises(Rejected):lease.claim(b'B',1,2)

    def test_foreign_session_cannot_read_or_retire_existing_output(self):
        lease=Lease(b'A');owner=lease.claim(b'A',1,1)
        lease.publish(owner);lease.submit(owner);lease.complete(owner)
        foreign=Token(b'B',owner.epoch,owner.request)
        with self.assertRaises(Rejected):lease.output(foreign)
        with self.assertRaises(Rejected):lease.retire(foreign)
        self.assertEqual(lease.state,'DONE')
        lease.output(owner);lease.retire(owner)
        self.assertEqual(lease.state,'FREE')


if __name__=='__main__':unittest.main()
