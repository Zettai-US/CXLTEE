/* Only kernel/platform boundaries are synthetic. CSL, RM snapshot, and the
 * UVM reservation function below are extracted from the actual driver source. */
#include <stdbool.h>
typedef NvU8 UvmCslIv[13];
typedef struct { CCSL_CONTEXT *ctx; } UvmCslContext;
typedef struct {
    bool rotation;
    struct { struct { NvU64 decrypted; } key_rotation; } conf_computing;
} uvm_channel_pool_t;
typedef struct {
    uvm_channel_pool_t *pool;
    struct { UvmCslContext ctx; int ctx_lock; } csl;
    bool ce, wlc, lcic, locked;
} uvm_channel_t;
static struct { bool conf_computing_enabled; } g_uvm_global;
static bool notifier;
static unsigned increments, snapshots, wipes;
static bool uvm_channel_is_ce(uvm_channel_t *c) { return c->ce; }
static bool uvm_channel_is_wlc(uvm_channel_t *c) { return c->wlc; }
static bool uvm_channel_is_lcic(uvm_channel_t *c) { return c->lcic; }
static bool uvm_channel_is_locked_for_push(uvm_channel_t *c) { return c->locked; }
static bool uvm_conf_computing_is_key_rotation_enabled_in_pool(uvm_channel_pool_t *p)
{ return p->rotation; }
static bool key_rotation_is_notifier_driven(void) { return notifier; }
static void uvm_mutex_lock(int *lock) { assert(!*lock); *lock = 1; }
static void uvm_mutex_unlock(int *lock) { assert(*lock); *lock = 0; }
static void atomic64_add(NvU64 value, NvU64 *counter) { *counter += value; }
static void memzero_explicit(void *p, size_t n) { memset(p, 0, n); ++wipes; }
#define UVM_CSL_OPERATION_ENCRYPT CCSL_DIR_HOST_TO_DEVICE
static NV_STATUS nvUvmInterfaceCslIncrementIv(UvmCslContext *ctx, NvU8 direction,
                                             NvU32 count, UvmCslIv *iv)
{
    ++increments;
    return ccslIncrementIv_IMPL(ctx->ctx, direction, count, (NvU8 *)iv);
}
static NV_STATUS nvUvmInterfaceCxlccPrepareH2d(UvmCslContext *ctx, NvU32 size,
                                             UvmCslIv *iv, NvU8 *key, NvU8 *nonce,
                                             NvBool logEncryption)
{
    ++snapshots;
    return nvGpuOpsCxlccPrepareH2d(ctx->ctx, size, (NvU8 *)iv, key, nonce, logEncryption);
}
