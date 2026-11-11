#!/usr/bin/env python3
"""Build a searchable, read-only map of repository files and Quartus inputs.

This is an inventory, not a SystemVerilog elaborator or a deletion tool.
QSF membership means a file is supplied to Quartus, not that it survives
synthesis. Symbol references conservatively include conditional branches.
Build snapshots and evidence archives are counted separately, never modified.
"""
from __future__ import annotations

import ast
from collections import Counter, defaultdict
import json
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / 'docs'
NATIVE = 'hardware_test_design/cxltyp2_ed_native_mmio.qsf'
EXCLUDED = ('build/', 'docs/evidence/', 'sim_work/', 'scripts/stage1_dice/')
OUTPUTS = {'docs/source-map.html', 'docs/source-map.json'}
HDL = {'.sv', '.v', '.svh', '.vh'}
TEXT = HDL | {'.c', '.h', '.cpp', '.cc', '.S', '.py', '.sh', '.tcl',
              '.qsf', '.qpf', '.qip', '.qsys', '.ip', '.sdc', '.f', '.ld',
              '.md', '.rst', '.json', '.txt', '.yml', '.yaml'}
COMMENT = re.compile(r'"(?:\\.|[^"\\])*"|/\*.*?\*/|//[^\n]*', re.S)


def git_files(*args: str) -> list[str]:
    return subprocess.check_output(['git', 'ls-files', '-z', *args], cwd=ROOT).decode().split('\0')[:-1]


def code_only(text: str) -> str:
    return COMMENT.sub(lambda m: m[0] if m[0].startswith('"') else ' ', text)


def manifests() -> dict[str, list[str]]:
    """Read literal file assignments only; do not execute untrusted Tcl."""
    members = defaultdict(list)
    for qsf in sorted((ROOT / 'hardware_test_design').glob('*.qsf')):
        for line in qsf.read_text().splitlines():
            m = re.match(r'\s*set_global_assignment\s+-name\s+(\w+_FILE)\s+("[^"]+"|\{[^}]+\}|\S+)', line)
            if not m:
                continue
            value = m[2].strip('"{}')
            if any(x in value for x in ('$','[','*')):
                continue
            path = (qsf.parent / value).resolve()
            if path.is_relative_to(ROOT):
                members[str(path.relative_to(ROOT))].append(str(qsf.relative_to(ROOT)))
    return {p: sorted(set(v)) for p, v in members.items()}


def area(path: str) -> str:
    if path.startswith('hardware_test_design/common/rv64/gen-collateral/'):
        return 'Generated Rocket'
    if '/rv64/ip/' in path or '/rv64/sdm_mailbox_hw/' in path or path.startswith('ip/'):
        return 'Generated SDM IP'
    if path.startswith('intel_rtile_cxl_top_cxltyp2_ed'):
        return 'Intel R-Tile IP'
    if '/obj_dir' in path or path.startswith('obj_dir/'):
        return 'Simulator output'
    if '/third_party/' in path:
        return 'Third-party crypto'
    if path.startswith('hardware_test_design/common/rv64/tb/'):
        return 'RTL verification'
    if path.startswith('hardware_test_design/common/rv64/'):
        return 'Security and native RTL'
    if path.startswith('hardware_test_design/common/mc_top/'):
        return 'DDR subsystem'
    if path.startswith('hardware_test_design/common/'):
        return 'CXL shell'
    if path.startswith('hardware_test_design/constraints/'):
        return 'Pins and timing'
    if path.startswith('hardware_test_design/') or Path(path).suffix in {'.qsf','.qpf'}:
        return 'Quartus project'
    if path.startswith('firmware/'):
        return 'Firmware: ' + path.split('/')[1]
    if path.startswith('kernel_driver/'):
        return 'Host drivers'
    if path.startswith(('tests/', 'benchmarks/')):
        return 'Verification and benchmarks'
    if path.startswith(('scripts/', 'tools/')):
        return 'Build and board tools'
    if path.startswith('docs/') or path == 'README.md':
        return 'Documentation'
    if path.startswith('kernels/'):
        return 'Legacy Vortex demos'
    return 'Repository support'


