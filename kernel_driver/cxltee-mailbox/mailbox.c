// SPDX-License-Identifier: MIT
#include "mailbox_api.h"
#include "authority_linux.h"
#include "transport.h"
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/ktime.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/pci.h>
#include <linux/sched/signal.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

static char target_bdf[16];
module_param_string(target_bdf, target_bdf, sizeof(target_bdf), 0444);
MODULE_PARM_DESC(target_bdf, "Required exact guest BDF of passed-through FPGA PF1; never PF0");
static unsigned int timeout_ms = 5000;
module_param(timeout_ms, uint, 0444);
MODULE_PARM_DESC(timeout_ms, "Whole logical message deadline, 1..30000 ms; default 5000");

/* The R-Tile Type2 ip2csr_avmm interface is PF1 BAR2. BAR0 is the separate
 * PIO interface; PF1_BAR01_SIZE does not describe this CSR aperture.
 * Map only the attestation page, never key/control pages or CXL HDM. */
#define CTMB_PCI_BAR 2
static DEFINE_MUTEX(mailbox_lock);
static struct {
    struct pci_dev *pdev;
    void __iomem *page;
    const void *owner;
    struct ctmb_transport transport;
} device;

static int read64(void *ctx, ctmb_u32 offset, ctmb_u64 *value) {
    (void)ctx;
    if (!device.page || offset >= CTMB_PAGE_SIZE || (offset & 7))
        return -ENODEV;
    if (offset >= CTMB_FRAME && offset != CTMB_RESP_LEN && offset != CTMB_RESP_PENDING &&
        offset != CTMB_RESP_OFFSET && offset != CTMB_RESP_TOTAL && offset != CTMB_RESP_FLAGS &&
        offset != CTMB_STATUS)
        return -EINVAL;
    *value = readq(device.page + offset);
    return 0;
}
static int write64(void *ctx, ctmb_u32 offset, ctmb_u64 value) {
    u64 status;
    (void)ctx;
    if (!device.page || offset >= CTMB_PAGE_SIZE || (offset & 7))
        return -ENODEV;
    if (offset >= CTMB_FRAME && offset != CTMB_REQ_LEN && offset != CTMB_REQ_SUBMIT &&
        offset != CTMB_REQ_OFFSET && offset != CTMB_REQ_TOTAL && offset != CTMB_REQ_FLAGS &&
        offset != CTMB_RESP_CONSUME)
        return -EINVAL;
    writeq(value, device.page + offset);
    /* Flush posted PCI writes through the same device, then reject a failed
     * link or mailbox error. This is not a cryptographic acceptance receipt. */
    status = readq(device.page + CTMB_STATUS);
    return status & ~3ULL ? -EIO : 0;
}
static ctmb_u64 now_ns(void *ctx) {
    (void)ctx;
    return ktime_get_ns();
}
static void relax(void *ctx) {
    (void)ctx;
    usleep_range(10, 30);
}
static int cancelled(void *ctx) {
    (void)ctx;
    return signal_pending(current);
}
static int linux_error(int result) {
    switch (result) {
    case CTMB_OK:
        return 0;
    case CTMB_ARGUMENT:
        return -EINVAL;
    case CTMB_TIMEOUT:
        return -ETIMEDOUT;
    case CTMB_CANCELLED:
        return -EINTR;
    case CTMB_PROTOCOL:
        return -EPROTO;
    case CTMB_CAPACITY:
        return -EMSGSIZE;
    default:
        return -EIO;
    }
}
int cxltee_mailbox_acquire(const void *owner) {
    int status = 0;
    if (!owner)
        return -EINVAL;
    mutex_lock(&mailbox_lock);
    if (!device.pdev)
        status = -ENODEV;
    else if (device.owner)
        status = -EBUSY;
    else if (device.transport.poisoned)
        status = -EIO;
    else if (!try_module_get(THIS_MODULE))
        status = -ENODEV;
    else {
        status = cta_linux_acquire(owner);
        if (status) module_put(THIS_MODULE);
        else device.owner = owner;
    }
    mutex_unlock(&mailbox_lock);
    return status;
}
/* Linux symbol_get() accepts GPL-only exports; the open GPU adapter uses
 * dynamic lookup so that absence of this transport fails closed. */
EXPORT_SYMBOL_GPL(cxltee_mailbox_acquire);
void cxltee_mailbox_release(const void *owner) {
    bool released = false;
    mutex_lock(&mailbox_lock);
    if (owner && device.owner == owner) {
        cta_linux_release(owner);
        device.owner = NULL;
        released = true;
    }
    mutex_unlock(&mailbox_lock);
    if (released)
        module_put(THIS_MODULE);
}
EXPORT_SYMBOL_GPL(cxltee_mailbox_release);
int cxltee_mailbox_send(const void *owner, const u8 *data, size_t length) {
    int status;
    mutex_lock(&mailbox_lock);
    if (!owner || device.owner != owner)
        status = -EPERM;
    else if (!device.pdev)
        status = -ENODEV;
    else
        status = linux_error(ctmb_send(&device.transport, data, length));
    mutex_unlock(&mailbox_lock);
    return status;
}
EXPORT_SYMBOL_GPL(cxltee_mailbox_send);
int cxltee_mailbox_receive(const void *owner, u8 *data, size_t *length) {
    int status;
    mutex_lock(&mailbox_lock);
    if (!owner || device.owner != owner)
        status = -EPERM;
    else if (!device.pdev)
        status = -ENODEV;
    else
        status = linux_error(ctmb_receive(&device.transport, data, length));
    mutex_unlock(&mailbox_lock);
    return status;
}
EXPORT_SYMBOL_GPL(cxltee_mailbox_receive);

