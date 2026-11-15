"""Add a physical readonly source to the owned GPU TD; retain rollback."""
from pathlib import Path
import datetime,fcntl,json,os,socket,subprocess,time

H=Path(__file__).resolve().parent
OLD=Path('/root/cxltee-gpu-auth-20261115')
MAP=Path('/root/cxltee-tdx-fpga-map-20261115/attempt-3')
KEY='/home/5iri/tdx-fpga-r5-20261026/guest_ed25519'
S={'status':'PREFLIGHT','events':[],'fpga_image_changed':False,
   'fpga_payload_access_requested':False,'gpu_authentication_proven':False}

def save():
    S['utc']=datetime.datetime.now(datetime.timezone.utc).isoformat()
    p=H/'state.tmp';p.write_text(json.dumps(S,indent=2)+'\n');p.replace(H/'state.json')

def run(args,timeout=30,check=True):
    r=subprocess.run(args,capture_output=True,text=True,timeout=timeout)
    S['events'].append({'argv':args,'returncode':r.returncode,'stdout':r.stdout,'stderr':r.stderr});save()
    if check and r.returncode:raise RuntimeError('Command failed: '+repr(args))
    return r

def qmp(path,command,args=None):
    with socket.socket(socket.AF_UNIX,socket.SOCK_STREAM) as sock:
        sock.settimeout(15);sock.connect(str(path));f=sock.makefile('rwb',buffering=0)
        json.loads(f.readline())
        def call(cmd,arguments=None):
            f.write((json.dumps({'execute':cmd,**({'arguments':arguments} if arguments else {})})+'\n').encode())
            while True:
                data=json.loads(f.readline())
                if 'return' in data:return data['return']
                if 'error' in data:raise RuntimeError(str(data['error']))
        call('qmp_capabilities');return call(command,args)

def identity(pid,ticks,name):
    p=Path('/proc')/str(pid)
    try:
        return p.joinpath('stat').read_text().rsplit(')',1)[1].split()[19]==str(ticks) and name.encode() in p.joinpath('cmdline').read_bytes()
    except FileNotFoundError:return False

def wait_gone(pid,ticks,name,seconds):
    deadline=time.monotonic()+seconds
    while identity(pid,ticks,name):
        if time.monotonic()>=deadline:raise RuntimeError('Owned TD did not stop; no forced GPU reset')
        time.sleep(1)

def guest(command,timeout=30):
    return subprocess.run(['ssh','-i',KEY,'-p','10035','-o','BatchMode=yes',
        '-o','IdentitiesOnly=yes','-o','StrictHostKeyChecking=yes',
        '-o','UserKnownHostsFile='+str(H/'known_hosts'),'-o','ConnectTimeout=3',
        'fpga@127.0.0.1',command],capture_output=True,text=True,timeout=timeout)

