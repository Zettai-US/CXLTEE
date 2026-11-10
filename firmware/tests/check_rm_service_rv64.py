#!/usr/bin/env python3
"""RV64 execution of real RM server against independently checked TEST vectors."""
import argparse
import hashlib
import json
from pathlib import Path
import resource
import signal
import subprocess
from check_rm_service import run
from check_runtime_control_rv64 import build,check_layout
def execute(out):
    run(out,None)
    elf=build(out,extra_flags=['-DTD_RM_REPLAY']);layout=check_layout(elf)
    def no_core():resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    result=subprocess.run(['qemu-riscv64',str(elf)],text=True,capture_output=True,timeout=120,preexec_fn=no_core)
    (out/'replay.log').write_text(result.stdout+result.stderr);print(result.stdout+result.stderr,end='',flush=True)
    assert result.returncode==0,result.returncode
    assert '81 encrypted exchanges, native K1/K2 reservation and expiry revoke PASS' in result.stdout
    negative=build(out,True,['-DTD_RM_REPLAY']);check_layout(negative)
    bad=subprocess.run(['qemu-riscv64',str(negative)],text=True,capture_output=True,timeout=30,preexec_fn=no_core)
    assert bad.returncode==-signal.SIGSEGV
    record={'scope':'RV64_EMULATED_AUTHENTICATED_RM_SERVICE','status':'PASS','layout':layout,'output':result.stdout,
            'negative_guard_exit':bad.returncode,'elf_sha256':hashlib.sha256(elf.read_bytes()).hexdigest(),
            'runtime_main_executed':False,'real_gpu_backend':False,'physical_fpga_executed':False,'production_identity':False}
    (out/'execution.json').write_text(json.dumps(record,indent=2)+'\n');print(json.dumps(record),flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--output',type=Path,required=True)
    a=p.parse_args();out=a.output.resolve();out.mkdir(parents=True,exist_ok=True);execute(out)