def comment_summary(text: str, suffix: str) -> str:
    if suffix == '.py':
        try:
            value = ast.get_docstring(ast.parse(text))
            if value:
                return ' '.join(value.split())[:420]
        except (SyntaxError, ValueError):
            pass
    if suffix in {'.md', '.rst', '.txt'}:
        for line in text.splitlines()[:25]:
            clean = line.strip().lstrip('# ').strip()
            if len(clean) > 8 and not set(clean) <= set('-=*_ '):
                return 'Document: ' + clean[:300]
    return ''


def description(path: str, text: str, symbols: list[str], roles: dict) -> tuple[str, str]:
    name = Path(path).name
    suffix = Path(path).suffix
    if path in roles or name in roles:
        return roles.get(path, roles.get(name)), 'Reviewed description'
    family = area(path)
    if '/gen-collateral/' in path:
        role = ('memory array' if re.search(r'ram|mem|regfile|banks|data_arrays|tag_array', name, re.I)
                else 'queue/buffer' if re.search(r'queue|fifo', name, re.I)
                else 'TileLink interconnect/adapter' if name.startswith('TL')
                else 'AXI interconnect/adapter' if name.startswith('AXI')
                else 'generated processor/peripheral component')
        return f'Chipyard/Rocket {role}: {", ".join(symbols) or name}. Retain the generated package; do not infer removability from a single revision.', 'Generated package metadata'
    if family == 'Third-party crypto':
        return f'Vendored cryptography dependency: {name}. BearSSL primitives, headers, tools or upstream tests supporting firmware/signing; preserved as a complete dependency.', 'Dependency package metadata'
    if family in {'Generated SDM IP', 'Intel R-Tile IP'}:
        return f'{family} package member {name}: {", ".join(symbols[:4]) or suffix.lstrip(".") or "build metadata"}. May be consumed transitively by QIP/IP regeneration or vendor simulation.', 'Generated package metadata'
    if name.startswith(('tb_', 'test_', 'kat_')) or '/test/' in path or '/tests/' in path:
        return f'Verification of {name.removeprefix("tb_").removeprefix("test_").removeprefix("kat_").rsplit(".",1)[0]}. Retained as regression/support coverage; it need not be synthesized.', 'File role and naming'
    doc = comment_summary(text, suffix)
    if doc:
        return doc, 'Source docstring/title'
    if suffix == '.qsf':
        return f'Quartus revision {Path(path).stem}: source/IP membership, macros, placement and implementation settings.', 'Build format'
    if suffix == '.qpf':
        return 'Quartus project revision list; the first revision is the default selection.', 'Build format'
    if suffix == '.sdc':
        return f'Timing/clock constraints for {Path(path).stem}; constrains implementation and must be reviewed with the corresponding RTL.', 'Build format'
    if suffix in {'.hex', '.mif'}:
        return f'Memory initialization data ({name}); may contain embedded boot/runtime bytes or generated IP parameters. Preserve with its producing firmware/IP build.', 'Build format'
    if suffix in {'.sof', '.rbf', '.rpt', '.summary', '.dump', '.log', '.done', '.pin', '.sld'}:
        return f'Build/programming artifact or diagnostic record: {name}. Preserved as existing build/recovery evidence; not editable source.', 'Artifact format'
    if suffix in {'.ip','.qsys','.qip','.sopcinfo','.qgsynthc','.cmp'}:
        return f'IP system/component metadata {name}; used for generation, interface description or transitive source membership.', 'Build format'
    if suffix in HDL and symbols:
        return f'{family} implementation defining {", ".join(symbols[:8])}. Source references and build membership below establish why it is retained.', 'Declared HDL symbols'
    if path.startswith('firmware/'):
        component = path.split('/')[1]
        kind = ('API/constants' if suffix == '.h' else 'memory layout' if suffix == '.ld'
                else 'startup/assembly support' if suffix == '.S' else 'implementation/build support')
        return f'{component} {kind}: {Path(path).stem.replace("_", " ")}. Retained for Stage1/runtime, provisioning or host/GPU/TD verification.', 'Subsystem and file role'
    if path.startswith('kernel_driver/'):
        return f'Host-side CXL or GPU driver integration/support: {name}. Needed for enumeration, transport, memory ownership or board diagnosis; outside FPGA synthesis.', 'Subsystem and file role'
    if path.startswith(('scripts/','tools/','benchmarks/','tests/')):
        return f'Build, board or verification support: {Path(path).stem.replace("_", " ")}. Retained unless a closed obsolete dependency group has been established.', 'Subsystem and file role'
    if name.startswith('Makefile'):
        return f'Build rules for {str(Path(path).parent)}.', 'Build format'
    return f'{family} support file {name}; no evidence establishing safe removal. Retained.', 'Conservative classification'


