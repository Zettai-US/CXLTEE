#include "gpu_profile.h"

int cxltee_gpu_profile_validate(const cxltee_gpu_profile_t *profile)
{
    uint64_t seen = 0u;

    if (profile == NULL || profile->root_der == NULL ||
        profile->root_der_len == 0u || profile->goldens == NULL ||
        profile->golden_count == 0u ||
        profile->golden_count > CXLTEE_GPU_PROFILE_MAX_GOLDENS ||
        profile->validation_days == 0u ||
        profile->validation_seconds > 86400u ||
        profile->issuer_count > CXLTEE_GPU_PROFILE_MAX_ISSUERS ||
        profile->boot_cert_count > 2u ||
        (profile->boot_cert_count &&
         (profile->boot_certs == NULL || profile->boot_cert_lens == NULL)) ||
        (profile->issuer_count &&
         (profile->issuers == NULL || profile->issuer_lens == NULL)))
        return 0;

    for (size_t i = 0u; i < profile->issuer_count; ++i)
        if (profile->issuers[i] == NULL || profile->issuer_lens[i] == 0u)
            return 0;
    for (size_t i = 0u; i < profile->boot_cert_count; ++i)
        if (profile->boot_certs[i] == NULL || profile->boot_cert_lens[i] == 0u)
            return 0;

    for (size_t i = 0u; i < profile->golden_count; ++i) {
        const gv_golden_t *golden = &profile->goldens[i];
        uint64_t bit;

        if (golden->index >= GV_RIM_MAX_ALTS * 16u ||
            golden->active != 1u || golden->size == 0u ||
            golden->size > GV_RIM_MEAS_MAX || golden->n_alts == 0u ||
            golden->n_alts > GV_RIM_MAX_ALTS)
            return 0;
        bit = UINT64_C(1) << golden->index;
        if ((seen & bit) != 0u)
            return 0;
        seen |= bit;
    }
    return 1;
}
