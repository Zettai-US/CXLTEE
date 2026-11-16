int main(int argc, char **argv)
{
    assert(argc == 4);
    failure = (unsigned)atoi(argv[1]);
    alloc_failure = (unsigned)atoi(argv[2]);
    locks_busy = (unsigned)atoi(argv[3]);
    unsigned initial_busy = locks_busy;
    ce_hal_t hal = {ce_decrypt, ce_encrypt};
    parent_t parent = {&hal, (void *)2};
    uvm_gpu_t gpu = {&parent, NULL};
    CXLTEE_NATIVE_PROBE_PARAMS result = {.request_id=7};
    NV_STATUS status = transfer(&gpu, &result);
    assert(!held_push && !held_reservation);
    /* No empty launch during firmware-error cleanup, and ACK is CPU-only. */
    assert(submitted_pushes == gpu_decrypts + gpu_encrypts);
    assert(reserves <= 1 && gpu_decrypts <= 1 && acks <= 1);
    if (!failure && !alloc_failure && initial_busy <= 1) {
        assert(status == NV_OK && result.verified == 1 && result.stage == CXLTEE_PROBE_ACKED);
        assert(result.iv_reserved == 1 && result.gpu_submissions == 1);
        assert(binds == 1 && reserves == 1 && gpu_decrypts == 1 && acks == 1 && released == 1);
        assert(submitted_pushes == 2);
        assert(!ingress_owner && !source_owner && module_refs == 1 && !fatals && retained);
        for (unsigned i=1;i<7;++i) assert(result.observed_ns[i] >= result.observed_ns[i-1]);
    }
    else {
        assert(status != NV_OK && !result.verified);
        if (retained) {
            assert(result.stage == CXLTEE_PROBE_QUARANTINED && module_refs == 1 && fatals == 1);
            assert(ingress_owner && source_owner && !released);
        }
        else assert(!ingress_owner && !source_owner && allocations == frees && !fatals && !module_refs);
    }
    if (failure >= FAIL_BIND && failure <= FAIL_RESULT_TIMEOUT) assert(!gpu_decrypts);
    if (failure >= FAIL_RESULT && failure <= FAIL_COMPARE) assert(!acks);
    /* Destroy the synthetic world. This is not a driver cleanup path or a
     * proof that real hardware DMA has stopped. */
    if (retained) {
        for (unsigned i=0;i<memories;++i) kfree(memory[i]);
        kfree(retained);
    }
    assert(allocations == frees);
    return 0;
}
