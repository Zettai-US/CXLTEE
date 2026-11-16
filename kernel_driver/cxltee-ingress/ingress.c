// SPDX-License-Identifier: MIT
#include "ingress_api.h"
#include "bounds.h"
#include <linux/io.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/pci.h>
#ifdef CONFIG_X86_64
#include <asm/cpufeature.h>
#include <asm/special_insns.h>
#endif

static char target_bdf[16];
module_param_string(target_bdf, target_bdf, sizeof(target_bdf), 0444);
MODULE_PARM_DESC(target_bdf, "Exact approved TD ciphertext-ingress PCI BDF, never the 16-GiB output view");
static DEFINE_MUTEX(ingress_lock);
static struct {
    struct pci_dev *pdev;
    void __iomem *aperture;
    const void *owner;
    u64 reservation_floor;
} ingress;

int cxltee_ingress_acquire(const void *owner)
{
    int result=0;
    if (!owner) return -EINVAL;
    mutex_lock(&ingress_lock);
    if (!ingress.pdev) result=-ENODEV;
    else if (ingress.owner) result=-EBUSY;
    else if (!try_module_get(THIS_MODULE)) result=-ENODEV;
    else { ingress.owner=owner; ingress.reservation_floor=0; }
    mutex_unlock(&ingress_lock);
    return result;
}
EXPORT_SYMBOL(cxltee_ingress_acquire);

int cxltee_ingress_publish(const void *owner, u64 reservation, u64 dpa,
                           const u8 private_record[CTI_RECORD_BYTES])
{
    int result=0;
    unsigned offset;
    if (!owner || !reservation || !cti_range_valid(dpa) ||
        !cti_record_shape_valid(private_record)) return -EINVAL;
    mutex_lock(&ingress_lock);
    if (owner!=ingress.owner) result=-EPERM;
    else if (!ingress.pdev || !ingress.aperture) result=-ENODEV;
    else if (reservation<=ingress.reservation_floor) result=-EALREADY;
    else {
        ingress.reservation_floor=reservation; /* No retry after publication begins. */
#ifdef CONFIG_X86_64
        /* The collector accepts full 64-byte lines. Never fall back to
         * partial stores or a read/modify/write of an active ingress slot.
         * Source is caller-owned private ciphertext; this module stores no key.
         * No reads of CXL memory are issued, including to flush writes. */
        wmb();
        for (offset=0;offset<CTI_RECORD_BYTES;offset+=CTI_STORE_BYTES)
            movdir64b_io(ingress.aperture+(dpa-CTI_DPA_BASE)+offset, private_record+offset);
        asm volatile("sfence" ::: "memory");
#else
        result=-EOPNOTSUPP;
#endif
    }
    mutex_unlock(&ingress_lock);
    return result;
}
EXPORT_SYMBOL(cxltee_ingress_publish);

void cxltee_ingress_release(const void *owner)
{
    bool released=false;
    mutex_lock(&ingress_lock);
    if (owner && owner==ingress.owner) {
        ingress.owner=NULL; ingress.reservation_floor=0; released=true;
    }
    mutex_unlock(&ingress_lock);
    if (released) module_put(THIS_MODULE);
}
EXPORT_SYMBOL(cxltee_ingress_release);

static int ingress_probe(struct pci_dev *pdev, const struct pci_device_id *id)
{
    int status;
    (void)id;
    if (!target_bdf[0] || strcmp(pci_name(pdev),target_bdf)) return -ENODEV;
#ifdef CONFIG_X86_64
    if (!boot_cpu_has(X86_FEATURE_TDX_GUEST) || !boot_cpu_has(X86_FEATURE_MOVDIR64B))
        return -EOPNOTSUPP;
#else
    return -EOPNOTSUPP;
#endif
    if (!(pci_resource_flags(pdev,2)&IORESOURCE_MEM) ||
        pci_resource_len(pdev,2)!=CTI_APERTURE_BYTES ||
        (pci_resource_start(pdev,2)&(CTI_APERTURE_BYTES-1))) return -EINVAL;
    mutex_lock(&ingress_lock);
    if (ingress.pdev || ingress.owner) { status=-EBUSY; goto out; }
    status=pci_enable_device_mem(pdev);
    if (status) goto out;
    status=pci_request_region(pdev,2,"cxltee_ingress");
    if (status) goto disable;
    ingress.aperture=pci_iomap_wc(pdev,2,CTI_APERTURE_BYTES);
    if (!ingress.aperture) { status=-ENOMEM; goto region; }
    ingress.pdev=pdev;
    mutex_unlock(&ingress_lock);
    return 0;
region:
    pci_release_region(pdev,2);
disable:
    pci_disable_device(pdev);
out:
    mutex_unlock(&ingress_lock);
    return status;
}
static void ingress_remove(struct pci_dev *pdev)
{
    mutex_lock(&ingress_lock);
    if (ingress.pdev==pdev) {
        pci_iounmap(pdev,ingress.aperture);ingress.aperture=NULL;ingress.pdev=NULL;
        pci_release_region(pdev,2);pci_disable_device(pdev);
        /* An outstanding owner retains its module reference until its own
         * teardown. A disappeared endpoint is never successful publication. */
    }
    mutex_unlock(&ingress_lock);
}
static const struct pci_device_id ids[]={{PCI_DEVICE(0x1af4,0x1110)},{0}};
MODULE_DEVICE_TABLE(pci,ids);
static struct pci_driver ingress_driver={
    .name="cxltee_ingress",.id_table=ids,.probe=ingress_probe,.remove=ingress_remove,
    .driver={.suppress_bind_attrs=true},
};
module_pci_driver(ingress_driver);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Explicitly bound TD ciphertext-ingress aperture, no userspace MMIO API");
