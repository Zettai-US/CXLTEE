#include "native_rm_binding.h"

static void wipe(void *memory, size_t length)
{
    volatile uint8_t *p = memory;
    while (length--) *p++ = 0u;
}

static int same_key(const uint8_t a[32], const uint8_t b[32])
{
    volatile uint8_t difference = 0u;
    for (unsigned i = 0u; i < 32u; ++i)
        difference = (uint8_t)(difference | (a[i] ^ b[i]));
    return difference == 0u;
}

static cc_status_t fail_closed(cc_session_t *gpu,
                               const cxltee_native_io_t *io,
                               cc_status_t status)
{
    /* This command requests cancellation but is not a drain acknowledgement.
     * The runtime owner must retain mappings and invoke its terminal hardware
     * teardown path before any key/session reuse. */
    (void)cxltee_native_revoke(io);
    cc_session_close(gpu);
    gpu->state = CC_SESSION_FAILED;
    return status;
}

cc_status_t cxltee_native_bind_rm_h2d(cc_session_t *gpu,
                                      const cxltee_native_io_t *io,
                                      uint64_t cookie, uint64_t generation,
                                      uint64_t native_session,
                                      const uint8_t rm_keyout[32])
{
    if (!gpu || !io || !rm_keyout || !io->mmio.read32 ||
        !io->mmio.write32 || !io->mmio.fence || !io->mmio.max_polls)
        return CC_ERR_NULL;
    if (!cookie || !generation || !native_session)
        return CC_ERR_STATE;

    cc_rm_channel_material_t channel = {0};
    cc_status_t status = cc_session_rm_channel(gpu, cookie, generation,
                                               &channel);
    if (status != CC_OK) {
        wipe(&channel, sizeof channel);
        return fail_closed(gpu, io, status);
    }
    if (!same_key(channel.h2d, rm_keyout)) {
        wipe(&channel, sizeof channel);
        return fail_closed(gpu, io, CC_ERR_AUTH);
    }
    status = cc_session_rm_pin_channel(gpu, cookie, generation);
    if (status != CC_OK) {
        wipe(&channel, sizeof channel);
        return fail_closed(gpu, io, status);
    }

    cxltee_native_status_t installed = cxltee_native_install(io, generation,
                                                               native_session,
                                                               channel.h2d);
    wipe(&channel, sizeof channel);
    if (installed != CXLTEE_NATIVE_OK)
        return fail_closed(gpu, io, CC_ERR_INTERNAL);
    return CC_OK;
}
