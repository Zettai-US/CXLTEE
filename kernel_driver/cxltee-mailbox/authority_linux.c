// SPDX-License-Identifier: MIT
#include "authority.h"
#include "authority_linux.h"
#include "mailbox_api.h"
#include <linux/jiffies.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/poll.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/wait.h>

/* Lock order: mailbox_lock -> authority_lock, never the reverse. No MMIO,
 * GPU, user callback or wait runs while holding authority_lock. */
static DEFINE_MUTEX(authority_lock);
static DECLARE_WAIT_QUEUE_HEAD(authority_wait);
static struct cta_state state;
static bool online;
static const void *kernel_owner;
static struct file *operator_owner;

static void abort_locked(void) {
    cta_abort(&state);
    wake_up_all(&authority_wait);
}
int cta_linux_acquire(const void *owner) {
    int result = 0;
    mutex_lock(&authority_lock);
    if (!online) result = -ENODEV;
    else if (kernel_owner) result = -EBUSY;
    else if (state.phase != CTA_IDLE) result = -EIO;
    else kernel_owner = owner;
    mutex_unlock(&authority_lock);
    return result;
}
void cta_linux_release(const void *owner) {
    mutex_lock(&authority_lock);
    if (owner && kernel_owner == owner) {
        kernel_owner = NULL;
        if (state.phase != CTA_IDLE) abort_locked();
    }
    mutex_unlock(&authority_lock);
}
int cxltee_authority_exchange(const void *owner, u32 kind, const u8 *request,
                              size_t length, u8 *reply, size_t *reply_length,
                              unsigned int deadline_ms) {
    int result;
    long waited;
    size_t capacity;
    if (!owner || !request || !reply || !reply_length || !deadline_ms || deadline_ms > 10000)
        return -EINVAL;
    capacity = *reply_length;
    *reply_length = 0;
    if (capacity != (kind == CTA_TIME ? CTA_TIME_REPLY : CTA_TD_REPLY)) return -EINVAL;
    mutex_lock(&authority_lock);
    if (kernel_owner != owner) { result = -EPERM; goto unlock; }
    if (!online) { result = -ENODEV; goto unlock; }
    if (!operator_owner) { result = -ENOTCONN; goto abort; }
    if (cta_begin(&state, kind, request, length)) { result = -EPROTO; goto abort; }
    wake_up_all(&authority_wait);
    mutex_unlock(&authority_lock);
    waited = wait_event_interruptible_timeout(authority_wait,
        READ_ONCE(state.phase) == CTA_REPLIED || READ_ONCE(state.phase) == CTA_FAILED ||
        !READ_ONCE(online), msecs_to_jiffies(deadline_ms));
    mutex_lock(&authority_lock);
    /* A timeout/signal stays terminal even if a late reply raced the waiter. */
    if (waited <= 0) { result = waited ? -EINTR : -ETIMEDOUT; goto abort; }
    if (!online || kernel_owner != owner || state.phase != CTA_REPLIED) {
        result = -EIO; goto abort;
    }
    result = cta_take(&state, reply, &capacity) ? -EPROTO : 0;
    if (result) goto abort;
    *reply_length = capacity;
    goto unlock;
abort:
    abort_locked();
    memzero_explicit(reply, capacity);
unlock:
    mutex_unlock(&authority_lock);
    return result;
}
EXPORT_SYMBOL_GPL(cxltee_authority_exchange);

