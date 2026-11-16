#include "td_native_flow.h"
#include <string.h>
static int overlap(const void *a, size_t n, const void *b, size_t m)
{
    uintptr_t x = (uintptr_t)a, y = (uintptr_t)b;
    return x <= y ? y - x < n : x - y < m;
}
static cc_status_t quarantine(td_native_flow_t *f, cc_status_t status)
{
    f->phase = TD_NATIVE_FLOW_QUARANTINED;
    f->ops.quarantine(f->ops.ctx, &f->active);
    td_rm_client_close(f->client);
    return status;
}
cc_status_t td_native_flow_init(td_native_flow_t *f, td_rm_client_t *client, uint64_t cookie,
                                uint64_t generation, const td_native_flow_ops_t *ops)
{
    if (!f || !client || !ops)
        return CC_ERR_NULL;
    if (overlap(f, sizeof(*f), client, sizeof(*client)) ||
        overlap(f, sizeof(*f), ops, sizeof(*ops)))
        return CC_ERR_UNSUPPORTED;
    const uint8_t *p = (const uint8_t *)f;
    uint8_t v = 0;
    for (size_t i = 0; i < sizeof(*f); i++)
        v |= p[i];
    if (v || client->phase != TD_RM_READY || !cookie || !generation || !ops->acquire ||
        !ops->submit || !ops->completed || !ops->drain || !ops->release || !ops->quarantine ||
        !ops->max_polls)
        return CC_ERR_STATE;
    f->client = client;
    f->cookie = cookie;
    f->generation = generation;
    f->ops = *ops;
    f->phase = TD_NATIVE_FLOW_READY;
    return CC_OK;
}
cc_status_t td_native_flow_run(td_native_flow_t *f, const td_rm_native_reservation_t *d)
{
    if (!f || !d)
        return CC_ERR_NULL;
    if (overlap(f, sizeof(*f), d, sizeof(*d)))
        return CC_ERR_UNSUPPORTED;
    if (f->phase != TD_NATIVE_FLOW_READY)
        return CC_ERR_STATE;
    if (overlap(f->client, sizeof(*f->client), d, sizeof(*d)))
        return CC_ERR_UNSUPPORTED;
    if (!d->reservation || d->reservation <= f->last_reservation || d->length != 4096)
        return CC_ERR_STATE;
    f->active = *d;
    f->last_reservation = d->reservation;
    f->phase = TD_NATIVE_FLOW_BUSY;
    cc_status_t status = f->ops.acquire(f->ops.ctx, &f->active);
    if (status != CC_OK)
        return quarantine(f, status);
    td_rm_native_reply_t reply = {0};
    status = td_rm_client_reserve_native(f->client, f->cookie, f->generation, &f->active, &reply);
    if (status != CC_OK)
        return quarantine(f, status);
    int ready = 0;
    for (uint32_t poll = 0; poll < f->ops.max_polls; poll++) {
        status = td_rm_client_native_result(f->client, f->cookie, f->generation,
                                            f->active.reservation, &reply);
        if (status != CC_OK)
            return quarantine(f, status);
        if (reply.status == TD_RM_NATIVE_SUCCESS) {
            ready = 1;
            break;
        }
    }
    if (!ready)
        return quarantine(f, CC_ERR_STATE);
    status = f->ops.submit(f->ops.ctx, &f->active); /* No retry after ambiguity. */
    if (status != CC_OK)
        return quarantine(f, status);
    ready = 0;
    for (uint32_t poll = 0; poll < f->ops.max_polls; poll++) {
        int result = f->ops.completed(f->ops.ctx, &f->active);
        if (result < 0 || result > 1)
            return quarantine(f, CC_ERR_AUTH);
        if (result == 1) {
            ready = 1;
            break;
        }
    }
    if (!ready)
        return quarantine(f, CC_ERR_STATE);
    status = f->ops.drain(f->ops.ctx, &f->active);
    if (status != CC_OK)
        return quarantine(f, status);
    status = td_rm_client_native_ack_result(f->client, f->cookie, f->generation,
                                            f->active.reservation, &reply);
    if (status != CC_OK)
        return quarantine(f, status);
    f->ops.release(f->ops.ctx, &f->active);
    memset(&f->active, 0, sizeof f->active);
    f->phase = TD_NATIVE_FLOW_READY;
    return CC_OK;
}
