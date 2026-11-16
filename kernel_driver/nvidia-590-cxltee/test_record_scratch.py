#!/usr/bin/env python3
"""Run the real secured-record vectors under both stack and private-scratch builds."""
from pathlib import Path
import hashlib, json, subprocess
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
OUT=ROOT/'build/nvidia-record-scratch-20261116'
OUT.mkdir(exist_ok=True)
CC=ROOT/'firmware/cc_host'
BEAR=ROOT/'firmware/gpu_verifier/third_party/BearSSL'
sources=[CC/'src/cc_spdm_record.c',CC/'src/cc_aead.c',CC/'src/cc_status.c']
common=['gcc','-std=c11','-O1','-g','-Wall','-Wextra','-Werror',
        '-fsanitize=address,undefined','-fno-omit-frame-pointer',
        '-I'+str(CC/'include'),'-I'+str(CC/'test'),'-I'+str(BEAR/'inc')]
receipt={'hardware_used':False,'live_kernel_stack_qualified':False,'cases':[]}
for name,test,flags in [('stack',CC/'test/kat_spdm_record.c',[]),
                        ('private',HERE/'test_record_scratch.c',['-DCC_RECORD_PRIVATE_SCRATCH=1'])]:
    args=common+flags+list(map(str,sources))+[str(test),str(BEAR/'build/libbearssl.a'),'-o',str(OUT/name)]
    subprocess.run(args,check=True)
    with (OUT/(name+'.log')).open('w') as log:
        subprocess.run([str(OUT/name)],stdout=log,stderr=subprocess.STDOUT,check=True)
    receipt['cases'].append({'name':name,'passed':True,'log_sha256':hashlib.sha256((OUT/(name+'.log')).read_bytes()).hexdigest()})
receipt['inputs']={str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest()
                  for p in sources+[HERE/'test_record_scratch.c',Path(__file__),CC/'include/cc_record_scratch.h']}
(OUT/'result.json').write_text(json.dumps(receipt,indent=2)+'\n')
print(json.dumps(receipt['cases']))
