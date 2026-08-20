#include "gpu_profile.h"

#include <stddef.h>

/* Fail-closed development default. Generate an audited deployment profile
 * with `make runtime-gpu-profile GPU_PROFILE_CONFIG=...`. */
int cxltee_gpu_profile_load(cxltee_gpu_profile_t *profile)
{
    if (profile != NULL)
        *profile = (cxltee_gpu_profile_t){0};
    return 0;
}
