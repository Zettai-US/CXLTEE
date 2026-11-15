import unittest
import numpy as np
from run_case import validate_arrays

class Validation(unittest.TestCase):
    def setUp(self):
        self.base=np.zeros((100,128),dtype=np.float32);self.base[:,0]=np.arange(100)
        self.q=np.zeros((1024,128),dtype=np.float32)
        self.ids=np.tile(np.arange(10),(1024,1));self.d=(self.ids**2).astype(np.float32)
    def test_good_and_recall(self):
        self.assertEqual(validate_arrays(self.ids,self.d,self.base,self.q,self.ids,self.d)['recall_at_10'],1)
    def test_corrupt_distance(self):
        self.d[7,3]+=1
        with self.assertRaisesRegex(ValueError,'source vectors'):validate_arrays(self.ids,self.d,self.base,self.q,self.ids)
    def test_duplicate_neighbor(self):
        self.ids[0,1]=self.ids[0,0]
        with self.assertRaisesRegex(ValueError,'Duplicate'):validate_arrays(self.ids,self.d,self.base,self.q,self.ids)
    def test_different_candidate_ranking(self):
        with self.assertRaisesRegex(ValueError,'CPU IVF'):validate_arrays(self.ids,self.d,self.base,self.q,self.ids,self.d+3)

if __name__=='__main__':unittest.main()
