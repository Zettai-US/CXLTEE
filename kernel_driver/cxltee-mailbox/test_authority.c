/* SPDX-License-Identifier: MIT */
#include "authority.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define CHECK(x) do { ++checks; assert(x); } while (0)
static void put64(unsigned char *p, ctmb_u64 v) {
    for (unsigned i = 0; i < 8; ++i) p[i] = v >> (8 * i);
}
static void put32(unsigned char *p, unsigned v) {
    for (unsigned i = 0; i < 4; ++i) p[i] = v >> (8 * i);
}
static size_t prepare(struct cta_state *s, unsigned kind, unsigned char reply[CTA_MAX_REPLY]) {
    unsigned char body[CTA_TD_REQUEST], packet[CTA_MAX_REQUEST];
    size_t n = sizeof(packet), bytes = kind == CTA_TIME ? CTA_TIME_REPLY : CTA_TD_REPLY;
    memset(body, 0xa5, sizeof(body));
    if (kind == CTA_TIME) memcpy(body, "CTTIME01", 8);
    else { put64(body, 7); body[248] = 4; }
    CHECK(cta_begin(s, kind, body, kind == CTA_TIME ? CTA_TIME_REQUEST : CTA_TD_REQUEST) == 0);
    CHECK(cta_read(s, packet, &n) == 0);
    CHECK(n == CTA_HEADER + (kind == CTA_TIME ? CTA_TIME_REQUEST : CTA_TD_REQUEST));
    CHECK(!memcmp(packet + CTA_HEADER, body, n - CTA_HEADER));
    memcpy(reply, packet, CTA_HEADER);
    put32(reply + 12, bytes);
    memset(reply + CTA_HEADER, 0xa5, bytes);
    if (kind == CTA_TIME) {
        memcpy(reply + CTA_HEADER, body, CTA_TIME_REQUEST);
        put64(reply + CTA_HEADER + 136, 1770000000);
    } else {
        memcpy(reply + CTA_HEADER, "CTLAB001", 8);
        memcpy(reply + CTA_HEADER + 8, body, 8);
        memcpy(reply + CTA_HEADER + 16, body + 136, 64);
        put64(reply + CTA_HEADER + 80, 1770000000);
        put64(reply + CTA_HEADER + 88, 1770000100);
        put64(reply + CTA_HEADER + 96, 1);
        put64(reply + CTA_HEADER + 104, 0);
    }
    return CTA_HEADER + bytes;
}
static void erased(const struct cta_state *s) {
    CHECK(!s->kind && !s->reply_length && !s->request_length);
    for (size_t i = 0; i < sizeof(s->request); ++i) CHECK(!s->request[i]);
    for (size_t i = 0; i < sizeof(s->reply); ++i) CHECK(!s->reply[i]);
}
int main(void) {
    unsigned char packet[CTA_MAX_REPLY], old[CTA_MAX_REPLY], output[CTA_MAX_REQUEST];
    for (unsigned kind = CTA_TIME; kind <= CTA_TD; ++kind) {
        struct cta_state s = {0};
        size_t n = prepare(&s, kind, packet), capacity = sizeof(output);
        CHECK(cta_reply(&s, packet, n) == 0);
        CHECK(cta_take(&s, output, &capacity) == 0);
        CHECK(capacity == n - CTA_HEADER);
        CHECK(!memcmp(output, packet + CTA_HEADER, capacity));
        CHECK(s.phase == CTA_IDLE && s.sequence == 1);
        erased(&s);
        memcpy(old, packet, n);
        prepare(&s, kind, packet);
        CHECK(s.sequence == 2);
        CHECK(cta_reply(&s, old, n) != 0); /* Prior valid reply cannot satisfy fresh request. */
        CHECK(s.phase == CTA_FAILED);
        erased(&s);
        for (size_t len = 0; len <= CTA_MAX_REPLY + 1; ++len) {
            if (len == n) continue;
            s = (struct cta_state){0};
            prepare(&s, kind, packet);
            CHECK(cta_reply(&s, packet, len) != 0);
            CHECK(s.phase == CTA_FAILED);
        }
        /* Mutate every envelope/binding byte. Signature bytes are intentionally
         * opaque here; actual bootstrap verifies them, never this courier. */
        for (size_t i = 0; i < CTA_HEADER + (kind == CTA_TIME ? 136u : 80u); ++i) {
            s = (struct cta_state){0};
            prepare(&s, kind, packet);
            packet[i] ^= 1;
            CHECK(cta_reply(&s, packet, n) != 0);
            CHECK(s.phase == CTA_FAILED);
        }
        s = (struct cta_state){0};
        prepare(&s, kind, packet);
        CHECK(cta_reply(&s, packet, n) == 0);
        CHECK(cta_reply(&s, packet, n) != 0); /* Duplicate invalidates even unclaimed result. */
        capacity = sizeof(output);
        CHECK(cta_take(&s, output, &capacity) != 0 && !capacity);
        s = (struct cta_state){0};
        prepare(&s, kind, packet);
        cta_abort(&s); /* Cancellation, owner loss, timeout or removal. */
        CHECK(cta_reply(&s, packet, n) != 0);
        erased(&s);
    }
    for (size_t n = 0; n < CTA_TD_REQUEST + 1; ++n) {
        struct cta_state s = {0};
        memset(output, 0, sizeof(output));
        CHECK(cta_begin(&s, CTA_TD, output, n) != 0); /* Short-circuit parser must not overread. */
        CHECK(s.phase == CTA_FAILED);
    }
    struct cta_state s = {0};
    memset(output, 1, sizeof(output)); memcpy(output, "CTTIME01", 8);
    CHECK(cta_begin(&s, CTA_TIME, output, CTA_TIME_REQUEST) == 0);
    size_t cap = 1;
    CHECK(cta_read(&s, packet, &cap) == CTMB_CAPACITY && !cap);
    CHECK(s.phase == CTA_QUEUED);
    CHECK(cta_reply(&s, packet, sizeof(packet)) != 0); /* Reply before request delivery. */
    s = (struct cta_state){.sequence = ~(ctmb_u64)0};
    CHECK(cta_begin(&s, CTA_TIME, output, CTA_TIME_REQUEST) != 0);
    CHECK(s.phase == CTA_FAILED && s.sequence == ~(ctmb_u64)0);
    s = (struct cta_state){0};
    size_t n = prepare(&s, CTA_TD, packet);
    put64(packet + CTA_HEADER + 88, 1770003601);
    CHECK(cta_reply(&s, packet, n) != 0);
    s = (struct cta_state){0};
    n = prepare(&s, CTA_TIME, packet);
    CHECK(cta_reply(&s, packet, n) == 0);
    cap = 1;
    CHECK(cta_take(&s, output, &cap) != 0 && !cap && s.phase == CTA_FAILED);
    printf("public authority transport: %u checks PASS (no signature or physical claim)\n", checks);
    return 0;
}
