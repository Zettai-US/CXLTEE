/* SPDX-License-Identifier: MIT */
#include "authority.h"
#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <string.h>
#endif
static ctmb_u64 get64(const ctmb_u8 *p) {
    ctmb_u64 v = 0;
    unsigned i;
    for (i = 0; i < 8; ++i) v |= (ctmb_u64)p[i] << (8 * i);
    return v;
}
static ctmb_u32 get32(const ctmb_u8 *p) {
    return (ctmb_u32)p[0] | (ctmb_u32)p[1] << 8 | (ctmb_u32)p[2] << 16 |
           (ctmb_u32)p[3] << 24;
}
static void put64(ctmb_u8 *p, ctmb_u64 v) {
    unsigned i;
    for (i = 0; i < 8; ++i) p[i] = v >> (8 * i);
}
static void put32(ctmb_u8 *p, ctmb_u32 v) {
    unsigned i;
    for (i = 0; i < 4; ++i) p[i] = v >> (8 * i);
}
static int any(const ctmb_u8 *p, size_t n) {
    ctmb_u8 v = 0;
    while (n--) v |= *p++;
    return v != 0;
}
static void clear(struct cta_state *s) {
    memset(s->request, 0, sizeof(s->request));
    memset(s->reply, 0, sizeof(s->reply));
    s->kind = 0;
    s->request_length = s->reply_length = 0;
}
void cta_abort(struct cta_state *s) {
    if (!s) return;
    clear(s);
    s->phase = CTA_FAILED;
}
static int fail(struct cta_state *s) {
    cta_abort(s);
    return CTMB_PROTOCOL;
}
int cta_begin(struct cta_state *s, ctmb_u32 kind, const ctmb_u8 *p, size_t n) {
    if (!s || !p) return CTMB_ARGUMENT;
    if (s->phase != CTA_IDLE || s->sequence == ~(ctmb_u64)0) return fail(s);
    if (kind == CTA_TIME) {
        if (n != CTA_TIME_REQUEST || memcmp(p, "CTTIME01", 8) || !any(p + 8, 32) ||
            !any(p + 40, 48) || !any(p + 88, 48)) return fail(s);
    } else if (kind == CTA_TD) {
        if (n != CTA_TD_REQUEST || !get64(p) || !any(p + 8, 32) || !any(p + 40, 48) ||
            !any(p + 88, 48) || !any(p + 136, 64) || !any(p + 200, 48) ||
            p[248] != 4 || !any(p + 249, 96)) return fail(s);
    } else return fail(s);
    clear(s);
    s->kind = kind;
    ++s->sequence;
    memcpy(s->request, "CTAU0001", 8);
    put32(s->request + 8, kind);
    put32(s->request + 12, n);
    put64(s->request + 16, s->sequence);
    memcpy(s->request + CTA_HEADER, p, n);
    s->request_length = CTA_HEADER + n;
    s->reply_length = kind == CTA_TIME ? CTA_TIME_REPLY : CTA_TD_REPLY;
    s->phase = CTA_QUEUED;
    return CTMB_OK;
}
int cta_read(struct cta_state *s, ctmb_u8 *out, size_t *n) {
    if (!s || !out || !n) return CTMB_ARGUMENT;
    if (s->phase != CTA_QUEUED) { *n = 0; return CTMB_PROTOCOL; }
    if (*n < s->request_length) { *n = 0; return CTMB_CAPACITY; }
    memcpy(out, s->request, s->request_length);
    *n = s->request_length;
    s->phase = CTA_DELIVERED;
    return CTMB_OK;
}
int cta_reply(struct cta_state *s, const ctmb_u8 *p, size_t n) {
    const ctmb_u8 *body, *request;
    if (!s || !p) return CTMB_ARGUMENT;
    if (s->phase != CTA_DELIVERED || n != CTA_HEADER + s->reply_length ||
        memcmp(p, "CTAU0001", 8) || get32(p + 8) != s->kind ||
        get32(p + 12) != s->reply_length || get64(p + 16) != s->sequence) return fail(s);
    body = p + CTA_HEADER;
    request = s->request + CTA_HEADER;
    if (s->kind == CTA_TIME) {
        if (memcmp(body, request, CTA_TIME_REQUEST) || !get64(body + 136)) return fail(s);
    } else {
        if (memcmp(body, "CTLAB001", 8) || memcmp(body + 8, request, 8) ||
            memcmp(body + 16, request + 136, 64) || !get64(body + 80) ||
            get64(body + 88) <= get64(body + 80) ||
            get64(body + 88) - get64(body + 80) > 3600 || !get64(body + 96) ||
            get64(body + 104)) return fail(s);
    }
    memcpy(s->reply, body, s->reply_length);
    s->phase = CTA_REPLIED;
    return CTMB_OK;
}
int cta_take(struct cta_state *s, ctmb_u8 *out, size_t *n) {
    if (!s || !out || !n) return CTMB_ARGUMENT;
    if (s->phase != CTA_REPLIED) { *n = 0; return CTMB_PROTOCOL; }
    if (*n < s->reply_length) { *n = 0; return fail(s); }
    memcpy(out, s->reply, s->reply_length);
    *n = s->reply_length;
    clear(s);
    s->phase = CTA_IDLE;
    return CTMB_OK;
}
