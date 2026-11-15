#!/usr/bin/env python3
"""Read-only source provenance preflight; never claims GPU authentication.

Only reads sysfs/proc metadata and stat()s a DAX character device. Does not open
DAX payload, map MMIO, touch PCI config, launch a VM, or change a device state.
Host-observed topology is evidence under a trusted deployment, not attestation.
"""
import argparse
import json
from pathlib import Path
import re
import stat
import os

BDF = re.compile(r'[0-9a-f]{4}:[0-9a-f]{2}:[0-9a-f]{2}\.[0-7]\Z')
DAX = re.compile(r'dax[0-9]+\.[0-9]+\Z')
REGION = re.compile(r'region[0-9]+\Z')
DECODER = re.compile(r'decoder[0-9]+\.[0-9]+\Z')

def read(path):
    return path.read_text().strip()

def integer(path):
    return int(read(path), 0)

def inspect_topology(sysroot, dax, bdf):
    if not DAX.fullmatch(dax) or not BDF.fullmatch(bdf):
        raise ValueError('noncanonical DAX name or PCI BDF')
    node = (sysroot/'bus/dax/devices'/dax).resolve(strict=True)
    regions = [p for p in node.parents if REGION.fullmatch(p.name)]
    if len(regions) != 1:
        raise ValueError('DAX does not resolve through exactly one CXL region')
    region = regions[0]
    if (sysroot/'bus/cxl/devices'/region.name).resolve(strict=True) != region:
        raise ValueError('DAX parent is not the registered CXL region')
    if integer(region/'commit') != 1 or read(region/'mode') != 'ram':
        raise ValueError('region is not committed CXL RAM')
    if integer(region/'interleave_ways') != 1:
        raise ValueError('multi-target regions are outside this single-card test')
    targets = sorted(p for p in region.glob('target*') if p.name[6:].isdigit())
    if [p.name for p in targets] != ['target0']:
        raise ValueError('region does not have exactly one target')
    target = read(targets[0])
    if not DECODER.fullmatch(target):
        raise ValueError('missing endpoint decoder target')
    decoder = (sysroot/'bus/cxl/devices'/target).resolve(strict=True)
    memdev = (decoder.parent/'uport').resolve(strict=True)
    pci = (sysroot/'bus/pci/devices'/bdf).resolve(strict=True)
    if memdev.parent != pci or not re.fullmatch(r'mem[0-9]+', memdev.name):
        raise ValueError('decoder does not terminate at the requested FPGA PCI function')
    if (sysroot/'bus/cxl/devices'/memdev.name).resolve(strict=True) != memdev:
        raise ValueError('unregistered endpoint memdev')
    if (integer(pci/'vendor'), integer(pci/'device')) != (0x8086, 0x0ddb):
        raise ValueError('unexpected FPGA PCI ID for this qualified test profile')
    size, base = integer(node/'size'), integer(node/'resource')
    if size != integer(region/'size') or base != integer(region/'resource') or size <= 0:
        raise ValueError('DAX extent differs from the complete single-card region')
    if integer(decoder/'dpa_size') != size:
        raise ValueError('endpoint DPA extent differs from region size')
    major,minor = map(int, read(node/'dev').split(':'))
    return {'dax': dax, 'region': region.name, 'decoder': target,
            'memdev': memdev.name, 'pci_bdf': bdf, 'pci_id': '8086:0ddb',
            'hpa_base': base, 'size_bytes': size, 'dpa_base': integer(decoder/'dpa_resource'),
            'alignment': integer(node/'align'), 'device_major': major, 'device_minor': minor}

def backing_objects(argv):
    """Extract only memory-backend objects; never output unrelated QEMU args."""
    objects = []
    for i, arg in enumerate(argv[:-1]):
        if arg != '-object':
            continue
        value = argv[i+1]
        if value.startswith('{'):
            obj = json.loads(value)
            kind = obj.get('qom-type', '')
        else:
            fields = value.split(',')
            kind = fields[0]
            obj = dict(item.split('=', 1) for item in fields[1:] if '=' in item)
        if kind.startswith('memory-backend-'):
            objects.append({'kind': kind, **{k:obj[k] for k in ['id','mem-path','size','share','offset','readonly'] if k in obj}})
    return objects

def byte_size(value):
    """Exact integer bytes or QEMU's integral binary size suffixes."""
    if type(value) is int:
        return value if value > 0 else None
    if not isinstance(value, str):
        return None
    match = re.fullmatch(r'([0-9]+)([kKMGT]?)', value)
    if not match:
        return None
    number, suffix = match.groups()
    size = int(number) * (1 << (10 * ('KMGT'.index(suffix.upper()) + 1)) if suffix else 1)
    return size if size > 0 else None

