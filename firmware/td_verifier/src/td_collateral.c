#include "td_collateral.h"
#include "td_quote.h"
#include "td_json.h"
#include "bearssl.h"
#include <string.h>

typedef struct { uint8_t sgx[16], tdx[16]; uint32_t pce; } level_t;
typedef struct { uint8_t signer[48], attributes[8], mask[8]; } module_t;

static uint16_t le16(const uint8_t *p) { return (uint16_t)(p[0] | (uint16_t)p[1]<<8); }

static int status(td_der_t s)
{
    static const char *const names[] = {"UpToDate", "OutOfDate", "Revoked",
        "ConfigurationNeeded", "OutOfDateConfigurationNeeded", "SWHardeningNeeded",
        "ConfigurationAndSWHardeningNeeded"};
    for (unsigned i = 0; i < sizeof(names)/sizeof(names[0]); ++i)
        if (td_json_equal(s, names[i])) return (int)i;
    return -1;
}

static int text(td_der_t s, size_t limit)
{
    td_der_t v;
    return td_json_string(s, &v) && v.len && v.len <= limit;
}

static int advisories(td_der_t input)
{
    td_der_t list, item;
    unsigned count = 0;
    int next;
    if (!input.len) return 1;
    if (!td_json_array(input, &list)) return 0;
    while ((next = td_json_next(&list, &item)) > 0)
        if (++count > 32 || !text(item, 128)) return 0;
    return next == 0;
}

static int level_fields(td_der_t input, uint64_t issue, unsigned allowed,
                        td_der_t *tcb, int *state)
{
    static const char *const keys[] = {"tcb", "tcbDate", "tcbStatus", "advisoryIDs"};
    td_der_t fields[4];
    uint64_t date;
    if (!td_json_map(input, keys, 4, fields) || !fields[0].len ||
        !td_json_date(fields[1], &date) || date > issue ||
        (*state = status(fields[2])) < 0 || !(allowed & (1u << *state)) ||
        !advisories(fields[3])) return 0;
    *tcb = fields[0];
    return 1;
}

static int components(td_der_t input, uint8_t out[16])
{
    static const char *const keys[] = {"svn", "category", "type"};
    td_der_t list, item, fields[3];
    unsigned count = 0;
    int next;
    if (!td_json_array(input, &list)) return 0;
    while ((next = td_json_next(&list, &item)) > 0) {
        uint32_t svn;
        if (count == 16 || !td_json_map(item, keys, 3, fields) ||
            !td_json_uint(fields[0], 255, &svn) ||
            (fields[1].len && !text(fields[1], 128)) ||
            (fields[2].len && !text(fields[2], 128))) return 0;
        out[count++] = (uint8_t)svn;
    }
    return next == 0 && count == 16;
}

static int level(td_der_t input, level_t *out)
{
    static const char *const keys[] = {"sgxtcbcomponents", "pcesvn", "tdxtcbcomponents"};
    td_der_t fields[3];
    return td_json_map(input, keys, 3, fields) && components(fields[0], out->sgx) &&
           td_json_uint(fields[1], 65535, &out->pce) && components(fields[2], out->tdx);
}

static int greater(const level_t *a, const level_t *b)
{
    int c = memcmp(a->sgx, b->sgx, 16);
    if (c) return c > 0;
    if (a->pce != b->pce) return a->pce > b->pce;
    return memcmp(a->tdx, b->tdx, 16) > 0;
}

static int matches(const level_t *required, const td_pck_identity_t *pck,
                   const uint8_t tee[16])
{
    if (pck->pce_svn < required->pce) return 0;
    for (unsigned i = 0; i < 16; ++i)
        if (pck->component_svn[i] < required->sgx[i]) return 0;
    for (unsigned i = tee[1] ? 2 : 0; i < 16; ++i)
        if (tee[i] < required->tdx[i]) return 0;
    return 1;
}

