#include "td_quote.h"
#include <string.h>

static const uint8_t intel_qe_vendor[16] = {
    0x93,0x9a,0x72,0x33,0xf7,0x9c,0x4c,0xa9,
    0x94,0x0a,0x0d,0xb3,0x95,0x7f,0x06,0x07
};

static uint16_t le16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | (uint16_t)p[1] << 8);
}

static uint32_t le32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 |
           (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static int overlap(const void *a, size_t alen, const void *b, size_t blen)
{
    uintptr_t x = (uintptr_t)a, y = (uintptr_t)b;
    if (!alen || !blen) return 0;
    return x <= y ? y - x < alen : x - y < blen;
}

typedef struct { const uint8_t *p; size_t left; } reader_t;

static const uint8_t *take(reader_t *r, size_t n)
{
    if (n > r->left) return NULL;
    const uint8_t *p = r->p;
    r->p += n;
    r->left -= n;
    return p;
}

td_quote_status_t td_quote_parse(const uint8_t *q, size_t n, td_quote_view_t *out)
{
    td_quote_view_t v = {0};
    const uint8_t *p;
    size_t report_offset;
    if (!out) return TD_QUOTE_ERR_NULL;
    if (q && overlap(q, n, out, sizeof(*out))) return TD_QUOTE_ERR_ALIAS;
    memset(out, 0, sizeof(*out));
    if (!q) return TD_QUOTE_ERR_NULL;
    if (n < 48 || n > TD_QUOTE_MAX_BYTES) return TD_QUOTE_ERR_LENGTH;
    v.version = le16(q);
    if ((v.version != 4 && v.version != 5) || le16(q + 2) != 2 ||
        le32(q + 4) != 0x81) return TD_QUOTE_ERR_UNSUPPORTED;
    if (le32(q + 8) != 0 || memcmp(q + 12, intel_qe_vendor, 16) != 0)
        return TD_QUOTE_ERR_FORMAT;
    if (v.version == 4) {
        v.body_type = 2;
        report_offset = 48;
        v.report_len = 584;
    } else {
        if (n < 54) return TD_QUOTE_ERR_LENGTH;
        v.body_type = le16(q + 48);
        if (v.body_type != 2 && v.body_type != 3)
            return TD_QUOTE_ERR_UNSUPPORTED;
        report_offset = 54;
        v.report_len = v.body_type == 2 ? 584 : 648;
        if (le32(q + 50) != v.report_len) return TD_QUOTE_ERR_LENGTH;
    }
    v.signed_data = q;
    v.signed_len = report_offset + v.report_len;
    if (n < v.signed_len + 4) return TD_QUOTE_ERR_LENGTH;
    v.report = q + report_offset;
    reader_t r = {q + v.signed_len + 4, n - v.signed_len - 4};
    if (le32(q + v.signed_len) != r.left) return TD_QUOTE_ERR_LENGTH;
    v.quote_signature = take(&r, 64);
    v.attestation_key = take(&r, 64);
    p = take(&r, 6);
    if (!v.quote_signature || !v.attestation_key || !p) return TD_QUOTE_ERR_LENGTH;
    if (le16(p) != 6) return TD_QUOTE_ERR_UNSUPPORTED;
    if (le32(p + 2) != r.left) return TD_QUOTE_ERR_LENGTH;
    v.qe_report = take(&r, 384);
    v.qe_report_signature = take(&r, 64);
    p = take(&r, 2);
    if (!v.qe_report || !v.qe_report_signature || !p) return TD_QUOTE_ERR_LENGTH;
    v.qe_auth_len = le16(p);
    if (v.qe_auth_len > TD_QUOTE_MAX_AUTH_BYTES) return TD_QUOTE_ERR_LENGTH;
    v.qe_auth_data = take(&r, v.qe_auth_len);
    p = take(&r, 6);
    if (!v.qe_auth_data || !p) return TD_QUOTE_ERR_LENGTH;
    if (le16(p) != 5) return TD_QUOTE_ERR_UNSUPPORTED;
    v.pck_chain_len = le32(p + 2);
    if (!v.pck_chain_len || v.pck_chain_len > TD_QUOTE_MAX_PCK_CHAIN_BYTES ||
        v.pck_chain_len != r.left) return TD_QUOTE_ERR_LENGTH;
    v.pck_chain = take(&r, v.pck_chain_len);
    *out = v;
    return TD_QUOTE_OK;
}
