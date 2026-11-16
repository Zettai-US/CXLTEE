/* SPDX-License-Identifier: MIT */
#include "nv-cxltee-native.h"

/* Every operation, including RESULT and ACK, holds an actual push reservation.
 * This excludes rotation and channel teardown until the caller ends the push.
 * The request is private kernel memory, owned by the caller, not an ioctl ABI.
 * Busy before IV allocation has no side effect; after iv_reserved is set any
 * failure is terminal and the caller must retain mappings until proven drain. */
NV_STATUS uvm_conf_computing_cxltee_native(uvm_channel_t *channel,
                                           NV_CXLTEE_NATIVE_REQUEST *request, const NvU8 *page,
                                           NvU8 *record)
{
    uvm_channel_pool_t *pool;
    NV_STATUS status;

    if (!request || !channel || !g_uvm_global.conf_computing_enabled ||
        !uvm_channel_is_ce(channel) || uvm_channel_is_wlc(channel) ||
        uvm_channel_is_lcic(channel) || !uvm_channel_is_locked_for_push(channel))
        return NV_ERR_NOT_SUPPORTED;

    pool = channel->pool;
    request->log_encryption = uvm_conf_computing_is_key_rotation_enabled_in_pool(pool);
    uvm_mutex_lock(&channel->csl.ctx_lock);
    status = nvUvmInterfaceCxlteeNative(&channel->csl.ctx, request, page, record);
    if (status == NV_OK && request->op == NV_CXLTEE_PREPARE && request->log_encryption &&
        !key_rotation_is_notifier_driven())
        atomic64_add(4096, &pool->conf_computing.key_rotation.decrypted);
    uvm_mutex_unlock(&channel->csl.ctx_lock);
    return status;
}
