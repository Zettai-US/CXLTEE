/* Private firmware session lifecycle, using real C SPDM and public fixtures.
 * No TD attestation, hardware slot write or physical GPU acceptance is claimed. */
#include <stdio.h>
#include <string.h>
#include "cc_session.h"
#include "cc_rm_kdf.h"
#include "plat_loopback.h"

static unsigned failures;
#define CHECK(c,m) do { if (!(c)) { printf("FAIL: %s (line %d)\n", m, __LINE__); ++failures; } } while (0)
static cc_session_t s;
static lb_ctx_t lb;
static cc_platform_t p;
static const uint8_t fixture_chain[128] = {1, 2, 3};
static int zero(const void *data, size_t len)
{
    const uint8_t *b = data;
    for (size_t i = 0; i < len; ++i) if (b[i]) return 0;
    return 1;
}

static void open_session(void)
{
    lb_init(&lb, &p, fixture_chain, sizeof fixture_chain, NULL, 0);
    lb.hash = CC_HASH_SHA384; lb.hash_len = 48;
    p.kdf_seed = NULL; p.kdf_derive = NULL;
    CHECK(cc_session_init(&s, &p) == CC_ERR_UNSUPPORTED,
          "legacy initializer still requires fabric callbacks");
    CHECK(cc_session_init_firmware(&s, &p) == CC_OK,
          "explicit firmware custody needs no fabric KDF");
    CHECK(cc_session_rm_start(&s) == CC_ERR_STATE, "unopened session denied");
    CHECK(cc_session_open(&s, 0x11, CC_SPDM_HASH_SHA_384, 0) == CC_OK,
          "real requester completes SHA384 loopback handshake");
    CHECK(cc_session_rm_start(&s) == CC_ERR_STATE && !s.firmware_keys_attempted,
          "unauthenticated GPU cannot create RM keystore");
    CHECK(cc_session_authenticate_peer_p384(&s, lb.identity_pub, lb.identity_pub_len) == CC_OK,
          "GPU handshake signature checked against test identity");
    CHECK(cc_session_cc_keys(&s, NULL, 0, 1) == CC_ERR_STATE,
          "firmware session cannot enter legacy custody path");
}

static cc_status_t timeout(void *ctx, const uint8_t *req, size_t n,
                            uint8_t *rsp, size_t *len)
{
    (void)ctx; (void)req; (void)n; (void)rsp; (void)len;
    return CC_ERR_INTERNAL;
}
static cc_status_t bad_tag(void *ctx, const uint8_t *req, size_t n,
                            uint8_t *rsp, size_t *len)
{
    (void)req; (void)n;
    const uint8_t app[4] = {0x11, 0x04, 0, 0};
    cc_status_t st = cc_spdm_record_encode(&((lb_ctx_t *)ctx)->records,
                                           app, sizeof app, NULL, 0, rsp, len);
    if (st == CC_OK) rsp[*len - 1] ^= 1;
    return st;
}

