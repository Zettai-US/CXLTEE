/* cc_spdm_record.c — SPDM secured-message records (see cc_spdm_record.h). */
#include "cc_spdm_record.h"
#include "cc_record_scratch.h"

/* Bare metal uses bounded stack scratch; the TD kernel build selects private
 * per-call storage because its RM alternate stack has only 12 KiB total. */
#ifndef CC_SPDM_REC_MAX_PLAIN
/* Bound scratch by the existing secured-record transport capacity, not the
 * nominal application-message size. The encrypted plaintext also contains
 * its length and optional padding. A physical GPU response had 4105 encrypted
 * bytes inside a 4127-byte record; the former 4096-byte guard rejected it
 * before authentication. Transport and caller output bounds remain enforced. */
#define CC_SPDM_REC_MAX_PLAIN 4160
#endif

static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(void *p, size_t n)
{
    volatile uint8_t *q = (volatile uint8_t *)p;
    for (size_t i = 0; i < n; i++) q[i] = 0;
}
static void put_le16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
}
static uint16_t get_le16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}
static void put_le(uint8_t *p, uint64_t v, unsigned n)
{
    for (unsigned i = 0; i < n; i++) p[i] = (uint8_t)(v >> (8u * i));
}

/* AEAD IV = salt XOR sequence_number, the counter zero-extended from index 0
 * (little-endian form; the big-endian variant places it at the high indices). */
static void build_iv(uint8_t iv[CC_SPDM_SALT_LEN],
                     const uint8_t salt[CC_SPDM_SALT_LEN], uint64_t seq)
{
    cc_memcpy(iv, salt, CC_SPDM_SALT_LEN);
    for (unsigned i = 0; i < 8; i++) iv[i] ^= (uint8_t)(seq >> (8u * i));
}

/* Header (also the AAD): session_id || seq(seq_hdr_len) || length. */
static size_t build_header(uint8_t *hdr, uint32_t session_id,
                           uint8_t seq_hdr_len, uint64_t seq, uint16_t length)
{
    size_t n = 0;
    put_le(hdr + n, session_id, 4); n += 4;
    if (seq_hdr_len) { put_le(hdr + n, seq, seq_hdr_len); n += seq_hdr_len; }
    put_le16(hdr + n, length); n += 2;
    return n;
}

cc_status_t cc_spdm_record_init(cc_spdm_record_ctx_t *ctx,
                                uint32_t session_id, uint8_t seq_hdr_len,
                                const uint8_t *tx_key, const uint8_t *tx_salt,
                                const uint8_t *rx_key, const uint8_t *rx_salt)
{
    if (ctx == NULL || tx_key == NULL || tx_salt == NULL ||
        rx_key == NULL || rx_salt == NULL) return CC_ERR_NULL;
    if (seq_hdr_len > CC_SPDM_MAX_SEQ_HDR) return CC_ERR_UNSUPPORTED;

    cc_memzero(ctx, sizeof(*ctx));
    ctx->session_id = session_id;
    ctx->seq_hdr_len = seq_hdr_len;
    cc_memcpy(ctx->tx.key, tx_key, CC_AEAD_KEY_LEN);
    cc_memcpy(ctx->tx.salt, tx_salt, CC_SPDM_SALT_LEN);
    cc_memcpy(ctx->rx.key, rx_key, CC_AEAD_KEY_LEN);
    cc_memcpy(ctx->rx.salt, rx_salt, CC_SPDM_SALT_LEN);
    return CC_OK;
}

void cc_spdm_record_wipe(cc_spdm_record_ctx_t *ctx)
{
    if (ctx) cc_memzero(ctx, sizeof(*ctx));
}

size_t cc_spdm_record_size(uint8_t seq_hdr_len, size_t app_len, size_t pad_len)
{
    return 4u + seq_hdr_len + 2u          /* header */
         + 2u + app_len + pad_len         /* ciphertext: len field + payload + pad */
         + CC_AEAD_TAG_LEN;               /* tag */
}

