"""Scoped TD metadata-only mapping experiment; no FPGA payload probes."""
import datetime,json,os,shlex,socket,subprocess,time
from pathlib import Path

H=Path(__file__).resolve().parent
BASE=Path('/root/cxltee-tdx-gpu-stability-20261114-run2/td/guest.qcow2')
GPU_RUN=Path('/root/cxltee-gpu-auth-20261115')
KEY='/home/5iri/tdx-fpga-r5-20261026/guest_ed25519'
PORT=10036
BOOT='0ad71807-bff1-497b-bfc3-ec2b2373dbd0'
S={'status':'PREFLIGHT','payload_reads_requested':False,'payload_writes_requested':False,
   'gpu_assigned':False,'gpu_authentication_proven':False,'events':[]}

def save():
    S['utc']=datetime.datetime.now(datetime.timezone.utc).isoformat()
    p=H/'state.tmp';p.write_text(json.dumps(S,indent=2)+'\n');p.replace(H/'state.json')

def run(args,timeout=30):
    r=subprocess.run(args,capture_output=True,text=True,timeout=timeout)
    S['events'].append({'argv':args,'returncode':r.returncode,'stdout':r.stdout,'stderr':r.stderr});save()
    if r.returncode:raise RuntimeError('Command failed: '+shlex.join(args))
    return r.stdout

def guest(command,timeout=30):
    return subprocess.run(['ssh','-i',KEY,'-p',str(PORT),'-o','BatchMode=yes',
        '-o','IdentitiesOnly=yes','-o','StrictHostKeyChecking=accept-new',
        '-o','UserKnownHostsFile='+str(H/'known_hosts'),'-o','ConnectTimeout=3',
        'fpga@127.0.0.1',command],capture_output=True,text=True,timeout=timeout)

def main():
    assert Path('/proc/sys/kernel/random/boot_id').read_text().strip()==BOOT
    assert Path('/sys/module/kvm_intel/parameters/tdx').read_text().strip()=='Y'
    gpu=Path('/proc/1329237')
    assert gpu.exists() and gpu.joinpath('stat').read_text().rsplit(')',1)[1].split()[19]=='8839974'
    assert b'cxltee-gpu-auth-20261115' in gpu.joinpath('cmdline').read_bytes()
    assert 'DRIVER=vfio-pci' in Path('/sys/bus/pci/devices/0000:8a:00.0/uevent').read_text().splitlines()
    assert not (H/'guest.qcow2').exists() and not (H/'qemu.pid').exists()
    with socket.socket() as sock:sock.bind(('127.0.0.1',PORT))
    topology=json.loads(run(['python3',str(GPU_RUN/'inspect_fpga_gpu_source.py'),
        '--dax','dax6.0','--pci','0000:3b:00.0']))['topology']
    assert topology['size_bytes']==17179869184 and topology['hpa_base']==13329431003136
    assert topology['alignment']==2097152 and topology['dpa_base']==0
    assert subprocess.run(['fuser','/dev/dax6.0'],capture_output=True).returncode==1
    # The stable parent is already a read-only backing file of the GPU TD.
    # Only a fresh child overlay is writable; never open the live TD disk.
    parent_fds=[p for p in gpu.joinpath('fd').iterdir() if p.resolve()==BASE]
    assert parent_fds
    for fd in parent_fds:
        flags=dict(line.split(':',1) for line in gpu.joinpath('fdinfo',fd.name).read_text().splitlines())['flags']
        assert int(flags.strip(),8)&os.O_ACCMODE==os.O_RDONLY
    run(['qemu-img','create','-f','qcow2','-F','qcow2','-b',str(BASE),str(H/'guest.qcow2')])
    args=['/usr/local/bin/qemu-system-x86_64','-name','cxltee-fpga-map-20261115',
      '-accel','kvm','-cpu','host','-smp','2','-m','4G',
      '-object','tdx-guest,id=tdx','-object','memory-backend-ram,id=mem0,size=4G',
      '-machine','q35,kernel-irqchip=split,confidential-guest-support=tdx,memory-backend=mem0',
      '-bios','/home/5iri/tdx-fpga-r5-20261026/OVMF.fpga-r5-signed.fd',
      '-nodefaults','-display','none','-vga','none','-monitor','none',
      '-serial','file:'+str(H/'serial.log'),'-D',str(H/'qemu.log'),
      '-qmp','unix:'+str(H/'qmp.sock')+',server=on,wait=off',
      '-drive','file='+str(H/'guest.qcow2')+',format=qcow2,if=none,id=disk0',
      '-device','virtio-blk-pci,drive=disk0',
      '-drive','file=/home/5iri/tdx-fpga-r5-20261026/seed.img,format=raw,if=none,id=seed0,readonly=on',
      '-device','virtio-blk-pci,drive=seed0',
      '-netdev','user,id=nic0,hostfwd=tcp:127.0.0.1:'+str(PORT)+'-:22',
      '-device','virtio-net-pci,netdev=nic0',
      '-object','memory-backend-file,id=fpga-source,mem-path=/dev/dax6.0,size=16G,align=2M,share=on,readonly=on,prealloc=off,merge=off,dump=off,discard-data=off',
      '-device','pcie-root-port,id=sourceport,bus=pcie.0,addr=0x7,chassis=7,slot=7,hotplug=off',
      '-device','ivshmem-plain,id=fpga-source-view,memdev=fpga-source,bus=sourceport,addr=0',
      '-global','q35-pcihost.pci-hole64-size=256G','-fw_cfg','name=opt/ovmf/X-PciMmio64Mb,string=262144',
      '-pidfile',str(H/'qemu.pid'),'-daemonize']
    (H/'plan.json').write_text(json.dumps({'argv':args,'host_topology':topology,
      'scope':'PCI shared-memory frontend backed by physical FPGA DAX; no payload access or GPU DMA qualification'},indent=2)+'\n')
    S['status']='STARTING';save();run(args,60)
    pid=int((H/'qemu.pid').read_text());proc=Path('/proc')/str(pid)
    S.update(status='WAITING_FOR_SSH',pid=pid,start_ticks=proc.joinpath('stat').read_text().rsplit(')',1)[1].split()[19]);save()
    for _ in range(36):
        assert proc.exists(),'Mapping TD exited'
        r=guest('cat /proc/sys/kernel/random/boot_id; systemd-detect-virt --cvm; mokutil --sb-state',10)
        if r.returncode==0:
            assert '\ntdx\n' in r.stdout and 'SecureBoot enabled' in r.stdout
            S.update(status='TD_BOOTED_SOURCE_ATTACHED_METADATA_ONLY',guest_boot_id=r.stdout.splitlines()[0]);save()
            (H/'boot.stdout').write_text(r.stdout)
            print(S['status'],flush=True)
            # A systemd service owns the daemonized QEMU cgroup. Remain alive
            # until the exact TD exits so service completion cannot kill it.
            while proc.exists():
                if proc.joinpath('stat').read_text().rsplit(')',1)[1].split()[19]!=S['start_ticks']:
                    raise RuntimeError('Mapping TD PID was reused')
                time.sleep(5)
            S['status']='TASK_VM_EXITED';save();return
        time.sleep(5)
    raise RuntimeError('Mapping TD did not reach SSH within bounded wait; inspect its logs before further actions')

if __name__=='__main__':
    try:main()
    except Exception as e:S.update(status='FAILED',error=str(e));save();raise
