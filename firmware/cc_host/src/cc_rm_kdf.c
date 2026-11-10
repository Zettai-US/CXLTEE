/* Contract: NVIDIA open-gpu-kernel-modules 590.48.01,
 * cc_keystore.h and conf_compute_keystore_gh100.c. No driver code is linked.
 */
#include "cc_rm_kdf.h"
#include "cc_hkdf.h"

static void wipe(void *p, size_t n)
{
    volatile uint8_t *q = (volatile uint8_t *)p;
    while (n--) *q++ = 0;
}

const char *cc_rm_global_key_label(uint32_t id)
{
    switch (id) {
    case CC_RM_CPU_GSP_LOCKED_RPC: return "cpu_gsp_locked_rpc";
    case CC_RM_GSP_CPU_LOCKED_RPC: return "gsp_cpu_locked_rpc";
    case CC_RM_CPU_GSP_DMA: return "cpu_gsp_dma";
    case CC_RM_GSP_CPU_DMA: return "gsp_cpu_dma";
    case CC_RM_GSP_CPU_REPLAYABLE_FAULT: return "gsp_cpu_replayable_fault";
    case CC_RM_GSP_CPU_NON_REPLAYABLE_FAULT: return "gsp_cpu_non_replayable_fault";
    case CC_RM_CPU_GSP_NVLE_P2P_WRAPPING: return "cpu_gsp_nvle_p2p_wrapping";
    case CC_RM_CPU_SEC2_DATA_USER: return "cpu_sec2_data_user";
    case CC_RM_CPU_SEC2_HMAC_USER: return "cpu_sec2_hmac_user";
    case CC_RM_CPU_SEC2_DATA_KERNEL: return "cpu_sec2_data_kernel";
    case CC_RM_CPU_SEC2_HMAC_KERNEL: return "cpu_sec2_hmac_kernel";
    case CC_RM_CPU_SEC2_DATA_SCRUBBER: return "cpu_sec2_data_scrubber";
    case CC_RM_CPU_SEC2_HMAC_SCRUBBER: return "cpu_sec2_hmac_scrubber";
    default: return NULL;
    }
}

static cc_status_t finish(cc_status_t status, uint8_t out[CC_KEY_LEN],
                           uint8_t next[CC_KEY_LEN])
{
    if (status == CC_OK) {
        for (size_t i = 0; i < CC_KEY_LEN; ++i) out[i] = next[i];
    } else {
        wipe(out, CC_KEY_LEN);
    }
    wipe(next, CC_KEY_LEN);
    return status;
}

cc_status_t cc_rm_derive_global_key(const uint8_t master[CC_MASTER_KEY_LEN],
                                    uint32_t id, uint8_t out[CC_KEY_LEN])
{
    if (out == NULL) return CC_ERR_NULL;
    uint8_t next[CC_KEY_LEN] = {0};
    const char *label = cc_rm_global_key_label(id);
    cc_status_t st = master == NULL ? CC_ERR_NULL :
                     label == NULL ? CC_ERR_UNSUPPORTED :
                     cc_derive_global_key(master, label, next);
    return finish(st, out, next);
}

cc_status_t cc_rm_update_global_key(const uint8_t current[CC_KEY_LEN],
                                    uint32_t id, uint8_t out[CC_KEY_LEN])
{
    if (out == NULL) return CC_ERR_NULL;
    uint8_t digest[CC_KEY_LEN] = {0}, next[CC_KEY_LEN] = {0};
    const char *label = cc_rm_global_key_label(id);
    cc_status_t st = current == NULL ? CC_ERR_NULL :
                     label == NULL ? CC_ERR_UNSUPPORTED :
                     cc_hash(CC_HASH_SHA256, current, CC_KEY_LEN, digest);
    if (st == CC_OK) st = cc_derive_global_key(digest, label, next);
    wipe(digest, sizeof digest);
    return finish(st, out, next);
}
