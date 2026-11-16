#include "td_profile.h"
#include <string.h>
#if defined(__riscv)
#include "platform.h"
#endif
/* Public phase codes only: no nonce, counter value, key, or response bytes.
 * Runtime's ordinary failure handler retains its enclosing TD_READY phase. */
static void clock_checkpoint(unsigned phase)
{
#if defined(__riscv)
    *(volatile uint32_t *)(uintptr_t)(CXLTEE_TRUST_BASE + UINT64_C(0x30)) =
        UINT32_C(0xb1000000) | phase;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
#else
    (void)phase;
#endif
}
static cxltee_signed_clock_t clock_state;
static int (*read_counter)(void *, uint64_t *);
static void *counter_context;
static int started;
void cxltee_runtime_clock_close(void)
{
    memset(&clock_state, 0, sizeof clock_state);
    read_counter = NULL;
    counter_context = NULL;
    started = 1;
}

int cxltee_td_policy_load(td_admission_policy_t *p)
{
    if (!p)
        return 0;
    memset(p, 0, sizeof(*p));
    uint8_t digest[48];
    if (td_admission_policy_digest(&cxltee_td_deployment.policy, digest) != TD_ADMISSION_OK)
        return 0;
    *p = cxltee_td_deployment.policy;
    return 1;
}
int cxltee_runtime_clock_start(const cc_platform_t *p, const uint8_t runtime[48],
                               int (*counter)(void *, uint64_t *), void *ctx)
{
    if (started || !p || !p->random || !p->send_recv || !runtime || !counter)
        return 0;
    started = 1;
    uint8_t nonce[32], digest[48], request[CXLTEE_TIME_REQUEST_BYTES],
        response[CXLTEE_TIME_RESPONSE_BYTES];
    uint64_t ticks;
    size_t n = sizeof response;
    clock_checkpoint(1);
    if (td_admission_policy_digest(&cxltee_td_deployment.policy, digest) != TD_ADMISSION_OK)
        return 0;
    clock_checkpoint(2);
    if (p->random(p->ctx, nonce, sizeof nonce) != CC_OK)
        return 0;
    clock_checkpoint(3);
    if (!counter(ctx, &ticks))
        return 0;
    clock_checkpoint(4);
    if (!cxltee_time_begin(&clock_state, &cxltee_td_deployment.clock, nonce, runtime, digest, ticks,
                           request))
        return 0;
    clock_checkpoint(5);
    if (p->send_recv(p->ctx, request, sizeof request, response, &n) != CC_OK ||
        n != sizeof response)
        return 0;
    clock_checkpoint(6);
    if (!counter(ctx, &ticks) || !cxltee_time_accept(&clock_state, response, ticks))
        return 0;
    read_counter = counter;
    counter_context = ctx;
    return 1;
}
int cxltee_runtime_clock_window(uint64_t *lo, uint64_t *hi, uint64_t *ticks)
{
    if (!lo || !hi || !ticks || lo == hi || lo == ticks || hi == ticks)
        return 0;
    *lo = *hi = *ticks = 0;
    if (!read_counter || !read_counter(counter_context, ticks) ||
        !cxltee_time_read(&clock_state, *ticks, lo, hi)) {
        read_counter = NULL;
        *lo = *hi = *ticks = 0;
        return 0;
    }
    return 1;
}
int cxltee_runtime_trusted_clock(uint64_t *wall, uint64_t *ticks)
{
    /* Legacy exact-time callers must not silently discard uncertainty. */
    if (wall)
        *wall = 0;
    if (ticks)
        *ticks = 0;
    return 0;
}