def main():
    assert Path('/proc/sys/kernel/random/boot_id').read_text().strip()=='0ad71807-bff1-497b-bfc3-ec2b2373dbd0'
    assert identity(1329237,'8839974','cxltee-gpu-auth-20261115')
    assert 'DRIVER=vfio-pci' in Path('/sys/bus/pci/devices/0000:8a:00.0/uevent').read_text().splitlines()
    if (H/'td').exists():
        assert not list((H/'td').iterdir()),'Prior attempt has VM artifacts'
    else:(H/'td').mkdir(mode=0o700)
    probe=guest('test "$(cat /proc/sys/kernel/random/boot_id)" = f8775593-737d-4da6-b373-7d4e32ea7b46 && nvidia-smi --query-compute-apps=pid --format=csv,noheader')
    (H/'old-idle-check.json').write_text(json.dumps({'returncode':probe.returncode,'stdout':probe.stdout,'stderr':probe.stderr},indent=2)+'\n')
    if probe.returncode==0:
        assert not probe.stdout.strip(),'New guest GPU workload; do not stop it'
    else:
        # Recovery is scoped to our exact previously qualified test TD. The
        # independent serial capture proves its hang predates any source attach.
        snapshot=json.loads((H/'precombine-rcu-stall.json').read_text())
        assert snapshot['main_td_before_fpga_source']
        assert 'rcu_preempt detected stalls' in (H/'precombine-rcu-serial.log').read_text()
        S['recovering_stalled_owned_td']=True;save()
    ms=json.loads((MAP/'state.json').read_text())
    if identity(ms['pid'],ms['start_ticks'],'cxltee-fpga-map-20261115'):
        assert ms['status']=='TD_BOOTED_SOURCE_ATTACHED_METADATA_ONLY'
        qmp(MAP/'qmp.sock','system_powerdown');wait_gone(ms['pid'],ms['start_ticks'],'cxltee-fpga-map-20261115',60)
    else:assert not (Path('/proc')/str(ms['pid'])).exists(),'Metadata TD PID was reused'
    S['status']='STOPPING_OWNED_GPU_TD';save()
    qmp(OLD/'td/qmp.sock','system_powerdown')
    try:wait_gone(1329237,'8839974','cxltee-gpu-auth-20261115',30)
    except RuntimeError:
        assert S.get('recovering_stalled_owned_td')
        qmp(OLD/'td/qmp.sock','quit');wait_gone(1329237,'8839974','cxltee-gpu-auth-20261115',20)
        S['stalled_test_guest_ram_state_lost']=True;save()
    lock=Path('/run/lock/cxltee-llm-kv.lock').open('a');deadline=time.monotonic()+15
    while True:
        try:fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB);break
        except BlockingIOError:
            if time.monotonic()>=deadline:raise RuntimeError('Campaign lock unavailable; do not compete with a new owner')
            time.sleep(1)
    assert run(['fuser','/dev/dax6.0'],check=False).returncode==1
    run(['qemu-img','create','-f','qcow2','-F','qcow2','-b',str(OLD/'td/guest.qcow2'),str(H/'td/guest.qcow2')])
    original=json.loads((OLD/'td-gpu-plan.json').read_text())['argv']
    args=[x.replace(str(OLD),str(H)).replace('cxltee-gpu-auth-20261115','cxltee-gpu-fpga-map-20261115') for x in original]
    args += ['-object','memory-backend-file,id=fpga-source,mem-path=/dev/dax6.0,size=16G,align=2M,share=on,readonly=on,prealloc=off,merge=off,dump=off,discard-data=off',
        '-device','pcie-root-port,id=sourceport,bus=pcie.0,addr=0x7,chassis=7,slot=7,hotplug=off',
        '-device','ivshmem-plain,id=fpga-source-view,memdev=fpga-source,bus=sourceport,addr=0',
        '-trace','events='+str(H/'trace-events')+',file='+str(H/'dma-trace.log')]
    (H/'trace-events').write_text('iommufd_backend_map_dma\niommufd_backend_map_file_dma\nvfio_listener_region_add_ram\nvfio_listener_region_add_no_dma_map\niommufd_cdev_attach_ioas_hwpt\n')
    (H/'td-gpu-plan.json').write_text(json.dumps({'argv':args,'port':10035,'fpga_passthrough':False,'readonly_fpga_memory_frontend':'ivshmem-plain'},indent=2)+'\n')
    S['status']='STARTING_GPU_TD_WITH_READONLY_FPGA_SOURCE';save()
    started=run(args,90,check=False)
    selected=H;selected_name='cxltee-gpu-fpga-map-20261115'
    if started.returncode:
        # A failed daemonized QEMU must have released ownership before retrying
        # the exact previous configuration. No host NVIDIA or FPGA reset here.
        if (H/'td/qemu.pid').exists():
            failed=int((H/'td/qemu.pid').read_text());assert not (Path('/proc')/str(failed)).exists()
        S.update(status='SOURCE_MAPPING_START_FAILED_RESTORING_OLD_TD',mapping_error=started.stderr);save()
        run(original,90);selected=OLD;selected_name='cxltee-gpu-auth-20261115'
    pid=int((selected/'td/qemu.pid').read_text());p=Path('/proc')/str(pid)
    ticks=p.joinpath('stat').read_text().rsplit(')',1)[1].split()[19]
    S.update(status='WAITING_FOR_GPU_TD_SSH',guest_pid=pid,guest_start_ticks=ticks,
             selected_run=str(selected),source_attached=selected==H);save()
    for _ in range(48):
        assert identity(pid,ticks,selected_name)
        probe=guest('cat /proc/sys/kernel/random/boot_id; systemd-detect-virt --cvm; mokutil --sb-state; nvidia-smi conf-compute -q',10)
        if probe.returncode==0:
            assert '\ntdx\n' in probe.stdout and 'SecureBoot enabled' in probe.stdout and 'CC State                   : ON' in probe.stdout
            (H/'boot.stdout').write_text(probe.stdout)
            S.update(status='TD_GPU_READY_FOR_ATTESTATION',guest_boot_id=probe.stdout.splitlines()[0]);save()
            print(S['status'],flush=True)
            while identity(pid,ticks,selected_name):time.sleep(5)
            S['status']='TASK_VM_EXITED';save();return
        time.sleep(5)
    raise RuntimeError('GPU TD did not reach SSH; preserve logs and device state for diagnosis')

if __name__=='__main__':
    try:main()
    except Exception as e:S.update(status='FAILED',error=str(e));save();raise
