#!/usr/bin/env python3
"""Test the bounded ciphertext aperture with TCG and temporary ordinary files."""
import argparse, hashlib, json, subprocess, tempfile
from pathlib import Path
from check_config import vm

def check(binary,output):
    checks=[]
    with tempfile.TemporaryDirectory(prefix='cxltee-ingress-config-') as temporary:
        root=Path(temporary);backing=root/'ciphertext.img'
        with backing.open('xb') as f:f.truncate(4*1024*1024)
        values={'size':'2M','offset':'2M','align':'2M','share':'on','readonly':'off',
                'rom':'off','prealloc':'off','discard-data':'off','x-cxltee-ciphertext-ingress':'on'}
        def props(changes=None):
            p=dict(values);p.update(changes or {})
            return f'memory-backend-file,id=source,mem-path={backing},'+','.join(f'{k}={v}' for k,v in p.items())
        directory=root/'valid';directory.mkdir()
        with vm(binary,directory,props()) as command:
            for key,expected in [('size',2097152),('offset',2097152),('align',2097152),
                                 ('readonly',False),('rom','off'),('share',True),
                                 ('x-cxltee-shared-source',False),('x-cxltee-ciphertext-ingress',True)]:
                assert command('qom-get',{'path':'/objects/source','property':key})=={'return':expected},key
            for property in ('x-cxltee-ciphertext-ingress','x-cxltee-shared-source'):
                result=command('qom-set',{'path':'/objects/source','property':property,'value':False})
                assert 'after allocation' in result['error']['desc']
        checks.append('bounded_writable_aperture_and_designations_immutable')
        for name,changes in [
            ('larger',{'size':'4M'}),('smaller',{'size':'1M'}),
            ('zero_offset',{'offset':'0'}),('wrong_offset',{'offset':'4M'}),
            ('wrong_alignment',{'align':'4K'}),('private',{'share':'off'}),
            ('readonly',{'readonly':'on','rom':'on'}),('rom',{'rom':'on'}),
            ('prealloc',{'prealloc':'on'}),('discard',{'discard-data':'on'}),
            ('combined_designations',{'x-cxltee-shared-source':'on'}),
        ]:
            r=subprocess.run([binary,'-machine','none,accel=tcg','-nodefaults','-display','none',
                              '-S','-object',props(changes)],capture_output=True,text=True,timeout=10)
            assert r.returncode!=0,(name,r.stderr)
            assert 'CXLTEE' in r.stderr or 'x-cxltee' in r.stderr or "property 'rom'" in r.stderr,(name,r.stderr)
            checks.append(name+'_rejected')
        r=subprocess.run([binary,'-machine','q35,accel=tcg,memory-backend=source','-m','2M',
                          '-nodefaults','-display','none','-S','-object',props()],capture_output=True,text=True,timeout=10)
        assert r.returncode!=0 and 'cannot be used as system RAM' in r.stderr,r.stderr
        checks.append('ingress_as_system_ram_rejected')
    result={'status':'BOUNDED_INGRESS_CONFIGURATION_PASS','checks':checks,
            'binary_sha256':hashlib.sha256(Path(binary).read_bytes()).hexdigest(),
            'scope':'TCG and ordinary files only','physical_fpga':False,'physical_gpu':False,
            'td_private_memory_verified':False,'ciphertext_authentication_proven':False}
    output.write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result))

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--qemu',required=True);p.add_argument('--output',type=Path,required=True)
    a=p.parse_args();check(a.qemu,a.output)
