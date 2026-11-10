#!/usr/bin/env python3
"""SIM-only protocol regression of actual rv64_cxl_top and cache-line adapter."""
import argparse, importlib.util, json, os, resource, shutil, subprocess, time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('fullwrapper',ROOT/'scripts/run_fullwrapper_default_negative.py')
common=importlib.util.module_from_spec(spec);spec.loader.exec_module(common)
TOP='tb_fullwrapper_embedded_rom'
def main():
 p=argparse.ArgumentParser(description=__doc__)
 p.add_argument('--output',type=Path,required=True)
 p.add_argument('--expect-red',action='store_true')
 args=p.parse_args();out=args.output.resolve()
 if out.exists():p.error('new output required')
 out.mkdir(parents=True);resource.setrlimit(resource.RLIMIT_CORE,(0,0))
 tracked=common.project_inventory(ROOT,common.RTL,common.GEN,common.TEST,ROOT/'scripts/run_fullwrapper_default_negative.py')|{Path(__file__).resolve(),common.TEST/(TOP+'.sv'),common.RTL/'runtime.signed.hex'}
 receipt=dict(status='RUNNING',source_root=str(ROOT),scope='SIM_ONLY_SYNTHETIC_AXI_PROTOCOL_ACTUAL_WRAPPER_ADAPTER_ROM',jobs=2,expected_red=args.expect_red,sources={str(x.relative_to(ROOT)):common.digest(x) for x in sorted(tracked)},commands=[],models=['actual generated DigitalTop external uncore/debug/JTAG reset inputs held asserted; no CPU instruction execution claim','CPU AXI output force supplies synthetic master stimulus','target R-ready force applies protocol backpressure','unchanged existing full-wrapper idle external pin model'],absent=['forced trust, admission, ROM data, adapter state, obligation counter','hardware or production provisioning proof'])
 def save(): (out/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
 def run(name,cmd,cwd,expected=0,marker=None):
  log=out/(name+'.log');start=time.time()
  with log.open('w') as h:r=subprocess.run(list(map(str,cmd)),cwd=cwd,stdout=h,stderr=subprocess.STDOUT,env=dict(os.environ,CCACHE_DISABLE='1'),timeout=1800)
  receipt['commands'].append(dict(name=name,argv=list(map(str,cmd)),cwd=str(cwd),returncode=r.returncode,seconds=time.time()-start,log_sha256=common.digest(log)));save()
  if r.returncode!=expected or marker and marker not in log.read_text():raise RuntimeError(f'{name}: unexpected result {r.returncode}; see {log}')
  print(name+': expected result confirmed',flush=True)
 try:
  for src in tracked:
   dest=out/'sources'/src.relative_to(ROOT);dest.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(src,dest)
  prefix=subprocess.check_output(['verilator','--getenv','VERILATOR_ROOT'],text=True).strip()
  receipt['tool_support_inputs']=common.verilator_support_inputs(prefix)
  receipt['tool_executables']={name:dict(path=shutil.which(name),sha256=common.digest(Path(shutil.which(name)))) for name in ['verilator','c++']};save()
  build=out/'build'
  run('build',['verilator','--binary','--timing','--assert','-Wno-fatal','--build-jobs','2','--top-module',TOP,'--Mdir',build,'-y',common.RTL,'-y',common.GEN,'-f',common.GEN/'filelist.f',common.GEN/'DigitalTop.sv',common.GEN/'chipyard.harness.TestHarness.IA780iCXLTEERocketConfig.top.mems.v',common.RTL/'cxltee_rocket_security_island.sv',common.TEST/(common.TOP+'.sv'),common.TEST/(TOP+'.sv')],common.GEN)
  receipt['verilator_input_coverage']=common.verify_verilator_inputs(build/('V'+TOP+'__verFiles.dat'),ROOT,receipt['sources'],receipt['tool_support_inputs'],common.GEN)
  exe=build/('V'+TOP);receipt['executable_sha256']=common.digest(exe);save()
  run('protocol',[exe],common.RTL.parent,expected=-6 if args.expect_red else 0,marker='ROM_TARGET_RESPONSE_REQUIRED' if args.expect_red else 'FULLWRAPPER_ROM_PROTOCOL_PASS')
  if any(common.digest(ROOT/name)!=sha for name,sha in receipt['sources'].items()):raise RuntimeError('SOURCE_DRIFT')
  receipt['status']='EXPECTED_RED_ROM_TARGET_RESPONSE_MISSING' if args.expect_red else 'ROM_PROTOCOL_PASS'
 except Exception as error:receipt.update(status='FAILED',error=str(error));print(str(error),flush=True)
 finally:save()
 print(receipt['status'],flush=True)
 return receipt['status']=='FAILED'
if __name__=='__main__':raise SystemExit(main())
