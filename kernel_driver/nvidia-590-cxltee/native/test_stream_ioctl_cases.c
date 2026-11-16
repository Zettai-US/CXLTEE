int main(void)
{
    struct file file = {1};
    CXLTEE_NATIVE_PROBE_PARAMS sample = {0};
    NvU8 page[4096]; memset(page, 0x63, sizeof(page));
    CXLTEE_NATIVE_STREAM_PARAMS q = {.records=1, .samples_ptr=(NvU64)(size_t)&sample,
                                    .input_page_ptr=(NvU64)(size_t)page};
    const CXLTEE_NATIVE_STREAM_PARAMS valid = q;
    unsigned long arg = (unsigned long)&q;
    assert(sizeof(q) == 64 && sizeof(sample) == 104);
    assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EACCES);
    authorized=false; assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EPERM); authorized=true;
    tdx_guest=false; assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EPERM); tdx_guest=true;
    uvm_cxltee_native_stream=false; assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EPERM); uvm_cxltee_native_stream=true;
    uvm_cxltee_native_probe=false; assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EPERM); uvm_cxltee_native_probe=true;
    g_uvm_global.conf_computing_enabled=false; assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EPERM); g_uvm_global.conf_computing_enabled=true;
    file.live=0; assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EPERM); file.live=1;
    for (unsigned invalid=0; invalid<8; ++invalid) {
        q=valid;
        switch (invalid) {
            case 0:q.records=0;break;
            case 1:q.records=4097;break;
            case 2:q.samples_ptr++;break;
            case 3:q.batch_id=1;break;
            case 4:q.reserved=1;break;
            case 5:q.observed_records=1;break;
            case 6:q.completed_records=1;break;
            case 7:q.rmStatus=1;break;
        }
        assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EINVAL);
    }
    q=valid;interrupt_lock=true;
    assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EINTR);interrupt_lock=false;
    assert(!reserves && !gpu_decrypts && allocations == frees);
    ce_hal_t hal = {ce_decrypt, ce_encrypt};
    parent_t parent = {&hal, (void *)2};
    uvm_gpu_t gpu = {&parent, NULL};
    saved_result.request_id=7;
    assert(transfer(&gpu, &saved_result) == NV_OK);probe_used=true;
    for (unsigned i=0; i<2; ++i) {
        next_record();q=valid;
        assert(uvm_cxltee_native_stream_ioctl(&file, arg) == 0);
        assert(!q.rmStatus && q.batch_id == expected_id && q.completed_records == 1 && q.observed_records == 1);
        assert(sample.request_id == expected_id && sample.verified && sample.stage == CXLTEE_PROBE_ACKED);
        assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EINVAL); /* output cannot be replayed as a command */
    }
    q=valid;((NvU8 *)&q.gpu_uuid)[0]=1;
    assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EACCES);
    q=valid;retained->last_reservation=~(NvU64)0;
    assert(uvm_cxltee_native_stream_ioctl(&file, arg) == -EOVERFLOW);
    assert(binds == 1 && module_refs == 1 && !fatals);
    for (unsigned i=0; i<memories; ++i) kfree(memory[i]);
    kfree(retained);assert(allocations == frees);
    puts("PASS: actual bounded ioctl validation and qualification gates, modeled OS boundaries");
    return 0;
}
