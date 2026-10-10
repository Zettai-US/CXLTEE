int main(void)
{
    unsigned fail;
    NvU8 cipher[4096], tag[16];
    memset(cipher, 0x95, sizeof(cipher)); memset(tag, 0xe3, sizeof(tag));
    for (fail = 0; fail <= 6; ++fail) {
        cxlcc_buffer_scope_t scope = {1, 0, NULL};
        cxlcc_buffer_provider_t provider = {0};
        cxlcc_buffer_view_t view;
        cxlcc_buffer_desc_t desc = {CXLCC_BUFFER_SYSMEM, 1, 1,
                                    {{1, 4096, {0}, 4096}, {2, 4096, {0}, 16}}};
        cxlcc_gpu_va_t sources[2];
        int gpu_token;
        uvm_gpu_t *gpu = (uvm_gpu_t *)&gpu_token;
        reset_native(); native_fail = fail;
        if (fail) {
            assert(cxlcc_buffer_open(&provider, &scope, &desc, &cxlcc_buffer_sysmem_ops, gpu, &view) == NV_ERR_NO_MEMORY);
            assert(frees == allocs && !scope.active);
        }
        else {
            unsigned expected[] = {61, 71, 60, 70, 81, 80};
            uvm_gpu_address_t native;
            assert(cxlcc_buffer_open(&provider, &scope, &desc, &cxlcc_buffer_sysmem_ops, gpu, &view) == NV_OK);
            assert(cxlcc_buffer_reserve(&provider, &view) == NV_OK);
            assert(cxlcc_buffer_produce(&provider, &view, cipher, tag) == NV_OK);
            assert(barriers == 2);
            assert(!memcmp(allocations[0]->bytes, cipher, 4096));
            assert(!memcmp(allocations[1]->bytes, tag, 16));
            assert(cxlcc_buffer_submit(&provider, &view, sources) == NV_OK);
            native = cxlcc_buffer_sysmem_address(sources[0]);
            assert(native.address == 0x10000 && native.is_virtual && native.is_unprotected);
            assert(native.aperture == UVM_APERTURE_MAX);
            sources[1].is_unprotected = false;
            assert(!cxlcc_buffer_sysmem_address(sources[1]).is_unprotected);
            assert(cxlcc_buffer_complete(&provider, &view) == NV_OK);
            assert(cxlcc_buffer_release(&provider, &view) == NV_OK);
            assert(frees == 2 && native_count == 6);
            assert(!memcmp(native_events, expected, sizeof(expected)));
        }
    }
    puts("PASS: 7 actual sysmem backend cases (native memory boundary shim)");
    return 0;
}
