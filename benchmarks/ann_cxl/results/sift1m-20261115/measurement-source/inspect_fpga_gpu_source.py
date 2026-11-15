#!/usr/bin/env python3
"""Read-only source provenance preflight; never claims GPU authentication.

Only reads sysfs/proc metadata and stat()s a DAX character device. Does not open
DAX payload, map MMIO, touch PCI config, launch a VM, or change a device state.
Host-observed topology is evidence under a trusted deployment, not attestation.
"""
import re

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
