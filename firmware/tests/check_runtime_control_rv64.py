#!/usr/bin/env python3
"""Freestanding control-state execution, not runtime_main/physical execution."""
import argparse
import hashlib
import json
from pathlib import Path
import resource
import signal
import subprocess
from check_runtime_control_flow import run,FIRMWARE,FLAGS
from check_rv64_enroll import ROOT,INCLUDES,MACROS,SOURCES,command,check_layout
def build(out,negative=False,extra_flags=()):
    elf=out/('control-negative.elf' if negative else 'control.elf')
    native_sources=([str(FIRMWARE/'runtime/native_rm_binding.c'),
                     str(FIRMWARE/'runtime/native_control.c'),
                     str(FIRMWARE/'runtime/native_rm_reservation.c'),
                     str(FIRMWARE/'runtime/producer_key.c')]
                    if '-DTD_RM_REPLAY' in extra_flags else [])
    command(['riscv64-linux-gnu-gcc','-march=rv64imac_zicsr_zifencei','-mabi=lp64','-mcmodel=medany',
             '-std=c11','-Os','-Wall','-Wextra','-Werror','-ffreestanding','-fno-pie','-fno-stack-protector',
             '-nostdlib','-nostartfiles','-static','-no-pie','-ffunction-sections','-fdata-sections',
             '-Wl,--gc-sections','-Wl,--build-id=none','-Wl,-Map='+str(elf)+'.map',
             '-T'+str(ROOT/'test/rv64_link.ld'),'-I'+str(out),*INCLUDES,*MACROS,*FLAGS,
             '-I'+str(FIRMWARE/'baremetal/include'),'-DCC_BAREMETAL',*extra_flags,
             *(['-DTEST_STACK_OVERFLOW'] if negative else []),
             str(ROOT/'test/rv64_start.S'),str(FIRMWARE/'runtime/rv64_control.c'),str(ROOT/'test/rv64_fixture.c'),
             str(FIRMWARE/'runtime/control_state.c'),*SOURCES,*native_sources,
             str(FIRMWARE/'baremetal/src/bm_string.c'),
             str(FIRMWARE/'cc_host/build-rv64/libbearssl.a'),'-o',str(elf)],timeout=120)
    return elf
def execute(out):
    run(out)
    elf=build(out);layout=check_layout(elf)
    def no_core():resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    result=subprocess.run(['qemu-riscv64',str(elf)],text=True,capture_output=True,timeout=120,preexec_fn=no_core)
    (out/'replay.log').write_text(result.stdout+result.stderr);print(result.stdout+result.stderr,end='',flush=True)
    assert result.returncode==0,result.returncode
    assert 'GPU relay -> C RM keys PASS' in result.stdout
    bad=build(out,True);check_layout(bad)
    negative=subprocess.run(['qemu-riscv64',str(bad)],text=True,capture_output=True,timeout=30,preexec_fn=no_core)
    assert negative.returncode==-signal.SIGSEGV
    summary={'scope':'EMULATED_CONTROL_STATE_WITH_SYNTHETIC_IDENTITIES','status':'PASS','layout':layout,
             'output':result.stdout,'negative_guard_exit':negative.returncode,'elf_sha256':hashlib.sha256(elf.read_bytes()).hexdigest(),
             'runtime_main_executed':False,'physical_fpga_executed':False,'real_gpu_backend':False,'production_identity':False}
    (out/'execution.json').write_text(json.dumps(summary,indent=2)+'\n');print(json.dumps(summary),flush=True)
if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args();out=args.output.resolve();out.mkdir(parents=True,exist_ok=True);execute(out)
