#include "td_x509_internal.h"
#include <string.h>

static const uint8_t base[] = {0x2a,0x86,0x48,0x86,0xf8,0x4d,1,13,1};

/* Read an OID/value tuple below the SGX extension, or one of its subtrees. */
static int entry(td_der_t *r, unsigned subtree, unsigned *id,
                 uint8_t *tag, td_der_t *value)
{
    td_der_t pair, oid;
    size_t prefix = sizeof(base) + (subtree != 0);
    if (!td_der_take(r, 0x30, &pair, NULL) || !td_der_take(&pair, 6, &oid, NULL) ||
        oid.len != prefix + 1 || memcmp(oid.data, base, sizeof(base)) ||
        (subtree && oid.data[sizeof(base)] != subtree) || !pair.len) return 0;
    *id = oid.data[prefix];
    *tag = pair.data[0];
    return td_der_take(&pair, *tag, value, NULL) && !pair.len;
}

static int tcb(td_der_t r, td_pck_identity_t *out)
{
    uint32_t seen = 0;
    while (r.len) {
        unsigned id; uint8_t tag; td_der_t value; uint64_t n;
        if (!entry(&r, 2, &id, &tag, &value) || id < 1 || id > 18 ||
            (seen & (1u << (id-1)))) return 0;
        seen |= 1u << (id-1);
        if (id <= 17) {
            if (tag != 2 || !td_der_uint(value, &n) || n > (id == 17 ? 65535u : 255u)) return 0;
            if (id == 17) out->pce_svn = (uint16_t)n;
            else out->component_svn[id-1] = (uint8_t)n;
        } else {
            if (tag != 4 || value.len != 16) return 0;
            memcpy(out->cpu_svn, value.data, 16);
        }
    }
    return seen == 0x3ffffu;
}

static int configuration(td_der_t r, td_pck_identity_t *out)
{
    unsigned seen = 0;
    while (r.len) {
        unsigned id; uint8_t tag; td_der_t value;
        if (!entry(&r, 7, &id, &tag, &value) || id < 1 || id > 3 ||
            (seen & (1u << (id-1))) || tag != 1 || value.len != 1 ||
            (value.data[0] != 0 && value.data[0] != 0xff)) return 0;
        seen |= 1u << (id-1);
        uint8_t flag = value.data[0] != 0;
        if (id == 1) out->dynamic_platform = flag;
        if (id == 2) out->cached_keys = flag;
        if (id == 3) out->smt_enabled = flag;
    }
    return seen == 7;
}

int td_sgx_extension(td_der_t encoded, td_pck_identity_t *out)
{
    td_der_t r;
    unsigned seen = 0;
    if (!td_der_one(encoded, 0x30, &r)) return 0;
    while (r.len) {
        unsigned id; uint8_t tag; td_der_t v;
        if (!entry(&r, 0, &id, &tag, &v) || id < 1 || id > 7 ||
            (seen & (1u << (id-1)))) return 0;
        seen |= 1u << (id-1);
        switch (id) {
        case 1:
            if (tag != 4 || v.len != 16) return 0;
            memcpy(out->ppid, v.data, 16); break;
        case 2:
            if (tag != 0x30 || !tcb(v, out)) return 0;
            break;
        case 3:
            if (tag != 4 || v.len != 2) return 0;
            memcpy(out->pce_id, v.data, 2); break;
        case 4:
            if (tag != 4 || v.len != 6) return 0;
            memcpy(out->fmspc, v.data, 6); break;
        case 5:
            if (tag != 10 || v.len != 1 || v.data[0] > 1) return 0;
            out->sgx_type = v.data[0]; break;
        case 6:
            if (tag != 4 || v.len != 16) return 0;
            memcpy(out->platform_instance_id, v.data, 16); break;
        case 7:
            if (tag != 0x30 || !configuration(v, out)) return 0;
            break;
        }
    }
    return seen == (out->sgx_type ? 127u : 31u);
}
