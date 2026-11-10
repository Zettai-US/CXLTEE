#include "td_x509_internal.h"
#include "bearssl.h"
#include <string.h>

static const uint8_t sigalg[] = {0x06,8,0x2a,0x86,0x48,0xce,0x3d,4,3,2};
static const uint8_t ec_alg[] = {0x06,7,0x2a,0x86,0x48,0xce,0x3d,2,1,
                               0x06,8,0x2a,0x86,0x48,0xce,0x3d,3,1,7};
static const uint8_t sgx_oid[] = {0x2a,0x86,0x48,0x86,0xf8,0x4d,1,13,1};

static int bytes(td_der_t value, const uint8_t *expected, size_t n)
{
    return value.len == n && memcmp(value.data, expected, n) == 0;
}

int td_x509_algorithm(td_der_t *r)
{
    td_der_t v;
    return td_der_take(r, 0x30, &v, NULL) && bytes(v, sigalg, sizeof(sigalg));
}

int td_x509_signature_value(td_der_t *r, td_der_t *signature)
{
    td_der_t bits, s, a, b, n;
    if (!td_der_take(r, 3, &bits, NULL) || bits.len < 9 || bits.len > 73 || bits.data[0])
        return 0;
    *signature = (td_der_t){bits.data + 1, bits.len - 1};
    if (!td_der_one(*signature, 0x30, &s) ||
        !td_der_take(&s, 2, &a, NULL) || !td_der_take(&s, 2, &b, NULL) || s.len)
        return 0;
    if (!td_der_positive(a, &n) || n.len > 32 || (n.len == 1 && !n.data[0])) return 0;
    return td_der_positive(b, &n) && n.len <= 32 && !(n.len == 1 && !n.data[0]);
}

int td_x509_serial(td_der_t *r, td_der_t *serial)
{
    td_der_t v;
    return td_der_take(r, 2, &v, NULL) && td_der_positive(v, serial) &&
           serial->len <= 20 && !(serial->len == 1 && serial->data[0] == 0);
}

int td_x509_signature(td_der_t tbs, td_der_t signature, td_der_t point)
{
    if (point.len != 65 || point.data[0] != 4) return 0;
    uint8_t digest[32];
    br_sha256_context hash;
    br_sha256_init(&hash);
    br_sha256_update(&hash, tbs.data, tbs.len);
    br_sha256_out(&hash, digest);
    br_ec_public_key key = {BR_EC_secp256r1, (unsigned char *)point.data, point.len};
    return br_ecdsa_i31_vrfy_asn1(&br_ec_prime_i31, digest, sizeof(digest),
                                 &key, signature.data, signature.len) != 0;
}

static int name(td_der_t encoded, td_der_t *cn)
{
    td_der_t r;
    unsigned seen = 0;
    if (encoded.len > 512 || !td_der_one(encoded, 0x30, &r)) return 0;
    while (r.len) {
        td_der_t set, entry, oid, value;
        if (!td_der_take(&r, 0x31, &set, NULL) || !td_der_take(&set, 0x30, &entry, NULL) ||
            set.len || !td_der_take(&entry, 6, &oid, NULL) || oid.len != 3 ||
            oid.data[0] != 0x55 || oid.data[1] != 4 || !entry.len) return 0;
        uint8_t tag = entry.data[0];
        if ((tag != 12 && tag != 19) || !td_der_take(&entry, tag, &value, NULL) ||
            entry.len || !value.len) return 0;
        unsigned bit;
        const char *text;
        switch (oid.data[2]) {
        case 3: bit = 1; text = NULL; *cn = value; break;
        case 10: bit = 2; text = "Intel Corporation"; break;
        case 7: bit = 4; text = "Santa Clara"; break;
        case 8: bit = 8; text = "CA"; break;
        case 6: bit = 16; text = "US"; break;
        default: return 0;
        }
        if (seen & bit) return 0;
        seen |= bit;
        if (text && !bytes(value, (const uint8_t *)text, strlen(text))) return 0;
    }
    return seen == 31;
}

static int distribution_points(td_der_t encoded)
{
    td_der_t points;
    unsigned count = 0;
    if (!td_der_one(encoded, 0x30, &points) || !points.len) return 0;
    while (points.len) {
        td_der_t point, choice, names;
        unsigned name_count = 0;
        if (++count > 4 || !td_der_take(&points, 0x30, &point, NULL) ||
            !td_der_take(&point, 0xa0, &choice, NULL) || point.len ||
            !td_der_take(&choice, 0xa0, &names, NULL) || choice.len || !names.len)
            return 0;
        /* Only fullName URI lists: no relative name, reason mask or cRLIssuer.
         * Those would change the meaning of a complete direct issuer CRL. */
        while (names.len) {
            td_der_t uri;
            if (++name_count > 4 || !td_der_take(&names, 0x86, &uri, NULL) ||
                !uri.len || uri.len > 2048) return 0;
            for (size_t i = 0; i < uri.len; ++i)
                if (uri.data[i] < 0x21 || uri.data[i] > 0x7e) return 0;
            int https = uri.len > 8 && !memcmp(uri.data, "https://", 8);
            int http = uri.len > 7 && !memcmp(uri.data, "http://", 7);
            if (!https && !http) return 0;
        }
    }
    return 1;
}

