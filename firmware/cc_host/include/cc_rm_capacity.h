#ifndef CC_RM_CAPACITY_H
#define CC_RM_CAPACITY_H

/* Shared by the firmware keystore and TD driver registry. CUDA/UVM creates
 * more than 32 live channels before the first application submission. Keep
 * this finite and verify the complete runtime against its private RAM bounds. */
#define CC_RM_MAX_CHANNELS 64u

#endif
