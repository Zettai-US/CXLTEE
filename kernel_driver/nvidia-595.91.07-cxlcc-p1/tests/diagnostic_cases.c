static CCSL_CONTEXT diag_ctx;
static CC_CRYPTOBUNDLE_STATS diag_stats;
static UvmCslIv diag_iv;
static UvmCslContext diag_wrapper;
static NvU8 diag_key[32], diag_nonce[12];
static unsigned diagnostic_cases;

static void reset_diagnostic(void)
{
    memset(&diag_ctx, 0, sizeof(diag_ctx));
    memset(&diag_stats, 0, sizeof(diag_stats));
    diag_ctx.hChannel = 1;
    diag_ctx.msgCounterSize = CSL_MSG_CTR_32;
    diag_ctx.pEncStatsBuffer = &diag_stats;
    memset(diag_ctx.keyOut, 0xa5, sizeof(diag_ctx.keyOut));
    assert(ccslIncrementIv_IMPL(&diag_ctx, CCSL_DIR_HOST_TO_DEVICE, 1, (NvU8 *)&diag_iv) == NV_OK);
    diag_wrapper.ctx = &diag_ctx;
    diag_wrapper.nvidia_stack = &diag_stats; /* non-dereferenced synthetic stack */
    memset(diag_key, 0xff, sizeof(diag_key));
    memset(diag_nonce, 0xff, sizeof(diag_nonce));
    test_platform_allowed = NV_TRUE;
    test_rejection = NULL;
    test_rejection_count = test_forwards = 0;
#ifndef DIAGNOSTIC_NO_TDX_BUILD
    test_tdx = NV_TRUE;
#endif
}
static void expect_diagnostic(const char *expected, NvBool key_available, NvBool nonce_available)
{
    unsigned i;
    assert(test_rejection && test_rejection_count == 1);
    assert(strcmp(test_rejection, expected) == 0);
    if (key_available)
        for (i = 0; i < sizeof(diag_key); ++i) assert(diag_key[i] == 0);
    if (nonce_available)
        for (i = 0; i < sizeof(diag_nonce); ++i) assert(diag_nonce[i] == 0);
    assert(diag_stats.numEncryptionsH2D == 0 && diag_stats.bytesEncryptedH2D == 0);
    ++diagnostic_cases;
}
int main(void)
{
    unsigned bad, mode, stack_present;
    const char *rm_reasons[] = {
        "context", "iv", "key", "nonce", "size", "channel", "counter_size",
        "stats", "freshness", "current_iv", "platform", "accounting"
    };
    for (bad = 0; bad < sizeof(rm_reasons) / sizeof(rm_reasons[0]); ++bad) {
        NV_STATUS expected = NV_ERR_INVALID_ARGUMENT;
        char reason[80];
        reset_diagnostic();
        if (bad == 5) diag_ctx.hChannel = 0;
        if (bad == 6) diag_ctx.msgCounterSize = CSL_MSG_CTR_64;
        if (bad == 7) diag_ctx.pEncStatsBuffer = NULL;
        if (bad == 8) diag_iv.fresh = 0;
        if (bad == 9) diag_iv.iv[0] ^= 1;
        if (bad == 10) { test_platform_allowed = NV_FALSE; expected = NV_ERR_NOT_SUPPORTED; }
        if (bad == 11) {
            memset(diag_ctx.ivOut, 0xff, 4);
            memcpy(diag_iv.iv, diag_ctx.ivOut, 12);
            expected = NV_ERR_INSUFFICIENT_RESOURCES;
        }
        assert(nvGpuOpsCxlccPrepareH2d(bad == 0 ? NULL : &diag_ctx,
                                     bad == 4 ? 4095 : 4096,
                                     bad == 1 ? NULL : (NvU8 *)&diag_iv,
                                     bad == 2 ? NULL : diag_key,
                                     bad == 3 ? NULL : diag_nonce, NV_TRUE) == expected);
        snprintf(reason, sizeof(reason), "CXLCC_P1_REJECT rm:%s\n", rm_reasons[bad]);
        expect_diagnostic(reason, bad != 2, bad != 3);
        assert(diag_iv.fresh == ((bad == 8 || bad == 11) ? 0 : 1));
    }
    /* Successful snapshots in both profiles must remain quiet. */
    for (mode = 0; mode < 2; ++mode) {
        reset_diagnostic();
        assert(nvGpuOpsCxlccPrepareH2d(&diag_ctx, 4096, (NvU8 *)&diag_iv,
                                     diag_key, diag_nonce, mode) == NV_OK);
        assert(!test_rejection_count && !diag_iv.fresh);
        assert(memcmp(diag_key, diag_ctx.keyOut, 32) == 0);
        assert(diag_stats.numEncryptionsH2D == mode);
        ++diagnostic_cases;
    }
#ifndef DIAGNOSTIC_NO_TDX_BUILD
    const char *wrapper_reasons[] = {"tdx", "context", "csl_context", "stack", "iv", "key", "nonce"};
    for (bad = 0; bad < sizeof(wrapper_reasons) / sizeof(wrapper_reasons[0]); ++bad) {
        char reason[80];
        if (bad == 3 && !rm_is_altstack_in_use())
            continue; /* NULL is the native non-altstack context state. */
        reset_diagnostic();
        if (bad == 0) test_tdx = NV_FALSE;
        if (bad == 2) diag_wrapper.ctx = NULL;
        if (bad == 3) diag_wrapper.nvidia_stack = NULL;
        assert(nvUvmInterfaceCxlccPrepareH2d(bad == 1 ? NULL : &diag_wrapper, 4096,
                                            bad == 4 ? NULL : &diag_iv,
                                            bad == 5 ? NULL : diag_key,
                                            bad == 6 ? NULL : diag_nonce, NV_FALSE) ==
               (bad == 0 ? NV_ERR_NOT_SUPPORTED : NV_ERR_INVALID_ARGUMENT));
        snprintf(reason, sizeof(reason), "CXLCC_P1_REJECT wrapper:%s\n", wrapper_reasons[bad]);
        expect_diagnostic(reason, bad != 5, bad != 6);
        assert(!test_forwards && diag_iv.fresh == 1);
    }
#endif
    /* Every build covers optional/required stacks and both accounting modes. */
    for (stack_present = 0; stack_present < 2; ++stack_present) {
        for (mode = 0; mode < 2; ++mode) {
            NV_STATUS status;
            reset_diagnostic();
            if (!stack_present)
                diag_wrapper.nvidia_stack = NULL;
            status = nvUvmInterfaceCxlccPrepareH2d(&diag_wrapper, 4096, &diag_iv,
                                                  diag_key, diag_nonce, mode);
#ifdef DIAGNOSTIC_NO_TDX_BUILD
            assert(status == NV_ERR_NOT_SUPPORTED);
            expect_diagnostic("CXLCC_P1_REJECT wrapper:tdx_build\n", NV_TRUE, NV_TRUE);
            assert(!test_forwards && diag_iv.fresh == 1);
#else
            if (rm_is_altstack_in_use() && !stack_present) {
                assert(status == NV_ERR_INVALID_ARGUMENT);
                expect_diagnostic("CXLCC_P1_REJECT wrapper:stack\n", NV_TRUE, NV_TRUE);
                assert(!test_forwards && diag_iv.fresh == 1);
            }
            else {
                assert(status == NV_OK);
                assert(test_forwards == 1 && !test_rejection_count && !diag_iv.fresh);
                assert(memcmp(diag_key, diag_ctx.keyOut, sizeof(diag_key)) == 0);
                assert(memcmp(diag_nonce, diag_iv.iv, sizeof(diag_nonce)) == 0);
                assert(diag_stats.numEncryptionsH2D == mode);
                assert(diag_stats.bytesEncryptedH2D == mode * 4096);
                ++diagnostic_cases;
            }
#endif
        }
    }
    printf("PASS: %u snapshot diagnostic cases (synthetic, no GPU)\n", diagnostic_cases);
    return 0;
}
