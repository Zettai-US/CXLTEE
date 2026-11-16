// SPDX-License-Identifier: MIT
/* GPU-source DMA mappings requested with DMA_TO_DEVICE. The approved QEMU
 * view separately supplies read-only host/IOMMU mapping enforcement. */
#include "source_api.h"
#include "source_bounds.h"
#include <linux/module.h>
#include <linux/mutex.h>
#ifdef CONFIG_X86_64
#include <asm/cpufeature.h>
#endif

static char target_bdf[16];
module_param_string(target_bdf,target_bdf,sizeof(target_bdf),0444);
MODULE_PARM_DESC(target_bdf,"Exact approved 16-GiB read-only CXL source-view BDF");
static DEFINE_MUTEX(source_lock);
static struct {
    struct pci_dev *view, *gpu;
    const void *owner;
    dma_addr_t cipher_dma, tag_dma;
} source;

int cxltee_source_acquire(const void *owner, struct pci_dev *gpu,
                         u64 cipher, u64 tag, struct cxltee_source_mapping *out)
{
    resource_size_t base;
    dma_addr_t cipher_dma,tag_dma;
    int status=0;
    if (!owner || !gpu || !out || gpu->vendor!=PCI_VENDOR_ID_NVIDIA ||
        !cts_pages_valid(cipher,tag)) return -EINVAL;
    memset(out,0,sizeof(*out));
    mutex_lock(&source_lock);
    if (!source.view) { status=-ENODEV; goto done; }
    if (source.owner) { status=-EBUSY; goto done; }
    if (!try_module_get(THIS_MODULE)) { status=-ENODEV; goto done; }
    base=pci_resource_start(source.view,2);
    /* These are PCI MMIO pages, never private TD RAM or page_to_phys output.
     * Use the real GPU DMA API; no assumption that GPA equals GPU DMA address.
     * No CPU mapping, readback, cache flush or payload copy occurs here. */
    cipher_dma=dma_map_resource(&gpu->dev,base+cipher,CTS_PAGE_BYTES,DMA_TO_DEVICE,0);
    if (dma_mapping_error(&gpu->dev,cipher_dma)) { status=-EIO; goto module; }
    tag_dma=dma_map_resource(&gpu->dev,base+tag,CTS_PAGE_BYTES,DMA_TO_DEVICE,0);
    if (dma_mapping_error(&gpu->dev,tag_dma)) {
        dma_unmap_resource(&gpu->dev,cipher_dma,CTS_PAGE_BYTES,DMA_TO_DEVICE,0);
        status=-EIO; goto module;
    }
    source.gpu=pci_dev_get(gpu);source.owner=owner;
    source.cipher_dma=cipher_dma;source.tag_dma=tag_dma;
    out->cipher_dma=cipher_dma;out->tag_dma=tag_dma;
    goto done;
module:
    module_put(THIS_MODULE);
done:
    mutex_unlock(&source_lock);
    return status;
}
EXPORT_SYMBOL(cxltee_source_acquire);

void cxltee_source_release_drained(const void *owner)
{
    bool released=false;
    mutex_lock(&source_lock);
    if (owner && owner==source.owner) {
        dma_unmap_resource(&source.gpu->dev,source.cipher_dma,CTS_PAGE_BYTES,DMA_TO_DEVICE,0);
        dma_unmap_resource(&source.gpu->dev,source.tag_dma,CTS_PAGE_BYTES,DMA_TO_DEVICE,0);
        pci_dev_put(source.gpu);source.gpu=NULL;source.owner=NULL;
        source.cipher_dma=0;source.tag_dma=0;released=true;
    }
    mutex_unlock(&source_lock);
    if (released) module_put(THIS_MODULE);
}
EXPORT_SYMBOL(cxltee_source_release_drained);

static int source_probe(struct pci_dev *pdev,const struct pci_device_id *id)
{
    int status;
    resource_size_t base=pci_resource_start(pdev,2);
    (void)id;
    if (!target_bdf[0] || strcmp(target_bdf,pci_name(pdev))) return -ENODEV;
#ifdef CONFIG_X86_64
    if (!boot_cpu_has(X86_FEATURE_TDX_GUEST)) return -EOPNOTSUPP;
#else
    return -EOPNOTSUPP;
#endif
    if (!(pci_resource_flags(pdev,2)&IORESOURCE_MEM) ||
        pci_resource_len(pdev,2)!=CTS_CAPACITY ||
        (base&(CTS_CAPACITY-1)) || base>U64_MAX-CTS_CAPACITY) return -EINVAL;
    mutex_lock(&source_lock);
    if (source.view || source.owner) { status=-EBUSY; goto done; }
    status=pci_enable_device_mem(pdev);
    if (status) goto done;
    status=pci_request_region(pdev,2,"cxltee_source");
    if (status) { pci_disable_device(pdev); goto done; }
    source.view=pdev;
done:
    mutex_unlock(&source_lock);return status;
}
static void source_remove(struct pci_dev *pdev)
{
    mutex_lock(&source_lock);
    if (source.view==pdev) {
        source.view=NULL;
        pci_release_region(pdev,2);pci_disable_device(pdev);
        /* VM topology is fixed with hotplug disabled. If it nevertheless
         * disappears, existing GPU mappings are not treated as drained. The
         * owner retains the GPU/module reference until separate teardown. */
    }
    mutex_unlock(&source_lock);
}
static const struct pci_device_id source_ids[]={{PCI_DEVICE(0x1af4,0x1110)},{0}};
MODULE_DEVICE_TABLE(pci,source_ids);
static struct pci_driver source_driver={
    .name="cxltee_source",.id_table=source_ids,.probe=source_probe,.remove=source_remove,
    .driver={.suppress_bind_attrs=true},
};
module_pci_driver(source_driver);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Explicit CXL source view for GPU DMA reads; no CPU data API");
