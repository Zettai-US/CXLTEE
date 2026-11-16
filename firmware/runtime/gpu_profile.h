#ifndef CXLTEE_RUNTIME_GPU_PROFILE_H
#define CXLTEE_RUNTIME_GPU_PROFILE_H

#include <stddef.h>
#include <stdint.h>

#include "gv_rim.h"

#define CXLTEE_GPU_PROFILE_MAX_GOLDENS 64u
#define CXLTEE_GPU_PROFILE_MAX_ISSUERS 6u

typedef struct {
    const uint8_t *root_der;
    size_t root_der_len;
    const gv_golden_t *goldens;
    size_t golden_count;
    uint32_t validation_days;
    uint32_t validation_seconds;
    /* Missing NVIDIA issuers, nearest wire issuer first, excluding root.
     * These are chain-building inputs, never additional trust anchors. */
    const uint8_t *const *issuers;
    const size_t *issuer_lens;
    size_t issuer_count;
    /* Public, deployment-pinned AK/IK certificates, leaf first. Runtime
     * validates these to root_der before GPU boot; never a new trust root. */
    const uint8_t *const *boot_certs;
    const size_t *boot_cert_lens;
    size_t boot_cert_count;
} cxltee_gpu_profile_t;

/* Strong generated implementation returns one only for audited provisioning. */
int cxltee_gpu_profile_load(cxltee_gpu_profile_t *profile);
int cxltee_gpu_profile_validate(const cxltee_gpu_profile_t *profile);

#endif
