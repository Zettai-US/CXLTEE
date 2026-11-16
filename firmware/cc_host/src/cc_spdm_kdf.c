/* cc_spdm_kdf.c — SPDM session key schedule (see cc_spdm_kdf.h). */
#include "cc_spdm_kdf.h"

/* "spdm1.1 " — 8 bytes; the version digits are patched per session. */
#define BIN_PREFIX      "spdm1.1 "
#define BIN_PREFIX_LEN  8
#define BIN_MAJOR_OFF   (2 + 4)   /* index of the major digit within `out` */
#define BIN_MINOR_OFF   (2 + 6)   /* index of the minor digit */

static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(void *p, size_t n)
{
    volatile uint8_t *q = (volatile uint8_t *)p;
    for (size_t i = 0; i < n; i++) q[i] = 0;
}
static size_t cc_strlen(const char *s)
{
    size_t n = 0;
    while (s[n]) n++;
    return n;
}

cc_status_t cc_spdm_bin_concat(uint16_t spdm_version,
                               const char *label, size_t label_len,
                               const uint8_t *context, size_t context_len,
                               uint16_t length,
                               uint8_t *out, size_t *out_len)
{
    if (label == NULL || out == NULL || out_len == NULL) return CC_ERR_NULL;
    if (context == NULL && context_len) return CC_ERR_NULL;

    size_t need = 2u + BIN_PREFIX_LEN + label_len + (context ? context_len : 0u);
    if (*out_len < need) return CC_ERR_SIZE;

    size_t n = 0;
    out[n++] = (uint8_t)(length & 0xFFu);          /* LE16 length */
    out[n++] = (uint8_t)((length >> 8) & 0xFFu);

    static const char prefix[] = BIN_PREFIX;
    for (size_t i = 0; i < BIN_PREFIX_LEN; i++) out[n++] = (uint8_t)prefix[i];

    /* Patch the version digits in place: "spdm1.1 " -> "spdm1.2 " etc.
     * These bytes are hashed, so a version mismatch changes every key. */
    out[BIN_MAJOR_OFF] = (uint8_t)('0' + ((spdm_version >> 12) & 0xFu));
    out[BIN_MINOR_OFF] = (uint8_t)('0' + ((spdm_version >> 8) & 0xFu));

    for (size_t i = 0; i < label_len; i++) out[n++] = (uint8_t)label[i];
    if (context) { cc_memcpy(out + n, context, context_len); n += context_len; }

    *out_len = n;
    return CC_OK;
}

/* Expand `secret` with bin_str(label, context) into `out_len` bytes. */
static cc_status_t expand_label(const cc_spdm_secrets_t *s,
                                const uint8_t *secret,
                                const char *label,
                                const uint8_t *context, size_t context_len,
                                uint8_t *out, size_t out_len)
{
    uint8_t bin[CC_SPDM_BIN_STR_MAX];
    size_t bin_len = sizeof(bin);
    size_t hlen = cc_hash_size(s->hash);

    cc_status_t st = cc_spdm_bin_concat(s->version, label, cc_strlen(label),
                                        context, context_len,
                                        (uint16_t)out_len, bin, &bin_len);
    if (st != CC_OK) return st;
    st = cc_hkdf_expand(s->hash, secret, hlen, bin, bin_len, out, out_len);
    cc_memzero(bin, sizeof(bin));
    return st;
}

cc_status_t cc_spdm_next_traffic_secret(const cc_spdm_secrets_t *s,
    const uint8_t *current, uint8_t next[CC_HASH_MAX_SIZE])
{
    if (!s || !current || !next) return CC_ERR_NULL;
    size_t n = cc_hash_size(s->hash);
    if (!n || (s->version != CC_SPDM_VERSION_11 &&
               s->version != CC_SPDM_VERSION_12)) return CC_ERR_UNSUPPORTED;
    uint8_t tmp[CC_HASH_MAX_SIZE] = {0};
    cc_status_t st = expand_label(s, current, CC_SPDM_LABEL_TRAFFIC_UPD,
                                  NULL, 0, tmp, n);
    if (st == CC_OK) cc_memcpy(next, tmp, sizeof tmp);
    cc_memzero(tmp, sizeof tmp);
    return st;
}

cc_status_t cc_spdm_derive_handshake_secrets(cc_spdm_secrets_t *s,
                                             cc_hash_t hash, uint16_t version,
                                             const uint8_t *dhe_secret, size_t dhe_len,
                                             const uint8_t *th1, size_t th1_len)
{
    if (s == NULL || dhe_secret == NULL || th1 == NULL) return CC_ERR_NULL;
    size_t hlen = cc_hash_size(hash);
    if (hlen == 0) return CC_ERR_UNSUPPORTED;
    if (dhe_len == 0 || th1_len != hlen) return CC_ERR_SIZE;

    cc_memzero(s, sizeof(*s));
    s->hash = hash;
    s->version = version;

    /* handshake_secret = HKDF-Extract(salt = HashLen zero bytes, ikm = Z). */
    cc_status_t st = cc_hkdf_extract(hash, NULL, 0, dhe_secret, dhe_len,
                                     s->handshake_secret);
    if (st != CC_OK) goto fail;

    st = expand_label(s, s->handshake_secret, CC_SPDM_LABEL_REQ_HS_DATA,
                      th1, th1_len, s->request_handshake_secret, hlen);
    if (st != CC_OK) goto fail;

    st = expand_label(s, s->handshake_secret, CC_SPDM_LABEL_RSP_HS_DATA,
                      th1, th1_len, s->response_handshake_secret, hlen);
    if (st != CC_OK) goto fail;

    return CC_OK;
fail:
    cc_memzero(s, sizeof(*s));
    return st;
}

