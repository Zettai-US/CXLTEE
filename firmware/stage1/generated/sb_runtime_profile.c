#include "sb_runtime_profile.h"

#include <stddef.h>
#include <stdint.h>

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

/*
 * Deliberately unprovisioned.  Replace only through the audited profile
 * generator: a development key must never silently become a production root.
 */
int sb_runtime_load_profile(sb_runtime_profile_t *profile)
{
    if (profile != NULL)
        secure_clear(profile, sizeof *profile);
    return 0;
}
