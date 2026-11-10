/* Fixed public fixture; no device secrets. Exercises C custody without the
 * CC_ALLOW_SOFTWARE_RATCHET bring-up macro. */
#include <stdio.h>
#include <string.h>
#include "cc_session.h"
#include "plat_loopback.h"

static unsigned failures;
#define CHECK(c, m) do { if (c) printf("PASS: %s\n", m); \
    else { printf("FAIL: %s\n", m); ++failures; } } while (0)

typedef struct {
    unsigned writes, fail_at, kdf_calls;
    unsigned slots[2];
    uint8_t keys[2][32];
} capture_t;

static cc_status_t install(void *ctx, unsigned slot,
                           const uint8_t *key, size_t len)
{
    capture_t *c = ctx;
    ++c->writes;
    if (c->writes == c->fail_at) return CC_ERR_INTERNAL;
    if (len != 32 || c->writes > 2) return CC_ERR_SIZE;
    c->slots[c->writes - 1] = slot;
    memcpy(c->keys[c->writes - 1], key, 32);
    return CC_OK;
}

static cc_status_t forbidden_seed(void *ctx, const uint8_t *key, size_t len)
{
    (void)key; (void)len; ++((capture_t *)ctx)->kdf_calls;
    return CC_ERR_INTERNAL;
}

static cc_status_t forbidden_derive(void *ctx, unsigned tx, unsigned rx,
                                    uint32_t *gen)
{
    (void)tx; (void)rx; (void)gen; ++((capture_t *)ctx)->kdf_calls;
    return CC_ERR_INTERNAL;
}

static void setup(cc_session_t *s, cc_platform_t *p, capture_t *c)
{
    memset(s, 0, sizeof *s); memset(p, 0, sizeof *p); memset(c, 0, sizeof *c);
    p->ctx = c; p->key_install = install;
    p->kdf_seed = forbidden_seed; p->kdf_derive = forbidden_derive;
    s->plat = p; s->state = CC_SESSION_ESTABLISHED;
    s->peer_authenticated = 1; s->secrets.hash = CC_HASH_SHA384;
    for (unsigned i = 0; i < 48; ++i) s->secrets.export_master_secret[i] = (uint8_t)i;
}

static int matches(const uint8_t *key, const char *hex)
{
    for (unsigned i = 0; i < 32; ++i) {
        unsigned v;
        if (sscanf(hex + 2*i, "%2x", &v) != 1 || key[i] != v) return 0;
    }
    return 1;
}

int main(void)
{
    static cc_session_t s;
    cc_platform_t p; capture_t c; uint32_t generation = 99;
    uint8_t full[48], native[32];
    setup(&s, &p, &c);
    CHECK(cc_spdm_export_master_key(&s.secrets, full, sizeof full) == CC_OK &&
          cc_spdm_export_master_key(&s.secrets, native, sizeof native) == CC_ERR_SIZE,
          "generic SHA-384 exporter still requires all 48 bytes");
    CHECK(cc_spdm_export_nvidia_master_key(&s.secrets, native, sizeof native) == CC_OK &&
          memcmp(full, native, sizeof native) == 0,
          "NVIDIA adapter exports the first 32 bytes of SHA-384 exporter");
    CHECK(cc_spdm_export_nvidia_master_key(&s.secrets, full, sizeof full) == CC_ERR_SIZE,
          "NVIDIA adapter refuses a non-32-byte contract");
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &generation) == CC_OK &&
          generation == 1 && c.writes == 2 && c.slots[0] == 0 && c.slots[1] == 1,
          "C derivation installs exactly one initial directional pair");
    CHECK(matches(c.keys[0], "e3f1fc594115791c7ad6176d02e696533329d4c7eb7fbad9a70882c246d8b794") &&
          matches(c.keys[1], "6b7ac6d072e898c454c348459297ce32234b47cacdedf388267c20decc436456"),
          "installed H2D and D2H keys match independent fixed HKDF vectors");
    CHECK(c.kdf_calls == 0 && !s.fabric_kdf_seeded,
          "firmware custody never calls hardware KDF even when it is available");
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &generation) == CC_ERR_STATE &&
          generation == 0 && c.writes == 2,
          "same session cannot reinstall the initial key pair");
    CHECK(cc_session_cc_keys(&s, NULL, 0, 1) == CC_ERR_STATE && c.kdf_calls == 0,
          "fabric derivation cannot follow firmware initial installation");
    cc_session_close(&s);
    CHECK(!s.firmware_keys_attempted && s.state == CC_SESSION_RESET,
          "session close clears the installation attempt state");

    setup(&s, &p, &c); s.peer_authenticated = 0;
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &generation) == CC_ERR_STATE && !c.writes,
          "unauthenticated peer cannot install keys");
    setup(&s, &p, &c); s.state = CC_SESSION_HANDSHAKING;
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &generation) == CC_ERR_STATE && !c.writes,
          "unfinished handshake cannot install keys");
    setup(&s, &p, &c); s.fabric_kdf_seeded = 1;
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &generation) == CC_ERR_STATE && !c.writes,
          "firmware derivation cannot follow fabric seeding");
    setup(&s, &p, &c);
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 0, &generation) == CC_ERR_UNSUPPORTED && !c.writes,
          "directional keys require distinct slots");
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, NULL) == CC_ERR_NULL && !c.writes,
          "missing generation output fails before side effects");

    for (unsigned fail_at = 1; fail_at <= 2; ++fail_at) {
        setup(&s, &p, &c); c.fail_at = fail_at; generation = 99;
        CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &generation) == CC_ERR_INTERNAL &&
              s.state == CC_SESSION_FAILED && generation == 0 && c.writes == fail_at,
              "slot installation failure is terminal and never publishes a generation");
        uint8_t zero[sizeof s.secrets] = {0};
        CHECK(memcmp(&s.secrets, zero, sizeof zero) == 0,
              "installation failure wipes SPDM secrets");
        CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &generation) == CC_ERR_STATE &&
              c.writes == fail_at, "partial installation cannot be retried on the same session");
    }
    setup(&s, &p, &c); s.secrets.hash = (cc_hash_t)99;
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &generation) == CC_ERR_UNSUPPORTED &&
          !c.writes && s.state == CC_SESSION_FAILED,
          "unknown exporter hash fails before installation");
    {
        static lb_ctx_t lb;
        static const uint8_t fixture_chain[128] = {1, 2, 3};
        lb_init(&lb, &p, fixture_chain, sizeof fixture_chain, NULL, 0);
        lb.hash = CC_HASH_SHA384; lb.hash_len = 48;
        CHECK(cc_session_init(&s, &p) == CC_OK &&
              cc_session_open(&s, 0x11, CC_SPDM_HASH_SHA_384, 0) == CC_OK &&
              cc_session_authenticate_peer_p384(&s, lb.identity_pub,
                                                 lb.identity_pub_len) == CC_OK,
              "real C requester completes SHA-384 loopback ECDHE and signature authentication");
        CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &generation) == CC_OK &&
              generation == 1 && lb.slot_writes == 2 && !lb.fab_seeded &&
              lb.fab_generation == 0,
              "authenticated SHA-384 session installs C-derived keys without fabric KDF");
        cc_session_close(&s);
    }
    printf("FIRMWARE-KEYS KAT %s\n", failures ? "FAILED" : "PASSED");
    return failures ? 1 : 0;
}
