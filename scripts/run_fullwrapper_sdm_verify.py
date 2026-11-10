#!/usr/bin/env python3
"""Actual Rocket/Stage1 manufacturer-root verification with external SDM error-response model."""
import argparse, hashlib, json, os, re, resource, shlex, shutil, subprocess, time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
RTL=ROOT/'hardware_test_design/common/rv64'; GEN=RTL/'gen-collateral'
TOP='tb_fullwrapper_sdm_verify'; TEST=ROOT/'tests/rocket_fullwrapper_boot_negative'
def digest(p): return hashlib.sha256(p.read_bytes()).hexdigest()
def project_inventory(root, rtl, gen, test, script):
 generated=[gen/s.strip() for s in (gen/'filelist.f').read_text().splitlines() if s.strip() and not s.startswith('+')]
 # -y GEN can resolve modules absent from filelist.f, including UNIQUIFIED RTL.
 return set(generated+list(gen.glob('*.v'))+list(gen.glob('*.sv'))+list(rtl.glob('*.sv'))+[gen/'filelist.f',gen/'DigitalTop.sv',rtl/'stage0.hex',rtl/'stage1.hex',root/'firmware/stage1/main.c',root/'firmware/stage1/src/sb_sdm_root_verify.c',root/'firmware/stage1/generated/sb_sdm_root_profile.c',root/'firmware/stage1/generated/sb_runtime_profile.c',test/(TOP+'.sv'),script])

def verilator_support_inputs(prefix):
 prefix=Path(prefix)
 if not prefix.is_absolute():raise RuntimeError('VERILATOR_ROOT_MUST_BE_ABSOLUTE')
 paths=[prefix/'bin/verilator_bin',prefix/'include/verilated_std.sv',prefix/'include/verilated_std_waiver.vlt',Path(shutil.which('verilator_bin'))]
 if any(not path.is_file() for path in paths):raise RuntimeError('MISSING_VERILATOR_PRIMARY_INPUT')
 return {str(path.resolve()):digest(path) for path in paths}