int main(void)
{
    static const uint32_t ids[] = {0,1,2,3,5,7,10,0x10000,0x10001,0x10002,0x10003,0x10004,0x10005};
    uint8_t master[32], expected[32];
    cc_rm_global_material_t global;
    cc_rm_channel_material_t a, b, out;
    cc_keyseed_t mirror;
    open_session();
    CHECK(cc_spdm_export_nvidia_master_key(&s.secrets, master, sizeof master) == CC_OK,
          "exporter comes from completed C handshake");
    CHECK(cc_session_rm_start(&s) == CC_OK && s.rm.active && s.firmware_keys_attempted,
          "managed RM session starts once");
    CHECK(cc_session_rm_start(&s) == CC_ERR_STATE, "managed start cannot rewind keys");
    CHECK(cc_session_rm_channel_capacity(&s) == CC_RM_MAX_CHANNELS, "initial cache capacity");
    uint32_t initial_generation = 99;
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &initial_generation) == CC_ERR_STATE &&
          !initial_generation && !lb.slot_writes, "initial-only install cannot follow RM start");
    for (unsigned i = 0; i < sizeof ids / sizeof *ids; ++i) {
        CHECK(cc_session_rm_global(&s, ids[i], &global) == CC_OK && global.generation == 0 && global.id == ids[i],
              "all thirteen global keys have initial generation zero");
        CHECK(cc_rm_derive_global_key(master, ids[i], expected) == CC_OK && !memcmp(expected, global.key, 32),
              "global key uses this session exporter");
    }
    CHECK(cc_session_rm_global(&s, 2, &global) == CC_OK, "read DMA key");
    CHECK(cc_rm_update_global_key(global.key, 2, expected) == CC_OK, "expected global rotation");
    CHECK(cc_session_rm_update_global(&s, 2, 0, &global) == CC_OK && global.generation == 1 &&
          !memcmp(global.key, expected, 32), "global rotation advances exactly its own key");
    CHECK(cc_session_rm_update_global(&s, 2, 0, &global) == CC_ERR_STATE && zero(&global, sizeof global),
          "stale global rotation rejected with cleared output");
    CHECK(cc_session_rm_global(&s, 4, &global) == CC_ERR_UNSUPPORTED && zero(&global, sizeof global),
          "reserved global ID denied");

    cc_keyseed_init(master, &mirror);
    CHECK(cc_session_rm_allocate_channel(&s, 1, 1, &a) == CC_OK && a.cookie == 1 && a.generation == 1,
          "first RM channel allocated");
    cc_keyseed_next(&mirror, expected, NULL);
    CHECK(!memcmp(expected, a.h2d, 32), "first channel follows global CE ratchet");
    CHECK(cc_session_rm_allocate_channel(&s, 2, 2, &b) == CC_OK, "second RM channel allocated");
    cc_keyseed_next(&mirror, expected, NULL);
    CHECK(!memcmp(expected, b.h2d, 32), "second channel follows next ratchet position");
    CHECK(cc_session_rm_pin_channel(&s, 1, 1) == CC_OK, "pin selected FPGA channel");
    CHECK(cc_session_rm_pin_channel(&s, 2, 2) == CC_ERR_STATE, "cannot replace pinned FPGA channel");
    CHECK(cc_session_rm_rotate_channel(&s, 1, 1, 3, &out) == CC_ERR_STATE && zero(&out, sizeof out),
          "pinned channel cannot rotate");
    CHECK(cc_session_rm_retire_channel(&s, 1, 1) == CC_ERR_STATE, "pinned channel cannot retire");
    CHECK(cc_session_rm_rotate_channel(&s, 2, 2, 3, &b) == CC_OK && b.generation == 3,
          "another channel rotation consumes global ratchet position");
    cc_keyseed_next(&mirror, expected, NULL);
    CHECK(!memcmp(expected, b.h2d, 32), "rotated channel has next ordered key");
    CHECK(cc_session_rm_channel(&s, 1, 1, &out) == CC_OK && !memcmp(&a, &out, sizeof a),
          "unrelated allocation and rotation preserve pinned key");
    CHECK(cc_session_rm_channel(&s, 2, 2, &out) == CC_ERR_STATE && zero(&out, sizeof out),
          "old channel generation cannot be read");
    CHECK(cc_session_rm_retire_channel(&s, 2, 3) == CC_OK, "retire unused channel");
    CHECK(cc_session_rm_allocate_channel(&s, 2, 4, &out) == CC_ERR_STATE,
          "retired cookie cannot be reused");
    CHECK(cc_session_rm_allocate_channel(&s, 3, 5, &out) == CC_ERR_STATE,
          "out of order CE generation rejected");
    CHECK(cc_session_rm_allocate_channel(&s, 3, 4, &out) == CC_OK,
          "rejected commands did not consume a seed");
    uint64_t cookie = 3, generation = 4;
    while (cc_session_rm_channel_capacity(&s)) {
        ++cookie; ++generation;
        CHECK(cc_session_rm_allocate_channel(&s, cookie, generation, &out) == CC_OK,
              "fill bounded channel cache");
    }
    CHECK(cc_session_rm_allocate_channel(&s, cookie + 1, generation + 1, &out) == CC_ERR_SIZE &&
          s.rm.ratchet.generation == generation && zero(&out, sizeof out),
          "capacity refusal does not silently discard or advance keys");
    CHECK(cc_session_rm_unpin_channel(&s, 1, 99) == CC_ERR_STATE, "wrong generation cannot unpin");
    CHECK(cc_session_rm_unpin_channel(&s, 1, 1) == CC_OK, "trusted caller releases exact pin after drain");
    CHECK(cc_session_rm_retire_channel(&s, 1, 1) == CC_OK, "released channel can retire");
    CHECK(zero(&s.rm.channels[0], sizeof s.rm.channels[0]), "retired cache entry is wiped");
    CHECK(!lb.slot_writes && !lb.fab_seeded, "cache never overwrites hardware slots or calls fabric KDF");
    CHECK(cc_session_rm_global(&s, 0, &s.rm.globals[0]) == CC_ERR_UNSUPPORTED,
          "output cannot alias private keystore");
    cc_session_close(&s);
    CHECK(zero(&s.rm, sizeof s.rm) && s.custody == CC_CUSTODY_FIRMWARE,
          "close wipes entire keystore and preserves explicit custody selection");
    CHECK(cc_session_rm_channel(&s, 3, 4, &out) == CC_ERR_STATE && zero(&out, sizeof out),
          "closed session cannot release a cached key");

    for (unsigned fault = 0; fault != 2; ++fault) {
        open_session();
        CHECK(cc_session_rm_start(&s) == CC_OK && cc_session_rm_allocate_channel(&s, 1, 1, &a) == CC_OK,
              "fresh session before fault injection");
        p.send_recv = fault ? bad_tag : timeout;
        uint8_t request[4] = {0x11, 0xE0, 0, 0}, response[64];
        memset(response, 0xa5, sizeof response); size_t len = sizeof response;
        CHECK(cc_session_exchange(&s, request, sizeof request, response, &len) ==
              (fault ? CC_ERR_AUTH : CC_ERR_INTERNAL), "injected record or transport error observed");
        CHECK(s.state == CC_SESSION_FAILED && zero(&s.rm, sizeof s.rm) &&
              zero(&s.secrets, sizeof s.secrets) && !len && zero(response, sizeof response),
              "uncertain or unauthenticated exchange terminally wipes all software key state");
        CHECK(cc_session_rm_allocate_channel(&s, 2, 2, &out) == CC_ERR_STATE,
              "failed session cannot allocate more keys");
    }
    open_session();
    CHECK(cc_session_install_initial_keys_in_firmware(&s, 0, 1, &initial_generation) == CC_OK,
          "explicit firmware initializer preserves existing initial-slot path");
    CHECK(cc_session_rm_start(&s) == CC_ERR_STATE, "RM manager cannot follow initial-only path");
    cc_session_close(&s);
    for (unsigned counter = 0; counter != 2; ++counter) {
        open_session();
        CHECK(cc_session_rm_start(&s) == CC_OK, "start before counter exhaustion");
        if (counter) {
            s.rm.globals[2].generation = UINT64_MAX;
            CHECK(cc_session_rm_update_global(&s, 2, UINT64_MAX, &global) == CC_ERR_STATE &&
                  zero(&global, sizeof global), "global counter cannot wrap");
        } else {
            s.rm.ratchet.generation = UINT64_MAX;
            CHECK(cc_session_rm_allocate_channel(&s, 1, 0, &out) == CC_ERR_STATE &&
                  zero(&out, sizeof out), "CE counter cannot wrap");
        }
        CHECK(s.state == CC_SESSION_FAILED && zero(&s.rm, sizeof s.rm) &&
              zero(&s.secrets, sizeof s.secrets), "exhaustion retires complete software session");
    }
    printf("RM SESSION KAT %s (%u failures)\n", failures ? "FAILED" : "PASSED", failures);
    return failures != 0;
}
