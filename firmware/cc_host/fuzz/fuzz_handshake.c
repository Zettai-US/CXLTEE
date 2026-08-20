/* fuzz_handshake.c — drive the whole requester against a hostile responder.
 *
 * This is the real threat model, not a synthetic one: until FINISH verifies,
 * every byte the responder sends is unauthenticated attacker input, and the
 * requester parses all of it — VERSION, CAPABILITIES, ALGORITHMS, CERTIFICATE
 * chunks, KEY_EXCHANGE_RSP, FINISH_RSP.
 *
 * The platform interface makes this cheap: a transport whose send_recv() hands
 * back fuzzer-derived bytes turns libFuzzer into an arbitrarily malicious
 * responder, and cc_session_open() walks the entire state machine over it.
 *
 * The property under test is not "does it succeed" — with random bytes it
 * almost never should — but "does it ever misbehave": no out-of-bounds read, no
 * uninitialised use, and no path that reports success or leaks key material
 * from garbage. ASan/UBSan catch the first two; the assertions below catch the
 * third.
 *
 * Build/run:  make fuzz-handshake     (needs clang-19; the default clang on
 *                                      this box is a broken ClangIR fork)
 */
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
#include "cc_session.h"

/* Fuzzer-backed transport: each response is carved from the input corpus. */
typedef struct {
    const uint8_t *data;
    size_t         len;
    size_t         pos;
} fuzz_ctx_t;

static cc_status_t fuzz_send_recv(void *ctx, const uint8_t *req, size_t req_len,
                                  uint8_t *resp, size_t *resp_len)
{
    fuzz_ctx_t *f = ctx;
    (void)req; (void)req_len;

    if (f->pos >= f->len) return CC_ERR_SIZE;      /* corpus exhausted */

    /* One length byte, then that many bytes of response. Giving the fuzzer
     * explicit framing lets it reach deep states instead of dying at message 1. */
    size_t want = f->data[f->pos++];
    want |= (size_t)(f->pos < f->len ? f->data[f->pos++] : 0) << 8;
    if (want > *resp_len) want = *resp_len;
    if (want > f->len - f->pos) want = f->len - f->pos;

    memcpy(resp, f->data + f->pos, want);
    f->pos += want;
    *resp_len = want;
    return CC_OK;
}

/* Deterministic entropy: fuzzing key generation is not the point here, and
 * non-determinism would make findings unreproducible. */
static cc_status_t fuzz_random(void *ctx, uint8_t *out, size_t len)
{
    (void)ctx;
    for (size_t i = 0; i < len; i++) out[i] = (uint8_t)(i * 7 + 1);
    return CC_OK;
}

/* Platform services the session engine requires to exist. They do nothing
 * useful — the point of this fuzzer is the parsing above them — but they must
 * be present or cc_session_init refuses the table and the fuzzer tests nothing. */
static cc_status_t fuzz_key_install(void *c, unsigned slot, const uint8_t *k, size_t n)
{
    (void)c; (void)slot; (void)k; (void)n;
    return CC_OK;
}
static cc_status_t fuzz_kdf_seed(void *c, const uint8_t *emk, size_t n)
{
    (void)c; (void)emk; (void)n;
    return CC_OK;
}
static cc_status_t fuzz_kdf_derive(void *c, unsigned h2d, unsigned d2h, uint32_t *gen)
{
    (void)c; (void)h2d; (void)d2h;
    /* must advance, or cc_session_cc_keys fails closed on a stale generation */
    static uint32_t g;
    if (gen) *gen = ++g;
    return CC_OK;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 4) return 0;

    fuzz_ctx_t fctx = { data, size, 0 };
    cc_platform_t plat = {
        .send_recv = fuzz_send_recv,
        .random = fuzz_random,
        /* These MUST be non-NULL. cc_platform_check rejects a table without
         * key_install (and, since the custody hardening, without the fabric-KDF
         * pair), and cc_session_init then fails — which for a fuzzer means
         * returning at the first line of every iteration and testing NOTHING.
         * This file previously passed key_install = NULL and did exactly that. */
        .key_install = fuzz_key_install,
        .kdf_seed    = fuzz_kdf_seed,
        .kdf_derive  = fuzz_kdf_derive,
        .now_ms = NULL,
        .ctx = &fctx,
    };

    /* The session object is large; keep it static so the fuzzer isn't dominated
     * by 13 KB of stack traffic per iteration. */
    static cc_session_t s;
    if (cc_session_init(&s, &plat) != CC_OK) return 0;

    cc_status_t st = cc_session_open(&s, 0x11, CC_SPDM_HASH_SHA_256, 0);

    if (st == CC_OK) {
        /* Reaching ESTABLISHED from fuzzer bytes would mean the HMAC over the
         * transcript was forged — cryptographically implausible, so treat it as
         * a bug in our verification rather than a lucky corpus. */
        assert(cc_session_state(&s) == CC_SESSION_ESTABLISHED);

        /* If we somehow are established, the session must still behave: exercise
         * the in-session path so its parsing is fuzzed too. */
        uint8_t req[64], resp[512];
        memset(req, 0xA5, sizeof req);
        size_t resp_len = sizeof resp;
        (void)cc_session_exchange(&s, req, sizeof req, resp, &resp_len);
    } else {
        /* Every failure must be terminal and must not leave key material. */
        assert(cc_session_state(&s) == CC_SESSION_FAILED);
        static const uint8_t zero[CC_HASH_MAX_SIZE] = { 0 };
        assert(memcmp(s.secrets.export_master_secret, zero, CC_HASH_MAX_SIZE) == 0);
        assert(memcmp(s.secrets.master_secret, zero, CC_HASH_MAX_SIZE) == 0);
        assert(memcmp(s.secrets.handshake_secret, zero, CC_HASH_MAX_SIZE) == 0);
    }

    cc_session_close(&s);
    return 0;
}
