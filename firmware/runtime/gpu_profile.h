#ifndef CXLTEE_RUNTIME_GPU_PROFILE_H
#define CXLTEE_RUNTIME_GPU_PROFILE_H

#include <stddef.h>
#include <stdint.h>

#include "gv_rim.h"

#define CXLTEE_GPU_PROFILE_MAX_GOLDENS 64u

typedef struct {
    const uint8_t *root_der;
    size_t root_der_len;
    const gv_golden_t *goldens;
    size_t golden_count;
    uint32_t validation_days;
    uint32_t validation_seconds;
} cxltee_gpu_profile_t;

/* Strong generated implementation returns one only for audited provisioning. */
int cxltee_gpu_profile_load(cxltee_gpu_profile_t *profile);
int cxltee_gpu_profile_validate(const cxltee_gpu_profile_t *profile);

#endif
