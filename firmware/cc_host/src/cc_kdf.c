/* cc_kdf.c — NVIDIA CC key schedule (HKDF-SHA256-Expand, see cc_kdf.h). */
#include "cc_kdf.h"
#include "cc_hkdf.h"

/* Local byte helpers — freestanding, no <string.h>. */
static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(void *p, size_t n)
{
    volatile uint8_t *q = (volatile uint8_t *)p;   /* volatile: not optimized away */
    for (size_t i = 0; i < n; i++) q[i] = 0;
}
static size_t cc_strlen(const char *s)
{
    size_t n = 0;
    while (s[n]) n++;
    return n;
}
static int cc_is_all_zero(const uint8_t *p, size_t n)
{
    uint8_t acc = 0;
    for (size_t i = 0; i < n; i++) acc |= p[i];
    return acc == 0;
}
static int cc_overlaps(const void *a, size_t an, const void *b, size_t bn)
{
    if (a == NULL || b == NULL) return 0;
    uintptr_t x = (uintptr_t)a, y = (uintptr_t)b;
    return x <= y ? y - x < an : x - y < bn;
}

/* The CC key schedule is SHA-256 by contract. Its 32-byte input is NVIDIA's
 * exporter prefix, even when SPDM negotiated SHA-384. Kept as its own name
 * so call sites read as the NVIDIA contract rather than generic HKDF. */
cc_status_t cc_hkdf_sha256_expand(const uint8_t *prk, size_t prk_len,
                                  const uint8_t *info, size_t info_len,
                                  uint8_t *out, size_t out_len)
{
    return cc_hkdf_expand(CC_HASH_SHA256, prk, prk_len, info, info_len, out, out_len);
}

cc_status_t cc_lce_label(unsigned lce, cc_dir_t dir, cc_class_t cls,
                         char *out, size_t out_len, size_t *out_len_used)
{
    static const char *const dirs[] = { "h2d", "d2h" };
    static const char *const clss[] = { "user", "kernel", "p2p" };

    if (out == NULL) return CC_ERR_NULL;
    if (out_len < CC_LCE_LABEL_MAX) return CC_ERR_SIZE;
    if (lce > 15u) return CC_ERR_UNSUPPORTED;
    if (dir != CC_DIR_H2D && dir != CC_DIR_D2H) return CC_ERR_UNSUPPORTED;
    if (cls != CC_CLASS_USER && cls != CC_CLASS_KERNEL && cls != CC_CLASS_P2P)
        return CC_ERR_UNSUPPORTED;

    size_t n = 0;
    out[n++] = 'L'; out[n++] = 'c'; out[n++] = 'e';
    out[n++] = (char)('0' + (lce / 10u));      /* always two digits: Lce00.. */
    out[n++] = (char)('0' + (lce % 10u));
    out[n++] = '_';
    for (const char *p = dirs[dir]; *p; p++) out[n++] = *p;
    out[n++] = '_';
    for (const char *p = clss[cls]; *p; p++) out[n++] = *p;
    out[n] = '\0';

    if (out_len_used) *out_len_used = n;
    return CC_OK;
}

cc_status_t cc_derive_global_key(const uint8_t master[CC_MASTER_KEY_LEN],
                                 const char *label,
                                 uint8_t key[CC_KEY_LEN])
{
    if (master == NULL || label == NULL || key == NULL) return CC_ERR_NULL;
    return cc_hkdf_sha256_expand(master, CC_MASTER_KEY_LEN,
                                 (const uint8_t *)label, cc_strlen(label),
                                 key, CC_KEY_LEN);
}

cc_status_t cc_keyseed_init(const uint8_t master[CC_MASTER_KEY_LEN],
                            cc_keyseed_t *ks)
{
    if (master == NULL || ks == NULL) return CC_ERR_NULL;
    cc_status_t st = cc_hkdf_sha256_expand(
        master, CC_MASTER_KEY_LEN,
        (const uint8_t *)CC_LABEL_INITIAL_KEYSEED, cc_strlen(CC_LABEL_INITIAL_KEYSEED),
        ks->seed, CC_SEED_LEN);
    if (st != CC_OK) { cc_memzero(ks, sizeof(*ks)); return st; }
    ks->generation = 0;
    return CC_OK;
}