cc_status_t cc_spdm_derive_data_secrets(cc_spdm_secrets_t *s,
                                        const uint8_t *th2, size_t th2_len)
{
    if (s == NULL || th2 == NULL) return CC_ERR_NULL;
    size_t hlen = cc_hash_size(s->hash);
    if (hlen == 0) return CC_ERR_UNSUPPORTED;
    if (th2_len != hlen) return CC_ERR_SIZE;

    /* salt1 = Expand(handshake_secret, "derived"); then
     * master_secret = Extract(salt = salt1, ikm = HashLen zero bytes). */
    uint8_t salt1[CC_HASH_MAX_SIZE];
    uint8_t zero_ikm[CC_HASH_MAX_SIZE];
    cc_memzero(zero_ikm, sizeof(zero_ikm));

    cc_status_t st = expand_label(s, s->handshake_secret, CC_SPDM_LABEL_DERIVED,
                                  NULL, 0, salt1, hlen);
    if (st != CC_OK) goto out;

    st = cc_hkdf_extract(s->hash, salt1, hlen, zero_ikm, hlen, s->master_secret);
    if (st != CC_OK) goto out;

    st = expand_label(s, s->master_secret, CC_SPDM_LABEL_REQ_APP_DATA,
                      th2, th2_len, s->request_data_secret, hlen);
    if (st != CC_OK) goto out;

    st = expand_label(s, s->master_secret, CC_SPDM_LABEL_RSP_APP_DATA,
                      th2, th2_len, s->response_data_secret, hlen);
    if (st != CC_OK) goto out;

    /* The one the CC stack actually wants. */
    st = expand_label(s, s->master_secret, CC_SPDM_LABEL_EXP_MASTER,
                      th2, th2_len, s->export_master_secret, hlen);

out:
    cc_memzero(salt1, sizeof(salt1));
    cc_memzero(zero_ikm, sizeof(zero_ikm));
    if (st != CC_OK) cc_memzero(s, sizeof(*s));
    return st;
}

cc_status_t cc_spdm_derive_aead_key_iv(const cc_spdm_secrets_t *s,
                                       const uint8_t *traffic_secret,
                                       uint8_t *key, size_t key_len,
                                       uint8_t *iv, size_t iv_len)
{
    if (s == NULL || traffic_secret == NULL || key == NULL || iv == NULL)
        return CC_ERR_NULL;
    if (key_len == 0 || iv_len == 0) return CC_ERR_SIZE;

    cc_status_t st = expand_label(s, traffic_secret, CC_SPDM_LABEL_KEY,
                                  NULL, 0, key, key_len);
    if (st != CC_OK) return st;
    st = expand_label(s, traffic_secret, CC_SPDM_LABEL_IV, NULL, 0, iv, iv_len);
    if (st != CC_OK) cc_memzero(key, key_len);
    return st;
}

cc_status_t cc_spdm_derive_finished_key(const cc_spdm_secrets_t *s,
                                        const uint8_t *handshake_secret,
                                        uint8_t *finished_key)
{
    if (s == NULL || handshake_secret == NULL || finished_key == NULL)
        return CC_ERR_NULL;
    size_t hlen = cc_hash_size(s->hash);
    if (hlen == 0) return CC_ERR_UNSUPPORTED;
    return expand_label(s, handshake_secret, CC_SPDM_LABEL_FINISHED,
                        NULL, 0, finished_key, hlen);
}

cc_status_t cc_spdm_export_master_key(const cc_spdm_secrets_t *s,
                                      uint8_t *out, size_t out_len)
{
    if (s == NULL || out == NULL) return CC_ERR_NULL;
    size_t hlen = cc_hash_size(s->hash);
    if (hlen == 0) return CC_ERR_UNSUPPORTED;
    /* Generic SPDM export: callers must request the entire secret. The
     * NVIDIA-specific prefix contract has a separately named adapter. */
    if (out_len != hlen) return CC_ERR_SIZE;
    cc_memcpy(out, s->export_master_secret, hlen);
    return CC_OK;
}

cc_status_t cc_spdm_export_nvidia_master_key(const cc_spdm_secrets_t *s,
                                             uint8_t *out, size_t out_len)
{
    if (s == NULL || out == NULL) return CC_ERR_NULL;
    if (out_len != 32u) return CC_ERR_SIZE;
    if (s->hash != CC_HASH_SHA256 && s->hash != CC_HASH_SHA384)
        return CC_ERR_UNSUPPORTED;
    cc_memcpy(out, s->export_master_secret, out_len);
    return CC_OK;
}

void cc_spdm_secrets_wipe(cc_spdm_secrets_t *s)
{
    if (s) cc_memzero(s, sizeof(*s));
}
