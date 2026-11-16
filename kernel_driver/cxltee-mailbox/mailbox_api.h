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
#endif
