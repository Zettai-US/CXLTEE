// SPDX-License-Identifier: MIT
/* Build in kernel-open/nvidia, not the OS-independent RM core. */
#include "os_mailbox.h"
#include "mailbox_api.h"
#include <linux/ktime.h>
#include <linux/module.h>
#include <linux/slab.h>

struct cxltee_os_io {
    int (*acquire)(const void *);
    void (*release)(const void *);
    int (*send)(const void *, const u8 *, size_t);
    int (*receive)(const void *, u8 *, size_t *);
    int (*authority)(const void *, u32, const u8 *, size_t, u8 *, size_t *, unsigned int);
    bool acquired;
};
void os_cxltee_release(void *context) {
    struct cxltee_os_io *io = context;
    if (!io) return;
    if (io->acquired) io->release(io);
    if (io->authority) symbol_put(cxltee_authority_exchange);
    if (io->receive) symbol_put(cxltee_mailbox_receive);
    if (io->send) symbol_put(cxltee_mailbox_send);
    if (io->release) symbol_put(cxltee_mailbox_release);
    if (io->acquire) symbol_put(cxltee_mailbox_acquire);
    kfree_sensitive(io);
}
NV_STATUS os_cxltee_acquire(void **context) {
    struct cxltee_os_io *io;
    if (!context || *context) return NV_ERR_INVALID_ARGUMENT;
    io = kzalloc(sizeof(*io), GFP_KERNEL);
    if (!io) return NV_ERR_NO_MEMORY;
    /* No module auto-load, fallback or retry. Symbols pin the exact mailbox
     * implementation until every RM/GSP callback has unwound. */
    io->acquire = symbol_get(cxltee_mailbox_acquire);
    io->release = symbol_get(cxltee_mailbox_release);
    io->send = symbol_get(cxltee_mailbox_send);
    io->receive = symbol_get(cxltee_mailbox_receive);
    io->authority = symbol_get(cxltee_authority_exchange);
    if (!io->acquire || !io->release || !io->send || !io->receive || !io->authority ||
        io->acquire(io)) {
        os_cxltee_release(io);
        return NV_ERR_NOT_READY;
    }
    io->acquired = true;
    *context = io;
    return NV_OK;
}
NV_STATUS os_cxltee_send(void *context, const NvU8 *p, NvU32 n) {
    struct cxltee_os_io *io = context;
    if (!io || !io->acquired || !p || !n || n > 8192) return NV_ERR_INVALID_ARGUMENT;
    return io->send(io, p, n) ? NV_ERR_INVALID_STATE : NV_OK;
}
NV_STATUS os_cxltee_receive(void *context, NvU8 *p, NvU32 *n) {
    struct cxltee_os_io *io = context;
    size_t length;
    int result;
    if (!io || !io->acquired || !p || !n || !*n || *n > 8192) return NV_ERR_INVALID_ARGUMENT;
    length = *n;
    *n = 0;
    result = io->receive(io, p, &length);
    if (result) return NV_ERR_INVALID_STATE;
    *n = length;
    return NV_OK;
}
NV_STATUS os_cxltee_authority(void *context, NvU32 kind, const NvU8 *request,
                              NvU32 request_length, NvU8 *reply, NvU32 *reply_length) {
    struct cxltee_os_io *io = context;
    size_t length;
    int result;
    if (!io || !io->acquired || !request || !reply || !reply_length) return NV_ERR_INVALID_ARGUMENT;
    length = *reply_length;
    *reply_length = 0;
    result = io->authority(io, kind, request, request_length, reply, &length, 10000);
    if (result) return NV_ERR_INVALID_STATE;
    *reply_length = length;
    return NV_OK;
}
NV_STATUS os_cxltee_monotonic_ns(NvU64 *out) {
    if (!out) return NV_ERR_INVALID_ARGUMENT;
    /* Explicitly operator-trusted LAB counter, never Intel/production time. */
    *out = ktime_get_boottime_ns();
    return NV_OK;
}
