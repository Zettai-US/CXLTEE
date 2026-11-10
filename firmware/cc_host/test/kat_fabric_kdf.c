/* kat_fabric_kdf.c — the hardened key-custody path (cc_platform.h §5).
 *
 * The claim under test is not "the fabric path works". It is the stronger, and
 * far more dangerous-if-false, claim:
 *
 *     moving the ratchet into fabric changes WHERE the keys live,
 *     and NOTHING about WHAT they are.
 *
 * If fabric derived even one different byte, firmware would look correct, every
 * other KAT would still pass, and the GPU would silently fail to decrypt — the
 * same class of bug that only libspdm interop caught for the handshake. So the
 * central test derives several generations both ways and compares them.
 *
 * Second, the custody property itself: in fabric mode no seed may accumulate in
 * firmware memory, so a NULL ratchet is accepted and a stray one is left
 * untouched.
 */
#include <stdio.h>
#include <string.h>
#include "cc_kdf.h"
#include "cc_session.h"
#include "cc_spdm_msg.h"
#include "cc_platform.h"
#include "plat_loopback.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)

static uint8_t fake_chain[512];

/* Bring up a loopback session. `fabric` selects the custody model.
 * lb_init is hardened by default, so the SOFTWARE case is the one that has to
 * ask — which is the whole point of the change this file guards. */
static cc_status_t start(cc_session_t *s, lb_ctx_t *lb, cc_platform_t *plat,
                         int fabric)
{
    lb_init(lb, plat, fake_chain, sizeof fake_chain, NULL, 0);
    if (!fabric) lb_disable_fabric_kdf(plat);
    cc_status_t st = cc_session_init(s, plat);
    if (st != CC_OK) return st;
    st = cc_session_open(s, 0x11, CC_SPDM_HASH_SHA_256, 0);
    if (st != CC_OK) return st;
    return cc_session_authenticate_peer_p384(s, lb->identity_pub,
                                              lb->identity_pub_len);
}