static td_collateral_status_t platform_levels(td_der_t input, uint64_t issue,
    const td_pck_identity_t *pck, const uint8_t *const tee[2], unsigned n)
{
    td_der_t list, item, body;
    level_t previous = {0}, current;
    int selected[2] = {-1,-1}, next;
    unsigned count = 0;
    if (!td_json_array(input, &list)) return TD_COLLATERAL_ERR_FORMAT;
    while ((next = td_json_next(&list, &item)) > 0) {
        int state;
        if (++count > TD_COLLATERAL_MAX_LEVELS || !level_fields(item, issue, 0x7f, &body, &state) ||
            !level(body, &current) || (count > 1 && !greater(&previous, &current)))
            return TD_COLLATERAL_ERR_FORMAT;
        previous = current;
        for (unsigned i = 0; i < n; ++i)
            if (selected[i] < 0 && matches(&current, pck, tee[i])) selected[i] = state;
    }
    if (next < 0 || !count) return TD_COLLATERAL_ERR_FORMAT;
    for (unsigned i = 0; i < n; ++i) if (selected[i] != 0) return TD_COLLATERAL_ERR_TCB;
    return TD_COLLATERAL_OK;
}

static int scalar_levels(td_der_t input, uint64_t issue, unsigned allowed, uint32_t limit,
                          const uint32_t requested[2], unsigned n, int selected[2])
{
    static const char *const key[] = {"isvsvn"};
    td_der_t list, item, body, svn_field[1];
    unsigned count = 0;
    uint32_t previous = 0;
    int next;
    selected[0] = selected[1] = -1;
    if (!td_json_array(input, &list)) return 0;
    while ((next = td_json_next(&list, &item)) > 0) {
        int state;
        uint32_t svn;
        if (++count > TD_COLLATERAL_MAX_LEVELS || !level_fields(item, issue, allowed, &body, &state) ||
            !td_json_map(body, key, 1, svn_field) || !td_json_uint(svn_field[0], limit, &svn) ||
            (count > 1 && previous <= svn)) return 0;
        previous = svn;
        for (unsigned i = 0; i < n; ++i)
            if (selected[i] < 0 && requested[i] >= svn) selected[i] = state;
    }
    return next == 0 && count != 0;
}

static int module_values(const td_der_t fields[3], module_t *out)
{
    return td_json_hex(fields[0], out->signer, 48) &&
           td_json_hex(fields[1], out->attributes, 8) && td_json_hex(fields[2], out->mask, 8);
}

static int module_identity(const module_t *m, const td_quote_view_t *quote)
{
    if (memcmp(m->signer, quote->report+64, 48)) return 0;
    /* Intel QVL v1.27 requires SEAMATTRIBUTES and its golden value zero,
     * even when attributesMask would ignore a bit. Do not mask away new semantics. */
    for (unsigned i = 0; i < 8; ++i)
        if (m->attributes[i] || quote->report[112+i]) return 0;
    return 1;
}

static int module_id(td_der_t input, unsigned *id)
{
    td_der_t s;
    uint8_t decoded;
    if (!td_json_string(input, &s) || s.len != 6 ||
        (s.data[0] != 'T' && s.data[0] != 't') ||
        (s.data[1] != 'D' && s.data[1] != 'd') ||
        (s.data[2] != 'X' && s.data[2] != 'x') || s.data[3] != '_') return 0;
    uint8_t hex_string[4] = {'"',s.data[4],s.data[5],'"'};
    if (!td_json_hex((td_der_t){hex_string,4}, &decoded, 1) || !decoded) return 0;
    *id = decoded;
    return 1;
}

