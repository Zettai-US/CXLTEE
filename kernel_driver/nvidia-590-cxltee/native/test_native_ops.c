/* Hosted boundary tests, NOT GPU/FPGA measurements. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "nv-cxltee-native.h"
#include "gpu/conf_compute/cxltee_provider.h"
typedef struct {
    unsigned gpuInstance;
} OBJGPU;
typedef struct {
    unsigned gpuAttachCount;
    struct {
        int bHccFeatureCapable, bApmFeatureCapable, bCCFeatureEnabled, bDevToolsModeEnabled,
            bMultiGpuProtectedPcieModeEnabled;
    } ccCaps;
} OBJGPUMGR;
typedef struct {
    int unused;
} RsClient;
typedef struct {
    OBJGPU *gpu;
    int bCCSecureChannel;
    int engine;
} KernelChannel;
enum { CSL_MSG_CTR_32, CSL_MSG_CTR_64 };
struct ccslContext_t {
    void *cxlteeOwner;
    NvU64 cxlteeEpoch;
    NvU32 hClient, hChannel, msgCounterSize;
    void *pEncStatsBuffer;
    NvU8 keyOut[32], ivOut[12], ivMaskOut[12];
};
static OBJGPU gpu;
static OBJGPUMGR test_manager;
static RsClient client;
static KernelChannel channel;
static struct ccslContext_t ctx;
static NV_STATUS api_error, gpu_error, iv_error, account_error, seal_error, reserve_error;
static int api_held, gpu_held, iv_calls, account_calls, seal_calls, reserve_calls, abort_calls,
    bind_calls;
static NvU64 epoch;
static NvBool live;
static int g_resServ;
#define RMAPI_LOCK_FLAGS_READ 1
#define RMAPI_LOCK_FLAGS_COND_ACQUIRE 2
#define RM_LOCK_MODULES_GPU_OPS 3
#define GPU_LOCK_GRP_SUBDEVICE 4
#define GPU_LOCK_FLAGS_COND_ACQUIRE 5
#define GPUS_LOCK_FLAGS_NONE 0
#define CCSL_DIR_HOST_TO_DEVICE 0
#define SYS_GET_INSTANCE() 0
#define SYS_GET_GPUMGR(x) (&test_manager)
#define GPU_RES_GET_GPU(x) ((x)->gpu)
#define RM_ENGINE_TYPE_IS_COPY(x) ((x) == 1)
#define kchannelGetEngineType(x) ((x)->engine)
#define portMemCmp memcmp
static void portMemCopy(void *d, size_t cap, const void *s, size_t n)
{
    assert(cap >= n);
    memcpy(d, s, n);
}
static NV_STATUS rmapiLockAcquire(unsigned flags, unsigned module)
{
    assert(flags == (RMAPI_LOCK_FLAGS_READ | RMAPI_LOCK_FLAGS_COND_ACQUIRE));
    assert(module == RM_LOCK_MODULES_GPU_OPS && !api_held && !gpu_held);
    if (!api_error)
        api_held = 1;
    return api_error;
}
static void rmapiLockRelease(void)
{
    assert(api_held && !gpu_held);
    api_held = 0;
}
static NV_STATUS rmGpuGroupLockAcquire(unsigned instance, unsigned group, unsigned flags,
                                       unsigned module, NvU32 *mask)
{
    assert(api_held && !gpu_held && instance == gpu.gpuInstance && group == GPU_LOCK_GRP_SUBDEVICE);
    assert(flags == GPU_LOCK_FLAGS_COND_ACQUIRE && module == RM_LOCK_MODULES_GPU_OPS);
    if (!gpu_error) {
        gpu_held = 1;
        *mask = 1;
    }
    return gpu_error;
}
static void rmGpuGroupLockRelease(unsigned mask, unsigned flags)
{
    assert(api_held && gpu_held && mask == 1 && !flags);
    gpu_held = 0;
}
static NV_STATUS serverGetClientUnderLock(void *server, unsigned handle, RsClient **out)
{
    assert(api_held && gpu_held && server == &g_resServ && handle == 1);
    *out = &client;
    return NV_OK;
}
static NV_STATUS CliGetKernelChannel(RsClient *c, unsigned handle, KernelChannel **out)
{
    assert(c == &client && handle == 2);
    *out = &channel;
    return NV_OK;
}
NvU64 cxlteeProviderEpoch(void *owner)
{
    assert(owner == &gpu && api_held && gpu_held);
    return epoch;
}
NvBool cxlteeProviderIsLive(void *owner)
{
    assert(owner == &gpu && api_held && gpu_held);
    return live;
}
NV_STATUS cxlteeProviderBindNative(void *owner, void *identity, const NvU8 key[32])
{
    assert(owner == &gpu && identity == &channel && key == ctx.keyOut && api_held && gpu_held);
    ++bind_calls;
    return NV_OK;
}
static NV_STATUS ccslIncrementIv(struct ccslContext_t *c, unsigned direction, unsigned count,
                                 NvU8 iv[13])
{
    assert(c == &ctx && api_held && gpu_held && direction == CCSL_DIR_HOST_TO_DEVICE && count == 1);
    ++iv_calls;
    ++c->ivOut[0];
    memcpy(iv, c->ivOut, 12);
    iv[12] = 1;
    return iv_error;
}
static NV_STATUS ccslLogEncryption(struct ccslContext_t *c, unsigned dir, unsigned n)
{
    assert(c == &ctx && dir == 0 && n == 4096 && iv_calls == 1);
    ++account_calls;
    return account_error;
}
NV_STATUS cxlteeProviderSealIngress(void *owner, NvU64 reservation, const NvU8 header[128],
                                    const NvU8 page[4096], NvU8 record[4352])
{
    assert(owner == &gpu && api_held && gpu_held && reservation == 11 && iv_calls == 1);
    assert(header[47] == 1 && page[0] == 0x7a);
    ++seal_calls;
    memset(record, 0xa5, 4352);
    return seal_error;
}
NV_STATUS cxlteeProviderReserveNative(void *owner, void *identity,
                                      const CXLTEE_NATIVE_DESCRIPTOR *d, CXLTEE_NATIVE_REPLY *reply)
{
    assert(owner == &gpu && identity == &channel && api_held && gpu_held && seal_calls == 1);
    assert(d->reservation == 11 && d->input_address == 2097152 && d->cipher_address == 8388608 &&
           d->tag_address == 8392704);
    for (unsigned i = 0; i < 12; ++i)
        assert(d->nonce[i] == (NvU8)(ctx.ivOut[i] ^ ctx.ivMaskOut[i]));
    ++reserve_calls;
    reply->status = CXLTEE_PROVIDER_NATIVE_QUEUED;
    return reserve_error;
}
NV_STATUS cxlteeProviderResultNative(void *owner, void *identity, NvU64 reservation,
                                     CXLTEE_NATIVE_REPLY *reply)
{
    assert(owner == &gpu && identity == &channel && reservation == 11 && api_held && gpu_held);
    reply->status = CXLTEE_PROVIDER_NATIVE_SUCCESS;
    return NV_OK;
}
NV_STATUS cxlteeProviderAckNative(void *owner, void *identity, NvU64 reservation,
                                  CXLTEE_NATIVE_REPLY *reply)
{
    assert(owner == &gpu && identity == &channel && reservation == 11 && api_held && gpu_held);
    reply->status = CXLTEE_PROVIDER_NATIVE_ACKED;
    return NV_OK;
}
void cxlteeProviderAbort(void *owner)
{
    assert(owner == &gpu && api_held && gpu_held);
    ++abort_calls;
    live = NV_FALSE;
}
#include "cxltee_native_ops.inc"

static NvU8 page[4096], record[4352];
static NV_CXLTEE_NATIVE_REQUEST q;
static void reset(void)
{
    assert(!api_held && !gpu_held);
    memset(&ctx, 0, sizeof ctx);
    ctx.cxlteeOwner = &gpu;
    ctx.cxlteeEpoch = 7;
    ctx.hClient = 1;
    ctx.hChannel = 2;
    ctx.pEncStatsBuffer = &gpu;
    memset(ctx.ivMaskOut, 0xc9, 12);
    memset(&q, 0, sizeof q);
    q.op = NV_CXLTEE_PREPARE;
    q.reservation = 11;
    q.input_dpa = 2097152;
    q.cipher_dpa = 8388608;
    q.tag_dpa = 8392704;
    q.header[47] = 1;
    memset(q.effective_iv, 0xff, 12);
    memset(record, 0xff, sizeof record);
    memset(page, 0x7a, sizeof page);
    channel = (KernelChannel){&gpu, 1, 1};
    test_manager = (OBJGPUMGR){1, {1, 0, 1, 0, 0}};
    epoch = 7;
    live = NV_TRUE;
    api_error = gpu_error = iv_error = account_error = seal_error = reserve_error = NV_OK;
    iv_calls = account_calls = seal_calls = reserve_calls = abort_calls = bind_calls = 0;
}
static void erased(void)
{
    for (unsigned i = 0; i < sizeof record; ++i)
        assert(record[i] == 0);
}
static void unlocked(void)
{
    assert(!api_held && !gpu_held);
}
int main(void)
{
    reset();
    api_error = NV_ERR_STATE_IN_USE;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == NV_ERR_STATE_IN_USE);
    assert(!iv_calls && !seal_calls && !reserve_calls && !q.iv_reserved);
    erased();
    unlocked();
    reset();
    gpu_error = NV_ERR_STATE_IN_USE;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == NV_ERR_STATE_IN_USE);
    assert(!iv_calls && !seal_calls && !reserve_calls && !q.iv_reserved);
    unlocked();
    reset();
    epoch = 8;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == NV_ERR_INVALID_STATE);
    assert(!iv_calls);
    unlocked();
    reset();
    channel.bCCSecureChannel = 0;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == NV_ERR_INVALID_CHANNEL);
    assert(!iv_calls);
    unlocked();
    reset();
    test_manager.ccCaps.bCCFeatureEnabled = 0;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == NV_ERR_INVALID_STATE);
    assert(!iv_calls);
    unlocked();
    reset();
    q.input_dpa = 0;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == NV_ERR_INVALID_ARGUMENT);
    assert(!iv_calls);
    unlocked();
    reset();
    q.op = NV_CXLTEE_BIND;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, NULL, NULL) == NV_OK);
    assert(bind_calls == 1 && !iv_calls);
    unlocked();
    reset();
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == NV_OK);
    assert(iv_calls == 1 && !account_calls && seal_calls == 1 && reserve_calls == 1 &&
           q.iv_reserved && !abort_calls);
    assert(q.fpga_status == CXLTEE_PROVIDER_NATIVE_QUEUED && q.effective_iv[0] == (1 ^ 0xc9));
    unlocked();
    reset();
    q.log_encryption = 1;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == NV_OK);
    assert(account_calls == 1);
    unlocked();
    reset();
    iv_error = NV_ERR_INVALID_STATE;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == iv_error);
    assert(q.iv_reserved && iv_calls == 1 && abort_calls == 1 && !seal_calls);
    erased();
    unlocked();
    reset();
    q.log_encryption = 1;
    account_error = NV_ERR_INVALID_STATE;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == account_error);
    assert(q.iv_reserved && abort_calls == 1 && !seal_calls);
    erased();
    unlocked();
    reset();
    seal_error = NV_ERR_INVALID_STATE;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == seal_error);
    assert(q.iv_reserved && abort_calls == 1 && !reserve_calls);
    erased();
    unlocked();
    reset();
    reserve_error = NV_ERR_INVALID_STATE;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, record) == reserve_error);
    assert(q.iv_reserved && abort_calls == 1 && reserve_calls == 1);
    erased();
    unlocked();
    reset();
    q.op = NV_CXLTEE_RESULT;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, NULL, NULL) == NV_OK);
    assert(q.fpga_status == CXLTEE_PROVIDER_NATIVE_SUCCESS && !iv_calls);
    unlocked();
    q.op = NV_CXLTEE_ACK;
    assert(nvGpuOpsCxlteeNative(&ctx, &q, NULL, NULL) == NV_OK);
    assert(q.fpga_status == CXLTEE_PROVIDER_NATIVE_ACKED && !iv_calls);
    unlocked();
    reset();
    assert(nvGpuOpsCxlteeNative(&ctx, &q, page, (NvU8 *)&ctx) == NV_ERR_INVALID_ARGUMENT);
    assert(ctx.cxlteeEpoch == 7 && ctx.hChannel == 2);
    unlocked();
    puts("Native RM boundary tests passed; modeled dependencies, no GPU/FPGA operation");
}
