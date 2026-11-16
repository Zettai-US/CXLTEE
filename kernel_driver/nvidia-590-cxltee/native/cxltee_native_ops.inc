/* SPDX-License-Identifier: MIT */
/* Included in nv_gpu_ops.c after its normal RM/CCSL definitions. */
#include "nv-cxltee-native.h"
#include "gpu/conf_compute/cxltee_provider.h"

static NvBool cxlteeNativeOverlap(const void *a, NvU32 n, const void *b, NvU32 m)
{
    NvUPtr x = (NvUPtr)a, y = (NvUPtr)b;
    return a && b && (x <= y ? y - x < n : x - y < m);
}
static void cxlteeNativeWipe(void *p, NvU32 n)
{
    volatile NvU8 *v = p;
    while (n--)
        *v++ = 0;
}
static NvBool cxlteeNativeAddresses(const NV_CXLTEE_NATIVE_REQUEST *q)
{
    const NvU64 limit = ((NvU64)1) << 34;
    return q->reservation && q->input_dpa >= 2097152 && q->input_dpa <= 4194304 - 4352 &&
           !(q->input_dpa & 63) && q->cipher_dpa >= 4194304 && q->cipher_dpa <= limit - 4096 &&
           q->tag_dpa >= 4194304 && q->tag_dpa <= limit - 4096 && !(q->cipher_dpa & 4095) &&
           !(q->tag_dpa & 4095) && q->cipher_dpa != q->tag_dpa;
}
NV_STATUS nvGpuOpsCxlteeNative(struct ccslContext_t *ctx, NV_CXLTEE_NATIVE_REQUEST *q,
                               const NvU8 *page, NvU8 *record)
{
    OBJGPU *gpu;
    OBJGPUMGR *manager;
    RsClient *client;
    KernelChannel *channel = NULL;
    NvU32 gpuMask = 0;
    NV_STATUS status;
    NvU8 iv[13] = {0};
    CXLTEE_NATIVE_DESCRIPTOR descriptor = {0};
    CXLTEE_NATIVE_REPLY reply = {0};
    if (!NV_CXLTEE_FIRMWARE_KEYS || !ctx || !q || !ctx->cxlteeOwner || !ctx->cxlteeEpoch ||
        !ctx->hChannel || ctx->msgCounterSize != CSL_MSG_CTR_32 || !ctx->pEncStatsBuffer ||
        q->op < NV_CXLTEE_BIND || q->op > NV_CXLTEE_ACK || q->log_encryption > 1 ||
        cxlteeNativeOverlap(ctx, sizeof(*ctx), q, sizeof(*q)))
        return NV_ERR_INVALID_ARGUMENT;
    if (q->op == NV_CXLTEE_PREPARE) {
        if (!page || !record || !cxlteeNativeAddresses(q) ||
            cxlteeNativeOverlap(page, 4096, record, 4352) ||
            cxlteeNativeOverlap(page, 4096, ctx, sizeof(*ctx)) ||
            cxlteeNativeOverlap(record, 4352, ctx, sizeof(*ctx)) ||
            cxlteeNativeOverlap(page, 4096, q, sizeof(*q)) ||
            cxlteeNativeOverlap(record, 4352, q, sizeof(*q)))
            return NV_ERR_INVALID_ARGUMENT;
        cxlteeNativeWipe(record, 4352);
    } else if (page || record ||
               ((q->op == NV_CXLTEE_RESULT || q->op == NV_CXLTEE_ACK) && !q->reservation))
        return NV_ERR_INVALID_ARGUMENT;
    q->iv_reserved = 0;
    q->fpga_status = 0;
    q->lock_busy = 0;
    cxlteeNativeWipe(q->effective_iv, 12);

    /* Never wait for RM locks while UVM holds CSL/channel ownership. Both
     * conditional acquires precede IV allocation and every FPGA command.
     * A caller may retry STATE_IN_USE only while iv_reserved is still zero. */
    status = rmapiLockAcquire(RMAPI_LOCK_FLAGS_READ | RMAPI_LOCK_FLAGS_COND_ACQUIRE,
                              RM_LOCK_MODULES_GPU_OPS);
    if (status != NV_OK) {
        q->lock_busy = 1;
        return status;
    }
    gpu = (OBJGPU *)ctx->cxlteeOwner;
    status = rmGpuGroupLockAcquire(gpu->gpuInstance, GPU_LOCK_GRP_SUBDEVICE,
                                   GPU_LOCK_FLAGS_COND_ACQUIRE, RM_LOCK_MODULES_GPU_OPS, &gpuMask);
    if (status != NV_OK) {
        q->lock_busy = 1;
        goto api;
    }
    manager = SYS_GET_GPUMGR(SYS_GET_INSTANCE());
    if (manager->gpuAttachCount != 1 || !manager->ccCaps.bHccFeatureCapable ||
        manager->ccCaps.bApmFeatureCapable || !manager->ccCaps.bCCFeatureEnabled ||
        manager->ccCaps.bDevToolsModeEnabled || manager->ccCaps.bMultiGpuProtectedPcieModeEnabled ||
        ctx->cxlteeEpoch != cxlteeProviderEpoch(gpu) || !cxlteeProviderIsLive(gpu)) {
        status = NV_ERR_INVALID_STATE;
        goto gpu_unlock;
    }
    status = serverGetClientUnderLock(&g_resServ, ctx->hClient, &client);
    if (status != NV_OK)
        goto gpu_unlock;
    status = CliGetKernelChannel(client, ctx->hChannel, &channel);
    if (status != NV_OK)
        goto gpu_unlock;
    if (GPU_RES_GET_GPU(channel) != gpu || !channel->bCCSecureChannel ||
        !RM_ENGINE_TYPE_IS_COPY(kchannelGetEngineType(channel))) {
        status = NV_ERR_INVALID_CHANNEL;
        goto gpu_unlock;
    }
    switch (q->op) {
    case NV_CXLTEE_BIND:
        status = cxlteeProviderBindNative(gpu, channel, ctx->keyOut);
        break;
    case NV_CXLTEE_PREPARE:
        descriptor.reservation = q->reservation;
        descriptor.input_address = q->input_dpa;
        descriptor.cipher_address = q->cipher_dpa;
        descriptor.tag_address = q->tag_dpa;
        descriptor.length = 4096;
        portMemCopy(descriptor.header, 128, q->header, 128);
        /* Burn before allocator/accounting work: even allocator ambiguity is
         * terminal for this channel. The effective nonce never comes from a
         * public descriptor, host seed, software fallback or previous record. */
        q->iv_reserved = 1;
        status = ccslIncrementIv(ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv);
        if (status != NV_OK)
            goto burn_failed;
        if (iv[12] != 1 || portMemCmp(iv, ctx->ivOut, 12)) {
            status = NV_ERR_INVALID_STATE;
            goto burn_failed;
        }
        iv[12] = 0;
        if (q->log_encryption) {
            status = ccslLogEncryption(ctx, CCSL_DIR_HOST_TO_DEVICE, 4096);
            if (status != NV_OK)
                goto burn_failed;
        }
        for (NvU32 i = 0; i < 12; ++i)
            descriptor.nonce[i] = iv[i] ^ ctx->ivMaskOut[i];
        status = cxlteeProviderSealIngress(gpu, q->reservation, q->header, page, record);
        if (status != NV_OK)
            goto burn_failed;
        status = cxlteeProviderReserveNative(gpu, channel, &descriptor, &reply);
        if (status != NV_OK)
            goto burn_failed;
        portMemCopy(q->effective_iv, 12, descriptor.nonce, 12);
        q->fpga_status = reply.status;
        break;
    case NV_CXLTEE_RESULT:
        status = cxlteeProviderResultNative(gpu, channel, q->reservation, &reply);
        if (status == NV_OK)
            q->fpga_status = reply.status;
        break;
    case NV_CXLTEE_ACK:
        status = cxlteeProviderAckNative(gpu, channel, q->reservation, &reply);
        if (status == NV_OK)
            q->fpga_status = reply.status;
        break;
    }
    goto gpu_unlock;
burn_failed:
    cxlteeNativeWipe(record, 4352);
    cxlteeProviderAbort(gpu);
gpu_unlock:
    cxlteeNativeWipe(iv, sizeof iv);
    cxlteeNativeWipe(&descriptor, sizeof descriptor);
    cxlteeNativeWipe(&reply, sizeof reply);
    rmGpuGroupLockRelease(gpuMask, GPUS_LOCK_FLAGS_NONE);
api:
    rmapiLockRelease();
    return status;
}
