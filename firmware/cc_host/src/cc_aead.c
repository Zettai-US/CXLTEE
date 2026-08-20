/* cc_aead.c — AES-256-GCM over BearSSL (see cc_aead.h). */
#include "cc_aead.h"
#include "bearssl_block.h"
#include "bearssl_hash.h"
#include "bearssl_aead.h"

static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(void *p, size_t n)
{
    volatile uint8_t *q = (volatile uint8_t *)p;
    for (size_t i = 0; i < n; i++) q[i] = 0;
}

/* One GCM pass over `data` (in place). `encrypt` selects the direction; on
 * decrypt a tag mismatch yields CC_ERR_AUTH. */
static cc_status_t gcm_run(const uint8_t *key, size_t key_len,
                           const uint8_t *iv, size_t iv_len,
                           const uint8_t *aad, size_t aad_len,
                           uint8_t *data, size_t len,
                           uint8_t *tag, int encrypt)
{
    if (key == NULL || iv == NULL || tag == NULL) return CC_ERR_NULL;
    if (aad == NULL && aad_len) return CC_ERR_NULL;
    if (data == NULL && len) return CC_ERR_NULL;
    if (key_len != CC_AEAD_KEY_LEN) return CC_ERR_UNSUPPORTED;
    if (iv_len == 0) return CC_ERR_SIZE;

    br_aes_ct64_ctr_keys bc;
    br_gcm_context gc;

    br_aes_ct64_ctr_init(&bc, key, key_len);
    br_gcm_init(&gc, &bc.vtable, br_ghash_ctmul64);
    br_gcm_reset(&gc, iv, iv_len);
    if (aad_len) br_gcm_aad_inject(&gc, aad, aad_len);
    br_gcm_flip(&gc);
    if (len) br_gcm_run(&gc, encrypt, data, len);

    cc_status_t st = CC_OK;
    if (encrypt) {
        br_gcm_get_tag(&gc, tag);
    } else if (!br_gcm_check_tag(&gc, tag)) {
        st = CC_ERR_AUTH;
    }

    cc_memzero(&bc, sizeof(bc));
    cc_memzero(&gc, sizeof(gc));
    return st;
}

cc_status_t cc_aes_gcm_seal(const uint8_t *key, size_t key_len,
                            const uint8_t *iv, size_t iv_len,
                            const uint8_t *aad, size_t aad_len,
                            const uint8_t *pt, size_t len,
                            uint8_t *ct, uint8_t tag[CC_AEAD_TAG_LEN])
{
    if (ct == NULL && len) return CC_ERR_NULL;
    if (pt == NULL && len) return CC_ERR_NULL;
    if (len && ct != pt) cc_memcpy(ct, pt, len);
    return gcm_run(key, key_len, iv, iv_len, aad, aad_len, ct, len, tag, 1);
}

cc_status_t cc_aes_gcm_open(const uint8_t *key, size_t key_len,
                            const uint8_t *iv, size_t iv_len,
                            const uint8_t *aad, size_t aad_len,
                            const uint8_t *ct, size_t len,
                            uint8_t *pt, const uint8_t tag[CC_AEAD_TAG_LEN])
{
    if (pt == NULL && len) return CC_ERR_NULL;
    if (ct == NULL && len) return CC_ERR_NULL;
    if (tag == NULL) return CC_ERR_NULL;

    /* br_gcm_check_tag needs a writable copy; the caller's tag stays const. */
    uint8_t tagcopy[CC_AEAD_TAG_LEN];
    cc_memcpy(tagcopy, tag, CC_AEAD_TAG_LEN);

    if (len && pt != ct) cc_memcpy(pt, ct, len);
    cc_status_t st = gcm_run(key, key_len, iv, iv_len, aad, aad_len, pt, len, tagcopy, 0);
    if (st != CC_OK && len) cc_memzero(pt, len);

    cc_memzero(tagcopy, sizeof(tagcopy));
    return st;
}
