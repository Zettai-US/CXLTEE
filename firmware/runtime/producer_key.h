#ifndef CXLTEE_RUNTIME_PRODUCER_KEY_H
#define CXLTEE_RUNTIME_PRODUCER_KEY_H

#include "cc_platform.h"
#include "cc_responder.h"

/* Derive the producer/TD ingress key from an established DSM SPDM session,
 * install it into the non-readable producer vault, and wipe the transient
 * firmware copies. The fixed label prevents NVIDIA GPU keys and producer keys
 * from ever sharing a cryptographic domain. */
cc_status_t cxltee_install_producer_key(
    const cc_responder_t *responder,
    const cc_platform_t *platform,
    unsigned producer_slot);

#endif
