/* Freestanding RV64 regression executed by qemu-riscv64. All keys below are
 * deterministic public fixtures. Inspect only after restoring the outer SP. */
#include <stdint.h>
#include <stddef.h>
#include "cc_session.h"
#include "bearssl_hmac.h"

extern void run_on_stack(void *, void *, void (*)(void), int);
static uint8_t arena[16416] __attribute__((aligned(16)));
static cc_session_t session;
static cc_platform_t platform;
static unsigned writes, fail_at;
static uint32_t generation;
static cc_status_t result;
static uint8_t installed[2][32];

static cc_status_t install(void *ctx, unsigned slot,
                           const uint8_t *key, size_t len)
{
    (void)ctx;
    ++writes;
    if (writes == fail_at) return CC_ERR_INTERNAL;
    if (slot > 1 || len != 32) return CC_ERR_SIZE;
    for (size_t i = 0; i < len; ++i) installed[slot][i] = key[i];
    return CC_OK;
}

static void derive(void)
{
    result = cc_session_install_initial_keys_in_firmware(
        &session, 0, 1, &generation);
}

static void setup(unsigned failure)
{
    for (size_t i = 0; i < sizeof arena; ++i) arena[i] = 0xa5;
    session = (cc_session_t){0};
    platform = (cc_platform_t){0};
    platform.key_install = install;
    session.plat = &platform;
    session.state = CC_SESSION_ESTABLISHED;
    session.peer_authenticated = 1;
    session.secrets.hash = CC_HASH_SHA384;
    for (unsigned i = 0; i < 48; ++i)
        session.secrets.export_master_secret[i] = (uint8_t)i;
    writes = 0; fail_at = failure; generation = 99;
}

static int equal(const uint8_t *left, const uint8_t *right, size_t len)
{
    for (size_t i = 0; i < len; ++i) if (left[i] != right[i]) return 0;
    return 1;
}

static int recover_keys(const uint8_t *bytes, size_t len,
                         const br_hmac_key_context *expected)
{
    static const char *const labels[2] = {"update_key1", "update_key2"};
    for (size_t offset = 0; offset + sizeof(br_hmac_context) <= len; ++offset) {
        br_hmac_context residue;
        uint8_t *dst = (uint8_t *)&residue;
        for (size_t i = 0; i < sizeof residue; ++i) dst[i] = bytes[offset+i];
        if (residue.dig.vtable != &br_sha256_vtable || residue.out_len != 32 ||
            !equal(residue.kso, expected->kso, 32)) continue;
        int recovered = 1;
        for (unsigned direction = 0; direction < 2; ++direction) {
            br_hmac_context candidate = residue;
            uint8_t key[32], counter = 1;
            /* The surviving inner state is after the 64-byte ipad block;
             * replace the buffered ratchet label with either GPU direction. */
            candidate.dig.sha256.count = 64;
            br_hmac_update(&candidate, labels[direction], 11);
            br_hmac_update(&candidate, &counter, 1);
            br_hmac_out(&candidate, key);
            if (!equal(key, installed[direction], sizeof key)) recovered = 0;
        }
        if (recovered) return 1;
    }
    return 0;
}

int main(void)
{
    /* Independent Python hmac/hashlib: Expand(00..1f,"ce_channel",32)
     * XOR HMAC's 0x5c outer pad. This recovers the initial channel seed. */
    static const uint8_t seed_opad[32] = {
        0x34,0x3e,0x34,0x9f,0x9a,0x54,0x3d,0x1a,
        0xe9,0x6a,0x4e,0x4b,0x61,0x88,0x3e,0xfb,
        0x69,0xc4,0x5e,0xb2,0xcd,0xc6,0x6e,0x62,
        0xcd,0x49,0xf0,0x8d,0x5f,0x9b,0x4d,0x29
    };
    uint8_t *bottom = arena + 16;
    uint8_t *top = bottom + 16384;
    const size_t retired_size = 16384 - 32;
    /* Compute the key-equivalent HMAC states on the ORIGINAL stack, so a
     * match in the alternate stack can only come from production derivation. */
    uint8_t seed[32];
    for (unsigned i = 0; i < 32; ++i) seed[i] = seed_opad[i] ^ 0x5c;
    br_hmac_key_context expected;
    br_hmac_key_init(&expected, &br_sha256_vtable, seed, sizeof seed);
    setup(0);
    run_on_stack(bottom, top, derive, 0);
    if (result != CC_OK || generation != 1) return 10;
    /* A positive residue control proves this regression reaches the real
     * BearSSL stack-copy issue, rather than testing only synthetic padding. */
    if (!recover_keys(bottom, retired_size, &expected)) return 11;

    for (unsigned failure = 0; failure <= 2; ++failure) {
        setup(failure);
        run_on_stack(bottom, top, derive, 1);
        if ((failure == 0 && (result != CC_OK || generation != 1)) ||
            (failure != 0 && (result != CC_ERR_INTERNAL || generation != 0))) return 12;
        for (size_t i = 0; i < retired_size; ++i)
            if (bottom[i] != 0) return 13;
        for (size_t i = 0; i < 16; ++i)
            if (arena[i] != 0xa5 || top[i] != 0xa5) return 14;
        const uint64_t *live = (const uint64_t *)(top - 32);
        for (size_t i = 0; i < 4; ++i)
            if (live[i] != UINT64_C(0x1122334455667788)) return 15;
    }
    return 0;
}
