#include "signed_clock.h"
#include "bearssl.h"
#include <string.h>

enum { PENDING = 1, ACTIVE, FAILED };
static int nonzero(const uint8_t *p, size_t n)
{
    uint8_t v = 0;
    while (n--)
        v |= *p++;
    return v != 0;
}
static uint64_t le64(const uint8_t *p)
{
    uint64_t v = 0;
    for (unsigned i = 0; i < 8; i++)
        v |= (uint64_t)p[i] << (8 * i);
    return v;
}
static int overlap(const void *a, size_t n, const void *b, size_t m)
{
    uintptr_t x = (uintptr_t)a, y = (uintptr_t)b;
    return x <= y ? y - x < n : x - y < m;
}
static int fail(cxltee_signed_clock_t *s)
{
    memset(s, 0, sizeof(*s));
    s->phase = FAILED;
    return 0;
}
static uint64_t ceiling(uint64_t n, uint64_t d)
{
    return n / d + (n % d != 0);
}

int cxltee_time_begin(cxltee_signed_clock_t *s, const cxltee_time_config_t *c,
                      const uint8_t nonce[32], const uint8_t runtime[48], const uint8_t policy[48],
                      uint64_t ticks, uint8_t request[CXLTEE_TIME_REQUEST_BYTES])
{
    if (!s || !c || !nonce || !runtime || !policy || !request)
        return 0;
    const void *p[] = {s, c, nonce, runtime, policy, request};
    const size_t n[] = {sizeof(*s), sizeof(*c), 32, 48, 48, CXLTEE_TIME_REQUEST_BYTES};
    for (unsigned i = 0; i < 6; i++)
        for (unsigned j = i + 1; j < 6; j++)
            if (overlap(p[i], n[i], p[j], n[j]))
                return 0;
    if (nonzero((const uint8_t *)s, sizeof(*s)))
        return 0;
    memset(request, 0, CXLTEE_TIME_REQUEST_BYTES);
    uint8_t point[97], one = 1;
    memcpy(point, c->authority, 97);
    if (!c->minimum_hz || c->maximum_hz < c->minimum_hz || !c->max_roundtrip_ticks ||
        c->max_age_ticks < c->max_roundtrip_ticks ||
        ceiling(c->max_age_ticks, c->minimum_hz) > 3600 || point[0] != 4 ||
        !br_ec_prime_i31.mul(point, 97, &one, 1, BR_EC_secp384r1) || !nonzero(nonce, 32) ||
        !nonzero(runtime, 48) || !nonzero(policy, 48))
        return fail(s);
    s->config = *c;
    s->sent = s->last_ticks = ticks;
    s->phase = PENDING;
    memcpy(s->request, "CTTIME01", 8);
    memcpy(s->request + 8, nonce, 32);
    memcpy(s->request + 40, runtime, 48);
    memcpy(s->request + 88, policy, 48);
    memcpy(request, s->request, CXLTEE_TIME_REQUEST_BYTES);
    return 1;
}

int cxltee_time_accept(cxltee_signed_clock_t *s, const uint8_t response[CXLTEE_TIME_RESPONSE_BYTES],
                       uint64_t ticks)
{
    static const char domain[] = "CXLTEE signed boot time v1";
    if (!s || !response || overlap(s, sizeof(*s), response, CXLTEE_TIME_RESPONSE_BYTES))
        return 0;
    if (s->phase != PENDING)
        return fail(s);
    s->phase = FAILED; /* Consume even malformed or replayed responses. */
    if (ticks < s->sent || ticks - s->sent > s->config.max_roundtrip_ticks ||
        memcmp(response, s->request, CXLTEE_TIME_REQUEST_BYTES))
        return fail(s);
    uint64_t issued = le64(response + CXLTEE_TIME_REQUEST_BYTES);
    if (!issued)
        return fail(s);
    uint8_t digest[48];
    br_sha384_context h;
    br_sha384_init(&h);
    br_sha384_update(&h, domain, sizeof domain);
    br_sha384_update(&h, response, 144);
    br_sha384_out(&h, digest);
    br_ec_public_key root = {BR_EC_secp384r1, s->config.authority, 97};
    if (!br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31, digest, 48, &root, response + 144, 96))
        return fail(s);
    s->received = s->last_ticks = ticks;
    s->issued = issued;
    s->phase = ACTIVE;
    return 1;
}

int cxltee_time_read(cxltee_signed_clock_t *s, uint64_t ticks, uint64_t *lo, uint64_t *hi)
{
    if (!s || !lo || !hi || overlap(s, sizeof(*s), lo, 8) || overlap(s, sizeof(*s), hi, 8) ||
        overlap(lo, 8, hi, 8))
        return 0;
    *lo = *hi = 0;
    if (s->phase != ACTIVE || ticks < s->last_ticks || ticks < s->received ||
        ticks - s->sent >= s->config.max_age_ticks)
        return fail(s);
    /* Delay may occur anywhere between challenge and receipt. Use the slowest
     * and fastest permitted oscillator rates, plus timestamp quantization. */
    uint64_t lower = (ticks - s->received) / s->config.maximum_hz;
    uint64_t upper = ceiling(ticks - s->sent, s->config.minimum_hz);
    if (upper == UINT64_MAX || s->issued > UINT64_MAX - upper - 1)
        return fail(s);
    *lo = s->issued + lower;
    *hi = s->issued + upper + 1;
    s->last_ticks = ticks;
    return 1;
}
