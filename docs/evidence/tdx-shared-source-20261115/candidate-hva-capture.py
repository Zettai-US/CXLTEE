"""Capture metadata only for this exact one-shot shared-source TD experiment."""
from pathlib import Path
import datetime,hashlib,json,re,socket,subprocess
H=Path('/root/cxltee-gpu-shared-source-hva-20261115')
B=Path('/root/cxltee-qemu-shared-source-20261115')
s=json.loads((H/'state.json').read_text())
assert s['status']=='QUALIFIED_TD_GPU_WITH_SOURCE_MAPPING_CHECK_PENDING'
assert s['shared_source_override'] is True
pid=s['guest_pid'];tick=s['guest_start_ticks']
def verify():
 assert Path('/proc',str(pid),'stat').read_text().rsplit(')',1)[1].split()[19]==tick
verify()
q=json.loads((H/'qualification.json').read_text())
assert q['status']=='TD_GPU_CC_CONTROL_PASS_FPGA_EXPERIMENT_PENDING'
assert q['guest_boot']==s['guest_boot_id']
r=subprocess.run(['python3',str(H/'inspect_fpga_gpu_source.py'),'--dax','dax6.0','--pci','0000:3b:00.0','--vm-pid',str(pid)],capture_output=True,text=True,check=True)
(H/'live-source-preflight.json').write_text(r.stdout)
subprocess.run(['python3',str(B/'inspect_metadata.py'),'--pid',str(pid),'--start-ticks',tick,'--binary-sha256','3aa8a2bcf46955d32640bd41cca852c100f22bd9168aa451cc514c1ac13d6120','--output',str(H/'live-qemu-metadata.json')],check=True,stdout=subprocess.DEVNULL)
metadata=json.loads((H/'live-qemu-metadata.json').read_text())
source=next(x for x in metadata['blocks'] if x['name'].endswith('/fpga-source'))
assert source['guest_memfd']==-1 and not source['has_attributes'] and not source['region']['has_discard_manager']
assert source['region']['readonly'] and source['fd_offset']==0
assert source['size_bytes']==17179869184
ram=next(x for x in metadata['blocks'] if x['name']=='mem0')
assert ram['guest_memfd']>=0 and ram['has_attributes'] and ram['region']['has_discard_manager']
fdpath=Path('/proc',str(pid),'fd',str(source['fd']))
assert fdpath.resolve(strict=True)==Path('/dev/dax6.0')
with socket.socket(socket.AF_UNIX) as sock:
 sock.settimeout(15);sock.connect(str(H/'td/qmp.sock'));f=sock.makefile('rwb',buffering=0);f.readline()
 out={}
 for ident,command in enumerate([{'execute':'qmp_capabilities'},{'execute':'query-pci'},{'execute':'human-monitor-command','arguments':{'command-line':'info mtree -f'}}]):
  command['id']=ident;f.write((json.dumps(command)+'\n').encode())
  while True:
   answer=json.loads(f.readline())
   if answer.get('id')==ident:
    assert 'error' not in answer,answer
    out[command['execute']]=answer['return'];break
(H/'live-qmp.json').write_text(json.dumps(out,indent=2)+'\n')
trace=H/'dma-trace.log'
# A byte-counted prefix is stable even though the active trace can append.
size=trace.stat().st_size
with trace.open('rb') as f: blob=f.read(size)
assert len(blob)==size
end=blob.rfind(b'\n')+1
prefix=blob[:end];lines=prefix.decode().splitlines()
selected=[]
# Preserve all read-only maps and address-space/device attachment events,
# plus all map/unmap events touching the expected source or host VMA.
lo=0x6400000000;hi=lo+source['size_bytes'];hva=source['host_virtual_base']
for number,line in enumerate(lines,1):
 keep=any(x in line for x in ['readonly=1','alloc_ioas','alloc_hwpt','attach_ioas_hwpt','connect_and_bind','fpga-source'])
 iova=re.search(r'\biova=(0x[0-9a-f]+)',line);extent=re.search(r'\bsize=(0x[0-9a-f]+)',line)
 if iova and extent:
  a=int(iova.group(1),16);n=int(extent.group(1),16)
  keep|=a<hi and a+n>lo
 addr=re.search(r'\baddr=(0x[0-9a-f]+)',line)
 if addr:keep|=hva<=int(addr.group(1),16)<hva+source['size_bytes']
 if keep:selected.append({'line':number,'text':line})
report={'scope':'Host metadata and a bounded QEMU trace prefix; no FPGA payload access or GPU submission',
 'utc':datetime.datetime.now(datetime.timezone.utc).isoformat(),'pid':pid,'start_ticks':tick,'guest_boot_id':s['guest_boot_id'],
 'trace_path':str(trace),'prefix_bytes':len(prefix),'prefix_sha256':hashlib.sha256(prefix).hexdigest(),'complete_lines':len(lines),
 'source_fd':source['fd'],'source_hva':hva,'source_size_bytes':source['size_bytes'],
 'expected_guest_bar_base':lo,'selected_events':selected,'gpu_authentication_proven':False,'fpga_producer_proven':False}
verify()
(H/'live-source-trace.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report,indent=2))
