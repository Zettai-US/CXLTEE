/* kat_ccsl.c — the CC secured-message layer against independent AES-256-GCM
 * vectors (Python `cryptography`), plus the IV/counter security properties.
 */
#include <stdio.h>
#include <string.h>
#include "cc_ccsl.h"
#include "cc_vectors.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)
#define EQ(a,b,n) (memcmp((a),(b),(n))==0)

int main(void)
{
    const size_t len = sizeof kat_gcm_pt;
    uint8_t ct[64], pt[64], tag[CC_TAG_LEN];
    cc_channel_t ch;
    cc_status_t st;

    /* --- CTR_32 channel, first message, masked IV ------------------------- */
    st = cc_channel_init(&ch, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    CHECK(st == CC_OK, "channel_init (CTR_32, mask, zero IV)");

    st = cc_ccsl_encrypt(&ch, kat_gcm_aad, sizeof kat_gcm_aad, kat_gcm_pt, len, ct, tag);
    CHECK(st == CC_OK && EQ(ct, kat_gcm_ct, len), "encrypt msg#1 -> ciphertext matches vector");
    CHECK(EQ(tag, kat_gcm_tag, CC_TAG_LEN),       "encrypt msg#1 -> GCM tag matches vector");
    CHECK(ch.iv[0] == 1,                          "counter incremented before use (LE, low byte)");

    /* --- decrypt round-trip ----------------------------------------------- */
    cc_channel_t rx;
    cc_channel_init(&rx, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    st = cc_ccsl_decrypt(&rx, kat_gcm_aad, sizeof kat_gcm_aad, kat_gcm_ct, len, pt, kat_gcm_tag);
    CHECK(st == CC_OK && EQ(pt, kat_gcm_pt, len), "decrypt -> plaintext recovered");

    /* --- tampering: ciphertext, tag, AAD ---------------------------------- */
    uint8_t bad_ct[64];
    memcpy(bad_ct, kat_gcm_ct, len); bad_ct[3] ^= 0x01;
    cc_channel_init(&rx, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    st = cc_ccsl_decrypt(&rx, kat_gcm_aad, sizeof kat_gcm_aad, bad_ct, len, pt, kat_gcm_tag);
    uint8_t zero[64] = {0};
    CHECK(st == CC_ERR_AUTH,      "tampered ciphertext -> CC_ERR_AUTH");
    CHECK(EQ(pt, zero, len),      "failed decrypt zeroes plaintext (no release)");

    uint8_t bad_tag[CC_TAG_LEN];
    memcpy(bad_tag, kat_gcm_tag, CC_TAG_LEN); bad_tag[15] ^= 0x80;
    cc_channel_init(&rx, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    st = cc_ccsl_decrypt(&rx, kat_gcm_aad, sizeof kat_gcm_aad, kat_gcm_ct, len, pt, bad_tag);
    CHECK(st == CC_ERR_AUTH, "tampered tag -> CC_ERR_AUTH");

    uint8_t bad_aad[sizeof kat_gcm_aad];
    memcpy(bad_aad, kat_gcm_aad, sizeof bad_aad); bad_aad[0] ^= 0x01;
    cc_channel_init(&rx, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    st = cc_ccsl_decrypt(&rx, bad_aad, sizeof bad_aad, kat_gcm_ct, len, pt, kat_gcm_tag);
    CHECK(st == CC_ERR_AUTH, "tampered AAD -> CC_ERR_AUTH");

    /* --- wrong counter (replay at the wrong position) --------------------- */
    cc_channel_init(&rx, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    cc_channel_advance(&rx, 1);   /* now decrypt uses counter 2, not 1 */
    st = cc_ccsl_decrypt(&rx, kat_gcm_aad, sizeof kat_gcm_aad, kat_gcm_ct, len, pt, kat_gcm_tag);
    CHECK(st == CC_ERR_AUTH, "message at wrong counter -> CC_ERR_AUTH (replay/reorder caught)");

    /* --- in-place operation ----------------------------------------------- */
    uint8_t inplace[64];
    memcpy(inplace, kat_gcm_pt, len);
    cc_channel_init(&ch, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    st = cc_ccsl_encrypt(&ch, kat_gcm_aad, sizeof kat_gcm_aad, inplace, len, inplace, tag);
    CHECK(st == CC_OK && EQ(inplace, kat_gcm_ct, len), "in-place encrypt matches vector");

    /* --- CTR_64 channel, third message, no mask, no AAD ------------------- */
    const char *msg = "hello ccsl";
    cc_channel_init(&ch, kat_gcm64_key, NULL, NULL, CC_CTR_64);
    st = cc_channel_advance(&ch, 2);                     /* counters 1,2 consumed */
    CHECK(st == CC_OK, "channel_advance skips counters");
    st = cc_ccsl_encrypt(&ch, NULL, 0, (const uint8_t *)msg, 10, ct, tag);
    CHECK(st == CC_OK && EQ(ct, kat_gcm64_ct, 10), "CTR_64 msg#3 ciphertext matches vector");
    CHECK(EQ(tag, kat_gcm64_tag, CC_TAG_LEN),      "CTR_64 msg#3 tag matches vector");

    /* --- explicit-IV variants don't disturb the channel counter ----------- */
    uint8_t ctr_iv[CC_IV_LEN] = {0};
    ctr_iv[0] = 1;
    cc_channel_init(&ch, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    st = cc_ccsl_encrypt_with_iv(&ch, ctr_iv, kat_gcm_aad, sizeof kat_gcm_aad,
                                 kat_gcm_pt, len, ct, tag);
    CHECK(st == CC_OK && EQ(ct, kat_gcm_ct, len) && EQ(tag, kat_gcm_tag, CC_TAG_LEN),
          "encrypt_with_iv reproduces msg#1");
    CHECK(ch.iv[0] == 0, "encrypt_with_iv leaves the channel counter untouched");
    st = cc_ccsl_decrypt_with_iv(&ch, ctr_iv, kat_gcm_aad, sizeof kat_gcm_aad,
                                 kat_gcm_ct, len, pt, kat_gcm_tag);
    CHECK(st == CC_OK && EQ(pt, kat_gcm_pt, len), "decrypt_with_iv round-trips");

    /* --- IV exhaustion must fail closed, never wrap ------------------------ */
    cc_channel_init(&ch, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    ch.iv[0] = ch.iv[1] = ch.iv[2] = ch.iv[3] = 0xFF;      /* counter at UINT32_MAX */
    st = cc_ccsl_encrypt(&ch, NULL, 0, kat_gcm_pt, len, ct, tag);
    CHECK(st == CC_ERR_IV_OVERFLOW, "CTR_32 exhaustion -> CC_ERR_IV_OVERFLOW");
    CHECK(ch.iv[0] == 0xFF && ch.iv[3] == 0xFF, "exhausted counter did NOT wrap to 0");

    cc_channel_init(&ch, kat_gcm64_key, NULL, NULL, CC_CTR_64);
    for (int i = 0; i < 8; i++) ch.iv[i] = 0xFF;           /* counter at UINT64_MAX */
    st = cc_ccsl_encrypt(&ch, NULL, 0, kat_gcm_pt, len, ct, tag);
    CHECK(st == CC_ERR_IV_OVERFLOW, "CTR_64 exhaustion -> CC_ERR_IV_OVERFLOW (full-width check)");

    /* A CTR_32 counter near the top must still allow the last message. */
    cc_channel_init(&ch, kat_gcm_key, NULL, kat_gcm_mask, CC_CTR_32);
    ch.iv[0] = 0xFE; ch.iv[1] = ch.iv[2] = ch.iv[3] = 0xFF;
    st = cc_ccsl_encrypt(&ch, NULL, 0, kat_gcm_pt, len, ct, tag);
    CHECK(st == CC_OK, "last usable counter value still encrypts");
    st = cc_ccsl_encrypt(&ch, NULL, 0, kat_gcm_pt, len, ct, tag);
    CHECK(st == CC_ERR_IV_OVERFLOW, "the message after that is refused");

    /* --- hygiene ---------------------------------------------------------- */
    cc_channel_wipe(&ch);
    CHECK(EQ(ch.key, zero, CC_KEY_LEN), "channel_wipe zeroes the key");

    CHECK(cc_ccsl_encrypt(NULL, NULL, 0, kat_gcm_pt, len, ct, tag) == CC_ERR_NULL, "encrypt rejects NULL channel");
    cc_channel_init(&ch, kat_gcm_key, NULL, NULL, CC_CTR_32);
    CHECK(cc_ccsl_encrypt(&ch, NULL, 0, kat_gcm_pt, 0, ct, tag) == CC_ERR_SIZE, "encrypt rejects len=0");
    CHECK(cc_channel_init(&ch, kat_gcm_key, NULL, NULL, (cc_ctr_size_t)7) == CC_ERR_UNSUPPORTED,
          "channel_init rejects unknown counter size");

    printf(fails ? "\nCCSL KAT FAILED (%d)\n" : "\nCCSL KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
