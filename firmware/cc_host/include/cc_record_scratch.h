#ifndef CC_RECORD_SCRATCH_H
#define CC_RECORD_SCRATCH_H
#include <stddef.h>

/* Optional trusted-platform storage for one secured-message call. Allocation
 * returns a new, private, disjoint span or NULL; no shared/DMA allocation and
 * no fallback to the small kernel stack. The record layer wipes the entire
 * span before release. Each call owns its span, including nested callbacks.
 * Bare-metal builds leave CC_RECORD_PRIVATE_SCRATCH undefined and retain
 * their allocation-free, separately budgeted stack implementation.
 */
#ifdef CC_RECORD_PRIVATE_SCRATCH
void *cc_record_private_allocate(size_t bytes);
void cc_record_private_release(void *buffer);
#endif
#endif
