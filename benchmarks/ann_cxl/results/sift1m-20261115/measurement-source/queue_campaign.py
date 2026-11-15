#!/usr/bin/env python3
"""Queue ANN after the existing LLM and wait-policy runs; never overlap hardware use."""
import argparse,fcntl,hashlib,json,shlex,subprocess,sys,time
from pathlib import Path

ROOT=Path(__file__).resolve().parents[2]
HERE=ROOT/'build/ann-cxl-20261114'
REMOTE='/root/cxltee-ann-cxl-20261114'
STATE={'status':'WAITING_FOR_LLM_AND_WAIT_CONTROLS','remote':REMOTE,'manuscript_updated':False}
def save(status=None,**extra):
    if status:STATE['status']=status
    STATE.update(extra,updated_utc=time.strftime('%Y-%m-%dT%H:%M:%SZ',time.gmtime()))
    p=HERE/'state.tmp';p.write_text(json.dumps(STATE,indent=2)+'\n');p.replace(HERE/'state.json')
def ssh(args):
    return subprocess.check_output(['ssh','-o','BatchMode=yes','-o','ConnectTimeout=10',
        '-o','ServerAliveInterval=15','6787p',shlex.join(args)],text=True,timeout=90)
def sync():
    subprocess.run(['rsync','-az','--include=*/','--include=*.json','--include=*.log',
        '--include=*.stderr','--include=*.ids','--include=*.distances','--exclude=*',
        '6787p:'+REMOTE+'/results/',str(HERE/'results')+'/'],check=True,timeout=90)
    return json.loads((HERE/'results/state.json').read_text())
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--reviewed-handoff',type=Path,
    help='Explicit receipt for a user-requested Qwen wrap-up, with restored workload and retained partial results')
args=parser.parse_args()
HERE.mkdir(exist_ok=True);save();lock=None
try:
    dependencies=[ROOT/'build/llm-bifrost-footprint-20261114/state.json',
                  ROOT/'build/llm-bifrost-footprint-20261114/wait-policy/state.json']
    if args.reviewed_handoff:
        review=json.loads(args.reviewed_handoff.read_text())
        assert review['status']=='USER_REQUESTED_WRAPUP_VERIFIED_FOR_ANN'
        previous=ROOT/'build/llm-bifrost-footprint-20261114/matrix/state.json'
        assert hashlib.sha256(previous.read_bytes()).hexdigest()==review['qwen_state_sha256']
        state=json.loads(previous.read_text())
        assert state['status']=='FAILED' and state['error']=='RuntimeError: Campaign interrupted by signal 15'
        assert 'restoration_error' not in state and review['timer_restored'] and review['dax_unused']
        assert review['no_new_hardware_errors'] and not review['qwen_full_matrix_complete']
        remote_previous=ssh(['cat','/root/cxltee-llm-bifrost-footprint-20261114/matrix/state.json'])
        assert hashlib.sha256(remote_previous.encode()).hexdigest()==review['qwen_state_sha256']
        assert ssh(['cat','/proc/sys/kernel/random/boot_id']).strip()==review['boot_id']
        assert ssh(['systemctl','show','cxltee-llm-footprint-matrix-20261114',
                    '-p','ActiveState','--value']).strip() not in ['active','activating','deactivating']
        save(scheduling='User requested Qwen wrap-up and ANN priority',
             handoff_sha256=hashlib.sha256(args.reviewed_handoff.read_bytes()).hexdigest())
    while not args.reviewed_handoff:
        states=[json.loads(p.read_text())['status'] for p in dependencies]
        if all(s=='COMPLETE_AND_WORKLOAD_RESTORED' for s in states):break
        if any(s in ['STOPPED_CHECK_REQUIRED','RECOVERY_REQUIRED_LOCK_RETAINED','FAILED','RECOVERY_REQUIRED'] for s in states):
            raise RuntimeError('Earlier hardware experiment requires review; ANN did not start')
        save(dependency_status=states);time.sleep(30)
    save('WAITING_FOR_ANN_INDEX')
    while True:
        prep=json.loads(ssh(['cat',REMOTE+'/index-state.json']))
        if prep['status']=='INDEX_READY_NOT_GPU_TESTED':break
        if prep['status']=='FAILED':raise RuntimeError('ANN preparation failed: '+prep.get('error',''))
        time.sleep(30)
    save('WAITING_FOR_BOARD_LOCK')
    lock=(ROOT/'build/ia780i-board-operation.lock').open('a')
    while True:
        try:fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB);break
        except BlockingIOError:time.sleep(30)
    # Frozen scripts are only uploaded before the first measured case.
    subprocess.run(['rsync','-az',str(HERE/'source')+'/','6787p:'+REMOTE+'/'],check=True,timeout=90)
    unit='cxltee-ann-matrix-20261114'
    ssh(['systemd-run','--unit='+unit,'--property=WorkingDirectory='+REMOTE,
         '--property=StandardOutput=append:'+REMOTE+'/campaign.log','--property=StandardError=inherit',
         REMOTE+'/data-venv/bin/python',REMOTE+'/run_campaign.py'])
    save('RUNNING_ANN',remote_unit=unit)
    while True:
        try:
            s=sync();save(remote_status=s['status'],cases=len(s['cases']))
            properties=ssh(['systemctl','show',unit,'-p','ActiveState','-p','ExecMainStatus'])
            active='ActiveState=active' in properties or 'ActiveState=activating' in properties
            terminal=s['status'] in ['COMPLETE_AND_WORKLOAD_RESTORED','FAILED','RECOVERY_REQUIRED']
            if terminal:
                if not active:
                    if s['status']=='RECOVERY_REQUIRED':
                        save('RECOVERY_REQUIRED_LOCK_RETAINED',error=s.get('restoration_error'))
                        while True:time.sleep(30)
                    if s['status']!='COMPLETE_AND_WORKLOAD_RESTORED':raise RuntimeError(str(s.get('error','ANN failed')))
                    if 'ExecMainStatus=0' not in properties:raise RuntimeError('Missing successful worker exit')
                    break
            elif not active:
                save('RECOVERY_REQUIRED_LOCK_RETAINED',error='Remote worker stopped without a restoration receipt')
                while True:time.sleep(30)
        except RuntimeError:raise
        except Exception as error:save(connection_or_sync_error=str(error))
        time.sleep(30)
    save('VALIDATING_AND_PLOTTING')
    subprocess.run([sys.executable,str(HERE/'source/summarize.py'),str(HERE/'results'),
                    '--output',str(HERE/'figures'),
                    '--paper-tools',str(ROOT/'69b9d800c6776c7b3e614828/tools')],check=True)
    save('COMPLETE_RESULTS_READY_FOR_PAPER',visual_review=False,manuscript_updated=False)
except Exception as error:
    save('STOPPED_CHECK_REQUIRED',error=type(error).__name__+': '+str(error));raise
finally:
    if lock is not None:lock.close()