int main(void)
{
    printf("cc_host fabric-KDF (hardened key custody) KAT\n");
    for (size_t i = 0; i < sizeof fake_chain; i++) fake_chain[i] = (uint8_t)i;

    /* NVIDIA uses SHA-384 for SPDM, then a 32-byte exporter prefix for CC. */
    {
        cc_session_t s; lb_ctx_t lb = {0}; cc_platform_t plat = {0};
        lb_init(&lb, &plat, fake_chain, sizeof fake_chain, NULL, 0);
        lb.hash = CC_HASH_SHA384;
        lb.hash_len = 48;
        CHECK(cc_session_init(&s, &plat) == CC_OK &&
              cc_session_open(&s, 0x11, CC_SPDM_HASH_SHA_384, 0) == CC_OK &&
              cc_session_authenticate_peer_p384(&s, lb.identity_pub,
                                                 lb.identity_pub_len) == CC_OK,
              "SHA-384 loopback handshake authenticates before CC derivation");
        CHECK(cc_session_cc_keys(&s, NULL, 0, 1) == CC_OK &&
              s.fabric_kdf_generation == 1,
              "SHA-384 exporter feeds the NVIDIA 32-byte fabric KDF contract");
        cc_session_close(&s);
    }

    /* ---- 1. platform-table validation ---------------------------------- */
    {
        lb_ctx_t lb; cc_platform_t plat;
        memset(&lb, 0, sizeof lb); memset(&plat, 0, sizeof plat);
        lb_init(&lb, &plat, fake_chain, sizeof fake_chain, NULL, 0);

        /* The default is now HARDENED — the weak path is never what you get by
         * forgetting to wire something. */
        CHECK(cc_platform_has_fabric_kdf(&plat) != 0,
              "a default platform reports FABRIC custody");
        CHECK(cc_platform_check(&plat) == CC_OK, "fabric table is valid");

        lb_disable_fabric_kdf(&plat);
        CHECK(cc_platform_has_fabric_kdf(&plat) == 0,
              "after disabling, platform reports SOFTWARE custody");
#ifdef CC_ALLOW_SOFTWARE_RATCHET
        CHECK(cc_platform_check(&plat) == CC_OK,
              "software-only table accepted ONLY because this is a bring-up build");
#else
        CHECK(cc_platform_check(&plat) == CC_ERR_UNSUPPORTED,
              "software-only table is REJECTED in a normal build");
#endif
        lb_enable_fabric_kdf(&lb, &plat);   /* re-arm for the half-pair checks */
        CHECK(cc_platform_has_fabric_kdf(&plat) != 0, "re-armed to FABRIC custody");

        /* Half a pair must be rejected: it would silently take the weaker path
         * while the integration believes it is hardened. */
        cc_platform_t half = plat;
        half.kdf_derive = NULL;
        CHECK(cc_platform_check(&half) == CC_ERR_NULL,
              "kdf_seed without kdf_derive is REJECTED");
        CHECK(cc_platform_has_fabric_kdf(&half) == 0,
              "...and never reports fabric custody");
        half = plat; half.kdf_seed = NULL;
        CHECK(cc_platform_check(&half) == CC_ERR_NULL,
              "kdf_derive without kdf_seed is REJECTED");
    }

    /* ---- 2. THE central property: identical keys, both ways -------------- */
    {
        enum { N = 4 };
        uint8_t fb_h2d[N][CC_KEY_LEN], fb_d2h[N][CC_KEY_LEN];
        uint8_t sw_h2d[N][CC_KEY_LEN], sw_d2h[N][CC_KEY_LEN];
        unsigned fb_slots, sw_slots;

        /* fabric: read what the modelled fabric derived (firmware cannot) */
        {
            cc_session_t s; lb_ctx_t lb; cc_platform_t plat;
            memset(&lb, 0, sizeof lb); memset(&plat, 0, sizeof plat);
            CHECK(start(&s, &lb, &plat, 1) == CC_OK, "fabric-mode session opens");
            unsigned before = lb.slot_writes;
            for (unsigned i = 0; i < N; i++) {
                if (cc_session_cc_keys(&s, NULL, 4, 5) != CC_OK) { fails++; break; }
                memcpy(fb_h2d[i], lb.fab_h2d, CC_KEY_LEN);
                memcpy(fb_d2h[i], lb.fab_d2h, CC_KEY_LEN);
            }
            fb_slots = lb.slot_writes - before;
        }

        /* software: mirror the schedule from the same session's master secret.
         * cc_session_cc_keys has no key-return path, by design, so the only way
         * to observe what it installed is to recompute it. */
        {
            cc_session_t s; lb_ctx_t lb; cc_platform_t plat;
            memset(&lb, 0, sizeof lb); memset(&plat, 0, sizeof plat);
            CHECK(start(&s, &lb, &plat, 0) == CC_OK, "software-mode session opens");

            cc_keyseed_t ratchet; memset(&ratchet, 0, sizeof ratchet);
            unsigned before = lb.slot_writes;
            for (unsigned i = 0; i < N; i++)
                if (cc_session_cc_keys(&s, &ratchet, 4, 5) != CC_OK) { fails++; break; }
            sw_slots = lb.slot_writes - before;

            uint8_t emk[CC_MASTER_KEY_LEN];
            cc_keyseed_t mirror;
            if (cc_spdm_export_master_key(&s.secrets, emk, sizeof emk) != CC_OK) fails++;
            if (cc_keyseed_init(emk, &mirror) != CC_OK) fails++;
            memset(emk, 0, sizeof emk);
            for (unsigned i = 0; i < N; i++)
                if (cc_keyseed_next(&mirror, sw_h2d[i], sw_d2h[i]) != CC_OK) fails++;
            memset(&mirror, 0, sizeof mirror);
        }

        int same = 1;
        for (unsigned i = 0; i < N; i++) {
            if (memcmp(sw_h2d[i], fb_h2d[i], CC_KEY_LEN) != 0) same = 0;
            if (memcmp(sw_d2h[i], fb_d2h[i], CC_KEY_LEN) != 0) same = 0;
        }
        CHECK(same, "fabric and software derive BYTE-IDENTICAL keys, all 4 generations");

        /* A ratchet stuck at generation 0 would also compare "identical", so
         * prove it actually advances. */
        int advancing = 1;
        for (unsigned i = 1; i < N; i++)
            if (memcmp(fb_h2d[i-1], fb_h2d[i], CC_KEY_LEN) == 0) advancing = 0;
        CHECK(advancing, "each generation differs from the last (ratchet advances)");
        CHECK(memcmp(fb_h2d[0], fb_d2h[0], CC_KEY_LEN) != 0,
              "h2d and d2h are distinct keys");
        CHECK(fb_slots == sw_slots && fb_slots == 2 * N,
              "both paths write the same slots (2 per generation)");
    }

    /* ---- 3. custody: firmware accumulates no seed material --------------- */
    {
        cc_session_t s; lb_ctx_t lb; cc_platform_t plat;
        memset(&lb, 0, sizeof lb); memset(&plat, 0, sizeof plat);
        CHECK(start(&s, &lb, &plat, 1) == CC_OK, "fabric-mode session opens");

        CHECK(cc_session_cc_keys(&s, NULL, 4, 5) == CC_OK,
              "fabric mode accepts a NULL ratchet");

        /* A caller that wrongly passes one must not get it populated: the whole
         * point is that no seed exists in firmware memory at any instant. */
        cc_keyseed_t stray; memset(&stray, 0, sizeof stray);
        CHECK(cc_session_cc_keys(&s, &stray, 4, 5) == CC_OK,
              "fabric mode tolerates a stray ratchet argument");
        uint8_t zero[CC_SEED_LEN]; memset(zero, 0, sizeof zero);
        CHECK(memcmp(stray.seed, zero, CC_SEED_LEN) == 0 && stray.generation == 0,
              "the stray ratchet is left UNTOUCHED — no seed lands in firmware");

        CHECK(s.fabric_kdf_generation == 2,
              "session mirrors the fabric generation (2 after two derives)");
        CHECK(s.fabric_kdf_seeded == 1,
              "the master secret is handed to fabric exactly once");
    }

    /* ---- 4. software mode must not be silently weakened ------------------ */
    {
        cc_session_t s; lb_ctx_t lb; cc_platform_t plat;
        memset(&lb, 0, sizeof lb); memset(&plat, 0, sizeof plat);
        CHECK(start(&s, &lb, &plat, 0) == CC_OK, "software-mode session opens");
        CHECK(cc_session_cc_keys(&s, NULL, 4, 5) == CC_ERR_NULL,
              "software mode REFUSES a NULL ratchet");
    }

    /* ---- 5. state discipline is unchanged by the new path ---------------- */
    {
        cc_session_t s; lb_ctx_t lb; cc_platform_t plat;
        memset(&lb, 0, sizeof lb); memset(&plat, 0, sizeof plat);
        lb_init(&lb, &plat, fake_chain, sizeof fake_chain, NULL, 0);
        lb_enable_fabric_kdf(&lb, &plat);
        CHECK(cc_session_init(&s, &plat) == CC_OK, "session init");
        CHECK(cc_session_cc_keys(&s, NULL, 4, 5) == CC_ERR_STATE,
              "no keys before the session is ESTABLISHED, fabric mode included");
    }

    if (fails) { printf("\nFABRIC-KDF KAT FAILED (%d)\n", fails); return 1; }
    printf("\nFABRIC-KDF KAT PASSED\n");
    return 0;
}