def main() -> None:
    roles = json.loads((DOCS / 'source-roles.json').read_text())
    cleanup_path = DOCS / 'source-cleanup.json'
    cleanup = json.loads(cleanup_path.read_text()) if cleanup_path.exists() else {'removed': []}
    removed = {r['path']: r for r in cleanup['removed']}
    tracked = set(git_files())
    paths = set(tracked) | set(git_files('--others', '--exclude-standard')) | set(removed)
    excluded = Counter(p.split('/')[0] for p in paths if p.startswith(EXCLUDED))
    paths = sorted(p for p in paths if not p.startswith(EXCLUDED) and p not in OUTPUTS)
    membership = manifests()
    contents, declarations = {}, {}
    for p in paths:
        f = ROOT / p
        if f.is_file() and not f.is_symlink() and f.stat().st_size <= 3_000_000 and (f.suffix in TEXT or f.name.startswith('Makefile')):
            contents[p] = f.read_text(errors='replace')
        if f.suffix in HDL and p in contents:
            declarations[p] = re.findall(r'\b(?:module|package|interface)\s+(?:automatic\s+)?(\w+)', code_only(contents[p]))
    owners = defaultdict(set)
    for p, symbols in declarations.items():
        for symbol in symbols:
            owners[symbol].add(p)
    referenced = defaultdict(set)
    for p, text in contents.items():
        if Path(p).suffix not in HDL or p in removed:
            continue
        for token in set(re.findall(r'\b[A-Za-z_]\w*\b', code_only(text))) & owners.keys():
            for target in owners[token] - {p}:
                referenced[target].add(p)
    rows = []
    for p in paths:
        f = ROOT / p
        kind = area(p)
        purpose, basis = description(p, contents.get(p,''), declarations.get(p,[]), roles)
        profiles = membership.get(p, [])
        if p in removed:
            status = 'Removed: ' + removed[p]['category']
            purpose = removed[p]['reason']
            basis = 'Reviewed cleanup manifest'
        elif not f.exists():
            status = 'Pre-existing missing file'
        elif NATIVE in profiles:
            status = 'Native manifest input'
        elif profiles:
            status = 'Other profile input'
        elif referenced[p]:
            status = 'Referenced RTL/package'
        elif kind in {'Generated Rocket','Generated SDM IP','Intel R-Tile IP','Third-party crypto'}:
            status = 'Retained dependency package'
        elif kind in {'RTL verification','Verification and benchmarks'} or '/test' in p or '/kat_' in p:
            status = 'Retained verification'
        elif Path(p).suffix in {'.sof','.rbf','.rpt','.summary','.dump','.log','.done','.pin','.sld'}:
            status = 'Retained build evidence'
        else:
            status = 'Retained support'
        rows.append(dict(path=p, area=kind, status=status, purpose=purpose, basis=basis,
                         profiles=profiles, referenced_by=sorted(referenced[p]),
                         symbols=declarations.get(p, []), tracked=p in tracked))
    report = dict(schema=1, selected_revision=NATIVE,
                  limits=['Literal QSF assignments, not complete Tcl evaluation or Quartus elaboration.',
                          'HDL references conservatively include conditional branches; comments are excluded.',
                          'Generated/vendor descriptions identify package roles; they are not a manual review of every generated implementation.',
                          'Ignored build workspaces and source/evidence snapshots are preserved outside this source inventory.'],
                  excluded_nonignored_snapshot_files=dict(excluded),
                  counts=dict(Counter(row['status'] for row in rows)), files=rows)
    (DOCS / 'source-map.json').write_text(json.dumps(report, indent=2)+'\n')
    payload = json.dumps(report, separators=(',',':')).replace('<','\\u003c').replace('&','\\u0026')
    page = '''<!doctype html><html lang="en"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>CXL hardware and source map</title>
<style>body{font:16px/1.5 system-ui,sans-serif;margin:2rem auto;max-width:1500px;padding:0 1.2rem;color:#182534;background:#f7f9fc}h1{font-size:2rem}a{color:#095ea8}code{font-size:.88em}header,details{background:white;border:1px solid #d9e1ec;padding:1rem;margin:1rem 0;border-radius:8px}nav{display:flex;gap:12px;flex-wrap:wrap;position:sticky;top:0;background:#f7f9fc;padding:12px 0}input,select,button{font:inherit;padding:8px;border:1px solid #a9b8cc;border-radius:4px}input{flex:1;min-width:220px}table{border-collapse:collapse;width:100%;background:white}th,td{text-align:left;vertical-align:top;padding:12px;border-bottom:1px solid #d9e1ec}th{background:#e9eff7}td:first-child{width:34%;overflow-wrap:anywhere}small{display:block;color:#52657c;margin-top:6px}.removed{opacity:.75}.chain{font:14px/1.8 monospace;white-space:pre-wrap}.badge{font-size:12px;font-weight:600;color:#315477}#count{margin:12px 0}</style>
<h1>CXL hardware and source map</h1>
<p>Read the board wiring first, then follow one record and one boot transition. This map explains each inventoried file, why it is retained, and which legacy files were removed.</p>
<header><strong>Current native architecture</strong><div class="chain">Host CXL → R-Tile → admission/IOPMP → striped encrypted-record collector
  → K1 authentication/decryption → K2 encryption → memory router → two DDR channels
Rocket → private boot/runtime memory + protected control CSRs → keys/admission/lifecycle
Rocket ↔ SDM mailbox + private SDOS workspace
Host PF1 ↔ public mailboxes/status; native DDR reads return stored ciphertext</div>
<p>The native aperture is a record-processing protocol, not a transparent general-purpose RAM interface. The GPU pull stream is disabled in the current top. Provisioning and hardware validation remain separate from this source cleanup.</p>
<p><strong>Reading order:</strong> <a href="../hardware_test_design/common/rv64/rv64_cxl_fpga_top.sv">board top</a> → <a href="../hardware_test_design/common/rv64/cxltee_native_striped_hdm_endpoint.sv">record collector</a> → <a href="../hardware_test_design/common/rv64/cxltee_native_hdm_endpoint.sv">scalar endpoint</a> → <a href="../hardware_test_design/common/rv64/cxltee_cxltc001_native_producer.sv">crypto processing</a> → <a href="../hardware_test_design/common/rv64/cxltee_native_two_channel_mc.sv">DDR routing</a>. Then read <a href="../hardware_test_design/common/rv64/rv64_cxl_top.sv">Rocket</a> and <a href="../hardware_test_design/common/rv64/cxltee_trust_control.sv">trust control</a>.</p></header>
<details><summary>What the labels mean and what was preserved</summary><ul>
<li>Native manifest input: explicitly listed by the selected QSF; this does not prove it survives synthesis.</li>
<li>Referenced RTL/package: another retained HDL file names the declared symbol. Conditional branches are included.</li>
<li>Retained support/verification: firmware, tests, drivers and build tools remain relevant even when not synthesized.</li>
<li>Generated IP is kept as a package, including regeneration and simulation metadata.</li>
<li>Build snapshots, archived evidence, current signed images and pre-existing edits were not cleaned indiscriminately.</li>
<li>Removed rows explain the obsolete component or generated simulator output. See <a href="source-cleanup.json">the deletion/restore manifest</a>.</li></ul>
<p><a href="source-map.json">Machine-readable inventory</a>. Regenerate with <code>python3 scripts/source_inventory.py</code>. Purpose descriptions distinguish reviewed explanations from metadata-derived entries.</p></details>
<nav><input id="query" aria-label="Search files" placeholder="Search filename, function, role or consumer"><select id="area" aria-label="Subsystem"><option value="">All subsystems</option></select><select id="status" aria-label="Retention status"><option value="">All statuses</option></select><label><input type="checkbox" id="dependencies"> Show generated/vendor packages</label></nav>
<div id="count" aria-live="polite"></div><table><thead><tr><th>File / role</th><th>What it does</th><th>Why it is here</th></tr></thead><tbody id="rows"></tbody></table><p><button id="prev">Previous</button> <button id="next">Next</button></p>
<script id="data" type="application/json">PAYLOAD</script><script>
const report=JSON.parse(document.getElementById('data').textContent),all=report.files;
const q=document.getElementById('query'),a=document.getElementById('area'),s=document.getElementById('status'),d=document.getElementById('dependencies'),body=document.getElementById('rows');let page=0;
for(const [el,key] of [[a,'area'],[s,'status']])for(const val of [...new Set(all.map(r=>r[key]))].sort()){const o=document.createElement('option');o.value=o.textContent=val;el.appendChild(o)}
const hidden=new Set(['Generated Rocket','Generated SDM IP','Intel R-Tile IP','Third-party crypto','Simulator output']);
function render(){const term=q.value.toLowerCase();const filtered=all.filter(r=>(!a.value||r.area===a.value)&&(!s.value||r.status===s.value)&&(d.checked||a.value||s.value.startsWith('Removed:')||!hidden.has(r.area))&&(!term||[r.path,r.purpose,...r.symbols,...r.referenced_by].join(' ').toLowerCase().includes(term)));const max=Math.max(0,Math.ceil(filtered.length/100)-1);page=Math.min(page,max);body.replaceChildren();for(const r of filtered.slice(page*100,(page+1)*100)){const tr=document.createElement('tr');if(r.status.startsWith('Removed:'))tr.className='removed';const td=document.createElement('td');const link=document.createElement(r.status.startsWith('Removed:')?'span':'a');link.textContent=r.path;if(link.tagName==='A')link.href='../'+r.path.split('/').map(encodeURIComponent).join('/');td.appendChild(link);const label=document.createElement('small');label.textContent=r.area;td.appendChild(label);tr.appendChild(td);const purpose=document.createElement('td');purpose.textContent=r.purpose;const basis=document.createElement('small');basis.textContent=r.basis;purpose.appendChild(basis);tr.appendChild(purpose);const why=document.createElement('td');const badge=document.createElement('span');badge.className='badge';badge.textContent=r.status;why.appendChild(badge);if(r.profiles.length){const x=document.createElement('small');x.textContent='QSF: '+r.profiles.map(p=>p.split('/').pop()).join(', ');why.appendChild(x)}if(r.referenced_by.length){const details=document.createElement('details');const title=document.createElement('summary');title.textContent=r.referenced_by.length+' HDL consumers';details.appendChild(title);for(const p of r.referenced_by){const x=document.createElement('small');x.textContent=p;details.appendChild(x)}why.appendChild(details)}tr.appendChild(why);body.appendChild(tr)}document.getElementById('count').textContent=filtered.length+' matching files / '+all.length+' inventoried · page '+(page+1)+' of '+(max+1);document.getElementById('prev').disabled=page===0;document.getElementById('next').disabled=page===max;}
for(const el of [q,a,s,d])el.addEventListener('input',()=>{page=0;render()});document.getElementById('prev').onclick=()=>{page--;render()};document.getElementById('next').onclick=()=>{page++;render()};render();
</script></html>'''.replace('PAYLOAD', payload)
    (DOCS / 'source-map.html').write_text(page)
    print(json.dumps({'files':len(rows),'statuses':report['counts'], 'excluded_snapshot_files':dict(excluded)},indent=2))


if __name__ == '__main__':
    main()
