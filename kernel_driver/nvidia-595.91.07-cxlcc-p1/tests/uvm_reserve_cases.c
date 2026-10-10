static void reset_case(uvm_channel_t *channel, uvm_channel_pool_t *pool,
                       CCSL_CONTEXT *ctx, CC_CRYPTOBUNDLE_STATS *stats)
{
    unsigned i;
    memset(ctx, 0, sizeof(*ctx));
    memset(stats, 0, sizeof(*stats));
    memset(pool, 0, sizeof(*pool));
    memset(channel, 0, sizeof(*channel));
    ctx->hChannel = 1;
    ctx->msgCounterSize = CSL_MSG_CTR_32;
    ctx->pEncStatsBuffer = stats;
    for (i = 0; i < 32; ++i) ctx->keyOut[i] = (NvU8)(i + 3);
    for (i = 0; i < 12; ++i) ctx->ivMaskOut[i] = (NvU8)(i + 9);
    channel->pool = pool;
    channel->csl.ctx.ctx = ctx;
    channel->ce = channel->locked = true;
    g_uvm_global.conf_computing_enabled = true;
    notifier = false;
    test_platform_allowed = NV_TRUE;
    increments = snapshots = wipes = 0;
}
static void assert_zero(const NvU8 *p, size_t size)
{
    size_t i;
    for (i = 0; i < size; ++i) assert(p[i] == 0);
}
int main(void)
{
    uvm_channel_t channel;
    uvm_channel_pool_t pool;
    CCSL_CONTEXT ctx;
    CC_CRYPTOBUNDLE_STATS stats;
    NvU8 key[32], nonce[12], before[12];
    NvBool reserved;
    unsigned mode, bad, i, cases = 0;

    /* Blackwell nonrotating; rotating with software and notifier accounting. */
    for (mode = 0; mode < 3; ++mode) {
        reset_case(&channel, &pool, &ctx, &stats);
        pool.rotation = mode != 0;
        notifier = mode == 2;
        reserved = NV_FALSE;
        assert(uvm_conf_computing_cxlcc_reserve(&channel, key, nonce, &reserved) == NV_OK);
        assert(reserved && increments == 1 && snapshots == 1 && wipes == 1);
        assert(!channel.csl.ctx_lock && ctx.ivOut[0] == 1);
        assert(memcmp(key, ctx.keyOut, 32) == 0);
        for (i = 0; i < 12; ++i) assert(nonce[i] == (ctx.ivOut[i] ^ ctx.ivMaskOut[i]));
        assert(stats.numEncryptionsH2D == (mode != 0));
        assert(stats.bytesEncryptedH2D == (mode ? 4096 : 0));
        assert(stats.numEncryptionsD2H == 0 && stats.bytesEncryptedD2H == 0);
        assert(pool.conf_computing.key_rotation.decrypted == (mode == 1 ? 4096 : 0));
        ++cases;
    }
    for (mode = 0; mode < 2; ++mode) {
        for (bad = 0; bad < 5; ++bad) {
            reset_case(&channel, &pool, &ctx, &stats);
            pool.rotation = mode;
            if (bad == 0) g_uvm_global.conf_computing_enabled = false;
            if (bad == 1) channel.ce = false;
            if (bad == 2) channel.wlc = true;
            if (bad == 3) channel.lcic = true;
            if (bad == 4) channel.locked = false;
            memset(key, 0xff, sizeof(key));
            memset(nonce, 0xff, sizeof(nonce));
            reserved = NV_TRUE;
            assert(uvm_conf_computing_cxlcc_reserve(&channel, key, nonce, &reserved) == NV_ERR_NOT_SUPPORTED);
            assert(!reserved && !increments && !snapshots && !channel.csl.ctx_lock);
            assert_zero(key, sizeof(key));
            assert_zero(nonce, sizeof(nonce));
            assert(stats.numEncryptionsH2D == 0 && pool.conf_computing.key_rotation.decrypted == 0);
            ++cases;
        }
        reset_case(&channel, &pool, &ctx, &stats);
        pool.rotation = mode;
        memset(ctx.ivOut, 0xff, 4);
        memcpy(before, ctx.ivOut, 12);
        assert(uvm_conf_computing_cxlcc_reserve(&channel, key, nonce, &reserved) != NV_OK);
        assert(!reserved && increments == 1 && snapshots == 0 && wipes == 1);
        assert(memcmp(before, ctx.ivOut, 12) == 0 && !channel.csl.ctx_lock);
        assert_zero(key, sizeof(key));
        assert_zero(nonce, sizeof(nonce));
        ++cases;

        /* RM failure after data-IV consumption must remain marked reserved. */
        reset_case(&channel, &pool, &ctx, &stats);
        pool.rotation = mode;
        test_platform_allowed = NV_FALSE;
        assert(uvm_conf_computing_cxlcc_reserve(&channel, key, nonce, &reserved) == NV_ERR_NOT_SUPPORTED);
        assert(reserved && increments == 1 && snapshots == 1 && wipes == 1);
        assert(!channel.csl.ctx_lock && ctx.ivOut[0] == 1);
        assert_zero(key, sizeof(key));
        assert_zero(nonce, sizeof(nonce));
        assert(stats.numEncryptionsH2D == 0 && pool.conf_computing.key_rotation.decrypted == 0);
        ++cases;
    }
    /* Last IV increments successfully, but native rotating-pool accounting
     * rejects the exhausted message pool. No key may escape that failure. */
    reset_case(&channel, &pool, &ctx, &stats);
    pool.rotation = true;
    memset(ctx.ivOut, 0xff, 4);
    ctx.ivOut[0] = 0xfe;
    assert(uvm_conf_computing_cxlcc_reserve(&channel, key, nonce, &reserved) == NV_ERR_INSUFFICIENT_RESOURCES);
    assert(reserved && increments == 1 && snapshots == 1 && wipes == 1);
    assert(!channel.csl.ctx_lock && ctx.ivOut[0] == 0xff);
    assert_zero(key, sizeof(key));
    assert_zero(nonce, sizeof(nonce));
    assert(stats.numEncryptionsH2D == 0 && pool.conf_computing.key_rotation.decrypted == 0);
    ++cases;
    printf("PASS: %u UVM reservation/accounting cases (synthetic kernel boundaries)\n", cases);
    return 0;
}
