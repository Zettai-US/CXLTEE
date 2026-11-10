#include "td_x509_internal.h"
#include <string.h>

/* Only complete, direct CRLs are supported. Reject delta/indirect/scoped CRLs
 * and unknown extensions even if marked noncritical. */
static int crl_extensions(td_der_t encoded, td_der_t *aki, uint64_t *number)
{
    td_der_t r;
    unsigned seen = 0;
    if (!td_der_one(encoded, 0x30, &r)) return 0;
    while (r.len) {
        td_der_t e, oid, value, v;
        unsigned bit;
        if (!td_der_take(&r, 0x30, &e, NULL) || !td_der_take(&e, 6, &oid, NULL) ||
            oid.len != 3 || oid.data[0] != 0x55 || oid.data[1] != 29 ||
            !td_der_take(&e, 4, &value, NULL) || e.len) return 0;
        if (oid.data[2] == 20) {
            bit = 1;
            if (!td_der_one(value, 2, &v) || !td_der_uint(v, number)) return 0;
        } else if (oid.data[2] == 35) {
            bit = 2;
            if (!td_der_one(value, 0x30, &v) || !td_der_take(&v, 0x80, aki, NULL) ||
                v.len || aki->len != 20) return 0;
        } else return 0;
        if (seen & bit) return 0;
        seen |= bit;
    }
    return seen == 3;
}

static int entry_extensions(td_der_t *entry)
{
    td_der_t r;
    unsigned seen = 0;
    if (!td_der_take(entry, 0x30, &r, NULL) || entry->len || !r.len) return 0;
    while (r.len) {
        td_der_t e, oid, value, v;
        uint64_t n;
        unsigned bit;
        if (!td_der_take(&r, 0x30, &e, NULL) || !td_der_take(&e, 6, &oid, NULL) ||
            oid.len != 3 || oid.data[0] != 0x55 || oid.data[1] != 29 ||
            !td_der_take(&e, 4, &value, NULL) || e.len) return 0;
        if (oid.data[2] == 21) {
            bit = 1;
            if (!td_der_one(value, 10, &v) || !td_der_uint(v, &n) ||
                n > 10 || n == 7 || n == 8) return 0; /* No removeFromCRL in a full CRL. */
        } else if (oid.data[2] == 24) {
            bit = 2;
            if (!value.len || value.data[0] != 0x18 || !td_der_time(&value, &n) || value.len)
                return 0;
        } else return 0;
        if (seen & bit) return 0;
        seen |= bit;
    }
    return 1;
}

td_x509_status_t td_crl_verify(td_der_t der, const td_cert_t *issuer,
                               td_der_t target, uint64_t now, uint64_t *number)
{
    td_der_t sequence, r, tbs, sig, v, name, entries = {0}, aki;
    uint64_t version, before, after;
    unsigned revoked = 0, count = 0;
    if (!der.data || !der.len || der.len > TD_X509_MAX_CRL_BYTES ||
        !td_der_one(der, 0x30, &sequence) || !td_der_take(&sequence, 0x30, &r, &tbs) ||
        !td_x509_algorithm(&sequence) || !td_x509_signature_value(&sequence, &sig) ||
        sequence.len || !td_der_take(&r, 2, &v, NULL) || !td_der_uint(v, &version) || version != 1 ||
        !td_x509_algorithm(&r) || !td_der_take(&r, 0x30, &v, &name) ||
        !td_der_time(&r, &before) || !td_der_time(&r, &after) || before >= after)
        return TD_X509_ERR_FORMAT;
    if (!td_der_equal(name, issuer->subject) || !(issuer->key_usage & 2u))
        return TD_X509_ERR_PROFILE;
    if (r.len && r.data[0] == 0x30) {
        if (!td_der_take(&r, 0x30, &entries, NULL) || !entries.len) return TD_X509_ERR_FORMAT;
    }
    while (entries.len) {
        td_der_t e, serial;
        uint64_t date;
        if (++count > TD_X509_MAX_REVOKED || !td_der_take(&entries, 0x30, &e, NULL) ||
            !td_x509_serial(&e, &serial) || !td_der_time(&e, &date) || date > before ||
            (e.len && !entry_extensions(&e)) || e.len) return TD_X509_ERR_FORMAT;
        if (target.len && td_der_equal(serial, target)) revoked = 1;
    }
    if (!td_der_take(&r, 0xa0, &v, NULL) || r.len || !crl_extensions(v, &aki, number))
        return TD_X509_ERR_FORMAT;
    if (!td_der_equal(aki, issuer->ski)) return TD_X509_ERR_PROFILE;
    if (!td_x509_signature(tbs, sig, issuer->point)) return TD_X509_ERR_SIGNATURE;
    /* nextUpdate is the time a replacement is due; equality is conservatively expired. */
    if (now < before || now >= after) return TD_X509_ERR_TIME;
    return revoked ? TD_X509_ERR_REVOKED : TD_X509_OK;
}
