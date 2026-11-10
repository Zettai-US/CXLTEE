from pathlib import Path
import subprocess,json,hashlib
r=Path(__file__).resolve().parents[2]; h=r/'hardware_test_design';c=h/'common/cafu_csr0';o=Path(__file__).resolve().parent
files=[c/'tmp_cafu_csr0_cfg_pkg.sv',c/'cafu_csr0_gbl_pkg.sv',c/'cafu_common_pkg.sv',h/'common/ed_rtlgen_pkg_v12.sv',h/'common/mc_top/ddr_mc_top_common_pkg.sv',c/'cafu_csr0_cfg_pkg.sv',c/'cafu_csr0_cfg.sv',c/'cafu_csr_doe.sv',o/'tb_cdat_lock.sv']
cmd=['verilator','--binary','--timing','--assert','-Wno-fatal','-Wno-BLKANDNBLK','--build-jobs','4','--top-module','tb_cdat_lock','--Mdir',str(o/'obj-lock'),'-DIA780I','-I'+str(h/'common'),'-I'+str(c),'-I'+str(r/'intel_rtile_cxl_top_cxltyp2_ed'),*map(str,files)]
with (o/'build-lock.log').open('w') as f:p=subprocess.run(cmd,stdout=f,stderr=subprocess.STDOUT)
if p.returncode:print((o/'build-lock.log').read_text()[-6000:]);raise SystemExit(p.returncode)
with (o/'run-lock.log').open('w') as f:p=subprocess.run([str(o/'obj-lock/Vtb_cdat_lock')],stdout=f,stderr=subprocess.STDOUT)
print((o/'run-lock.log').read_text());raise SystemExit(p.returncode)
