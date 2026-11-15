"""Read QEMU management structs only. Never follows RAMBlock.host payload."""
from pathlib import Path
import argparse,hashlib,json,os,re,struct,subprocess
ap=argparse.ArgumentParser();ap.add_argument('--pid',type=int,required=True);ap.add_argument('--start-ticks',required=True);ap.add_argument('--binary-sha256',required=True);ap.add_argument('--output',type=Path,required=True);a=ap.parse_args()
p=Path('/proc')/str(a.pid)
def start():return p.joinpath('stat').read_text().rsplit(')',1)[1].split()[19]
assert start()==a.start_ticks
exe=p.joinpath('exe').resolve(strict=True);assert exe.name=='qemu-system-x86_64'
assert hashlib.sha256(exe.read_bytes()).hexdigest()==a.binary_sha256
# Validate every used layout against the selected binary's own DWARF, offline.
expressions=['sizeof(RAMBlock)','sizeof(MemoryRegion)','(long)&((RAMList *)0)->blocks','(long)&((RAMBlock *)0)->mr','(long)&((RAMBlock *)0)->host','(long)&((RAMBlock *)0)->used_length','(long)&((RAMBlock *)0)->flags','(long)&((RAMBlock *)0)->idstr','(long)&((RAMBlock *)0)->next','(long)&((RAMBlock *)0)->fd','(long)&((RAMBlock *)0)->fd_offset','(long)&((RAMBlock *)0)->guest_memfd','(long)&((RAMBlock *)0)->attributes','(long)&((MemoryRegion *)0)->ram','(long)&((MemoryRegion *)0)->readonly','(long)&((MemoryRegion *)0)->ram_block','(long)&((MemoryRegion *)0)->rdm']
cmd=['gdb','-nx','-nh','--batch',str(exe)]
for e in expressions:cmd+=['-ex','p/d '+e]
r=subprocess.run(cmd,capture_output=True,text=True,check=True,timeout=30)
layout=[int(x) for x in re.findall(r'^\$\d+ = (\d+)$',r.stdout,re.M)]
assert layout==[472,272,56,16,24,48,72,76,336,368,376,384,392,41,43,56,256],layout
nm=subprocess.check_output(['nm',str(exe)],text=True)
match=re.findall(r'^([0-9a-f]+) [bBdD] ram_list$',nm,re.M);assert len(match)==1
rows=[r.split() for r in p.joinpath('maps').read_text().splitlines()]
base=[int(r[0].split('-')[0],16) for r in rows if len(r)>5 and r[-1]==str(exe) and int(r[2],16)==0];assert len(base)==1
regions=[tuple(int(x,16) for x in r[0].split('-')) for r in rows if r[1].startswith('r')]
fd=os.open(p/'mem',os.O_RDONLY)
def read(addr,size):
 assert any(lo<=addr and addr+size<=hi for lo,hi in regions)
 x=os.pread(fd,size,addr);assert len(x)==size;return x
def u64(b,o=0):return struct.unpack_from('<Q',b,o)[0]
result=[];seen=set()
try:
 pointer=u64(read(base[0]+int(match[0],16)+56,8))
 while pointer:
  assert pointer not in seen and len(seen)<32;seen.add(pointer)
  b=read(pointer,472);name=b[76:332].split(b'\0',1)[0].decode()
  if name=='mem0' or name.endswith('/fpga-source'):
   m=read(u64(b,16),272);assert u64(m,56)==pointer
   result.append({'name':name,'host_virtual_base':u64(b,24),'size_bytes':u64(b,48),'ram_flags':hex(struct.unpack_from('<I',b,72)[0]),'fd':struct.unpack_from('<i',b,368)[0],'fd_offset':u64(b,376),'guest_memfd':struct.unpack_from('<i',b,384)[0],'has_attributes':bool(u64(b,392)),'region':{'ram':bool(m[41]),'readonly':bool(m[43]),'has_discard_manager':bool(u64(m,256))}})
  pointer=u64(b,336)
finally:os.close(fd)
assert start()==a.start_ticks
assert len(result)==2
out={'scope':'QEMU management metadata only; no guest private memory or FPGA payload read','binary_sha256':a.binary_sha256,'pid':a.pid,'start_ticks':a.start_ticks,'blocks':result}
a.output.write_text(json.dumps(out,indent=2)+'\n');print(json.dumps(out,indent=2))