static int authority_open(struct inode *inode, struct file *file) {
    int result = 0;
    (void)inode;
    mutex_lock(&authority_lock);
    if (!online) result = -ENODEV;
    else if (operator_owner) result = -EBUSY;
    else if (state.phase == CTA_FAILED) result = -EIO;
    else operator_owner = file;
    mutex_unlock(&authority_lock);
    return result;
}
static int authority_release(struct inode *inode, struct file *file) {
    (void)inode;
    mutex_lock(&authority_lock);
    if (operator_owner == file) {
        operator_owner = NULL;
        if (kernel_owner) abort_locked();
    }
    mutex_unlock(&authority_lock);
    return 0;
}
static ssize_t authority_read(struct file *file, char __user *out, size_t capacity,
                               loff_t *position) {
    u8 buffer[CTA_MAX_REQUEST];
    size_t length = sizeof(buffer);
    int result;
    (void)position;
    /* One read = one complete packet, not a stream. */
    if (capacity < CTA_MAX_REQUEST) return -EMSGSIZE;
    if (!(file->f_flags & O_NONBLOCK)) {
        result = wait_event_interruptible(authority_wait,
            READ_ONCE(state.phase) == CTA_QUEUED || READ_ONCE(state.phase) == CTA_FAILED ||
            !READ_ONCE(online));
        if (result) return result;
    }
    mutex_lock(&authority_lock);
    if (!online || operator_owner != file || state.phase == CTA_FAILED) result = -EIO;
    else if (state.phase != CTA_QUEUED) result = -EAGAIN;
    else result = cta_read(&state, buffer, &length) ? -EPROTO : 0;
    mutex_unlock(&authority_lock);
    /* Faulting userspace must not hold the lock past the kernel deadline. */
    if (!result && copy_to_user(out, buffer, length)) {
        result = -EFAULT;
        mutex_lock(&authority_lock);
        abort_locked();
        mutex_unlock(&authority_lock);
    }
    return result ? result : (ssize_t)length;
}
static ssize_t authority_write(struct file *file, const char __user *in, size_t length,
                                loff_t *position) {
    u8 buffer[CTA_MAX_REPLY];
    int result = 0;
    (void)position;
    if (length < CTA_HEADER || length > sizeof(buffer)) result = -EMSGSIZE;
    else if (copy_from_user(buffer, in, length)) result = -EFAULT;
    mutex_lock(&authority_lock);
    if (!online || operator_owner != file || state.phase == CTA_FAILED) { result = -EIO; goto unlock; }
    if (!result) result = cta_reply(&state, buffer, length) ? -EPROTO : 0;
    if (result) abort_locked();
    else wake_up_all(&authority_wait);
unlock:
    mutex_unlock(&authority_lock);
    return result ? result : (ssize_t)length;
}
static __poll_t authority_poll(struct file *file, poll_table *wait) {
    __poll_t mask = 0;
    poll_wait(file, &authority_wait, wait);
    mutex_lock(&authority_lock);
    if (!online || operator_owner != file || state.phase == CTA_FAILED) mask = EPOLLERR | EPOLLHUP;
    else if (state.phase == CTA_QUEUED) mask = EPOLLIN | EPOLLRDNORM;
    else if (state.phase == CTA_DELIVERED) mask = EPOLLOUT | EPOLLWRNORM;
    mutex_unlock(&authority_lock);
    return mask;
}
static const struct file_operations authority_fops = {
    .owner = THIS_MODULE, .open = authority_open, .release = authority_release,
    .read = authority_read, .write = authority_write, .poll = authority_poll, .llseek = no_llseek,
};
static struct miscdevice authority_misc = {
    .minor = MISC_DYNAMIC_MINOR, .name = "cxltee_authority", .fops = &authority_fops, .mode = 0600,
};
int cta_linux_online(void) {
    int result;
    mutex_lock(&authority_lock);
    if (online || kernel_owner || operator_owner) { result = -EBUSY; goto unlock; }
    /* Device re-probe is the only reset. Preserve sequence across re-probes. */
    cta_abort(&state);
    state.phase = CTA_IDLE;
    result = misc_register(&authority_misc);
    if (!result) online = true;
unlock:
    mutex_unlock(&authority_lock);
    return result;
}
void cta_linux_offline(void) {
    mutex_lock(&authority_lock);
    online = false;
    abort_locked();
    mutex_unlock(&authority_lock);
    misc_deregister(&authority_misc);
}