def verify_verilator_inputs(metadata, source_root, project_hashes, tool_hashes, cwd):
 """Fail closed on unrecorded or changed actual Verilator S-record inputs."""
 source_root=Path(source_root).resolve();cwd=Path(cwd)
 recorded_tools={str(Path(path).resolve()):h for path,h in tool_hashes.items()}
 observed_project={};observed_tools={};source_records=0
 for line in Path(metadata).read_text().splitlines():
  if not line.split() or line.split(maxsplit=1)[0]!='S':continue
  try:fields=shlex.split(line)
  except ValueError as error:raise RuntimeError('MALFORMED_VERILATOR_SOURCE_RECORD') from error
  if len(fields)!=8 or not all(field.isdecimal() for field in fields[1:7]):
   raise RuntimeError('MALFORMED_VERILATOR_SOURCE_RECORD')
  source_records+=1;path=Path(fields[-1]);path=(path if path.is_absolute() else cwd/path).resolve()
  if path.is_relative_to(source_root):
   key=str(path.relative_to(source_root))
   if key not in project_hashes:raise RuntimeError('UNRECORDED_PROJECT_INPUT '+key)
   expected=project_hashes[key];target=observed_project
  else:
   key=str(path)
   if key not in recorded_tools:raise RuntimeError('UNRECORDED_EXTERNAL_INPUT '+key)
   expected=recorded_tools[key];target=observed_tools
  if not path.is_file() or digest(path)!=expected:raise RuntimeError('SOURCE_DRIFT '+str(path))
  target[key]=expected
 if not source_records:raise RuntimeError('NO_VERILATOR_SOURCE_RECORDS')
 return dict(metadata_sha256=digest(Path(metadata)),source_records=source_records,
             project_input_count=len(observed_project),tool_input_count=len(observed_tools),
             project_inputs=observed_project,tool_inputs=observed_tools)

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--output',type=Path,required=True);p.add_argument('--jobs',type=int,default=2);p.add_argument('--reference-firmware-root',type=Path,required=True);args=p.parse_args();out=args.output.resolve()
 if out.exists() or not 1<=args.jobs<=2:p.error('new output and jobs in 1..2 required')
 out.mkdir(parents=True);resource.setrlimit(resource.RLIMIT_CORE,(0,0))
 generated=[GEN/s.strip() for s in (GEN/'filelist.f').read_text().splitlines() if s.strip() and not s.startswith('+')]
 tracked=project_inventory(ROOT,RTL,GEN,TEST,Path(__file__).resolve())
 receipt=dict(status='RUNNING',scope='ACTUAL_FULLWRAPPER_AUTHENTICATED_ROOT_PROFILE_SDM_ERROR_REJECTION',source_root=str(ROOT),jobs=args.jobs,started_utc=time.strftime('%Y-%m-%dT%H:%M:%SZ',time.gmtime()),sources={str(x.relative_to(ROOT)):digest(x) for x in sorted(tracked)},commands=[],models=['external clocks/reset and idle JTAG/UART/teardown/courier; framed SDM error 0x85 response model','CXL ready with no response; any actual CXL request is fatal','native backend not-ready; any native cfg request is fatal','transport/crypto readiness high but no internal trust/root/admission grants'],actual=['unchanged generated DigitalTop and SRAM models','unchanged rv64_cxl_top and transitive RTL','actual Stage0 ROM and rebuilt Stage1 TCM bound to ELF','real local RAM, boot control, trust/evidence/root gates and security island'],absent=['signed-peer or happy secure boot','runtime load, runtime profile execution, native operation/consumer, TD authorization','board FPGA/CXL/DDR/GPU physical evidence','physical certificate validation, device key provisioning, programming'])
 def save(): (out/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
 def run(name,argv,cwd=ROOT,expected=0,marker=None,timeout=1800):
  log=out/(name+'.log');started=time.time()
  with log.open('w') as h:r=subprocess.run(list(map(str,argv)),cwd=cwd,stdout=h,stderr=subprocess.STDOUT,timeout=timeout,env=dict(os.environ,CCACHE_DISABLE='1'))
  receipt['commands'].append(dict(name=name,argv=list(map(str,argv)),cwd=str(cwd),returncode=r.returncode,seconds=time.time()-started,log_sha256=digest(log)));save()
  if r.returncode!=expected or marker and marker not in log.read_text():raise RuntimeError(f'{name}: unexpected result {r.returncode}; see {log}')
  print(name+': expected result confirmed',flush=True);return log
 save()
 try:
  for src in tracked:
   dest=out/'sources'/src.relative_to(ROOT);dest.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(src,dest)
  for tool in ['verilator','c++','riscv64-linux-gnu-objcopy','riscv64-linux-gnu-objdump']:
   run('tool-'+tool,[tool,'--version'])
  receipt['tool_executables']={tool:dict(path=shutil.which(tool),sha256=digest(Path(shutil.which(tool)))) for tool in ['verilator','c++','riscv64-linux-gnu-objcopy','riscv64-linux-gnu-objdump']}
  prefix=run('tool-verilator-root',['verilator','--getenv','VERILATOR_ROOT']).read_text().strip()
  receipt['tool_support_inputs']=verilator_support_inputs(prefix)
  receipt['tool_support_capture']='PREFLIGHT_BEFORE_BUILD'
  for name,h in receipt['tool_support_inputs'].items():
   destination=out/'tool-support'/Path(name).name;destination.parent.mkdir(exist_ok=True);shutil.copy2(name,destination)
   if digest(destination)!=h:raise RuntimeError('TOOL_SUPPORT_SNAPSHOT_DRIFT '+name)
  save()
  for stage in ['stage0','stage1']:
   elf=args.reference_firmware_root.resolve()/(stage+'.elf');shutil.copy2(elf,out/(stage+'.elf'));binary=out/(stage+'.bin');run(stage+'-elf-bin',['riscv64-linux-gnu-objcopy','-O','binary',elf,binary])
   image=b''.join(int(s,16).to_bytes(8,'little') for s in (RTL/(stage+'.hex')).read_text().split() if s and not s.startswith('@'))
   data=binary.read_bytes()
   if image[:len(data)]!=data:raise RuntimeError(stage+' ELF differs from actual loaded HEX')
   receipt.setdefault('image_binding',{})[stage]=dict(reference_elf=str(elf),elf_sha256=digest(elf),bin_sha256=digest(binary),hex_sha256=digest(RTL/(stage+'.hex')),elf_binary_prefix_matches_hex=True,elf_bytes=len(data),hex_bytes=len(image))
   run(stage+'-disassembly',['riscv64-linux-gnu-objdump','-d',elf])
  build=out/'build';build.mkdir()
  run('build',['verilator','--binary','--timing','--assert','-Wno-fatal','--build-jobs',str(args.jobs),'--top-module',TOP,'--Mdir',build,'-y',RTL,'-y',GEN,'-f',GEN/'filelist.f',GEN/'DigitalTop.sv',GEN/'chipyard.harness.TestHarness.IA780iCXLTEERocketConfig.top.mems.v',RTL/'cxltee_rocket_security_island.sv',TEST/(TOP+'.sv')],cwd=GEN)
  receipt['verilator_input_coverage']=verify_verilator_inputs(build/(f'V{TOP}__verFiles.dat'),ROOT,receipt['sources'],receipt['tool_support_inputs'],GEN)
  save()
  exe=build/('V'+TOP);receipt['executable_sha256']=digest(exe)
  run('tdd-red-suppressed-cpu',[exe,'+suppress_cpu_boot'],cwd=RTL.parent,expected=-6,marker='CPU_EXECUTION_REQUIRED')
  run('default-rejection',[exe],cwd=RTL.parent,marker='FULLWRAPPER_SDM_REJECTION_PASS')
  drift=[name for name,h in receipt['sources'].items() if digest(ROOT/name)!=h]
  if drift:raise RuntimeError('source drift '+repr(drift))
  receipt['status']='EXPECTED_SDM_REJECTION_PASS'
 except Exception as e:receipt.update(status='FAILED',error=str(e));print(str(e),flush=True)
 finally:
  receipt['finished_utc']=time.strftime('%Y-%m-%dT%H:%M:%SZ',time.gmtime());receipt['artifacts']={str(x.relative_to(out)):digest(x) for x in out.rglob('*') if x.is_file() and 'build' not in x.relative_to(out).parts and x.name!='receipt.json'};save()
 print(receipt['status'],flush=True);return receipt['status']=='FAILED'
if __name__=='__main__':raise SystemExit(main())
