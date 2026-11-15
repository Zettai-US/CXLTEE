from pathlib import Path
import sys,subprocess,json
H=Path(__file__).resolve().parent
label=sys.argv[1];assert label.replace('-','').replace('_','').isalnum()
timeout=int(sys.argv[2]);command=sys.argv[3]
a=['ssh','-i','/home/5iri/tdx-fpga-r5-20261026/guest_ed25519','-p','10035','-o','BatchMode=yes','-o','IdentitiesOnly=yes','-o','StrictHostKeyChecking=accept-new','-o','UserKnownHostsFile='+str(H/'known_hosts'),'-o','ConnectTimeout=5','fpga@127.0.0.1',command]
r=subprocess.run(a,capture_output=True,text=True,timeout=timeout)
(H/(label+'.stdout')).write_text(r.stdout);(H/(label+'.stderr')).write_text(r.stderr)
(H/(label+'.json')).write_text(json.dumps({'returncode':r.returncode,'command':command},indent=2)+'\n')
print('Guest command',label,'returncode',r.returncode)
print(r.stdout[-10000:]);print(r.stderr[-2000:]);sys.exit(r.returncode)
