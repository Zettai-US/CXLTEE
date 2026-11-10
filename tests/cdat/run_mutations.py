from pathlib import Path
import subprocess,json,hashlib
r=Path(__file__).resolve().parents[2];h=r/'hardware_test_design';c=h/'common/cafu_csr0';o=Path(__file__).resolve().parent
source=(c/'cafu_csr0_cfg.sv').read_text()
cases={
 'old_dsmas_capacity':('HDM_SIZE_BYTES[39:32], up_DSMAS_5',"8'h4, up_DSMAS_5"),
 'zero_dsemts_length':('HDM_SIZE_BYTES[39:32], up_DSEMTS_5',"8'h0, up_DSEMTS_5"),
 'old_checksum':('TYPE2_CDAT_HEADER1[15:8], up_CDAT_1',"8'h41, up_CDAT_1")}
results={}
for name,(old,new) in cases.items():
 assert source.count(old)==1
 d=o/'mutations'/name;d.mkdir(parents=True,exist_ok=False);p=d/'cafu_csr0_cfg.sv';p.write_text(source.replace(old,new))
 files=[c/'tmp_cafu_csr0_cfg_pkg.sv',c/'cafu_csr0_gbl_pkg.sv',c/'cafu_common_pkg.sv',h/'common/ed_rtlgen_pkg_v12.sv',h/'common/mc_top/ddr_mc_top_common_pkg.sv',c/'cafu_csr0_cfg_pkg.sv',p,c/'cafu_csr_doe.sv',o/'tb_cdat.sv']
 cmd=['verilator','--binary','--timing','--assert','-Wno-fatal','-Wno-BLKANDNBLK','--build-jobs','4','--top-module','tb_cdat','--Mdir',str(d/'obj'),'-DIA780I','-I'+str(h/'common'),'-I'+str(c),'-I'+str(r/'intel_rtile_cxl_top_cxltyp2_ed'),*map(str,files)]
 with (d/'build.log').open('w') as f:rc=subprocess.run(cmd,stdout=f,stderr=subprocess.STDOUT).returncode
 assert rc==0, f'{name}: compile failure is not detection'
 with (d/'run.log').open('w') as f:rc=subprocess.run([str(d/'obj/Vtb_cdat')],stdout=f,stderr=subprocess.STDOUT).returncode
 log=(d/'run.log').read_text();assert rc!=0 and ('CDAT checksum' in log or 'capacity' in log),log
 results[name]={'detected':True,'exit_code':rc,'log':log,'mutated_sha256':hashlib.sha256(p.read_bytes()).hexdigest()}
 print(name,'DETECTED',flush=True)
(o/'mutation-receipt.json').write_text(json.dumps({'status':'PASS','mutations':results},indent=2)+'\n')
