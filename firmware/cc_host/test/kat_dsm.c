/* kat_dsm.c — our Responder (DSM) driven by our own Requester.
 *
 * This is the "be attested" half working: a peer runs SPDM against this device
 * and ends up with a keyed session. Both ends are firmware here, which would be
 * weak evidence on its own — except that the SAME requester is separately
 * validated against DMTF libspdm (make interop), and the responder reuses the
 * same transcript, key schedule, ECDHE and record modules. So the pieces are
 * reference-checked; this test checks the responder state machine wiring.
 *
 * The criterion is the same one interop uses: both sides must independently
 * derive the same export master secret.
 */
#include <stdio.h>
#include <string.h>
#include "cc_session.h"
#include "cc_kdf.h"
#include "cc_responder.h"
#include "bearssl_ec.h"
#include "bearssl_hash.h"
#include "bearssl_rand.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)

/* The device identity key. On the Rocket this lives in the SDM/fabric and
 * firmware only ever asks for signatures; here a fixed test key stands in. */
static uint8_t dev_priv[48];
static uint8_t dev_pub[97];
static size_t  dev_pub_len;

static cc_responder_t g_rsp;
static uint8_t chain[512];

static cc_status_t plat_random(void *c, uint8_t *out, size_t len)
{
    (void)c;
    static uint32_t s = 0xA5A5F00Du;
    for (size_t i = 0; i < len; i++) { s = s * 1664525u + 1013904223u; out[i] = (uint8_t)(s >> 24); }
    return CC_OK;
}

/* Device-identity signature: ECDSA-P384 over the transcript hash, raw r||s as
 * SPDM carries it. */
static cc_status_t plat_sign(void *c, const uint8_t *tbs, size_t tbs_len,
                             uint8_t *sig, size_t *sig_len)
{
    (void)c;
    br_ec_private_key sk = { BR_EC_secp384r1, dev_priv, sizeof dev_priv };
    size_t n = br_ecdsa_i31_sign_raw(&br_ec_prime_i31, &br_sha384_vtable,
                                     tbs, &sk, sig);
    if (n == 0) return CC_ERR_INTERNAL;
    (void)tbs_len;
    *sig_len = n;
    return CC_OK;
}

static cc_status_t plat_key_install(void *c, unsigned slot, const uint8_t *k, size_t n)
{
    (void)c; (void)slot; (void)k;
    return (n == 32) ? CC_OK : CC_ERR_SIZE;
}

/* Modelled fabric ratchet. This test is about the responder role, so the keys
 * themselves are not under test here — what matters is that the platform table
 * satisfies the mandatory custody contract (cc_platform.h §5). Equivalence with
 * the software schedule is proved in kat_fabric_kdf. */
static uint8_t  g_fab_seed[32];
static int      g_fab_seeded;
static uint32_t g_fab_gen;

static cc_status_t plat_kdf_seed(void *c, const uint8_t *emk, size_t n)
{
    (void)c;
    if (emk == NULL) return CC_ERR_NULL;
    if (n != CC_MASTER_KEY_LEN) return CC_ERR_SIZE;
    cc_keyseed_t ks;
    cc_status_t st = cc_keyseed_init(emk, &ks);
    if (st != CC_OK) return st;
    memcpy(g_fab_seed, ks.seed, sizeof g_fab_seed);
    g_fab_gen = ks.generation;
    g_fab_seeded = 1;
    memset(&ks, 0, sizeof ks);
    return CC_OK;
}

static cc_status_t plat_kdf_derive(void *c, unsigned h2d, unsigned d2h, uint32_t *gen)
{
    (void)c; (void)h2d; (void)d2h;
    if (!g_fab_seeded) return CC_ERR_STATE;
    cc_keyseed_t ks; memset(&ks, 0, sizeof ks);
    memcpy(ks.seed, g_fab_seed, sizeof ks.seed);
    ks.generation = g_fab_gen;
    uint8_t k1[32], k2[32];
    cc_status_t st = cc_keyseed_next(&ks, k1, k2);
    memset(k1, 0, sizeof k1); memset(k2, 0, sizeof k2);
    if (st != CC_OK) { memset(&ks, 0, sizeof ks); return st; }
    memcpy(g_fab_seed, ks.seed, sizeof g_fab_seed);
    g_fab_gen = ks.generation;
    memset(&ks, 0, sizeof ks);
    if (gen) *gen = g_fab_gen;
    return CC_OK;
}

/* Transport: hand the requester's bytes straight to our responder. */
static cc_status_t plat_send_recv(void *c, const uint8_t *req, size_t req_len,
                                  uint8_t *resp, size_t *resp_len)
{
    (void)c;
    return cc_responder_handle(&g_rsp, req, req_len, resp, resp_len);
}

