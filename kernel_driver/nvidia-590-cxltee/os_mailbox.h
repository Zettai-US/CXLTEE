/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_NVIDIA_OS_MAILBOX_H
#define CXLTEE_NVIDIA_OS_MAILBOX_H
#include "nvtypes.h"
#include "nvstatus.h"
NV_STATUS os_cxltee_acquire(void **);
void os_cxltee_release(void *);
NV_STATUS os_cxltee_send(void *, const NvU8 *, NvU32);
NV_STATUS os_cxltee_receive(void *, NvU8 *, NvU32 *);
NV_STATUS os_cxltee_authority(void *, NvU32, const NvU8 *, NvU32, NvU8 *, NvU32 *);
NV_STATUS os_cxltee_monotonic_ns(NvU64 *);
#endif
