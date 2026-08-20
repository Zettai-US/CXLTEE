/* kat_kdf.c — the CC key schedule against independently-computed vectors.
 *
 * Vectors in cc_vectors.h come from scratchpad/genvec.py (Python hmac/hashlib
 * + `cryptography`), which reproduces the published RFC 5869 OKMs exactly — so
 * a match here is cross-implementation evidence, not self-agreement.
 */
#include <stdio.h>
#include <string.h>
#include "cc_kdf.h"
#include "cc_vectors.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)
#define EQ(a,b,n) (memcmp((a),(b),(n))==0)

static void derive_and_check(const char *label, const uint8_t *want, const char *msg)
{
    uint8_t k[CC_KEY_LEN];
    cc_status_t st = cc_derive_global_key(test_master_key, label, k);
    CHECK(st == CC_OK && EQ(k, want, CC_KEY_LEN), msg);
}

int main(void)
{
    /* --- HKDF-Expand primitive, RFC 5869 --------------------------------- */
    uint8_t okm[42];
    cc_status_t st = cc_hkdf_sha256_expand(rfc5869_tc1_prk, sizeof rfc5869_tc1_prk,
                                           rfc5869_tc1_info, sizeof rfc5869_tc1_info,
                                           okm, sizeof okm);
    CHECK(st == CC_OK && EQ(okm, rfc5869_tc1_okm, sizeof okm), "RFC 5869 TC1 Expand (multi-block)");

    st = cc_hkdf_sha256_expand(rfc5869_tc3_prk, sizeof rfc5869_tc3_prk,
                               NULL, 0, okm, sizeof okm);
    CHECK(st == CC_OK && EQ(okm, rfc5869_tc3_okm, sizeof okm), "RFC 5869 TC3 Expand (empty info)");

    /* --- Blackwell per-channel forward ratchet ---------------------------- */
    cc_keyseed_t ks;
    st = cc_keyseed_init(test_master_key, &ks);
    CHECK(st == CC_OK && EQ(ks.seed, kat_seed0, CC_SEED_LEN), "keyseed_init -> seed0 (\"ce_channel\")");

    uint8_t h2d[CC_KEY_LEN], d2h[CC_KEY_LEN];
    st = cc_keyseed_next(&ks, h2d, d2h);
    CHECK(st == CC_OK && EQ(h2d, kat_h2d0, CC_KEY_LEN), "channel 0 H2D key (\"update_key1\")");
    CHECK(EQ(d2h, kat_d2h0, CC_KEY_LEN),                "channel 0 D2H key (\"update_key2\")");
    CHECK(EQ(ks.seed, kat_seed1, CC_SEED_LEN),          "ratchet -> seed1 (\"update_keyseeed\")");
    CHECK(ks.generation == 1,                           "generation counter advanced");

    st = cc_keyseed_next(&ks, h2d, NULL);
    CHECK(st == CC_OK && EQ(h2d, kat_h2d1, CC_KEY_LEN), "channel 1 H2D key");
    CHECK(EQ(ks.seed, kat_seed2, CC_SEED_LEN),          "ratchet -> seed2");

    /* Forward secrecy: the old seed must be gone from the struct. */
    CHECK(!EQ(ks.seed, kat_seed1, CC_SEED_LEN),         "old seed overwritten (forward ratchet)");

    cc_keyseed_wipe(&ks);
    uint8_t zero[CC_SEED_LEN] = {0};
    CHECK(EQ(ks.seed, zero, CC_SEED_LEN),               "keyseed_wipe zeroes the seed");

    /* --- global keys ------------------------------------------------------ */
    derive_and_check(CC_LABEL_GSP_CPU_LOCKED_RPC, kat_gk_gsp_cpu_locked_rpc, "global key gsp_cpu_locked_rpc");
    derive_and_check(CC_LABEL_CPU_GSP_LOCKED_RPC, kat_gk_cpu_gsp_locked_rpc, "global key cpu_gsp_locked_rpc");
    derive_and_check(CC_LABEL_CPU_GSP_DMA,        kat_gk_cpu_gsp_dma,        "global key cpu_gsp_dma");
    derive_and_check(CC_LABEL_CPU_SEC2_DATA_KERN, kat_gk_cpu_sec2_data_kernel, "global key cpu_sec2_data_kernel");

    /* --- LCE label builder + derivation through it ------------------------ */
    char lbl[CC_LCE_LABEL_MAX];
    size_t used = 0;
    st = cc_lce_label(0, CC_DIR_H2D, CC_CLASS_KERNEL, lbl, sizeof lbl, &used);
    CHECK(st == CC_OK && strcmp(lbl, "Lce00_h2d_kernel") == 0 && used == 16, "label Lce00_h2d_kernel");
    derive_and_check(lbl, kat_gk_lce00_h2d_kernel, "global key via built label Lce00_h2d_kernel");

    st = cc_lce_label(3, CC_DIR_D2H, CC_CLASS_USER, lbl, sizeof lbl, &used);
    CHECK(st == CC_OK && strcmp(lbl, "Lce03_d2h_user") == 0, "label Lce03_d2h_user");
    derive_and_check(lbl, kat_gk_lce03_d2h_user, "global key via built label Lce03_d2h_user");

    st = cc_lce_label(15, CC_DIR_H2D, CC_CLASS_P2P, lbl, sizeof lbl, &used);
    CHECK(st == CC_OK && strcmp(lbl, "Lce15_h2d_p2p") == 0, "label Lce15_h2d_p2p (two-digit)");
    derive_and_check(lbl, kat_gk_lce15_h2d_p2p, "global key via built label Lce15_h2d_p2p");

    /* --- wire-format guards: a "corrected" label must NOT match ----------- */
    uint8_t k_typo[CC_KEY_LEN], k_fixed[CC_KEY_LEN];
    cc_hkdf_sha256_expand(kat_seed0, CC_SEED_LEN,
                          (const uint8_t *)"update_keyseeed", 15, k_typo, CC_KEY_LEN);
    cc_hkdf_sha256_expand(kat_seed0, CC_SEED_LEN,
                          (const uint8_t *)"update_keyseed", 14, k_fixed, CC_KEY_LEN);
    CHECK(EQ(k_typo, kat_seed1, CC_SEED_LEN) && !EQ(k_fixed, kat_seed1, CC_SEED_LEN),
          "label is wire format: \"update_keyseeed\" [sic] required");

    /* NUL must not be part of the info (driver passes strlen). */
    uint8_t k_nul[CC_KEY_LEN];
    cc_hkdf_sha256_expand(test_master_key, CC_MASTER_KEY_LEN,
                          (const uint8_t *)"ce_channel", 11 /* includes NUL */, k_nul, CC_KEY_LEN);
    CHECK(!EQ(k_nul, kat_seed0, CC_SEED_LEN), "label NUL excluded from HKDF info");

    /* --- negatives -------------------------------------------------------- */
    CHECK(cc_hkdf_sha256_expand(NULL, 32, NULL, 0, okm, 32) == CC_ERR_NULL, "expand rejects NULL prk");
    CHECK(cc_hkdf_sha256_expand(test_master_key, 32, NULL, 0, okm, 0) == CC_ERR_SIZE, "expand rejects L=0");
    CHECK(cc_hkdf_sha256_expand(test_master_key, 32, NULL, 0, okm, 255*32+1) == CC_ERR_SIZE,
          "expand rejects L > 255*HashLen");
    CHECK(cc_keyseed_init(NULL, &ks) == CC_ERR_NULL, "keyseed_init rejects NULL master");
    CHECK(cc_lce_label(16, CC_DIR_H2D, CC_CLASS_USER, lbl, sizeof lbl, NULL) == CC_ERR_UNSUPPORTED,
          "lce_label rejects index > 15");
    CHECK(cc_lce_label(0, CC_DIR_H2D, CC_CLASS_USER, lbl, 4, NULL) == CC_ERR_SIZE,
          "lce_label rejects short buffer");

    printf(fails ? "\nKDF KAT FAILED (%d)\n" : "\nKDF KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