static int mailbox_open(struct inode *inode, struct file *file) {
    (void)inode;
    if (file->f_flags & O_NONBLOCK)
        return -EOPNOTSUPP;
    return cxltee_mailbox_acquire(file);
}
static int mailbox_release(struct inode *inode, struct file *file) {
    (void)inode;
    cxltee_mailbox_release(file);
    return 0;
}
static ssize_t mailbox_read(struct file *file, char __user *out, size_t capacity,
                            loff_t *position) {
    u8 *buffer;
    size_t length = capacity;
    int status;
    (void)position;
    if (!capacity || capacity > CTMB_MAX_MESSAGE)
        return -EINVAL;
    buffer = kzalloc(capacity, GFP_KERNEL);
    if (!buffer)
        return -ENOMEM;
    status = cxltee_mailbox_receive(file, buffer, &length);
    if (!status && copy_to_user(out, buffer, length)) {
        status = -EFAULT;
        mutex_lock(&mailbox_lock);
        device.transport.poisoned = 1;
        mutex_unlock(&mailbox_lock);
    }
    kfree_sensitive(buffer);
    return status ? status : (ssize_t)length;
}
static ssize_t mailbox_write(struct file *file, const char __user *in, size_t length,
                             loff_t *position) {
    u8 *buffer;
    int status;
    (void)position;
    if (!length || length > CTMB_MAX_MESSAGE)
        return -EINVAL;
    buffer = memdup_user(in, length);
    if (IS_ERR(buffer))
        return PTR_ERR(buffer);
    status = cxltee_mailbox_send(file, buffer, length);
    kfree_sensitive(buffer);
    return status ? status : (ssize_t)length;
}
static const struct file_operations mailbox_fops = {
    .owner = THIS_MODULE,
    .open = mailbox_open,
    .release = mailbox_release,
    .read = mailbox_read,
    .write = mailbox_write,
    .llseek = no_llseek,
};
static struct miscdevice mailbox_misc = {
    .minor = MISC_DYNAMIC_MINOR,
    .name = "cxltee_mailbox",
    .fops = &mailbox_fops,
    .mode = 0600,
};
static int mailbox_probe(struct pci_dev *pdev, const struct pci_device_id *id) {
    int status;
    (void)id;
    if (strcmp(pci_name(pdev), target_bdf))
        return -ENODEV;
    if ((pdev->class >> 8) != 0x1200)
        return -ENODEV; /* PF1 accelerator, never PF0 memory. */
    if (!(pci_resource_flags(pdev, CTMB_PCI_BAR) & IORESOURCE_MEM) ||
        pci_resource_len(pdev, CTMB_PCI_BAR) != 2 * 1024 * 1024)
        return -EINVAL;
    mutex_lock(&mailbox_lock);
    if (device.pdev || device.owner) {
        status = -EBUSY;
        goto unlock;
    }
    status = pci_enable_device_mem(pdev);
    if (status)
        goto unlock;
    status = pci_request_region(pdev, CTMB_PCI_BAR, "cxltee_mailbox");
    if (status)
        goto disable;
    device.page = pci_iomap_range(pdev, CTMB_PCI_BAR, CTMB_BAR_OFFSET, CTMB_PAGE_SIZE);
    if (!device.page) {
        status = -ENOMEM;
        goto region;
    }
    device.transport = (struct ctmb_transport){.read64 = read64,
                                               .write64 = write64,
                                               .now_ns = now_ns,
                                               .relax = relax,
                                               .cancelled = cancelled,
                                               .timeout_ns = (u64)timeout_ms * 1000000};
    status = cta_linux_online();
    if (status)
        goto unmap;
    status = misc_register(&mailbox_misc);
    if (status) {
        cta_linux_offline();
        goto unmap;
    }
    device.pdev = pdev;
    dev_info(&pdev->dev, "exclusive CXLTEE mailbox: BAR2 + 0x2000, 4096 bytes\n");
    goto unlock;
unmap:
    pci_iounmap(pdev, device.page);
    device.page = NULL;
region:
    pci_release_region(pdev, CTMB_PCI_BAR);
disable:
    pci_disable_device(pdev);
unlock:
    mutex_unlock(&mailbox_lock);
    return status;
}
static void mailbox_remove(struct pci_dev *pdev) {
    misc_deregister(&mailbox_misc);
    cta_linux_offline();
    mutex_lock(&mailbox_lock);
    device.transport.poisoned = 1;
    device.pdev = NULL;
    pci_iounmap(pdev, device.page);
    device.page = NULL;
    pci_release_region(pdev, CTMB_PCI_BAR);
    pci_disable_device(pdev);
    mutex_unlock(&mailbox_lock);
}
static const struct pci_device_id mailbox_ids[] = {{PCI_DEVICE(0x8086, 0x0ddb)}, {}};
MODULE_DEVICE_TABLE(pci, mailbox_ids);
static struct pci_driver mailbox_driver = {.name = "cxltee_mailbox",
                                           .id_table = mailbox_ids,
                                           .probe = mailbox_probe,
                                           .remove = mailbox_remove};
static int __init mailbox_init(void) {
    if (!target_bdf[0] || !timeout_ms || timeout_ms > CTMB_MAX_TIMEOUT_MS)
        return -EINVAL;
    return pci_register_driver(&mailbox_driver);
}
static void __exit mailbox_exit(void) { pci_unregister_driver(&mailbox_driver); }
module_init(mailbox_init);
module_exit(mailbox_exit);
MODULE_LICENSE("Dual MIT/GPL");
MODULE_DESCRIPTION("Bounded exclusive ciphertext mailbox for the CXLTEE TD");
