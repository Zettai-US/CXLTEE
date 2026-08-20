/* cc_ccsl.c — CC secured-message layer over BearSSL AES-256-GCM.
 *
  * AES-256-GCM comes from cc_aead (constant-time bitsliced AES + GHASH); this
 * tables) and br_ghash_ctmul64 (no data-dependent branches). This code runs in
 * the TEE next to the keys; a table-driven AES would be a cache side channel.
 */
#include "cc_ccsl.h"
#include "cc_aead.h"

static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(void *p, size_t n)
{
    volatile uint8_t *q = (volatile uint8_t *)p;
    for (size_t i = 0; i < n; i++) q[i] = 0;
}

/* Little-endian load/store of the counter field. */
static uint64_t ctr_load(const uint8_t *iv, unsigned nbytes)
{
    uint64_t v = 0;
    for (unsigned i = 0; i < nbytes; i++) v |= (uint64_t)iv[i] << (8u * i);
    return v;
}
static void ctr_store(uint8_t *iv, unsigned nbytes, uint64_t v)
{
    for (unsigned i = 0; i < nbytes; i++) iv[i] = (uint8_t)(v >> (8u * i));
}

/* Increment the channel counter, refusing to wrap.
 *
 * Deviation from the reference implementation, deliberate: NVIDIA's 64-bit
 * branch range-checks only the low 32 bits of the counter, so the guard cannot
 * fire and the counter can wrap after 2^64 messages. We check the full width.
 * Ours is strictly more conservative — it fails closed where theirs would
 * silently reuse an IV — and the divergence is unreachable in practice. */
static cc_status_t ctr_increment(uint8_t *iv, cc_ctr_size_t size, uint64_t inc)
{
    unsigned nbytes;
    uint64_t max;

    switch (size) {
    case CC_CTR_32: nbytes = 4; max = 0xFFFFFFFFull;         break;
    case CC_CTR_64: nbytes = 8; max = 0xFFFFFFFFFFFFFFFFull; break;
    default: return CC_ERR_UNSUPPORTED;
    }
    if (inc == 0 || inc > max) return CC_ERR_SIZE;

    uint64_t cur = ctr_load(iv, nbytes);
    if (cur > max - inc) return CC_ERR_IV_OVERFLOW;   /* rekey required */
    ctr_store(iv, nbytes, cur + inc);
    return CC_OK;
}

/* Build the effective GCM IV: counter_iv XOR mask. */
static void iv_apply_mask(uint8_t out[CC_IV_LEN],
                          const uint8_t counter_iv[CC_IV_LEN],
                          const uint8_t mask[CC_IV_LEN])
{
    for (size_t i = 0; i < CC_IV_LEN; i++) out[i] = counter_iv[i] ^ mask[i];
}

cc_status_t cc_channel_init(cc_channel_t *ch,
                            const uint8_t key[CC_KEY_LEN],
                            const uint8_t iv[CC_IV_LEN],
                            const uint8_t iv_mask[CC_IV_LEN],
                            cc_ctr_size_t ctr_size)
{
    if (ch == NULL || key == NULL) return CC_ERR_NULL;
    if (ctr_size != CC_CTR_32 && ctr_size != CC_CTR_64) return CC_ERR_UNSUPPORTED;

    cc_memzero(ch, sizeof(*ch));
    cc_memcpy(ch->key, key, CC_KEY_LEN);
    if (iv)      cc_memcpy(ch->iv, iv, CC_IV_LEN);
    if (iv_mask) cc_memcpy(ch->iv_mask, iv_mask, CC_IV_LEN);
    ch->ctr_size = ctr_size;
    return CC_OK;
}

void cc_channel_wipe(cc_channel_t *ch)
{
    if (ch) cc_memzero(ch, sizeof(*ch));
}

cc_status_t cc_channel_advance(cc_channel_t *ch, uint64_t increment)
{
    if (ch == NULL) return CC_ERR_NULL;
    return ctr_increment(ch->iv, ch->ctr_size, increment);
}

