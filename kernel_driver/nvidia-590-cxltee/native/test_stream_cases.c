/* Model only external boundaries; execute the real repeated-record worker. */
static void next_record(void)
{
    ++expected_id;
    reserves = publications = fpga_ready = gpu_decrypts = gpu_encrypts = 0;
    tracks = completed = readbacks = acks = released = submitted_pushes = 0;
    reserve_calls = alloc_calls = 0;
}

int main(int argc, char **argv)
{
    assert(argc == 3);
    unsigned second_failure = (unsigned)atoi(argv[1]);
    unsigned second_alloc_failure = (unsigned)atoi(argv[2]);
    ce_hal_t hal = {ce_decrypt, ce_encrypt};
    parent_t parent = {&hal, (void *)2};
    uvm_gpu_t gpu = {&parent, NULL};
    CXLTEE_NATIVE_PROBE_PARAMS first = {.request_id=7};
    assert(transfer(&gpu, &first) == NV_OK && retained && retained->reusable);
    assert(binds == 1 && bind_calls == 1 && module_refs == 1 && memories == 3);
    for (unsigned round = 0; round < 8; ++round) {
        /* Reject reused reservations before allocation, IV consumption or DMA. */
        CXLTEE_NATIVE_PROBE_PARAMS stale = {.request_id=expected_id};
        unsigned prior_allocations = allocations, prior_pushes = submitted_pushes;
        assert(transfer_record(&gpu, &stale, true, NULL) == NV_ERR_INVALID_STATE);
        assert(retained->reusable && allocations == prior_allocations &&
               submitted_pushes == prior_pushes);
        next_record();
        failure = second_failure;
        alloc_failure = second_alloc_failure;
        CXLTEE_NATIVE_PROBE_PARAMS result = {.request_id=expected_id};
        NV_STATUS status = transfer_record(&gpu, &result, true, NULL);
        assert(!held_push && !held_reservation && binds == 1 && bind_calls == 1);
        assert(module_refs == 1 && memories == 3);
        assert(submitted_pushes == gpu_decrypts + gpu_encrypts);
        if (!failure && !alloc_failure) {
            assert(status == NV_OK && result.verified && result.stage == CXLTEE_PROBE_ACKED);
            assert(retained->reusable && retained->last_reservation == expected_id);
            assert(reserves == 1 && gpu_decrypts == 1 && acks == 1 && released == 1);
            assert(!ingress_owner && !source_owner && !fatals);
        } else {
            assert(status != NV_OK && !result.verified && !retained->reusable);
            assert(result.stage == CXLTEE_PROBE_QUARANTINED && fatals == 1);
            assert(!released && (acks == 0) == (failure != FAIL_ACK));
            /* Quarantine is sticky: a later fresh ID cannot start more DMA. */
            unsigned prior_pushes = submitted_pushes;
            result = (CXLTEE_NATIVE_PROBE_PARAMS){.request_id=expected_id + 1};
            assert(transfer_record(&gpu, &result, true, NULL) == NV_ERR_INVALID_STATE);
            assert(submitted_pushes == prior_pushes && fatals == 1);
            break;
        }
    }
    /* Destroy only the synthetic test world, never a physical cleanup path. */
    for (unsigned i=0; i<memories; ++i) kfree(memory[i]);
    kfree(retained);
    assert(allocations == frees);
    return 0;
}
