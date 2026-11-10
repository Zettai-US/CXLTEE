from pathlib import Path
import json,hashlib,datetime
r=Path(__file__).resolve().parents[2];t=Path(__file__).resolve().parent
log=(t/'run.log').read_text();assert 'ALL_CDAT_TESTS_PASS' in log
files=[p for p in (r/'hardware_test_design/common/cafu_csr0').glob('*') if p.is_file()]+[r/'hardware_test_design/common/mc_top/ddr_mc_top_common_pkg.sv',t/'tb_cdat.sv',t/'run.py']
receipt={'status':'PASS','utc':datetime.datetime.now(datetime.timezone.utc).isoformat(),'simulator':'Verilator 5.032','capacities_bytes':[0x10000000,0x400000000,0x800000000,0x1000000000],'cdat_length':72,'checks':['production CSR + production DOE','complete DOE handle chain 0->1->4->5->ffff','checksum','DSMAS and DSEMTS capacity','DVSEC agrees','reset','header reload','abort recovery','removed DSLBIS handle rejected','repeated reads before pop','Mem_Enable/Config_Lock reset defaults'],'source_sha256':{str(p.relative_to(r)):hashlib.sha256(p.read_bytes()).hexdigest() for p in files},'log':log,'simulation_waivers':['BLKANDNBLK: generated CSR reserves disjoint bits using blocking assignments; sequential data bits are nonblocking']}
(t/'receipt.json').write_text(json.dumps(receipt,indent=2)+'\n')
log=(t/'run-lock.log').read_text();assert 'ALL_CDAT_LOCK_TESTS_PASS' in log
(t/'lock-receipt.json').write_text(json.dumps({'status':'PASS','utc':datetime.datetime.now(datetime.timezone.utc).isoformat(),'checks':['MMIO cannot set config lock','unlocked Mem_Enable set and clear','Config_Lock set and sticky','locked Mem_Enable rejected','reset restores valid CDAT and unlocked disabled defaults'],'test_sha256':hashlib.sha256((t/'tb_cdat_lock.sv').read_bytes()).hexdigest(),'source_sha256':receipt['source_sha256'],'log':log},indent=2)+'\n')
print('Final CDAT and lock receipts recorded')
