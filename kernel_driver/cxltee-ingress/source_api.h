/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_SOURCE_API_H
#define CXLTEE_SOURCE_API_H
#include <linux/dma-mapping.h>
#include <linux/pci.h>

/* Trusted TD kernel caller; no userspace/raw physical-address interface.
 * Caller retains the admitted GPU/channel and must establish a synchronous
 * GPU drain before release. On ambiguity retain the lease, never free/reuse.
 * Mapping is not FPGA publication, GPU authentication, or completion. */
struct cxltee_source_mapping {
    dma_addr_t cipher_dma, tag_dma;
};
int cxltee_source_acquire(const void *owner, struct pci_dev *gpu,
                         u64 cipher_dpa, u64 tag_dpa,
                         struct cxltee_source_mapping *mapping);
void cxltee_source_release_drained(const void *owner);
#endif
