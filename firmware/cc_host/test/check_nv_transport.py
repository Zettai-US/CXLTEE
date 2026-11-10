#!/usr/bin/env python3
"""Independent NVIDIA 590.48.01 descriptor oracle; no GPU/RM interaction."""
import ctypes as ct
import os
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

ROOT=Path(__file__).resolve().parents[1]
class View(ct.Structure):
    _fields_=[('payload',ct.c_void_p),('length',ct.c_size_t)]

def main():
    checks=0
    def eq(got,want):
        nonlocal checks
        assert got==want,(got,want);checks+=1
    with tempfile.TemporaryDirectory(prefix='nv-spdm-descriptor-') as tmp:
        library=Path(tmp)/'descriptor.so'
        cmd=shlex.split(os.environ.get('CC_HOST','cc'))
        cmd+=['-std=c11','-Wall','-Wextra','-Werror','-O2','-fPIC','-shared','-I'+str(ROOT/'include'),
              str(ROOT/'src/cc_nv_spdm_transport.c'),'-o',str(library)]
        subprocess.run(cmd,check=True)
        lib=ct.CDLL(str(library))
        lib.cc_nv_spdm_header.argtypes=[ct.c_int,ct.c_size_t,ct.c_void_p]
        lib.cc_nv_spdm_parse.argtypes=[ct.c_void_p,ct.c_size_t,ct.c_int,ct.c_void_p]
        for kind in range(3):
            for length in range(1,4597):
                out=ct.create_string_buffer(b'G'+bytes(12)+b'H',14)
                eq(lib.cc_nv_spdm_header(kind,length,ct.addressof(out)+1),0)
                eq(out.raw,b'G'+struct.pack('<III',kind,length,0x10)+b'H')
            for length in [1,4,24,2048,4094,4160,4596]:
                raw=struct.pack('<III',kind,length,0x10)+bytes(i%251 for i in range(length))
                frame=ct.create_string_buffer(raw);view=View()
                eq(lib.cc_nv_spdm_parse(frame,len(raw),kind,ct.byref(view)),0)
                eq((view.payload,view.length),(ct.addressof(frame)+12,length));eq(frame.raw[:-1],raw)
                for wrong in [k for k in range(3) if k!=kind]:
                    eq(lib.cc_nv_spdm_parse(frame,len(raw),wrong,ct.byref(view)),4)
                    eq((view.payload,view.length),(None,0))
        for kind,length,expected in [(3,1,6),(-1,1,6),(0,0,2),(1,4597,2),(2,2**32,2),(0,2**64-1,2)]:
            out=ct.create_string_buffer(b'G'+b'X'*12+b'H',14)
            eq(lib.cc_nv_spdm_header(kind,length,ct.addressof(out)+1),expected)
            eq(out.raw,b'G'+bytes(12)+b'H')
        valid=struct.pack('<III',1,32,0x10)+bytes(range(32))
        malformed=[valid[:n] for n in range(len(valid))]+[valid+b'X']
        for field in range(3):
            for value in [0,1,2,3,0x10,0x11,4596,4597,2**32-1]:
                header=[1,32,0x10];header[field]=value
                candidate=struct.pack('<III',*header)+valid[12:]
                if candidate!=valid:malformed.append(candidate)
        malformed.append(struct.pack('<III',1,4597,0x10)+bytes(4597))
        for raw in malformed:
            frame=ct.create_string_buffer(raw);view=View(1,99)
            assert lib.cc_nv_spdm_parse(frame,len(raw),1,ct.byref(view))!=0;checks+=1
            eq((view.payload,view.length),(None,0));eq(frame.raw[:-1],raw)
        frame=ct.create_string_buffer(valid+bytes(ct.sizeof(View)))
        for offset in [0,1,11,12,24,43]:
            before=frame.raw
            eq(lib.cc_nv_spdm_parse(frame,len(valid),1,ct.addressof(frame)+offset),6)
            eq(frame.raw,before)
        view=View(1,99)
        eq(lib.cc_nv_spdm_parse(None,1,0,ct.byref(view)),1);eq((view.payload,view.length),(None,0))
        eq(lib.cc_nv_spdm_parse(frame,len(valid),1,None),1)
        eq(lib.cc_nv_spdm_header(0,1,None),1)
        before=frame.raw
        eq(lib.cc_nv_spdm_parse(frame,0,1,ct.addressof(frame)),6);eq(frame.raw,before)
    print(f'NVIDIA descriptor independent struct oracle: {checks} assertions PASS')
    print('Framing only; no live GPU, authenticated TD relay or physical CXL tested.')

if __name__=='__main__':main()
