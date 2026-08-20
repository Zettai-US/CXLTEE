/*
 * Fail-closed repository default.  Replace only through
 * tools/generate_sdm_profile.py with the IA-780i deployment's audited Altera
 * trust anchor and signed-RIM-derived device-state policy.
 */
#include "sb_sdm_root_verify.h"

#include <stddef.h>
#include <stdint.h>

int sb_sdm_root_load_profile(sb_sdm_root_profile_t *profile)
{
    volatile uint8_t *bytes;
    size_t length;

    if (profile == NULL)
        return -1;
    bytes = (volatile uint8_t *)profile;
    length = sizeof *profile;
    while (length-- != 0u)
        *bytes++ = 0u;
    return -1;
}
