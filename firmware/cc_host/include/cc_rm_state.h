#ifndef CC_RM_STATE_H
#define CC_RM_STATE_H
#include "cc_kdf.h"

#define CC_RM_GLOBAL_KEYS 13u
#define CC_RM_MAX_CHANNELS 32u

/* Private firmware buffers; never host-readable wire structures. */
typedef struct {
    uint32_t id;
    uint64_t generation;
    uint8_t key[CC_KEY_LEN];
} cc_rm_global_material_t;

typedef struct {
    uint64_t cookie, generation;
    uint8_t h2d[CC_KEY_LEN], d2h[CC_KEY_LEN];
} cc_rm_channel_material_t;

typedef struct {
    cc_keyseed_t ratchet;
    cc_rm_global_material_t globals[CC_RM_GLOBAL_KEYS];
    cc_rm_channel_material_t channels[CC_RM_MAX_CHANNELS];
    uint64_t last_cookie, pinned_cookie, pinned_generation;
    uint8_t active;
} cc_rm_state_t;
#endif
