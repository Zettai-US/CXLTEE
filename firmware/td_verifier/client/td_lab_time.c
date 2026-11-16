/* SPDX-License-Identifier: MIT */
#include "td_lab_time.h"
#include "bearssl.h"
#include <string.h>
enum { WAITING = 1, READY, FAILED };
static void wipe(void *p, size_t n) {
    volatile uint8_t *b = p;
    while (n--) *b++ = 0;
}
static int any(const void *p, size_t n) {
    const uint8_t *b = p;
    uint8_t v = 0;
    while (n--) v |= *b++;
    return v != 0;
}
static int overlap(const void *a, size_t n, const void *b, size_t m) {
    uintptr_t x = (uintptr_t)a, y = (uintptr_t)b;
    return a && b && n && m && (x <= y ? y - x < n : x - y < m);
}
static uint64_t get64(const uint8_t *p) {
    uint64_t n = 0;
    for (unsigned i = 0; i < 8; ++i) n |= (uint64_t)p[i] << (8 * i);
    return n;
}
void td_lab_time_close(td_lab_time_t *s) {
    if (s) wipe(s, sizeof(*s));
}
static int fail(td_lab_time_t *s) {
    td_lab_time_close(s);
    s->phase = FAILED;
    return 0;
}
static uint64_t ceil_div(uint64_t n, uint64_t d) { return n / d + (n % d != 0); }
int td_lab_time_begin(td_lab_time_t *s, const td_lab_time_policy_t *p,
                      td_lab_monotonic_fn counter, void *ctx, const uint8_t request[136]) {
    if (!s || !p || !counter || !request || overlap(s, sizeof(*s), p, sizeof(*p)) ||
        overlap(s, sizeof(*s), request, 136) || overlap(s, sizeof(*s), ctx, 1) ||
        any(s, sizeof(*s))) return 0;
    if (p->operator_controls_vm_clock != 1 || p->authority[0] != 4 ||
        p->minimum_hz < 500000000 || p->maximum_hz > 2000000000 ||
        p->maximum_hz < p->minimum_hz || !p->admission_tick_hz || p->admission_tick_hz > 1000000000 ||
        !p->max_roundtrip_ms || p->max_roundtrip_ms > 10000 ||
        !p->max_age_seconds || p->max_age_seconds > 3600 ||
        memcmp(request, "CTTIME01", 8) || !any(request + 8, 32) ||
        !any(request + 40, 48) || !any(request + 88, 48)) return fail(s);
    s->policy = *p;
    s->counter = counter;
    s->context = ctx;
    memcpy(s->request, request, 136);
    if (!counter(ctx, &s->sent) || !s->sent) return fail(s);
    s->last = s->sent;
    s->phase = WAITING;
    return 1;
}
int td_lab_time_accept(td_lab_time_t *s, const uint8_t response[240]) {
    static const char domain[] = "CXLTEE signed boot time v1";
    if (!s || !response || overlap(s, sizeof(*s), response, 240)) return 0;
    if (s->phase != WAITING) return fail(s);
    uint64_t now;
    uint8_t hash[48];
    if (!s->counter(s->context, &now) || now < s->sent ||
        now - s->sent > s->policy.minimum_hz * s->policy.max_roundtrip_ms / 1000 ||
        memcmp(s->request, response, 136) || !get64(response + 136)) return fail(s);
    s->last = now;
    br_sha384_context h;
    br_sha384_init(&h); br_sha384_update(&h, domain, sizeof(domain));
    br_sha384_update(&h, response, 144); br_sha384_out(&h, hash);
    br_ec_public_key key = {BR_EC_secp384r1, s->policy.authority, 97};
    int valid = br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31, hash, 48, &key, response + 144, 96);
    wipe(hash, sizeof(hash));
    if (!valid) return fail(s);
    /* Count signature verification latency in the bound, too. */
    if (!s->counter(s->context, &now) || now < s->last || now < s->sent ||
        now - s->sent > s->policy.minimum_hz * s->policy.max_roundtrip_ms / 1000) return fail(s);
    s->issued = get64(response + 136);
    s->received = s->last = now;
    s->phase = READY;
    return 1;
}
static int sample(td_lab_time_t *s, uint64_t *lo, uint64_t *hi, uint64_t *ticks) {
    uint64_t now;
    if (s->phase != READY) return 0;
    if (!s->counter(s->context, &now) || now < s->last || now < s->received || now < s->sent ||
        now - s->sent > s->policy.minimum_hz * s->policy.max_age_seconds) return fail(s);
    uint64_t delta = now - s->sent;
    uint64_t lower = (now - s->received) / s->policy.maximum_hz;
    uint64_t upper = 1 + ceil_div(delta, s->policy.minimum_hz);
    if (s->issued > UINT64_MAX - upper) return fail(s);
    *lo = s->issued + lower;
    *hi = s->issued + upper;
    /* Round upward: this client must not postpone expiration by truncation. */
    *ticks = (delta / s->policy.minimum_hz) * s->policy.admission_tick_hz +
             ceil_div((delta % s->policy.minimum_hz) * s->policy.admission_tick_hz,
                       s->policy.minimum_hz);
    s->last = now;
    return 1;
}
static int outputs(td_lab_time_t *s, uint64_t *a, uint64_t *b) {
    return s && a && b && !overlap(a, 8, b, 8) &&
        !overlap(s, sizeof(*s), a, 8) && !overlap(s, sizeof(*s), b, 8) &&
        !overlap(a, 8, s->context, 1) && !overlap(b, 8, s->context, 1);
}
int td_lab_time_certificate(void *ctx, uint64_t *lo, uint64_t *hi) {
    td_lab_time_t *s = ctx;
    uint64_t ticks, lower, upper;
    if (!outputs(s, lo, hi)) return 0;
    *lo = *hi = 0;
    if (!sample(s, &lower, &upper, &ticks)) return 0;
    *lo = lower; *hi = upper;
    return 1;
}
int td_lab_time_admission(void *ctx, uint64_t *wall, uint64_t *ticks) {
    td_lab_time_t *s = ctx;
    uint64_t lower, upper, elapsed;
    if (!outputs(s, wall, ticks)) return 0;
    *wall = *ticks = 0;
    if (!sample(s, &lower, &upper, &elapsed)) return 0;
    *wall = upper; *ticks = elapsed;
    return 1;
}
