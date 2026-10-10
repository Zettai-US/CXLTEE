static void verify_source_free(uvm_mem_t *mem)
{
    cxlcc_buffer_provider_t *p = p1_source_scope.active;
    if (p && (p->cookies[0] == mem || p->cookies[1] == mem)) {
        assert(!p->reserved || (p->state == CXLCC_BUFFER_COMPLETE && verified_readback));
        assert(!mem->cpu && !mem->gpu);
    }
}

int main(void)
{
    unsigned i, cases = 0;
    ce_t ce = {ce_decrypt, ce_encrypt};
    parent_t parent = {&ce};
    uvm_gpu_t gpu = {&parent, NULL};
    before_free = verify_source_free;
    /* All fourteen native alloc/map boundaries before reservation. */
    for (i = 1; i <= 14; ++i) {
        cxlcc_p1_lease_t lease = {0};
        reset_native(); native_fail = i;
        assert(p1_transfer(&gpu, &lease) == NV_ERR_NO_MEMORY);
        assert(!p1_quarantine && !p1_source_scope.active && frees == allocs);
        assert(!lease.reservations && !lease.submissions && !module_refs && !fatals);
        cases++;
    }
    for (i = FAIL_NONE; i <= FAIL_COMPARE; ++i) {
        cxlcc_p1_lease_t lease = {0};
        NV_STATUS status;
        reset_native(); worker_fail = i;
        reservations = submissions = returns = ended = tracks = module_refs = fatals = generations = 0;
        verified_readback = false;
        status = p1_transfer(&gpu, &lease);
        assert(lease.reservations == reservations && reservations <= 1);
        assert(lease.submissions == submissions && submissions <= 1);
        if (i == FAIL_NONE) {
            assert(status == NV_OK && lease.verified && lease.stage == CXLCC_P1_VERIFIED);
            assert(reservations == 1 && submissions == 1 && returns == 1 && ended == 2);
            assert(frees == 5 && !p1_quarantine && !p1_source_scope.active);
        }
        else if (i == FAIL_PUSH) {
            assert(status != NV_OK && frees == 5 && !p1_quarantine && !p1_source_scope.active);
        }
        else {
            unsigned j;
            assert(status != NV_OK && !lease.verified && lease.stage == CXLCC_P1_QUARANTINED);
            assert(p1_quarantine && p1_source_scope.active == &p1_quarantine->source);
            assert(p1_quarantine->source.state == CXLCC_BUFFER_QUARANTINED);
            assert(!frees && module_refs == 1 && fatals == 1);
            assert(allocations[0]->gpu && allocations[1]->gpu);
            assert(cxlcc_buffer_release(&p1_quarantine->source, &p1_quarantine->source_view) == NV_ERR_INVALID_STATE);
            /* Destroy the fake world after assertions. Not a production reset
             * or a claimed DMA-stop proof, and not via provider release. */
            for (j = 0; j < 8; ++j) { free(allocations[j]); allocations[j] = NULL; }
            free(p1_quarantine); p1_quarantine = NULL; p1_source_scope.active = NULL;
        }
        cases++;
    }
    printf("PASS: %u actual P1 worker cases (native/crypto boundary shims, no GPU)\n", cases);
    return 0;
}