static int extensions(td_der_t r, td_cert_t *c)
{
    td_der_t seq;
    unsigned seen = 0;
    if (!td_der_one(r, 0x30, &seq)) return 0;
    while (seq.len) {
        td_der_t e, oid, value, v;
        unsigned bit, critical = 0;
        if (!td_der_take(&seq, 0x30, &e, NULL) || !td_der_take(&e, 6, &oid, NULL)) return 0;
        if (e.len && e.data[0] == 1) {
            if (!td_der_take(&e, 1, &v, NULL) || v.len != 1 || v.data[0] != 0xff) return 0;
            critical = 1; /* DEFAULT false must be omitted in DER. */
        }
        if (!td_der_take(&e, 4, &value, NULL) || e.len) return 0;
        if (bytes(oid, sgx_oid, sizeof(sgx_oid))) {
            bit = 32;
            if (critical) return 0;
            c->sgx = value;
        } else if (oid.len == 3 && oid.data[0] == 0x55 && oid.data[1] == 29) {
            switch (oid.data[2]) {
            case 35:
                bit = 1;
                if (critical || !td_der_one(value, 0x30, &v) ||
                    !td_der_take(&v, 0x80, &c->aki, NULL) || v.len || c->aki.len != 20) return 0;
                break;
            case 14:
                bit = 2;
                if (critical || !td_der_one(value, 4, &c->ski) || c->ski.len != 20) return 0;
                break;
            case 15:
                bit = 4;
                if (!critical || !td_der_one(value, 3, &v) || v.len != 2 ||
                    v.data[0] > 7 || !v.data[1] || (v.data[1] & ((1u << v.data[0])-1u))) return 0;
                /* Canonical BIT STRING has no unused trailing significant zero. */
                if (!(v.data[1] & (1u << v.data[0]))) return 0;
                c->key_usage = v.data[1];
                break;
            case 19:
                bit = 8;
                if (!critical || !td_der_one(value, 0x30, &v)) return 0;
                if (v.len) {
                    td_der_t flag, path;
                    uint64_t number;
                    if (!td_der_take(&v, 1, &flag, NULL) || flag.len != 1 || flag.data[0] != 0xff)
                        return 0;
                    c->ca = 1;
                    if (v.len) {
                        if (!td_der_take(&v, 2, &path, NULL) || !td_der_uint(path, &number) || number > 255)
                            return 0;
                        c->has_path_len = 1; c->path_len = (unsigned)number;
                    }
                }
                if (v.len) return 0;
                break;
            case 31:
                bit = 16;
                /* Firmware never follows a certificate-provided network URL. */
                if (critical || !distribution_points(value)) return 0;
                break;
            default: return 0; /* Unsupported Intel certificate profile. */
            }
        } else return 0;
        if (seen & bit) return 0;
        seen |= bit;
    }
    return (seen & 31u) == 31u;
}

int td_cert_parse(td_der_t der, td_cert_t *out)
{
    td_cert_t c = {0};
    td_der_t seq, tbs, v, serial, ignored_cn, valid, spki, alg, point, ext;
    uint64_t version;
    if (!der.data || !der.len || der.len > TD_X509_MAX_CERT_BYTES ||
        !td_der_one(der, 0x30, &seq) || !td_der_take(&seq, 0x30, &tbs, &c.tbs) ||
        !td_x509_algorithm(&seq) || !td_x509_signature_value(&seq, &c.signature) || seq.len)
        return 0;
    if (!td_der_take(&tbs, 0xa0, &v, NULL) || !td_der_take(&v, 2, &serial, NULL) ||
        v.len || !td_der_uint(serial, &version) || version != 2 ||
        !td_x509_serial(&tbs, &c.serial) || !td_x509_algorithm(&tbs) ||
        !td_der_take(&tbs, 0x30, &v, &c.issuer) || !name(c.issuer, &ignored_cn) ||
        !td_der_take(&tbs, 0x30, &valid, NULL) ||
        !td_der_time(&valid, &c.not_before) || !td_der_time(&valid, &c.not_after) ||
        valid.len || c.not_before > c.not_after ||
        !td_der_take(&tbs, 0x30, &v, &c.subject) || !name(c.subject, &c.cn) ||
        !td_der_take(&tbs, 0x30, &spki, NULL) || !td_der_take(&spki, 0x30, &alg, NULL) ||
        !bytes(alg, ec_alg, sizeof(ec_alg)) || !td_der_take(&spki, 3, &point, NULL) ||
        spki.len || point.len != 66 || point.data[0] || point.data[1] != 4 ||
        !td_der_take(&tbs, 0xa3, &ext, NULL) || tbs.len || !extensions(ext, &c)) return 0;
    c.point = (td_der_t){point.data+1, 65};
    *out = c;
    return 1;
}
