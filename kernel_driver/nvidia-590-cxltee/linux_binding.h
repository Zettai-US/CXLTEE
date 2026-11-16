/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_NVIDIA_LINUX_BINDING_H
#define CXLTEE_NVIDIA_LINUX_BINDING_H
#include "nvtypes.h"
#include "nvstatus.h"
/* One physical PF1/one GPU in this deployment. Caller holds RM API/GPU locks. */
NV_STATUS cxlteeTdRegisterLinux(void *gpu_owner);
#endif
