int main(void)
{
    struct file fd = {1};
    UVM_TEST_CXLCC_P1_PARAMS params;
    memset(&params, 0xff, sizeof(params));
    assert(uvm_cxlcc_p1_ioctl(&fd, (unsigned long)&params) == 0);
    assert(params.rmStatus == global_status && params.verified == 0);
    assert(params.stage == 6 && params.reservations == 1 && params.submissions == 1);
    assert(handler_calls == 1);
    /* A forged success flag must also be cleared on the invalid-FD path. */
    fd.initialized = 0;
    memset(&params, 0xff, sizeof(params));
    assert(uvm_cxlcc_p1_ioctl(&fd, (unsigned long)&params) == 0);
    assert(params.rmStatus == NV_ERR_ILLEGAL_ACTION && params.verified == 0);
    assert(params.stage == 0 && params.reservations == 0 && params.submissions == 0);
    assert(handler_calls == 1);
    copy_fails = 1;
    assert(uvm_cxlcc_p1_ioctl(&fd, (unsigned long)&params) == -EFAULT);
    copy_fails = 2;
    assert(uvm_cxlcc_p1_ioctl(&fd, (unsigned long)&params) == -EFAULT);
    puts("PASS: 4 ioctl replay/copy-error cases (synthetic kernel boundaries)");
    return 0;
}
