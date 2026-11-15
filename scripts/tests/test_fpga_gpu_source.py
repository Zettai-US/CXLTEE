import importlib.util
import os
from pathlib import Path
import stat
import tempfile
import types
import unittest

spec=importlib.util.spec_from_file_location('source_probe',Path(__file__).resolve().parents[1]/'inspect_fpga_gpu_source.py')
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)

class SourceTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name)
        self.region=self.root/'devices/platform/root0/decoder0.6/region6'
        self.node=self.region/'dax_region6/dax6.0'
        self.pci=self.root/'devices/pci0000:3b/0000:3b:00.0'
        self.mem=self.pci/'mem0'
        self.decoder=self.root/'devices/platform/root0/endpoint7/decoder7.0'
        for p in [self.node,self.mem,self.decoder]:p.mkdir(parents=True)
        for link,target in [('bus/dax/devices/dax6.0',self.node),('bus/cxl/devices/region6',self.region),('bus/cxl/devices/mem0',self.mem),('bus/cxl/devices/decoder7.0',self.decoder),('bus/pci/devices/0000:3b:00.0',self.pci)]:
            path=self.root/link;path.parent.mkdir(parents=True,exist_ok=True);path.symlink_to(target)
        (self.decoder.parent/'uport').symlink_to(self.mem)
        for parent,values in [(self.region,{'commit':'1','mode':'ram','interleave_ways':'1','target0':'decoder7.0','size':'0x400000000','resource':'0xc1f80000000'}),(self.node,{'size':'17179869184','resource':'0xc1f80000000','align':'2097152','dev':'249:0'}),(self.pci,{'vendor':'0x8086','device':'0x0ddb'}),(self.decoder,{'dpa_size':'0x400000000','dpa_resource':'0x0'})]:
            for k,v in values.items():(parent/k).write_text(v)
    def topology(self):return m.inspect_topology(self.root,'dax6.0','0000:3b:00.0')
    def test_real_endpoint_shape(self):
        self.assertEqual(self.topology()['size_bytes'],16<<30)
    def test_wrong_endpoint(self):
        (self.decoder.parent/'uport').unlink();(self.decoder.parent/'uport').symlink_to(self.region)
        with self.assertRaises(ValueError):self.topology()
    def test_wrong_pci_id(self):
        (self.pci/'vendor').write_text('0x1b36')
        with self.assertRaises(ValueError):self.topology()
    def test_interleaved_source(self):
        (self.region/'interleave_ways').write_text('2')
        with self.assertRaises(ValueError):self.topology()
    def test_extent_mismatch(self):
        (self.node/'resource').write_text('0xc1f80001000')
        with self.assertRaises(ValueError):self.topology()
    def test_uncommitted(self):
        (self.region/'commit').write_text('0')
        with self.assertRaises(ValueError):self.topology()
    def test_file_backing_cannot_claim_dax(self):
        topo=self.topology();obj={'kind':'memory-backend-file','share':'on','size':'16G'}
        st=types.SimpleNamespace(st_mode=stat.S_IFREG,st_rdev=os.makedev(249,0))
        self.assertFalse(m.physical_backing(obj,topo,st))
        st.st_mode=stat.S_IFCHR
        self.assertTrue(m.physical_backing(obj,topo,st))
        for key,val in [('share','off'),('offset',4096),('readonly',True),('kind','memory-backend-ram')]:
            self.assertFalse(m.physical_backing(dict(obj,**{key:val}),topo,st))
        st.st_rdev=os.makedev(249,1)
        self.assertFalse(m.physical_backing(obj,topo,st))
    def test_readonly_is_separate_from_writable_source(self):
        topo=self.topology();obj={'kind':'memory-backend-file','share':'on','size':16<<30,'readonly':'on'}
        st=types.SimpleNamespace(st_mode=stat.S_IFCHR,st_rdev=os.makedev(249,0))
        self.assertFalse(m.physical_backing(obj,topo,st))
        self.assertTrue(m.physical_backing(obj,topo,st,allow_readonly=True))
        for size in [None,True,0,'15G','17G','0x400000000','16.0G','16garbage']:
            self.assertFalse(m.physical_backing(dict(obj,size=size),topo,st,allow_readonly=True))
    def test_complete_shared_mapping_only(self):
        topo=self.topology();st=types.SimpleNamespace(st_dev=os.makedev(0,7),st_ino=1820)
        row='1000000000-1400000000 r--s 00000000 00:07 1820 /dev/dax6.0'
        good=m.matching_mappings([row],topo,st,readonly=True)
        self.assertEqual(good[0]['size_bytes'],16<<30)
        self.assertFalse(m.matching_mappings([row],topo,st,readonly=False))
        for old,new in [('r--s','r--p'),('r--s','r-xs'),('1400000000','1300000000'),
                        ('00000000 00:07','00200000 00:07'),('00:07','00:08'),('1820','1821')]:
            self.assertFalse(m.matching_mappings([row.replace(old,new)],topo,st,readonly=True))
        self.assertTrue(m.matching_mappings([row.replace('r--s','rw-s')],topo,st,readonly=False))
    def test_only_memory_object_arguments(self):
        args=['qemu-system-x86_64','-object','secret,id=key,file=/private/key','-object','memory-backend-file,id=cxl,mem-path=/dev/dax6.0,share=on','-object','{"qom-type":"memory-backend-ram","id":"private","size":4096}']
        result=m.backing_objects(args)
        self.assertEqual(len(result),2);self.assertNotIn('/private/key',str(result))
        self.assertEqual(result[0]['mem-path'],'/dev/dax6.0')

if __name__=='__main__':unittest.main()