static td_collateral_status_t modules(td_der_t base, td_der_t identities, uint64_t issue,
    const uint8_t *const tee[2], unsigned n, const td_quote_view_t *quote)
{
    static const char *const base_keys[] = {"mrsigner", "attributes", "attributesMask"};
    static const char *const identity_keys[] = {"id", "mrsigner", "attributes", "attributesMask", "tcbLevels"};
    td_der_t fields[5], list, item;
    module_t m;
    uint8_t seen[32] = {0};
    unsigned count = 0, found[2] = {0,0};
    int next = 0;
    if (!td_json_map(base, base_keys, 3, fields) || !module_values(fields, &m))
        return TD_COLLATERAL_ERR_FORMAT;
    for (unsigned i = 0; i < n; ++i) if (!tee[i][1]) found[i] = 1;
    if (!tee[0][1] && !module_identity(&m, quote)) return TD_COLLATERAL_ERR_IDENTITY;
    if (identities.len) {
        if (!td_json_array(identities, &list)) return TD_COLLATERAL_ERR_FORMAT;
        while ((next = td_json_next(&list, &item)) > 0) {
            unsigned id;
            int selected[2];
            uint32_t requested[2] = {tee[0][0], n == 2 ? tee[1][0] : 0};
            if (++count > TD_COLLATERAL_MAX_MODULES || !td_json_map(item, identity_keys, 5, fields) ||
                !module_id(fields[0], &id) || (seen[id/8] & (1u << (id%8))) ||
                !module_values(fields+1, &m) ||
                !scalar_levels(fields[4], issue, 7, 255, requested, n, selected))
                return TD_COLLATERAL_ERR_FORMAT;
            seen[id/8] |= (uint8_t)(1u << (id%8));
            for (unsigned i = 0; i < n; ++i) {
                if (tee[i][1] != id) continue;
                found[i] = 1;
                if (selected[i] != 0) return TD_COLLATERAL_ERR_TCB;
                if (i == 0 && !module_identity(&m, quote)) return TD_COLLATERAL_ERR_IDENTITY;
            }
        }
    }
    if (next < 0 || (identities.len && !count)) return TD_COLLATERAL_ERR_FORMAT;
    for (unsigned i = 0; i < n; ++i) if (!found[i]) return TD_COLLATERAL_ERR_TCB;
    return TD_COLLATERAL_OK;
}

static td_collateral_status_t validity(td_der_t issue_field, td_der_t next_field,
    td_der_t number_field, uint64_t now, uint32_t minimum, uint64_t *issue,
    uint64_t *next, uint32_t *number)
{
    if (!td_json_date(issue_field, issue) || !td_json_date(next_field, next) ||
        !td_json_uint(number_field, UINT32_MAX, number) || *issue >= *next)
        return TD_COLLATERAL_ERR_FORMAT;
    if (!now || now < *issue || now >= *next) return TD_COLLATERAL_ERR_TIME;
    return *number >= minimum ? TD_COLLATERAL_OK : TD_COLLATERAL_ERR_POLICY;
}

static td_collateral_status_t tcb_info(td_der_t input, uint64_t now, uint32_t minimum,
    const td_pck_identity_t *pck, const td_quote_view_t *quote, td_collateral_result_t *out)
{
    static const char *const keys[] = {"id", "version", "issueDate", "nextUpdate", "fmspc", "pceId",
        "tcbType", "tcbEvaluationDataNumber", "tdxModule", "tdxModuleIdentities", "tcbLevels"};
    td_der_t f[11];
    uint32_t version, type;
    uint8_t fmspc[6], pce[2];
    uint64_t issue;
    if (!td_json_map(input, keys, 11, f) || !td_json_equal(f[0], "TDX") ||
        !td_json_uint(f[1], 3, &version) || version != 3 || !td_json_uint(f[6], 0, &type) ||
        !td_json_hex(f[4], fmspc, 6) || !td_json_hex(f[5], pce, 2)) return TD_COLLATERAL_ERR_FORMAT;
    td_collateral_status_t s = validity(f[2], f[3], f[7], now, minimum, &issue,
                                         &out->next_update, &out->tcb_evaluation_number);
    if (s != TD_COLLATERAL_OK) return s;
    if (memcmp(fmspc, pck->fmspc, 6) || memcmp(pce, pck->pce_id, 2)) return TD_COLLATERAL_ERR_IDENTITY;
    unsigned n = quote->body_type == 3 ? 2 : 1;
    const uint8_t *tee[2] = {quote->report, n == 2 ? quote->report+584 : NULL};
    s = platform_levels(f[10], issue, pck, tee, n);
    if (s != TD_COLLATERAL_OK) return s;
    return modules(f[8], f[9], issue, tee, n, quote);
}

