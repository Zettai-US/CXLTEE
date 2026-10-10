static void init_context(CCSL_CONTEXT *ctx, CC_CRYPTOBUNDLE_STATS *stats)
{
    unsigned i;
    memset(ctx, 0, sizeof(*ctx));
    memset(stats, 0, sizeof(*stats));
    ctx->hChannel = 1;
    ctx->msgCounterSize = CSL_MSG_CTR_32;
    ctx->pEncStatsBuffer = stats;
    for (i = 0; i < 32; ++i) {
        ctx->keyOut[i] = (NvU8)i;
        ctx->keyIn[i] = (NvU8)(255 - i);
    }
    for (i = 0; i < 12; ++i) {
        ctx->ivMaskOut[i] = (NvU8)(0x90 + i);
        ctx->ivOut[i] = (NvU8)(0x10 + i);
    }
}

static int all_zero(const NvU8 *buf, size_t size)
{
    size_t i;
    for (i = 0; i < size; ++i)
        if (buf[i]) return 0;
    return 1;
}

int main(void)
{
    CCSL_CONTEXT ctx, reference;
    CC_CRYPTOBUNDLE_STATS stats;
    NvU8 iv[13], other_iv[13], key[32], nonce[12], counter[12];
    NvU8 plain[4096], expected[4096], actual[4096], tag[16], expected_tag[16];
    size_t actual_size = sizeof(actual);
    unsigned i, cases = 0;

    init_context(&ctx, &stats);
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv) == NV_OK);
    memcpy(counter, ctx.ivOut, 12);
    reference = ctx;
    memcpy(other_iv, iv, sizeof(iv));
    for (i = 0; i < sizeof(plain); ++i) plain[i] = (NvU8)(i * 19 + 7);
    assert(ccslEncryptWithIv_IMPL(&reference, sizeof(plain), plain, other_iv,
                                  NULL, 0, expected, expected_tag) == NV_OK);
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_TRUE) == NV_OK);
    assert(iv[12] == 0 && memcmp(counter, ctx.ivOut, 12) == 0);
    assert(memcmp(key, ctx.keyOut, 32) == 0 && memcmp(key, ctx.keyIn, 32) != 0);
    assert(stats.numEncryptionsH2D == 1 && stats.bytesEncryptedH2D == 4096);
    assert(stats.numEncryptionsD2H == 0 && stats.bytesEncryptedD2H == 0);
    for (i = 0; i < 12; ++i) assert(nonce[i] == (NvU8)(iv[i] ^ ctx.ivMaskOut[i]));
    assert(libspdm_aead_aes_gcm_encrypt(key, 32, nonce, 12, NULL, 0, plain,
                                      sizeof(plain), tag, 16, actual, &actual_size));
    assert(memcmp(expected, actual, 4096) == 0 && memcmp(expected_tag, tag, 16) == 0);
    cases++;

    /* Consumed IV cannot yield a second record or accounting charge. */
    memset(key, 0xff, sizeof(key));
    memset(nonce, 0xff, sizeof(nonce));
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_TRUE) != NV_OK);
    assert(all_zero(key, sizeof(key)) && all_zero(nonce, sizeof(nonce)));
    assert(stats.numEncryptionsH2D == 1 && stats.bytesEncryptedH2D == 4096);
    cases++;

    /* Reject wrong chunk lengths before consuming freshness/accounting. */
    const unsigned sizes[] = {0, 1, 4095, 4097, UINT32_MAX};
    for (i = 0; i < sizeof(sizes) / sizeof(sizes[0]); ++i) {
        init_context(&ctx, &stats);
        assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv) == NV_OK);
        assert(nvGpuOpsCxlccPrepareH2d(&ctx, sizes[i], iv, key, nonce, NV_TRUE) != NV_OK);
        assert(iv[12] == 1 && stats.numEncryptionsH2D == 0);
        cases++;
    }

    /* Non-channel key scopes and D2H IVs are never delegated. */
    init_context(&ctx, &stats);
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_DEVICE_TO_HOST, 1, iv) == NV_OK);
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_TRUE) != NV_OK);
    cases++;
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv) == NV_OK);
    ctx.msgCounterSize = CSL_MSG_CTR_64;
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_TRUE) != NV_OK);
    cases++;
    ctx.msgCounterSize = CSL_MSG_CTR_32;
    ctx.hChannel = 0;
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_TRUE) != NV_OK);
    cases++;
    ctx.hChannel = 1;
    ctx.pEncStatsBuffer = NULL;
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_TRUE) != NV_OK);
    cases++;

    /* Null inputs and stale reservations cannot export material. */
    assert(nvGpuOpsCxlccPrepareH2d(NULL, 4096, iv, key, nonce, NV_TRUE) != NV_OK);
    assert(all_zero(key, sizeof(key)) && all_zero(nonce, sizeof(nonce)));
    cases++;
    init_context(&ctx, &stats);
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, NULL, key, nonce, NV_TRUE) != NV_OK);
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, NULL, nonce, NV_TRUE) != NV_OK);
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, NULL, NV_TRUE) != NV_OK);
    cases++;
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv) == NV_OK);
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, other_iv) == NV_OK);
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_TRUE) != NV_OK);
    assert(iv[12] == 1 && stats.numEncryptionsH2D == 0);
    cases++;

    /* Native counter exhaustion: no wrap and no output after accounting failure. */
    memset(ctx.ivOut, 0xff, 4);
    memcpy(counter, ctx.ivOut, 12);
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv) != NV_OK);
    assert(memcmp(counter, ctx.ivOut, 12) == 0);
    memcpy(iv, ctx.ivOut, 12);
    iv[12] = 1;
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_TRUE) != NV_OK);
    assert(iv[12] == 0 && all_zero(key, 32) && all_zero(nonce, 12));
    assert(stats.numEncryptionsH2D == 0);
    cases++;
    init_context(&ctx, &stats);
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv) == NV_OK);
    test_platform_allowed = NV_FALSE;
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_TRUE) == NV_ERR_NOT_SUPPORTED);
    assert(iv[12] == 1 && stats.numEncryptionsH2D == 0);
    assert(all_zero(key, 32) && all_zero(nonce, 12));
    cases++;
    /* Nonrotating pools retain identical nonce/freshness and admission rules. */
    test_platform_allowed = NV_TRUE;
    init_context(&ctx, &stats);
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv) == NV_OK);
    memcpy(counter, ctx.ivOut, 12);
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_FALSE) == NV_OK);
    assert(iv[12] == 0 && memcmp(counter, ctx.ivOut, 12) == 0);
    assert(memcmp(key, ctx.keyOut, 32) == 0);
    assert(stats.numEncryptionsH2D == 0 && stats.bytesEncryptedH2D == 0);
    for (i = 0; i < 12; ++i) assert(nonce[i] == (NvU8)(iv[i] ^ ctx.ivMaskOut[i]));
    cases++;
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_FALSE) != NV_OK);
    assert(all_zero(key, 32) && all_zero(nonce, 12));
    assert(stats.numEncryptionsH2D == 0);
    cases++;
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, iv) == NV_OK);
    assert(ccslIncrementIv_IMPL(&ctx, CCSL_DIR_HOST_TO_DEVICE, 1, other_iv) == NV_OK);
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, iv, key, nonce, NV_FALSE) != NV_OK);
    assert(iv[12] == 1 && all_zero(key, 32) && all_zero(nonce, 12));
    cases++;
    test_platform_allowed = NV_FALSE;
    assert(nvGpuOpsCxlccPrepareH2d(&ctx, 4096, other_iv, key, nonce, NV_FALSE) == NV_ERR_NOT_SUPPORTED);
    assert(other_iv[12] == 1 && all_zero(key, 32) && all_zero(nonce, 12));
    assert(stats.numEncryptionsH2D == 0 && stats.bytesEncryptedH2D == 0);
    cases++;
    printf("PASS: %u native snapshot cases (synthetic, no GPU)\n", cases);
    return 0;
}
