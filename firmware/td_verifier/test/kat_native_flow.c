/* Hosted sequencing/fault-injection test; GPU/transport are modeled. */
#include "td_native_flow.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static td_native_flow_t flow;
static td_rm_client_t client;
static unsigned step, fail_at, quarantined, released, closed, submits, acks;
static int never_ready, never_complete;
static cc_status_t event(unsigned expected)
{
    assert(++step == expected);
    return fail_at == expected ? CC_ERR_INTERNAL : CC_OK;
}
static cc_status_t acquire(void *ctx, const td_rm_native_reservation_t *d)
{
    (void)ctx;
    assert(d->reservation);
    return event(1);
}
cc_status_t td_rm_client_reserve_native(td_rm_client_t *c, uint64_t cookie, uint64_t generation,
                                        const td_rm_native_reservation_t *d,
                                        td_rm_native_reply_t *r)
{
    assert(c == &client && cookie == 3 && generation == 4);
    (void)d;
    r->status = TD_RM_NATIVE_QUEUED;
    return event(2);
}
static cc_status_t publish(void *ctx, const td_rm_native_reservation_t *d,
                            const uint8_t *record)
{
    (void)ctx; (void)d;
    assert(record == NULL);
    return event(3); /* Cannot publish before RESERVE. */
}
cc_status_t td_rm_client_native_result(td_rm_client_t *c, uint64_t cookie, uint64_t generation,
                                       uint64_t id, td_rm_native_reply_t *r)
{
    (void)c;
    (void)cookie;
    (void)generation;
    (void)id;
    if (never_ready) {
        assert(step >= 3);
        step = 4;
        r->status = TD_RM_NATIVE_PENDING;
        return CC_OK;
    }
    r->status = TD_RM_NATIVE_SUCCESS;
    return event(4);
}
static cc_status_t submit(void *ctx, const td_rm_native_reservation_t *d)
{
    (void)ctx;
    (void)d;
    submits++;
    return event(5);
}
static int completed(void *ctx, const td_rm_native_reservation_t *d)
{
    (void)ctx;
    (void)d;
    if (never_complete) {
        step = 6;
        return 0;
    }
    return event(6) == CC_OK ? 1 : -1;
}
static cc_status_t drain(void *ctx, const td_rm_native_reservation_t *d)
{
    (void)ctx;
    (void)d;
    return event(7);
}
cc_status_t td_rm_client_native_ack_result(td_rm_client_t *c, uint64_t cookie, uint64_t generation,
                                           uint64_t id, td_rm_native_reply_t *r)
{
    (void)c;
    (void)cookie;
    (void)generation;
    (void)id;
    acks++;
    r->status = TD_RM_NATIVE_ACKED;
    return event(8);
}
static void release(void *ctx, const td_rm_native_reservation_t *d)
{
    (void)ctx;
    (void)d;
    assert(event(9) == CC_OK);
    released++;
}
static void quarantine(void *ctx, const td_rm_native_reservation_t *d)
{
    (void)ctx;
    assert(d->reservation && flow.phase == TD_NATIVE_FLOW_QUARANTINED);
    quarantined++;
}
void td_rm_client_close(td_rm_client_t *c)
{
    assert(c == &client);
    closed++;
}
static const td_native_flow_ops_t ops = {acquire, submit,     completed, drain,
                                         release, quarantine, NULL,      3, publish};
/* This unit tests sequencing only; the composed runtime test links real crypto. */
cc_status_t cc_session_seal_ingress(cc_session_t *s, uint64_t n, const uint8_t h[128],
                                    const uint8_t p[4096], uint8_t r[4352])
{ (void)s; (void)n; (void)h; (void)p; (void)r; assert(0); return CC_ERR_INTERNAL; }
static void setup(void)
{
    memset(&flow, 0, sizeof flow);
    memset(&client, 0, sizeof client);
    client.phase = TD_RM_READY;
    step = fail_at = quarantined = released = closed = submits = acks = 0;
    never_ready = never_complete = 0;
    assert(td_native_flow_init(&flow, &client, 3, 4, &ops) == CC_OK);
}
int main(void)
{
    td_rm_native_reservation_t d = {.reservation = 1, .length = 4096};
    setup();
    assert(td_native_flow_run(&flow, &d) == CC_OK);
    assert(step == 9 && released == 1 && submits == 1 && acks == 1 && !quarantined);
    assert(td_native_flow_run(&flow, &d) != CC_OK && submits == 1); /* No ID reuse. */
    d.reservation = 2;
    step = 0;
    assert(td_native_flow_run(&flow, &d) == CC_OK);
    assert(released == 2 && submits == 2 && acks == 2);
    for (unsigned failure = 1; failure <= 8; failure++) {
        setup();
        fail_at = failure;
        assert(td_native_flow_run(&flow, &d) != CC_OK);
        assert(quarantined == 1 && closed == 1 && !released && submits <= 1);
        assert(flow.active.reservation == d.reservation); /* Retain lease metadata. */
        assert(td_native_flow_run(&flow, &d) != CC_OK && quarantined == 1);
        if (failure < 8)
            assert(!acks);
    }
    setup();
    never_ready = 1;
    assert(td_native_flow_run(&flow, &d) != CC_OK);
    assert(!submits && !acks && !released && quarantined == 1);
    setup();
    never_complete = 1;
    assert(td_native_flow_run(&flow, &d) != CC_OK);
    assert(submits == 1 && !acks && !released && quarantined == 1);
    setup();
    assert(td_native_flow_run(&flow, &flow.active) == CC_ERR_UNSUPPORTED && !step);
    puts("Native flow sequencing, eight failure points, poll timeouts and no premature release: "
         "PASS (modeled backend)");
}
