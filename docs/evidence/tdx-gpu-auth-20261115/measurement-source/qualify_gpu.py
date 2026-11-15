"""Fresh GPU admission and ordinary CC control; not FPGA-produced-record proof."""
from pathlib import Path
import datetime,hashlib,json,secrets,shlex,subprocess,time

H=Path(__file__).resolve().parent
G='/home/fpga/gpu-auth-20261115'
KEY='/home/5iri/tdx-fpga-r5-20261026/guest_ed25519'
S={'status':'WAITING_FOR_TD','gpu_authentication_of_fpga_records':False,
   'intel_td_attestation':False,'trust_profile':'OPERATOR_APPROVED_LAB'}

def save():
    S['utc']=datetime.datetime.now(datetime.timezone.utc).isoformat()
    temp=H/'qualification.tmp';temp.write_text(json.dumps(S,indent=2)+'\n');temp.replace(H/'qualification.json')

def guest(label,command,timeout=30):
    r=subprocess.run(['python3',str(H/'guest_exec.py'),label,str(timeout),command],
                     capture_output=True,text=True,timeout=timeout+10)
    (H/(label+'-worker.log')).write_text(r.stdout+r.stderr)
    if r.returncode:raise RuntimeError('Guest step failed: '+label)
    return (H/(label+'.stdout')).read_text()

def copy_to_guest(path):
    subprocess.run(['scp','-q','-i',KEY,'-P','10035','-o','BatchMode=yes','-o','IdentitiesOnly=yes',
        '-o','StrictHostKeyChecking=yes','-o','UserKnownHostsFile='+str(H/'known_hosts'),
        str(path),'fpga@127.0.0.1:'+G+'/'+path.name],check=True,timeout=40)

def main():
    save()
    for _ in range(120):
        p=H/'state.json'
        state=json.loads(p.read_text()) if p.exists() else {}
        if state.get('status')=='TD_GPU_READY_FOR_ATTESTATION':break
        if 'error' in state:raise RuntimeError('Host transition failed')
        time.sleep(5)
    assert state.get('status')=='TD_GPU_READY_FOR_ATTESTATION'
    boot=guest('fresh_boot','cat /proc/sys/kernel/random/boot_id').strip()
    nonce=secrets.token_hex(32);S.update(status='ATTESTING',guest_boot=boot,nonce=nonce);save()
    prefix='test "$(cat /proc/sys/kernel/random/boot_id)" = '+shlex.quote(boot)+' && '
    guest('prepare_tools','mkdir -m 700 '+shlex.quote(G))
    for name in ['validate_gpu_claims_v3.py','cc_compute_check']:
        copy_to_guest(H/name)
    guest('tool_identity','chmod 700 '+G+'/cc_compute_check; sha256sum '+G+'/cc_compute_check '+G+'/validate_gpu_claims_v3.py')
    args=['sudo','-n','nvattest','--format','json','--log-level','info','attest','--device','gpu',
          '--verifier','local','--gpu-evidence-source','nvml','--nonce',nonce,
          '--rim-url','https://rim.attestation.nvidia.com','--ocsp-url','https://ocsp.ndis.nvidia.com',
          '--verify-rim-signatures','--verify-rim-cert-chain']
    (H/'attestation-request.json').write_text(json.dumps({'nonce':nonce,'guest_boot_id':boot,'argv':args},indent=2)+'\n')
    guest('attestation',prefix+shlex.join(args),240)
    guest('public_evidence',prefix+shlex.join(['sudo','-n','nvattest','--format','json','collect-evidence',
          '--device','gpu','--gpu-evidence-source','nvml','--nonce',nonce]),120)
    for name in ['attestation.stdout','public_evidence.stdout']:copy_to_guest(H/name)
    policy=json.loads(guest('attestation_policy',prefix+shlex.join(['python3',G+'/validate_gpu_claims_v3.py',
          G+'/attestation.stdout',nonce,boot,G+'/public_evidence.stdout']),40))
    assert policy['result']=='ATTESTATION_POLICY_PASS' and policy['nonce']==nonce and policy['guest_boot_id']==boot
    S.update(status='GPU_ATTESTATION_PASS',gpu_policy=policy);save()
    ready=guest('set_ready',prefix+'sudo -n nvidia-smi conf-compute -srs 1 && nvidia-smi conf-compute -q')
    fields={k.strip():v.strip() for line in ready.splitlines() if ':' in line for k,v in [line.split(':',1)]}
    assert fields['CC State']=='ON' and fields['CC GPUs Ready State']=='Ready'
    S.update(status='GPU_CC_READY',ready_set=True);save()
    results=[]
    for i in range(3):
        result=json.loads(guest('compute_'+str(i+1),prefix+'timeout 100 '+G+'/cc_compute_check',110))
        assert result['result']=='COMPUTE_AND_COPY_PASS' and result['rounds']>=64
        results.append(result);S.update(status='GPU_CONTROL_RUNNING',compute=results);save()
    guest('final_health',prefix+'systemd-detect-virt --cvm; nvidia-smi conf-compute -q; sudo -n dmesg | tail -100')
    S.update(status='TD_GPU_CC_CONTROL_PASS_FPGA_EXPERIMENT_PENDING',
      gpu_authentication_of_fpga_records=False,
      controls_scope='Ordinary NVIDIA encrypted host-to-GPU copies and GPU compute in a TDX VM; no FPGA producer or CXL source',
      compute_binary_sha256=hashlib.sha256((H/'cc_compute_check').read_bytes()).hexdigest())
    save();print(S['status'],flush=True)

if __name__=='__main__':
    try:main()
    except Exception as e:
        S.update(status='QUALIFICATION_FAILED',error=str(e));save();raise
