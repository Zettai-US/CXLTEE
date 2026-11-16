/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_LINUX_MAILBOX_API_H
#define CXLTEE_LINUX_MAILBOX_API_H
#include <linux/types.h>
/* Trusted TD kernel callers only. The owner is a private, stable context
 * pointer. One owner spans all send/receive calls, including GPU callbacks.
 * No key, verdict, reset, BAR-offset or DMA mapping API is exported. */
int cxltee_mailbox_acquire(const void *owner);
void cxltee_mailbox_release(const void *owner);
int cxltee_mailbox_send(const void *owner, const u8 *data, size_t length);
int cxltee_mailbox_receive(const void *owner, u8 *data, size_t *length);
/* Same acquired owner; canonical public time/TD challenges only (authority.h).
 * Root userspace returns an untrusted signature, never keys or a verdict.
 * TD and FPGA verify it. Exactly one 1..10000 ms transaction, no retry. */
int cxltee_authority_exchange(const void *owner, u32 kind, const u8 *request,
                              size_t length, u8 *reply, size_t *reply_length,
                              unsigned int deadline_ms);
#endif
