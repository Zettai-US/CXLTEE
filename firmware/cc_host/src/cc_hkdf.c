/* cc_hkdf.c — HKDF over BearSSL HMAC. */
#include "cc_hkdf.h"
#include "bearssl_hash.h"
#include "bearssl_hmac.h"

static const br_hash_class *hash_vtable(cc_hash_t h)
{
    switch (h) {
    case CC_HASH_SHA256: return &br_sha256_vtable;
    case CC_HASH_SHA384: return &br_sha384_vtable;
    default:             return NULL;
    }
}

size_t cc_hash_size(cc_hash_t h)
{
    switch (h) {
    case CC_HASH_SHA256: return 32;
    case CC_HASH_SHA384: return 48;
    default:             return 0;
    }
}

cc_status_t cc_hash(cc_hash_t h, const uint8_t *in, size_t in_len, uint8_t *out)
{
    const br_hash_class *vt = hash_vtable(h);
    if (vt == NULL) return CC_ERR_UNSUPPORTED;
    if (out == NULL) return CC_ERR_NULL;
    if (in == NULL && in_len) return CC_ERR_NULL;

    br_hash_compat_context ctx;
    vt->init(&ctx.vtable);
    if (in_len) vt->update(&ctx.vtable, in, in_len);
    vt->out(&ctx.vtable, out);
    return CC_OK;
}

cc_status_t cc_hkdf_extract(cc_hash_t h,
                            const uint8_t *salt, size_t salt_len,
                            const uint8_t *ikm, size_t ikm_len,
                            uint8_t *prk)
{
    const br_hash_class *vt = hash_vtable(h);
    size_t hlen = cc_hash_size(h);
    if (vt == NULL) return CC_ERR_UNSUPPORTED;
    if (prk == NULL) return CC_ERR_NULL;
    if (ikm == NULL && ikm_len) return CC_ERR_NULL;
    if (salt == NULL && salt_len) return CC_ERR_NULL;

    /* RFC 5869: absent salt means HashLen zero bytes. */
    uint8_t zero_salt[CC_HASH_MAX_SIZE];
    if (salt == NULL) {
        for (size_t i = 0; i < hlen; i++) zero_salt[i] = 0;
        salt = zero_salt;
        salt_len = hlen;
    }

    /* PRK = HMAC(key = salt, message = IKM). */
    br_hmac_key_context kc;
    br_hmac_context hc;
    br_hmac_key_init(&kc, vt, salt, salt_len);
    br_hmac_init(&hc, &kc, 0);
    if (ikm_len) br_hmac_update(&hc, ikm, ikm_len);
    br_hmac_out(&hc, prk);

    for (size_t i = 0; i < sizeof(kc); i++) ((volatile uint8_t *)&kc)[i] = 0;
    return CC_OK;
}

cc_status_t cc_hkdf_expand(cc_hash_t h,
                           const uint8_t *prk, size_t prk_len,
                           const uint8_t *info, size_t info_len,
                           uint8_t *out, size_t out_len)
{
    const br_hash_class *vt = hash_vtable(h);
    size_t hlen = cc_hash_size(h);
    if (vt == NULL) return CC_ERR_UNSUPPORTED;
    if (prk == NULL || out == NULL) return CC_ERR_NULL;
    if (info == NULL && info_len != 0) return CC_ERR_NULL;
    if (prk_len == 0 || out_len == 0) return CC_ERR_SIZE;
    if (out_len > 255u * hlen) return CC_ERR_SIZE;   /* RFC 5869: L <= 255*HashLen */

    br_hmac_key_context kc;
    br_hmac_key_init(&kc, vt, prk, prk_len);

    uint8_t t[CC_HASH_MAX_SIZE];
    size_t t_len = 0;            /* T(0) is empty */
    size_t done = 0;
    uint8_t counter = 1;

    while (done < out_len) {
        br_hmac_context hc;
        br_hmac_init(&hc, &kc, 0);
        if (t_len) br_hmac_update(&hc, t, t_len);      /* T(i-1) */
        if (info_len) br_hmac_update(&hc, info, info_len);
        br_hmac_update(&hc, &counter, 1);              /* i, one byte */
        br_hmac_out(&hc, t);
        t_len = hlen;

        size_t take = out_len - done;
        if (take > hlen) take = hlen;
        for (size_t i = 0; i < take; i++) out[done + i] = t[i];
        done += take;
        counter++;
    }

    for (size_t i = 0; i < sizeof(t); i++) ((volatile uint8_t *)t)[i] = 0;
    for (size_t i = 0; i < sizeof(kc); i++) ((volatile uint8_t *)&kc)[i] = 0;
    return CC_OK;
}