cc_status_t cc_spdm_record_encode(cc_spdm_record_ctx_t *ctx,
                                  const uint8_t *app, size_t app_len,
                                  const uint8_t *pad, size_t pad_len,
                                  uint8_t *out, size_t *out_len)
{
    if (ctx == NULL || out == NULL || out_len == NULL) return CC_ERR_NULL;
    if (app == NULL && app_len) return CC_ERR_NULL;
    if (pad == NULL && pad_len) return CC_ERR_NULL;
    if (app_len == 0) return CC_ERR_SIZE;
    if (app_len > 0xFFFFu) return CC_ERR_SIZE;

    size_t plain_len = 2u + app_len + pad_len;
    if (plain_len > CC_SPDM_REC_MAX_PLAIN) return CC_ERR_SIZE;
    size_t total = cc_spdm_record_size(ctx->seq_hdr_len, app_len, pad_len);
    if (plain_len + CC_AEAD_TAG_LEN > 0xFFFFu) return CC_ERR_SIZE;
    if (*out_len < total) { *out_len = total; return CC_ERR_SIZE; }

    /* Never wrap the sequence number: a repeated (key, IV) breaks GCM. */
    if (ctx->tx.sequence_number == 0xFFFFFFFFFFFFFFFFull) return CC_ERR_IV_OVERFLOW;

    uint64_t seq = ctx->tx.sequence_number;
    uint8_t hdr[CC_SPDM_REC_HDR_MAX];
    size_t hdr_len = build_header(hdr, ctx->session_id, ctx->seq_hdr_len, seq,
                                  (uint16_t)(plain_len + CC_AEAD_TAG_LEN));

    /* Assemble the plaintext: app_data_length || app_data || padding. */
#ifdef CC_RECORD_PRIVATE_SCRATCH
    uint8_t *plain = cc_record_private_allocate(CC_SPDM_REC_MAX_PLAIN);
    if (!plain) return CC_ERR_INTERNAL;
#else
    uint8_t plain[CC_SPDM_REC_MAX_PLAIN];
#endif
    put_le16(plain, (uint16_t)app_len);
    cc_memcpy(plain + 2, app, app_len);
    if (pad_len) cc_memcpy(plain + 2 + app_len, pad, pad_len);

    uint8_t iv[CC_SPDM_SALT_LEN];
    build_iv(iv, ctx->tx.salt, seq);

    cc_memcpy(out, hdr, hdr_len);
    cc_status_t st = cc_aes_gcm_seal(ctx->tx.key, CC_AEAD_KEY_LEN,
                                     iv, CC_SPDM_SALT_LEN,
                                     hdr, hdr_len,
                                     plain, plain_len,
                                     out + hdr_len, out + hdr_len + plain_len);
    if (st == CC_OK) {
        ctx->tx.sequence_number++;      /* only on success */
        *out_len = total;
    }

    cc_memzero(plain, CC_SPDM_REC_MAX_PLAIN);
#ifdef CC_RECORD_PRIVATE_SCRATCH
    cc_record_private_release(plain);
#endif
    cc_memzero(iv, sizeof(iv));
    return st;
}

cc_status_t cc_spdm_record_decode(cc_spdm_record_ctx_t *ctx,
                                  const uint8_t *rec, size_t rec_len,
                                  uint8_t *app, size_t *app_len)
{
    if (ctx == NULL || rec == NULL || app == NULL || app_len == NULL)
        return CC_ERR_NULL;

    size_t hdr_len = 4u + ctx->seq_hdr_len + 2u;
    /* Smallest legal record: header + the 2-byte length field + tag. */
    if (rec_len < hdr_len + 2u + CC_AEAD_TAG_LEN) return CC_ERR_SIZE;

    /* The session id is authenticated (it is part of the AAD), but check it
     * up front so a misrouted record fails fast and unambiguously. */
    uint32_t sid = (uint32_t)rec[0] | ((uint32_t)rec[1] << 8) |
                   ((uint32_t)rec[2] << 16) | ((uint32_t)rec[3] << 24);
    if (sid != ctx->session_id) return CC_ERR_AUTH;

    uint16_t length = get_le16(rec + hdr_len - 2u);
    if ((size_t)length + hdr_len != rec_len) return CC_ERR_SIZE;
    if (length < 2u + CC_AEAD_TAG_LEN) return CC_ERR_SIZE;

    size_t cipher_len = (size_t)length - CC_AEAD_TAG_LEN;
    if (cipher_len > CC_SPDM_REC_MAX_PLAIN) return CC_ERR_SIZE;

    if (ctx->rx.sequence_number == 0xFFFFFFFFFFFFFFFFull) return CC_ERR_IV_OVERFLOW;

    uint8_t iv[CC_SPDM_SALT_LEN];
    build_iv(iv, ctx->rx.salt, ctx->rx.sequence_number);

#ifdef CC_RECORD_PRIVATE_SCRATCH
    uint8_t *plain = cc_record_private_allocate(CC_SPDM_REC_MAX_PLAIN);
    if (!plain) {
        cc_memzero(iv, sizeof(iv));
        return CC_ERR_INTERNAL;
    }
#else
    uint8_t plain[CC_SPDM_REC_MAX_PLAIN];
#endif
    cc_status_t st = cc_aes_gcm_open(ctx->rx.key, CC_AEAD_KEY_LEN,
                                     iv, CC_SPDM_SALT_LEN,
                                     rec, hdr_len,                 /* AAD */
                                     rec + hdr_len, cipher_len,
                                     plain, rec + hdr_len + cipher_len);
    if (st != CC_OK) goto out;

    /* Authenticated from here on — but still range-check, because a peer may
     * be buggy or hostile and an inconsistent length must not read past the
     * decrypted buffer. */
    uint16_t adl = get_le16(plain);
    if ((size_t)adl + 2u > cipher_len) { st = CC_ERR_SIZE; goto out; }
    if (*app_len < adl) { *app_len = adl; st = CC_ERR_SIZE; goto out; }

    cc_memcpy(app, plain + 2, adl);
    *app_len = adl;
    ctx->rx.sequence_number++;          /* only on success: forgeries cannot desync */

out:
    cc_memzero(plain, CC_SPDM_REC_MAX_PLAIN);
#ifdef CC_RECORD_PRIVATE_SCRATCH
    cc_record_private_release(plain);
#endif
    cc_memzero(iv, sizeof(iv));
    return st;
}
