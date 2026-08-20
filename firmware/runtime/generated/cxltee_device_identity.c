#include "device_identity.h"

/* Fail-closed development default. Provision only an Altera FCS-exported,
 * SDM-wrapped key object and its matching root-to-leaf SPDM chain. */
int cxltee_device_identity_load(cxltee_device_identity_t *identity)
{
    if (identity != NULL)
        *identity = (cxltee_device_identity_t){0};
    return 0;
}