cc_status_t cc_ccsl_encrypt(cc_channel_t *ch,
                            const uint8_t *aad, size_t aad_len,
                            const uint8_t *pt, size_t len,
                            uint8_t *ct, uint8_t tag[CC_TAG_LEN])
{
    if (ch == NULL || ct == NULL || tag == NULL) return CC_ERR_NULL;
    if (pt == NULL && len) return CC_ERR_NULL;
    if (aad == NULL && aad_len) return CC_ERR_NULL;
    if (len == 0) return CC_ERR_SIZE;

    cc_status_t st = ctr_increment(ch->iv, ch->ctr_size, 1);
    if (st != CC_OK) return st;

    uint8_t iv[CC_IV_LEN];
    iv_apply_mask(iv, ch->iv, ch->iv_mask);

    st = cc_aes_gcm_seal(ch->key, CC_KEY_LEN, iv, CC_IV_LEN, aad, aad_len, pt, len, ct, tag);

    cc_memzero(iv, sizeof(iv));
    return st;
}

cc_status_t cc_ccsl_decrypt(cc_channel_t *ch,
                            const uint8_t *aad, size_t aad_len,
                            const uint8_t *ct, size_t len,
                            uint8_t *pt, const uint8_t tag[CC_TAG_LEN])
{
    if (ch == NULL || pt == NULL || tag == NULL) return CC_ERR_NULL;
    if (ct == NULL && len) return CC_ERR_NULL;
    if (aad == NULL && aad_len) return CC_ERR_NULL;
    if (len == 0) return CC_ERR_SIZE;

    cc_status_t st = ctr_increment(ch->iv, ch->ctr_size, 1);
    if (st != CC_OK) return st;

    uint8_t iv[CC_IV_LEN];
    iv_apply_mask(iv, ch->iv, ch->iv_mask);

    st = cc_aes_gcm_open(ch->key, CC_KEY_LEN, iv, CC_IV_LEN, aad, aad_len, ct, len, pt, tag);

    cc_memzero(iv, sizeof(iv));
    return st;
}

cc_status_t cc_ccsl_encrypt_with_iv(const cc_channel_t *ch,
                                    const uint8_t counter_iv[CC_IV_LEN],
                                    const uint8_t *aad, size_t aad_len,
                                    const uint8_t *pt, size_t len,
                                    uint8_t *ct, uint8_t tag[CC_TAG_LEN])
{
    if (ch == NULL || counter_iv == NULL || ct == NULL || tag == NULL) return CC_ERR_NULL;
    if (pt == NULL && len) return CC_ERR_NULL;
    if (aad == NULL && aad_len) return CC_ERR_NULL;
    if (len == 0) return CC_ERR_SIZE;

    uint8_t iv[CC_IV_LEN];
    iv_apply_mask(iv, counter_iv, ch->iv_mask);

    cc_status_t st = cc_aes_gcm_seal(ch->key, CC_KEY_LEN, iv, CC_IV_LEN,
                                     aad, aad_len, pt, len, ct, tag);

    cc_memzero(iv, sizeof(iv));
    return st;
}

cc_status_t cc_ccsl_decrypt_with_iv(const cc_channel_t *ch,
                                    const uint8_t counter_iv[CC_IV_LEN],
                                    const uint8_t *aad, size_t aad_len,
                                    const uint8_t *ct, size_t len,
                                    uint8_t *pt, const uint8_t tag[CC_TAG_LEN])
{
    if (ch == NULL || counter_iv == NULL || pt == NULL || tag == NULL) return CC_ERR_NULL;
    if (ct == NULL && len) return CC_ERR_NULL;
    if (aad == NULL && aad_len) return CC_ERR_NULL;
    if (len == 0) return CC_ERR_SIZE;

    uint8_t iv[CC_IV_LEN];
    iv_apply_mask(iv, counter_iv, ch->iv_mask);

    cc_status_t st = cc_aes_gcm_open(ch->key, CC_KEY_LEN, iv, CC_IV_LEN,
                                     aad, aad_len, ct, len, pt, tag);

    cc_memzero(iv, sizeof(iv));
    return st;
}
