/* SPDX-License-Identifier: MIT */
#ifndef CXLTEE_NVIDIA_TD_ADAPTER_H
#define CXLTEE_NVIDIA_TD_ADAPTER_H
#include "gpu/conf_compute/cxltee_provider.h"
#include "td_lab_bootstrap.h"
#ifndef CXLTEE_OPERATOR_LAB_PROFILE
#error "This adapter requires the explicitly operator-approved laboratory profile"
#endif

/* Immutable trusted-TD inputs, never an ioctl or host-populated structure.
 * Allocate private, zeroed storage (not DMA/shared pages); release/acquire bind
 * the same exclusive mailbox owner for the lifetime of the provider. Services
 * and their context must outlive deferred close, including nested GPU RPC.
 * certificate/admission clocks are mandatory trusted services; this adapter
 * supplies no wall-clock/TSC fallback. Allocation/free callbacks may not fail
 * silently or reenter. release does not imply a GPU/DMA drain. */
typedef struct {
    const td_lab_bootstrap_policy_t *policy;
    const td_lab_bootstrap_services_t *services;
    void *(*allocate_zero)(size_t);
    void (*free_private)(void *);
    NV_STATUS (*acquire)(void *context, const void *owner);
    void (*release)(void *context, const void *owner);
    void (*failure)(void *context, uint32_t public_step, int public_error);
    void *context;
} CXLTEE_TD_BINDING;

/* Register before _spdmFirmwareStart calls cxlteeProviderOpen. open uses the
 * exact wrapped GSP callback provided by that path. No key seed, exporter,
 * admission boolean or host-selected policy enters the provider. Close uses
 * cxlteeProviderClose; the registry defers destruction until callbacks return.
 * This registers native protocol operations, not a CE IV allocator, verified
 * CXL mapping, hardware submitter or drain receipt. */
NV_STATUS cxlteeTdRegister(void *gpu_owner, const CXLTEE_TD_BINDING *);
/* Complete signed time and FPGA identity before GPU firmware starts. The
 * registered provider remains non-live until open completes TD admission,
 * physical GPU authentication and firmware HANDOFF. */
NV_STATUS cxlteeTdRegisterPrepared(void *gpu_owner, const CXLTEE_TD_BINDING *);
#endif