def physical_backing(obj, topology, st, *, allow_readonly=False):
    return (obj['kind']=='memory-backend-file' and
            stat.S_ISCHR(st.st_mode) and
            (os.major(st.st_rdev),os.minor(st.st_rdev)) ==
            (topology['device_major'],topology['device_minor']) and
            obj.get('share') in ('on', True) and
            obj.get('readonly','off') in (('off',False,'on',True) if allow_readonly else ('off',False)) and
            byte_size(obj.get('size')) == topology['size_bytes'] and
            obj.get('offset',0) in (0,'0'))

def matching_mappings(rows, topology, st, *, readonly):
    """Match complete shared VMAs, never merely a pathname in /proc/maps.

    Device/inode are the backing filesystem identity, distinct from st_rdev.
    Requiring the whole source in one VMA is deliberately conservative: split
    mappings need a separate coverage/lifetime proof and do not qualify here.
    """
    matches = []
    for row in rows:
        fields = row.split(None,5)
        if len(fields) != 6 or fields[1] != ('r--s' if readonly else 'rw-s'):
            continue
        try:
            start,end = (int(x,16) for x in fields[0].split('-'))
            major,minor = (int(x,16) for x in fields[3].split(':'))
            if (end-start != topology['size_bytes'] or int(fields[2],16) != 0 or
                (major,minor) != (os.major(st.st_dev),os.minor(st.st_dev)) or
                int(fields[4]) != st.st_ino):
                continue
        except ValueError:
            continue
        matches.append({'host_virtual_base':start, 'size_bytes':end-start,
                        'file_offset':0, 'permissions':fields[1]})
    return matches

def inspect_vm(procroot, pid, topology):
    proc = procroot/str(pid)
    before = read(proc/'stat').rsplit(')',1)[1].split()[19]
    argv = (proc/'cmdline').read_bytes().decode().strip('\0').split('\0')
    if not argv or not Path(argv[0]).name.startswith('qemu-system-'):
        raise ValueError('selected process is not a QEMU system VM')
    objects = backing_objects(argv)
    mappings = read(proc/'maps').splitlines()
    matches, readonly_matches = [], []
    for obj in objects:
        path = obj.get('mem-path')
        if not isinstance(path,str) or not path.startswith('/'):
            continue
        try:
            st=Path(path).stat()
        except OSError:
            continue
        if not physical_backing(obj,topology,st,allow_readonly=True):
            continue
        readonly = obj.get('readonly','off') in ('on',True)
        vmas = matching_mappings(mappings,topology,st,readonly=readonly)
        if len(vmas) == 1:
            (readonly_matches if readonly else matches).append({**obj,'mapping':vmas[0]})
    after = read(proc/'stat').rsplit(')',1)[1].split()[19]
    if before != after:
        raise ValueError('VM process changed during observation')
    return {'pid':pid, 'memory_backends':objects, 'matching_live_dax_backends':matches,
            'matching_readonly_dax_backends':readonly_matches,
            'qemu_mapping_observed':len(matches)==1,
            'qemu_readonly_mapping_observed':len(readonly_matches)==1,
            'guest_dma_mapping_proven':False, 'gpu_source_address_proven':False}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--dax',required=True);p.add_argument('--pci',required=True)
    p.add_argument('--vm-pid',type=int)
    a=p.parse_args()
    report={'schema_version':1,'status':'SOURCE_PREFLIGHT_INCOMPLETE',
            'gpu_authentication_proven':False,'fpga_producer_proven':False,
            'hardware_operations':[], 'trust':'operator-observed host metadata, not remote attestation'}
    try:
        report['topology']=inspect_topology(Path('/sys'),a.dax,a.pci)
        report['status']='HOST_FPGA_DAX_TOPOLOGY_OBSERVED_ONLY'
        if a.vm_pid:
            report['vm']=inspect_vm(Path('/proc'),a.vm_pid,report['topology'])
            if report['vm']['qemu_mapping_observed']:
                report['status']='HOST_AND_QEMU_SOURCE_OBSERVED_ONLY'
            elif report['vm']['qemu_readonly_mapping_observed']:
                report['status']='HOST_AND_QEMU_READONLY_SOURCE_OBSERVED_ONLY'
    except (OSError,ValueError,IndexError,KeyError) as error:
        report['error']=str(error)
    print(json.dumps(report,indent=2))
    # A source preflight never promotes topology or host claims into a data-plane pass.
    return 0 if 'topology' in report and 'error' not in report else 1

if __name__=='__main__':
    raise SystemExit(main())
