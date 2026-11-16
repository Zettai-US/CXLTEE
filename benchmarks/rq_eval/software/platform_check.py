"""Mode observations for the approved lab profile, not remote attestation."""
import hashlib
import json
import os
from pathlib import Path
import subprocess


def command(*args):
    return subprocess.check_output(args, text=True, stderr=subprocess.PIPE, timeout=30).strip()


def inventory():
    cc = command('nvidia-smi', 'conf-compute', '-q')
    fields = {k.strip(): v.strip() for line in cc.splitlines() if ':' in line
              for k, v in [line.split(':', 1)]}
    result = dict(cvm=command('systemd-detect-virt', '--cvm'), kernel=os.uname().release,
        guest_boot_id=Path('/proc/sys/kernel/random/boot_id').read_text().strip(),
        gpu=command('nvidia-smi', '--query-gpu=name,uuid,driver_version', '--format=csv,noheader'),
        confidential_compute=fields, cpu_affinity=sorted(os.sched_getaffinity(0)),
        trust_profile='operator-approved laboratory; no Intel production quote validation',
        mode_query_is_attestation=False, fpga_involved=False, storage='TD private RAM',
        stock_vendor_k2=True)
    assert result['cvm'] == 'tdx'
    assert fields.get('CC State') == 'ON' and fields.get('CC GPUs Ready State') == 'Ready'
    assert '\n' not in result['gpu'] and result['gpu'].endswith('590.48.01')
    assert not any(Path('/sys/module', m).exists() for m in
                   ('cxltee_mailbox', 'cxltee_ingress', 'cxltee_source'))
    # This run must not use the FPGA-patched producer hook in the old candidate.
    assert not Path('/sys/module/nvidia_uvm/parameters/uvm_cxltee_native_probe').exists()
    admission=Path(__file__).resolve().parents[4]/'admission/receipt.json'
    receipt=json.loads(admission.read_text())
    assert receipt['status']=='FRESH_GPU_ATTESTATION_VERIFIED_READY'
    assert receipt['guest_boot_id']==result['guest_boot_id'] and receipt['gpu_uuid'] in result['gpu']
    for name,digest in receipt['artifacts'].items():
        assert hashlib.sha256((admission.parent/name).read_bytes()).hexdigest()==digest
    result['gpu_admission_receipt_sha256']=hashlib.sha256(admission.read_bytes()).hexdigest()
    result['cc_raw_sha256'] = hashlib.sha256(cc.encode()).hexdigest()
    return result


def save(path, data):
    path=Path(path)
    temp=path.with_suffix('.tmp')
    temp.write_text(json.dumps(data,indent=2)+'\n');temp.replace(path)


if __name__=='__main__': print(json.dumps(inventory(),indent=2))
