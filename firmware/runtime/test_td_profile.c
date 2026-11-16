#include "TEST_profile_vectors.h"
#include "td_profile.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint64_t counter_value = 100;
static unsigned sends;
static int counter(void *ctx, uint64_t *ticks)
{
    (void)ctx;
    *ticks = counter_value;
    counter_value += 99;
    return 1;
}
static cc_status_t random_bytes(void *ctx, uint8_t *out, size_t n)
{
    (void)ctx;
    assert(n == 32);
    for (unsigned i = 0; i < 32; i++)
        out[i] = (uint8_t)i;
    return CC_OK;
}
static cc_status_t courier(void *ctx, const uint8_t *in, size_t n, uint8_t *out, size_t *m)
{
    (void)ctx;
    sends++;
    assert(n == 136 && !memcmp(in, response, 136) && *m == 240);
    memcpy(out, response, 240);
    *m = 240;
    return CC_OK;
}
int main(void)
{
    td_admission_policy_t p;
    uint8_t digest[48];
    uint64_t lo = 1, hi = 1, ticks = 1;
    assert(!cxltee_runtime_clock_window(&lo, &hi, &ticks) && !lo && !hi && !ticks);
    assert(cxltee_td_policy_load(&p));
    assert(td_admission_policy_digest(&p, digest) == TD_ADMISSION_OK);
    assert(!memcmp(digest, response + 88, 48));
    cc_platform_t platform = {.random = random_bytes, .send_recv = courier};
    assert(cxltee_runtime_clock_start(&platform, response + 40, counter, NULL));
    assert(cxltee_runtime_clock_window(&lo, &hi, &ticks));
    assert(lo == 1800000000 && hi == 1800000003 && ticks == 298);
    assert(!cxltee_runtime_clock_start(&platform, response + 40, counter, NULL) && sends == 1);
    counter_value = 10000;
    assert(!cxltee_runtime_clock_window(&lo, &hi, &ticks) && !lo && !hi && !ticks);
    counter_value = 400;
    assert(!cxltee_runtime_clock_window(&lo, &hi, &ticks));
    puts("Generated TD profile + actual policy digest + signed clock startup/expiry: PASS (TEST "
         "authority)");
}
