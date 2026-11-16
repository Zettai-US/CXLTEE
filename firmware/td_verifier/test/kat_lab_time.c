/* TEST ONLY: real signatures, operator-assumed modeled VM counter. */
#include "td_lab_time.h"
#include "TEST_fpga_identity.h"
#include "bearssl.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define CHECK(x) do { ++checks; assert(x); } while (0)
static td_lab_time_t state;
static uint64_t ticks, increment;
static int failed_counter;
static int counter(void *ctx, uint64_t *out) {
    (void)ctx;
    *out = ticks;
    ticks += increment;
    return !failed_counter;
}
static void put64(uint8_t *p, uint64_t n) {
    for (unsigned i = 0; i < 8; ++i) p[i] = n >> (i * 8);
}
static uint8_t request[136], response[240];
static td_lab_time_policy_t policy;
static void sign_time(uint64_t unix_time) {
    static const char domain[] = "CXLTEE signed boot time v1";
    memcpy(response, request, 136);
    put64(response + 136, unix_time);
    uint8_t hash[48];
    br_sha384_context h;
    br_sha384_init(&h); br_sha384_update(&h, domain, sizeof(domain));
    br_sha384_update(&h, response, 144); br_sha384_out(&h, hash);
    br_ec_private_key key = {BR_EC_secp384r1, (unsigned char *)time_scalar, 48};
    CHECK(br_ecdsa_i31_sign_raw(&br_ec_prime_i31, &br_sha384_vtable, hash, &key, response + 144) == 96);
}
static void setup(void) {
    memset(&state, 0, sizeof(state));
    memset(request, 1, sizeof(request)); memcpy(request, "CTTIME01", 8);
    ticks = 1000000000; increment = 0; failed_counter = 0;
    policy = (td_lab_time_policy_t){.minimum_hz = 1000000000, .maximum_hz = 1000000000,
        .admission_tick_hz = 100000000, .max_roundtrip_ms = 1000, .max_age_seconds = 3600,
        .operator_controls_vm_clock = 1};
    memcpy(policy.authority, time_public, 97);
    sign_time(1794000000);
}
int main(void) {
    uint64_t lo, hi, elapsed;
    setup();
    CHECK(td_lab_time_begin(&state, &policy, counter, NULL, request));
    ticks += 250000000;
    CHECK(td_lab_time_accept(&state, response));
    CHECK(td_lab_time_certificate(&state, &lo, &hi));
    CHECK(lo == 1794000000 && hi == 1794000002);
    ticks += 2000000000;
    CHECK(td_lab_time_certificate(&state, &lo, &hi));
    CHECK(lo == 1794000002 && hi == 1794000004);
    CHECK(td_lab_time_admission(&state, &hi, &elapsed) && elapsed == 225000000);
    ticks -= 1;
    CHECK(!td_lab_time_certificate(&state, &lo, &hi) && !lo && !hi);
    CHECK(!td_lab_time_accept(&state, response));
    for (unsigned i = 0; i < sizeof(response); ++i) {
        setup();
        CHECK(td_lab_time_begin(&state, &policy, counter, NULL, request));
        response[i] ^= 1;
        CHECK(!td_lab_time_accept(&state, response));
        CHECK(!td_lab_time_admission(&state, &hi, &elapsed));
    }
    setup(); policy.operator_controls_vm_clock = 0;
    CHECK(!td_lab_time_begin(&state, &policy, counter, NULL, request));
    setup(); CHECK(td_lab_time_begin(&state, &policy, counter, NULL, request));
    ticks += 1000000001;
    CHECK(!td_lab_time_accept(&state, response));
    setup(); CHECK(td_lab_time_begin(&state, &policy, counter, NULL, request));
    ticks += 1; increment = UINT64_MAX;
    CHECK(!td_lab_time_accept(&state, response)); /* rollback during verification */
    setup(); CHECK(td_lab_time_begin(&state, &policy, counter, NULL, request));
    CHECK(td_lab_time_accept(&state, response));
    ticks += UINT64_C(3600000000001);
    CHECK(!td_lab_time_certificate(&state, &lo, &hi) && !lo && !hi);
    setup(); sign_time(UINT64_MAX);
    CHECK(td_lab_time_begin(&state, &policy, counter, NULL, request));
    CHECK(td_lab_time_accept(&state, response));
    CHECK(!td_lab_time_certificate(&state, &lo, &hi));
    setup(); CHECK(td_lab_time_begin(&state, &policy, counter, NULL, request));
    failed_counter = 1;
    CHECK(!td_lab_time_accept(&state, response));
    setup(); CHECK(td_lab_time_begin(&state, &policy, counter, NULL, request));
    CHECK(td_lab_time_accept(&state, response));
    td_lab_time_t before = state;
    CHECK(!td_lab_time_certificate(&state, &state.sent, &hi));
    CHECK(!memcmp(&state, &before, sizeof(state)));
    td_lab_time_close(&state);
    memset(&before, 0, sizeof(before));
    CHECK(!memcmp(&state, &before, sizeof(state)));
    printf("Operator-lab TD clock: %u checks PASS; signed UTC, modeled trusted VM counter; NOT production trusted time\n", checks);
    return 0;
}
