# Explicitly shared FPGA source window for the laboratory TD

This is a downstream QEMU experiment, pinned to `v10.1.0-rc4`, commit
`88f72048d2f5835a1b9eaba690c7861393aef283`. It does not modify FPGA RTL,
the NVIDIA driver, or the host's installed QEMU.

## Observed problem

On 15 November 2026, the GPU TD booted with a read-only 16 GiB
`/dev/dax6.0` backend exposed through `ivshmem-plain`. The complete physical
source mapping and guest BAR existed, but the IOMMU trace contained no map
for that source. QEMU's management metadata showed that this backend also
had a private `guest_memfd` and a RAM discard manager.

QEMU's [backend initialization](https://github.com/qemu/qemu/blob/88f72048d2f5835a1b9eaba690c7861393aef283/backends/hostmem.c)
inherits the machine's `guest_memfd` requirement for every memory backend.
The [RAM attribute manager](https://github.com/qemu/qemu/blob/88f72048d2f5835a1b9eaba690c7861393aef283/system/ram-block-attributes.c)
tracks private/shared conversion; the source had not been made available to
VFIO through that path. `share=on` specifies a shared host mapping and does
not, by itself, remove this private guest backing.

The intended contents of this external source are FPGA-produced ciphertext,
so its mapping is shared and read-only from the start. Private TD working RAM
remains separate.

The first combined GPU boot then reached a second failure: QEMU selected
`IOMMU_IOAS_MAP_FILE` for the DAX character-device descriptor. That interface
expects a memfd. With a hardware page table present, the DAX map returned
`EINVAL` and QEMU exited during boot. A separate 2 MiB preflight reproduced
that error and successfully mapped the same read-only DAX VMA with
`IOMMU_IOAS_MAP`. No device was attached to that preflight page table and no
DMA or payload access was requested.

## Changes

`0001-readonly-shared-device-source.patch` adds an opt-in file-backend property:

```text
x-cxltee-shared-source=on
```

It requires `share=on,readonly=on`, rejects preallocation, discard-on-exit
and persistent-memory mode, and omits the private `guest_memfd` only for the
selected backend. The property cannot change after allocation. Selecting
this backend as system RAM is explicitly rejected, including through NUMA's
`machine_consume_memdev` path. Ordinary backends retain their defaults.

The selected source also uses its retained VMA for VFIO mapping instead of
the memfd mapping interface. VFIO rechecks read-only/shared state and absence
of private backing before taking this path. This is selected before mapping;
an error is still reported and cannot silently substitute another source.

The patch touches five QEMU files:

| File | Purpose |
|---|---|
| `backends/hostmem-file.c` | Validate the opt-in and create the read-only shared source |
| `include/system/hostmem.h` | Retain the source designation |
| `hw/core/machine.c` | Reject this source as system RAM |
| `hw/vfio/container-base.c` | Map this read-only source through its retained VMA |
| `qapi/qom.json` | Accept the option in the typed object interface |

## Build and checks

```sh
sh tools/qemu-shared-source/build.sh /absolute/new/build-directory
```

The script uses a new directory and does not install the binary. Its seven
configuration checks use TCG and temporary ordinary files. They exercise
valid/default behavior, immutability, four invalid configurations, and
rejection as system RAM. They do not access FPGA/GPU hardware.

A separate Secure Boot TD subsequently booted with the patched binary.
Management metadata confirmed that its FPGA source had `guest_memfd=-1`
and no attribute/discard manager, while its 4 GiB `mem0` retained private
guest backing and the conversion manager. This is a mapping prerequisite;
GPU DMA and FPGA-produced-record authentication require separate live checks.

The subsequent combined TD/GPU retry observed a successful read-only mapping
of the complete physical 16 GiB source in the GPU's IOMMU domain. Fresh GPU
attestation and three ordinary copy/compute controls also passed. See the
[live evidence](../../docs/evidence/tdx-shared-source-20261115/README.md).
These controls did not submit source DMA or FPGA-produced records to the GPU.

Use this option only with the qualified, retained physical source mapping.
An ordinary file can exercise the configuration tests but cannot serve as
evidence of physical FPGA backing. Keep GPU attestation, laboratory TD
authorization, FPGA identity, native key/IV ownership, and drain checks.

## Bounded ciphertext ingress candidate

`0002-bounded-ciphertext-ingress.patch` adds a separate opt-in aperture for
publishing sealed K1 records from the TD. It leaves the source's read-only
contract in place. The new object requires exactly `size=2M,offset=2M,align=2M`,
`share=on,readonly=off,rom=off`, with preallocation, discard and pmem disabled:

```text
x-cxltee-ciphertext-ingress=on
```

The two designations are mutually exclusive and immutable after allocation.
Neither can supply system RAM. VFIO maps the retained external VMA with its
configured permissions; ordinary TD working RAM keeps its private backing.
The TD writer must encrypt in private memory before publishing ciphertext.
This property provides no authentication or FPGA admission. The actual DAX
identity, physical bounds, record reservation and visibility fence still need
independent verification. The aperture is a transfer workspace, not a claim
that a complete Qwen KV cache fits or has a persistent storage protocol.

`check_ingress.py` tests the new binary with TCG and ordinary temporary files:
valid bounds, immutability, invalid size/offset/alignment and sharing modes,
and rejection as system RAM. A successful configuration test does not prove
TD confidentiality, physical CXL writes, GPU DMA or authenticated consumption.
