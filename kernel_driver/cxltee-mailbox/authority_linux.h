/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_AUTHORITY_LINUX_H
#define CXLTEE_AUTHORITY_LINUX_H
int cta_linux_online(void);
void cta_linux_offline(void);
int cta_linux_acquire(const void *owner);
void cta_linux_release(const void *owner);
#endif