cc_status_t cc_keyseed_next(cc_keyseed_t *ks,
                            uint8_t h2d[CC_KEY_LEN],
                            uint8_t d2h[CC_KEY_LEN])
{
    if (ks == NULL) return CC_ERR_NULL;
    /* Shape errors leave state and outputs untouched: wiping an aliased output
     * would itself corrupt the live seed. Callers serialize this primitive. */
    if (cc_overlaps(h2d, CC_KEY_LEN, d2h, CC_KEY_LEN) ||
        cc_overlaps(h2d, CC_KEY_LEN, ks, sizeof *ks) ||
        cc_overlaps(d2h, CC_KEY_LEN, ks, sizeof *ks))
        return CC_ERR_UNSUPPORTED;

    uint8_t next[CC_SEED_LEN] = {0};
    uint8_t hk[CC_KEY_LEN] = {0}, dk[CC_KEY_LEN] = {0};
    cc_status_t st = CC_OK;
    if (ks->generation == UINT64_MAX || cc_is_all_zero(ks->seed, CC_SEED_LEN)) {
        st = CC_ERR_STATE;
        goto out;
    }

    if (h2d != NULL) {
        st = cc_hkdf_sha256_expand(ks->seed, CC_SEED_LEN,
                                   (const uint8_t *)CC_LABEL_H2D_UPDATE_KEY,
                                   cc_strlen(CC_LABEL_H2D_UPDATE_KEY), hk, CC_KEY_LEN);
        if (st != CC_OK) goto out;
        /* LCEs raise an error/interrupt on an all-zero key — treat as fatal. */
        if (cc_is_all_zero(hk, CC_KEY_LEN)) { st = CC_ERR_WEAK_KEY; goto out; }
    }
    if (d2h != NULL) {
        st = cc_hkdf_sha256_expand(ks->seed, CC_SEED_LEN,
                                   (const uint8_t *)CC_LABEL_D2H_UPDATE_KEY,
                                   cc_strlen(CC_LABEL_D2H_UPDATE_KEY), dk, CC_KEY_LEN);
        if (st != CC_OK) goto out;
        if (cc_is_all_zero(dk, CC_KEY_LEN)) { st = CC_ERR_WEAK_KEY; goto out; }
    }

    /* Publish only after both outputs and the next seed have succeeded. */
    st = cc_hkdf_sha256_expand(ks->seed, CC_SEED_LEN,
                               (const uint8_t *)CC_LABEL_UPDATE_KEYSEED,
                               cc_strlen(CC_LABEL_UPDATE_KEYSEED),
                               next, CC_SEED_LEN);
    if (st != CC_OK) goto out;
    if (cc_is_all_zero(next, CC_SEED_LEN)) { st = CC_ERR_WEAK_KEY; goto out; }
    if (h2d) cc_memcpy(h2d, hk, CC_KEY_LEN);
    if (d2h) cc_memcpy(d2h, dk, CC_KEY_LEN);
    cc_memcpy(ks->seed, next, CC_SEED_LEN);
    ks->generation++;

out:
    cc_memzero(next, sizeof next);
    cc_memzero(hk, sizeof hk);
    cc_memzero(dk, sizeof dk);
    if (st != CC_OK) {
        /* Fail closed: never leave a half-derived key pair usable. */
        if (h2d) cc_memzero(h2d, CC_KEY_LEN);
        if (d2h) cc_memzero(d2h, CC_KEY_LEN);
        cc_keyseed_wipe(ks);
    }
    return st;
}

void cc_keyseed_wipe(cc_keyseed_t *ks)
{
    if (ks) cc_memzero(ks, sizeof(*ks));
}
