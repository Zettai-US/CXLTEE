/* kat_spdm_kdf.c — the SPDM session key schedule against an independent model.
 *
 * Ends by walking the whole chain the real system uses:
 *   ECDHE secret -> SPDM export master secret -> NVIDIA CC channel keys.
 */
#include <stdio.h>
#include <string.h>
#include "cc_spdm_kdf.h"
#include "cc_kdf.h"
#include "cc_vectors.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)
#define EQ(a,b,n) (memcmp((a),(b),(n))==0)

int main(void)
{
    /* --- bin_str construction (the HKDF info; wire format) ---------------- */
    uint8_t bin[CC_SPDM_BIN_STR_MAX];
    size_t bin_len = sizeof bin;
    cc_status_t st = cc_spdm_bin_concat(CC_SPDM_VERSION_11, CC_SPDM_LABEL_REQ_HS_DATA,
                                        strlen(CC_SPDM_LABEL_REQ_HS_DATA),
                                        kat_spdm_th1, sizeof kat_spdm_th1, 32,
                                        bin, &bin_len);
    CHECK(st == CC_OK && bin_len == sizeof kat_spdm_binstr_reqhs &&
          EQ(bin, kat_spdm_binstr_reqhs, bin_len), "bin_str: LE16 len || \"spdm1.1 \" || label || TH");
    CHECK(bin[2]=='s' && bin[3]=='p' && bin[4]=='d' && bin[5]=='m' &&
          bin[6]=='1' && bin[7]=='.' && bin[8]=='1' && bin[9]==' ', "bin_str version digits patched in place");

    bin_len = sizeof bin;
    st = cc_spdm_bin_concat(CC_SPDM_VERSION_11, CC_SPDM_LABEL_KEY, strlen(CC_SPDM_LABEL_KEY),
                            NULL, 0, 32, bin, &bin_len);
    CHECK(st == CC_OK && bin_len == sizeof kat_spdm_binstr_key &&
          EQ(bin, kat_spdm_binstr_key, bin_len), "bin_str with no context (\"key\")");

    /* --- stage 1: DHE secret + TH1 -> handshake secrets -------------------- */
    cc_spdm_secrets_t s;
    st = cc_spdm_derive_handshake_secrets(&s, CC_HASH_SHA256, CC_SPDM_VERSION_11,
                                          kat_spdm_dhe, sizeof kat_spdm_dhe,
                                          kat_spdm_th1, sizeof kat_spdm_th1);
    CHECK(st == CC_OK && EQ(s.handshake_secret, kat_spdm_hs, 32), "handshake_secret = Extract(0, Z)");
    CHECK(EQ(s.request_handshake_secret, kat_spdm_reqhs, 32),     "request handshake secret (\"req hs data\")");
    CHECK(EQ(s.response_handshake_secret, kat_spdm_rsphs, 32),    "response handshake secret (\"rsp hs data\")");

    /* --- stage 2: TH2 -> master secret, data secrets, export master -------- */
    st = cc_spdm_derive_data_secrets(&s, kat_spdm_th2, sizeof kat_spdm_th2);
    CHECK(st == CC_OK && EQ(s.master_secret, kat_spdm_ms, 32),  "master_secret = Extract(salt1, 0)");
    CHECK(EQ(s.request_data_secret, kat_spdm_reqd, 32),         "request data secret (\"req app data\")");
    CHECK(EQ(s.response_data_secret, kat_spdm_rspd, 32),        "response data secret (\"rsp app data\")");
    CHECK(EQ(s.export_master_secret, kat_spdm_export, 32),      "EXPORT MASTER SECRET (\"exp master\")");

    /* --- AEAD material + finished key -------------------------------------- */
    uint8_t key[32], iv[12];
    st = cc_spdm_derive_aead_key_iv(&s, s.request_data_secret, key, sizeof key, iv, sizeof iv);
    CHECK(st == CC_OK && EQ(key, kat_spdm_aead_key, 32), "AEAD key from request data secret (\"key\")");
    CHECK(EQ(iv, kat_spdm_aead_iv, 12),                  "AEAD IV  from request data secret (\"iv\")");

    uint8_t fin[32];
    st = cc_spdm_derive_finished_key(&s, s.request_handshake_secret, fin);
    CHECK(st == CC_OK && EQ(fin, kat_spdm_finished, 32), "finished key (\"finished\")");

    /* --- the version is hashed: 1.1 and 1.2 must not agree ----------------- */
    cc_spdm_secrets_t s12;
    cc_spdm_derive_handshake_secrets(&s12, CC_HASH_SHA256, CC_SPDM_VERSION_12,
                                     kat_spdm_dhe, sizeof kat_spdm_dhe,
                                     kat_spdm_th1, sizeof kat_spdm_th1);
    cc_spdm_derive_data_secrets(&s12, kat_spdm_th2, sizeof kat_spdm_th2);
    CHECK(EQ(s12.export_master_secret, kat_spdm12_export, 32), "SPDM 1.2 export master matches its own model");
    CHECK(!EQ(s12.export_master_secret, s.export_master_secret, 32),
          "SPDM 1.2 != 1.1 from identical inputs (version is in the bin_str)");

    /* --- transcript binding: a different TH2 changes the export master ----- */
    cc_spdm_secrets_t s_alt;
    uint8_t th2_alt[32];
    memcpy(th2_alt, kat_spdm_th2, 32); th2_alt[0] ^= 0x01;
    cc_spdm_derive_handshake_secrets(&s_alt, CC_HASH_SHA256, CC_SPDM_VERSION_11,
                                     kat_spdm_dhe, sizeof kat_spdm_dhe,
                                     kat_spdm_th1, sizeof kat_spdm_th1);
    cc_spdm_derive_data_secrets(&s_alt, th2_alt, 32);
    CHECK(!EQ(s_alt.export_master_secret, s.export_master_secret, 32),
          "transcript-bound: one flipped TH2 bit changes the export master");

    /* --- THE SEAM: SPDM export master -> NVIDIA CC channel keys ------------ */
    uint8_t emk[CC_MASTER_KEY_LEN];
    st = cc_spdm_export_master_key(&s, emk, sizeof emk);
    CHECK(st == CC_OK && EQ(emk, kat_spdm_export, 32), "export_master_key() hands out the CC root");

    cc_keyseed_t ks;
    uint8_t h2d[CC_KEY_LEN];
    CHECK(cc_keyseed_init(emk, &ks) == CC_OK && EQ(ks.seed, kat_chain_seed0, 32),
          "chain: exportMasterKey -> CC seed0 (\"ce_channel\")");
    CHECK(cc_keyseed_next(&ks, h2d, NULL) == CC_OK && EQ(h2d, kat_chain_h2d0, 32),
          "chain: seed0 -> channel 0 H2D key — ECDHE to copy-engine key, end to end");

    /* --- negatives ---------------------------------------------------------- */
    CHECK(cc_spdm_export_master_key(&s, emk, 48) == CC_ERR_SIZE,
          "export_master_key refuses a wrong-size buffer (no silent truncation)");
    CHECK(cc_spdm_derive_handshake_secrets(&s, CC_HASH_SHA256, CC_SPDM_VERSION_11,
                                           kat_spdm_dhe, sizeof kat_spdm_dhe,
                                           kat_spdm_th1, 48) == CC_ERR_SIZE,
          "TH1 length must equal the session hash size");
    CHECK(cc_spdm_derive_handshake_secrets(&s, (cc_hash_t)9, CC_SPDM_VERSION_11,
                                           kat_spdm_dhe, sizeof kat_spdm_dhe,
                                           kat_spdm_th1, 32) == CC_ERR_UNSUPPORTED,
          "unknown hash rejected");
    bin_len = 4;
    CHECK(cc_spdm_bin_concat(CC_SPDM_VERSION_11, CC_SPDM_LABEL_KEY, 3, NULL, 0, 32,
                             bin, &bin_len) == CC_ERR_SIZE, "bin_concat rejects a short buffer");

    /* --- SHA-384 session: sizes track the hash ----------------------------- */
    uint8_t th384[48];
    for (int i = 0; i < 48; i++) th384[i] = (uint8_t)i;
    cc_spdm_secrets_t s384;
    st = cc_spdm_derive_handshake_secrets(&s384, CC_HASH_SHA384, CC_SPDM_VERSION_12,
                                          kat_spdm_dhe, sizeof kat_spdm_dhe, th384, 48);
    CHECK(st == CC_OK, "SHA-384 session derives (48-byte secrets)");
    st = cc_spdm_derive_data_secrets(&s384, th384, 48);
    CHECK(st == CC_OK && cc_spdm_export_master_key(&s384, emk, 32) == CC_ERR_SIZE,
          "SHA-384 export master is 48 bytes — a 32-byte read is refused");

    cc_spdm_secrets_wipe(&s);
    uint8_t zero[32] = {0};
    CHECK(EQ(s.export_master_secret, zero, 32), "secrets_wipe clears the export master");

    printf(fails ? "\nSPDM-KDF KAT FAILED (%d)\n" : "\nSPDM-KDF KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