static td_collateral_status_t qe_identity(td_der_t input, uint64_t now, uint32_t minimum,
    const td_quote_view_t *quote, td_collateral_result_t *out)
{
    static const char *const keys[] = {"id", "version", "issueDate", "nextUpdate", "tcbEvaluationDataNumber",
        "miscselect", "miscselectMask", "attributes", "attributesMask", "mrsigner", "isvprodid", "tcbLevels"};
    td_der_t f[12];
    uint8_t misc[4], misc_mask[4], attrs[16], attrs_mask[16], mr_signer[32];
    uint32_t version, product;
    uint64_t issue, next;
    if (!td_json_map(input, keys, 12, f) || !td_json_equal(f[0], "TD_QE") ||
        !td_json_uint(f[1], 2, &version) || version != 2 ||
        !td_json_hex(f[5], misc, 4) || !td_json_hex(f[6], misc_mask, 4) ||
        !td_json_hex(f[7], attrs, 16) || !td_json_hex(f[8], attrs_mask, 16) ||
        !td_json_hex(f[9], mr_signer, 32) || !td_json_uint(f[10], 65535, &product))
        return TD_COLLATERAL_ERR_FORMAT;
    td_collateral_status_t s = validity(f[2], f[3], f[4], now, minimum, &issue, &next,
                                         &out->qe_evaluation_number);
    if (s != TD_COLLATERAL_OK) return s;
    if (next < out->next_update) out->next_update = next;
    const uint8_t *report = quote->qe_report;
    if (memcmp(report+128, mr_signer, 32) || le16(report+256) != product)
        return TD_COLLATERAL_ERR_IDENTITY;
    /* PCS hex encodes MISCSELECT bytes in report order. QVL interprets both
     * as little-endian integers; bytewise masking avoids an endian reversal. */
    for (unsigned i = 0; i < 4; ++i)
        if ((report[16+i] & misc_mask[i]) != misc[i]) return TD_COLLATERAL_ERR_IDENTITY;
    for (unsigned i = 0; i < 16; ++i)
        if ((report[48+i] & attrs_mask[i]) != attrs[i]) return TD_COLLATERAL_ERR_IDENTITY;
    uint32_t requested[2] = {le16(report+258),0};
    int selected[2];
    if (!scalar_levels(f[11], issue, 7, 65535, requested, 1, selected)) return TD_COLLATERAL_ERR_FORMAT;
    return selected[0] == 0 ? TD_COLLATERAL_OK : TD_COLLATERAL_ERR_TCB;
}

/* QVL verifies signatures over the reserialized JSON body. On this ASCII profile that
 * means removing whitespace outside strings, preserving member/array order
 * and canonical integer spellings. Only escapes emitted unchanged by QVL's
 * writer are supported. Reject slash/Unicode escapes rather than inventing a
 * second Unicode serializer in firmware. The complete JSON was validated. */
static int canonical_digest(td_der_t body, uint8_t digest[32])
{
    br_sha256_context hash;
    br_sha256_init(&hash);
    int quoted = 0;
    size_t start = 0;
    for (size_t i = 0; i < body.len; ++i) {
        uint8_t c = body.data[i];
        if (quoted && c == '\\') {
            if (++i == body.len) return 0;
            c = body.data[i];
            if (c != '"' && c != '\\' && c != 'b' && c != 'f' &&
                c != 'n' && c != 'r' && c != 't') return 0;
        } else if (c == '"') quoted = !quoted;
        else if (!quoted && (c == ' ' || c == '\t' || c == '\r' || c == '\n')) {
            br_sha256_update(&hash, body.data+start, i-start);
            start = i+1;
        }
    }
    if (quoted) return 0;
    br_sha256_update(&hash, body.data+start, body.len-start);
    br_sha256_out(&hash, digest);
    return 1;
}

static td_collateral_status_t envelope(td_der_t input, const char *field,
                                       const uint8_t point[65], td_der_t *body)
{
    const char *keys[2] = {field,"signature"};
    td_der_t f[2];
    uint8_t signature[64], digest[32];
    if (!input.data || !input.len || input.len > TD_COLLATERAL_MAX_JSON ||
        !td_json_map(input, keys, 2, f) || !f[0].len || f[0].data[0] != '{' ||
        !td_json_hex(f[1], signature, 64)) return TD_COLLATERAL_ERR_FORMAT;
    if (point[0] != 4) return TD_COLLATERAL_ERR_SIGNATURE;
    if (!canonical_digest(f[0], digest)) return TD_COLLATERAL_ERR_FORMAT;
    br_ec_public_key key = {BR_EC_secp256r1, (unsigned char *)point, 65};
    if (!br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31, digest, 32, &key, signature, 64))
        return TD_COLLATERAL_ERR_SIGNATURE;
    *body = f[0];
    return TD_COLLATERAL_OK;
}

