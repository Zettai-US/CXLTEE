static void platform_fixture(uvm_channel_t *channel, uvm_channel_pool_t *pool,
                             CCSL_CONTEXT *ctx, CC_CRYPTOBUNDLE_STATS *stats,
                             unsigned profile, NvBool nvle, NvBool rotation)
{
    const NvU32 counts[] = {1, 0, 2, UINT32_MAX};
    memset(&test_manager, 0, sizeof(test_manager));
    test_manager.gpuAttachCount = profile < 4 ? counts[profile] : 1;
    test_manager.ccCaps.bHccFeatureCapable = NV_TRUE;
    test_manager.ccCaps.bCCFeatureEnabled = NV_TRUE;
    test_manager.ccCaps.bMultiGpuNvleModeEnabled = nvle;
    if (profile == 4) test_manager.ccCaps.bCCFeatureEnabled = NV_FALSE;
    if (profile == 5) test_manager.ccCaps.bHccFeatureCapable = NV_FALSE;
    if (profile == 6) test_manager.ccCaps.bApmFeatureCapable = NV_TRUE;
    if (profile == 7) test_manager.ccCaps.bDevToolsModeEnabled = NV_TRUE;
    if (profile == 8) test_manager.ccCaps.bMultiGpuProtectedPcieModeEnabled = NV_TRUE;
    /* Profile 2 also covers two attached GPUs when only one is initialized:
     * the policy must use attached count, never an initialized-only query. */
    memset(channel, 0, sizeof(*channel));
    memset(pool, 0, sizeof(*pool));
    memset(ctx, 0, sizeof(*ctx));
    memset(stats, 0, sizeof(*stats));
    ctx->hChannel = 1;
    ctx->msgCounterSize = CSL_MSG_CTR_32;
    ctx->pEncStatsBuffer = stats;
    memset(ctx->keyOut, 0xa5, sizeof(ctx->keyOut));
    memset(ctx->ivMaskOut, 0x69, sizeof(ctx->ivMaskOut));
    channel->pool = pool;
    channel->csl.ctx.ctx = ctx;
    channel->ce = channel->locked = true;
    pool->rotation = rotation;
    g_uvm_global.conf_computing_enabled = true;
    notifier = false;
    increments = snapshots = wipes = 0;
    test_rejection = NULL;
    test_rejection_count = 0;
}

static void platform_check_outputs(CCSL_CONTEXT *ctx, CC_CRYPTOBUNDLE_STATS *stats,
                                   NvU8 *key, NvU8 *nonce, NvBool allowed, NvBool rotation)
{
    unsigned i;
    for (i = 0; i < 32; ++i) assert(key[i] == (allowed ? ctx->keyOut[i] : 0));
    for (i = 0; i < 12; ++i)
        assert(nonce[i] == (allowed ? (ctx->ivOut[i] ^ ctx->ivMaskOut[i]) : 0));
    assert(stats->numEncryptionsH2D == (NvU64)(allowed && rotation));
    assert(stats->bytesEncryptedH2D == (allowed && rotation ? 4096 : 0));
    assert(stats->numEncryptionsD2H == 0 && stats->bytesEncryptedD2H == 0);
    if (!allowed) {
        assert(test_rejection_count == 1);
        assert(strcmp(test_rejection, "CXLCC_P1_REJECT rm:platform\n") == 0);
    }
}

int main(void)
{
    uvm_channel_t channel;
    uvm_channel_pool_t pool;
    CCSL_CONTEXT ctx;
    CC_CRYPTOBUNDLE_STATS stats;
    NvU8 key[32], nonce[12], iv[13], before[12];
    NvBool reserved;
    unsigned profile, mode, nvle_case, cases = 0;
    /* First case reproduces CC-on Blackwell with one attached GPU. */
    for (nvle_case = 0; nvle_case < 2; ++nvle_case) {
        for (mode = 0; mode < 2; ++mode) {
            for (profile = 0; profile < 9; ++profile) {
                const NvBool allowed = profile == 0;
                const NV_STATUS expected = allowed ? NV_OK : NV_ERR_NOT_SUPPORTED;
                platform_fixture(&channel, &pool, &ctx, &stats, profile, !nvle_case, mode);
                assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv) == NV_OK);
                memcpy(before, ctx.ivOut, 12);
                memset(key, 0xff, sizeof(key));
                memset(nonce, 0xff, sizeof(nonce));
                assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, mode) == expected);
                assert(iv[12] == !allowed && memcmp(before, ctx.ivOut, 12) == 0);
                platform_check_outputs(&ctx, &stats, key, nonce, allowed, mode);
                ++cases;

                platform_fixture(&channel, &pool, &ctx, &stats, profile, !nvle_case, mode);
                memset(key, 0xff, sizeof(key));
                memset(nonce, 0xff, sizeof(nonce));
                reserved = NV_FALSE;
                assert(uvm_conf_computing_cxlcc_reserve(&channel, key, nonce, &reserved) == expected);
                assert(reserved && increments == 1 && snapshots == 1 && wipes == 1);
                assert(!channel.csl.ctx_lock && ctx.ivOut[0] == 1);
                assert(pool.conf_computing.key_rotation.decrypted == (allowed && mode ? 4096 : 0));
                platform_check_outputs(&ctx, &stats, key, nonce, allowed, mode);
                ++cases;
            }
        }
    }
    printf("PASS: %u real-platform RM/UVM cases (synthetic fixed topology, no GPU)\n", cases);
    return 0;
}
