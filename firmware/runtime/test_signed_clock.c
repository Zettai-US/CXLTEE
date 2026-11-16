/* Synthetic public signatures; no device or deployment key involved. */
#include "TEST_time_vectors.h"
#include "signed_clock.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static cxltee_signed_clock_t state;
static cxltee_time_config_t config;
static uint8_t request[136];
static void begin(void)
{
    memset(&state, 0, sizeof state);
    memset(&config, 0, sizeof config);
    memcpy(config.authority, authority, 97);
    config.minimum_hz = 99;
    config.maximum_hz = 101;
    config.max_roundtrip_ticks = 1000;
    config.max_age_ticks = 9900;
    assert(cxltee_time_begin(&state, &config, reply + 8, reply + 40, reply + 88, 100, request));
    assert(!memcmp(request, reply, 136));
}
int main(void)
{
    uint64_t lo = 0, hi = 0;
    begin();
    assert(cxltee_time_accept(&state, reply, 199));
    assert(cxltee_time_read(&state, 199, &lo, &hi) && lo == 1800000000 && hi == 1800000002);
    assert(cxltee_time_read(&state, 300, &lo, &hi) && lo == 1800000001 && hi == 1800000004);
    assert(!cxltee_time_read(&state, 299, &lo, &hi) && !lo && !hi);
    assert(!cxltee_time_read(&state, 301, &lo, &hi));
    begin();
    assert(!cxltee_time_accept(&state, reply, 1101));
    assert(!cxltee_time_accept(&state, reply, 200)); /* Failed attempt consumed. */
    begin();
    assert(!cxltee_time_accept(&state, reply, 99));
    begin();
    assert(cxltee_time_accept(&state, reply, 200));
    assert(!cxltee_time_accept(&state, reply, 201)); /* Same-boot replay. */
    begin();
    assert(cxltee_time_accept(&state, reply, 200));
    assert(cxltee_time_read(&state, 9999, &lo, &hi));
    assert(!cxltee_time_read(&state, 10000, &lo, &hi));
    begin();
    assert(cxltee_time_accept(&state, reply, 200));
    cxltee_signed_clock_t before = state;
    assert(!cxltee_time_read(&state, 210, &lo, &lo) && !memcmp(&state, &before, sizeof state));
    /* Every wire byte is signature/binding protected. */
    for (unsigned i = 0; i < sizeof reply; i++) {
        uint8_t corrupt[sizeof reply];
        memcpy(corrupt, reply, sizeof reply);
        corrupt[i] ^= 1;
        begin();
        assert(!cxltee_time_accept(&state, corrupt, 200));
        assert(!cxltee_time_read(&state, 201, &lo, &hi));
    }
    begin();
    assert(!cxltee_time_begin(&state, &config, reply + 8, reply + 40, reply + 88, 100, request));
    memset(&state, 0, sizeof state);
    config.minimum_hz = 0;
    assert(!cxltee_time_begin(&state, &config, reply + 8, reply + 40, reply + 88, 100, request));
    begin();
    assert(cxltee_time_accept(&state, overflow_reply, 200));
    assert(!cxltee_time_read(&state, 200, &lo, &hi) && !lo && !hi);
    puts("Signed clock: 240 wire mutations, "
         "signature/binding/replay/latency/rollback/expiry/overflow cases PASS");
}
