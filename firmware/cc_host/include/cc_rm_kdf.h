/* NVIDIA RM 590.48.01 global key schedule adapter, implemented in firmware C.
 * This is a private-memory primitive, not an admission or key-export protocol.
 * Callers must authenticate the TD before encrypting any required RM copy for
 * delivery. The host must never receive these plaintext outputs. Caller-owned
 * buffers and retired crypto stack frames must be scrubbed on retirement.
 */
#ifndef CC_RM_KDF_H
#define CC_RM_KDF_H
#include "cc_kdf.h"

/* NVIDIA global ID = (keyspace << 16) | local ID. Reserved slots are excluded.
 * These are global GSP/SEC2 IDs. Blackwell CE channels use cc_keyseed_next(),
 * never the Hopper LCE global labels or the update function below. */
enum {
    CC_RM_CPU_GSP_LOCKED_RPC = 0x00000,
    CC_RM_GSP_CPU_LOCKED_RPC = 0x00001,
    CC_RM_CPU_GSP_DMA = 0x00002,
    CC_RM_GSP_CPU_DMA = 0x00003,
    CC_RM_GSP_CPU_REPLAYABLE_FAULT = 0x00005,
    CC_RM_GSP_CPU_NON_REPLAYABLE_FAULT = 0x00007,
    CC_RM_CPU_GSP_NVLE_P2P_WRAPPING = 0x0000a,
    CC_RM_CPU_SEC2_DATA_USER = 0x10000,
    CC_RM_CPU_SEC2_HMAC_USER = 0x10001,
    CC_RM_CPU_SEC2_DATA_KERNEL = 0x10002,
    CC_RM_CPU_SEC2_HMAC_KERNEL = 0x10003,
    CC_RM_CPU_SEC2_DATA_SCRUBBER = 0x10004,
    CC_RM_CPU_SEC2_HMAC_SCRUBBER = 0x10005
};

/* NULL for unsupported/reserved IDs; returned labels have static lifetime. */
const char *cc_rm_global_key_label(uint32_t id);

/* Expand(master, label(id), 32); master is NVIDIA's 32-byte exporter prefix.
 * Unknown/reserved IDs fail CC_ERR_UNSUPPORTED. Null arguments fail CC_ERR_NULL.
 * Any error zeroes the supplied output; success permits input/output aliasing.
 * All keys here, including SEC2 HMAC keys, have 32 bytes in this pinned profile. */
cc_status_t cc_rm_derive_global_key(const uint8_t master[CC_MASTER_KEY_LEN],
                                    uint32_t id, uint8_t out[CC_KEY_LEN]);

/* Expand(SHA256(current), label(id), 32). Same argument/output contract above.
 * This calculates material only: it does not authorize a rotation, advance
 * device state or reset IVs. The caller coordinates RM/GSP acknowledgement. */
cc_status_t cc_rm_update_global_key(const uint8_t current[CC_KEY_LEN],
                                    uint32_t id, uint8_t out[CC_KEY_LEN]);
#endif