int main(void)
{
    printf("== DSM: our Responder attested by our Requester ==\n");

    for (size_t i = 0; i < sizeof chain; i++) chain[i] = (uint8_t)(i * 7 + 11);
    for (size_t i = 0; i < sizeof dev_priv; i++) dev_priv[i] = (uint8_t)(i + 3);
    {   /* derive the matching public key so the test key is self-consistent */
        br_ec_private_key sk = { BR_EC_secp384r1, dev_priv, sizeof dev_priv };
        br_ec_public_key pk;
        dev_pub_len = br_ec_compute_pub(&br_ec_prime_i31, &pk, dev_pub, &sk);
    }
    CHECK(dev_pub_len == 97, "device identity key usable (P-384)");

    cc_platform_t plat = {
        .send_recv = plat_send_recv, .random = plat_random,
        .key_install = plat_key_install, .sign = plat_sign,
        /* The fabric ratchet is REQUIRED (cc_platform.h §5), so even a table
         * built for the responder role must model it — the peer requester in
         * this test opens a session through it. */
        .kdf_seed = plat_kdf_seed, .kdf_derive = plat_kdf_derive,
        .now_ms = NULL, .ctx = NULL
    };

    cc_status_t st = cc_responder_init(&g_rsp, &plat, 0x11, CC_SPDM_HASH_SHA_384,
                                       chain, sizeof chain);
    CHECK(st == CC_OK, "responder initialised with its certificate chain");
    CHECK(cc_responder_state(&g_rsp) == CC_RSP_RESET, "responder starts in RESET");

    /* A responder that cannot sign cannot be attested — refuse at init. */
    cc_platform_t nosign = plat; nosign.sign = NULL;
    static cc_responder_t r2;
    CHECK(cc_responder_init(&r2, &nosign, 0x11, CC_SPDM_HASH_SHA_384,
                            chain, sizeof chain) == CC_ERR_NULL,
          "responder without a signing service is refused");

    /* ---- the peer attests us ------------------------------------------- */
    static cc_session_t s;
    CHECK(cc_session_init(&s, &plat) == CC_OK, "peer session bound");
    st = cc_session_open(&s, 0x11, CC_SPDM_HASH_SHA_384, 0);
    printf("  cc_session_open -> %s\n", cc_status_str(st));
    CHECK(st == CC_OK, "peer completes the handshake against our responder");
    CHECK(cc_responder_state(&g_rsp) == CC_RSP_ESTABLISHED, "responder reaches ESTABLISHED");
    CHECK(cc_session_state(&s) == CC_SESSION_ESTABLISHED, "peer reaches ESTABLISHED");
    CHECK(cc_session_authenticate_peer_p384(&s, dev_pub, dev_pub_len) == CC_OK,
          "peer binds KEY_EXCHANGE_RSP to the responder identity key");

    /* The criterion. */
    uint8_t ours[48], theirs[48];
    CHECK(cc_responder_export_master_key(&g_rsp, ours, sizeof ours) == CC_OK &&
          cc_spdm_export_master_key(&s.secrets, theirs, sizeof theirs) == CC_OK &&
          memcmp(ours, theirs, 48) == 0,
          "*** both sides derive the SAME export master secret ***");

    /* The peer received our certificate chain and can now judge it. */
    const uint8_t *got; size_t got_len;
    CHECK(cc_session_cert_chain(&s, &got, &got_len) == CC_OK &&
          got_len == sizeof chain && memcmp(got, chain, got_len) == 0,
          "peer received our certificate chain intact");

    /* ---- state discipline ---------------------------------------------- */
    uint8_t junk[8] = { 0x11, 0xE4, 0, 0, 0, 0, 0, 0 };
    uint8_t out[256]; size_t out_len = sizeof out;
    static cc_responder_t r3;
    cc_responder_init(&r3, &plat, 0x11, CC_SPDM_HASH_SHA_384, chain, sizeof chain);
    st = cc_responder_handle(&r3, junk, sizeof junk, out, &out_len);
    CHECK(st != CC_OK && out_len == 4 && out[1] == CC_SPDM_ERROR_CODE,
          "KEY_EXCHANGE before negotiation -> SPDM ERROR, not silence");
    CHECK(cc_responder_state(&r3) == CC_RSP_FAILED, "and the responder fails closed");

    cc_responder_close(&g_rsp);
    uint8_t zero[32] = {0};
    CHECK(memcmp(g_rsp.secrets.export_master_secret, zero, 32) == 0,
          "close wipes the responder's secrets");

    printf(fails ? "\nDSM KAT FAILED (%d)\n" : "\nDSM KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
