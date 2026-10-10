/* Kernel TDX detection and RM forwarding are the injected wrapper boundaries.
 * The real wrapper, snapshot primitive, and native CSL run in this harness. */
typedef struct { NvU8 iv[12]; NvU8 fresh; } UvmCslIv;
typedef struct { CCSL_CONTEXT *ctx; void *nvidia_stack; } UvmCslContext;
#ifndef DIAGNOSTIC_NO_TDX_BUILD
#define CONFIG_X86_64 1
#define X86_FEATURE_TDX_GUEST 1
static NvBool test_tdx = NV_TRUE;
#define boot_cpu_has(feature) test_tdx
#endif
#define NV_DBG_ERRORS 0
#define nv_printf(level, ...) test_log(__VA_ARGS__)
static unsigned test_forwards;
static NV_STATUS rm_gpu_ops_cxlcc_prepare_h2d(void *stack, CCSL_CONTEXT *ctx,
                                             NvU32 size, NvU8 *iv, NvU8 *key,
                                             NvU8 *nonce, NvBool log_encryption)
{
    assert(!rm_is_altstack_in_use() || stack);
    ++test_forwards;
    return nvGpuOpsCxlccPrepareH2d(ctx, size, iv, key, nonce, log_encryption);
}