static td_collateral_status_t evaluate(td_der_t tcb, td_der_t qe,
    const uint8_t tcb_point[65], const uint8_t qe_point[65],
    uint64_t now, uint32_t minimum, const td_pck_identity_t *pck,
    const uint8_t *quote_bytes, size_t quote_len, td_collateral_result_t *out)
{
    td_quote_view_t quote;
    td_der_t tcb_body, qe_body;
    td_collateral_result_t result = {0};
    if (td_quote_parse(quote_bytes, quote_len, &quote) != TD_QUOTE_OK) return TD_COLLATERAL_ERR_FORMAT;
    td_collateral_status_t s = envelope(tcb, "tcbInfo", tcb_point, &tcb_body);
    if (s != TD_COLLATERAL_OK) return s;
    s = envelope(qe, "enclaveIdentity", qe_point, &qe_body);
    if (s != TD_COLLATERAL_OK) return s;
    s = tcb_info(tcb_body, now, minimum, pck, &quote, &result);
    if (s != TD_COLLATERAL_OK) return s;
    s = qe_identity(qe_body, now, minimum, &quote, &result);
    if (s == TD_COLLATERAL_OK) *out = result;
    return s;
}

static td_collateral_status_t output_prepare(td_der_t tcb, td_der_t qe, td_der_t tcb_signer,
    td_der_t qe_signer, td_der_t crl, const td_pck_identity_t *pck, const uint8_t *quote, size_t quote_len,
    td_collateral_result_t *out)
{
    if (!out) return TD_COLLATERAL_ERR_NULL;
    td_der_t all[] = {tcb,qe,tcb_signer,qe_signer,crl,{(const uint8_t *)pck,sizeof(*pck)},{quote,quote_len}};
    for (unsigned i = 0; i < sizeof(all)/sizeof(all[0]); ++i)
        if (td_der_overlap(all[i], out, sizeof(*out))) return TD_COLLATERAL_ERR_ALIAS;
    memset(out, 0, sizeof(*out));
    return pck && quote && tcb.data && qe.data ? TD_COLLATERAL_OK : TD_COLLATERAL_ERR_NULL;
}

td_collateral_status_t td_collateral_verify(td_der_t tcb, td_der_t qe, td_der_t tcb_signer,
    td_der_t qe_signer, td_der_t crl, uint64_t now, uint32_t minimum, const td_pck_identity_t *pck,
    const uint8_t *quote, size_t quote_len, td_collateral_result_t *out)
{
    uint8_t tcb_point[65], qe_point[65];
    td_collateral_status_t s = output_prepare(tcb, qe, tcb_signer, qe_signer, crl, pck, quote, quote_len, out);
    if (s != TD_COLLATERAL_OK) return s;
    if (!tcb_signer.data || !qe_signer.data || !crl.data) return TD_COLLATERAL_ERR_NULL;
    if (!now) return TD_COLLATERAL_ERR_TIME;
    if (td_x509_verify_tcb_signer(tcb_signer, crl, now, tcb_point) != TD_X509_OK) return TD_COLLATERAL_ERR_SIGNER;
    if (td_der_equal(tcb_signer, qe_signer)) memcpy(qe_point, tcb_point, 65);
    else if (td_x509_verify_tcb_signer(qe_signer, crl, now, qe_point) != TD_X509_OK) return TD_COLLATERAL_ERR_SIGNER;
    return evaluate(tcb, qe, tcb_point, qe_point, now, minimum, pck, quote, quote_len, out);
}

#ifdef TD_COLLATERAL_TEST_KEY
/* No alternate-signer API in ordinary firmware objects. */
td_collateral_status_t td_collateral_test_verify(td_der_t tcb, td_der_t qe,
    const uint8_t tcb_point[65], const uint8_t qe_point[65],
    uint64_t now, uint32_t minimum, const td_pck_identity_t *pck,
    const uint8_t *quote, size_t quote_len, td_collateral_result_t *out)
{
    td_collateral_status_t s = output_prepare(tcb, qe, (td_der_t){tcb_point,65},
                                              (td_der_t){qe_point,65}, (td_der_t){0},
                                              pck, quote, quote_len, out);
    if (s != TD_COLLATERAL_OK) return s;
    if (!tcb_point || !qe_point) return TD_COLLATERAL_ERR_NULL;
    return evaluate(tcb, qe, tcb_point, qe_point, now, minimum, pck, quote, quote_len, out);
}
#endif
