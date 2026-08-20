/* mkseed.c — seed corpus generator for fuzz_handshake.
 *
 * Random bytes cannot produce a well-formed ALGORITHMS response, so an unseeded
 * fuzzer stalls in the first two messages and never reaches the interesting
 * parsers (KEY_EXCHANGE_RSP, the certificate chunk loop, FINISH_RSP). Seeding
 * with a real, successful handshake lets the fuzzer mutate *outward* from
 * validity and actually exercise the deep states.
 *
 * It records the responder's replies in exactly the framing fuzz_handshake
 * expects: LE16(length) || bytes, one per round trip.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cc_session.h"
#include "plat_loopback.h"
#include "cc_spdm_record.h"

static uint8_t  seed[65536];
static size_t   seed_len;
static cc_platform_t inner;

/* Wrap the loopback transport and record what it returns. */
static cc_status_t recording_send_recv(void *ctx, const uint8_t *req, size_t req_len,
                                       uint8_t *resp, size_t *resp_len)
{
    cc_status_t st = inner.send_recv(inner.ctx, req, req_len, resp, resp_len);
    if (st != CC_OK) return st;
    if (seed_len + 2 + *resp_len <= sizeof seed) {
        seed[seed_len++] = (uint8_t)(*resp_len & 0xFF);
        seed[seed_len++] = (uint8_t)((*resp_len >> 8) & 0xFF);
        memcpy(seed + seed_len, resp, *resp_len);
        seed_len += *resp_len;
    }
    (void)ctx;
    return CC_OK;
}

int main(int argc, char **argv)
{
    if (argc < 2) { fprintf(stderr, "usage: mkseed <outfile>\n"); return 2; }

    static uint8_t chain[512];
    for (size_t i = 0; i < sizeof chain; i++) chain[i] = (uint8_t)(i * 13 + 5);

    static lb_ctx_t lb;
    lb.fault = LB_FAULT_NONE;
    lb_init(&lb, &inner, chain, sizeof chain, NULL, 0);

    cc_platform_t plat = inner;
    plat.send_recv = recording_send_recv;

    static cc_session_t s;
    if (cc_session_init(&s, &plat) != CC_OK) { fprintf(stderr, "init failed\n"); return 1; }
    cc_status_t st = cc_session_open(&s, 0x11, CC_SPDM_HASH_SHA_256, 0);
    if (st != CC_OK) { fprintf(stderr, "handshake failed: %s\n", cc_status_str(st)); return 1; }

    /* A valid secured record, keyed exactly as fuzz_record.c keys its context —
     * so the fuzzer can mutate a real record instead of only malformed ones. */
    if (argc >= 3) {
        static const uint8_t key[32] = {
            0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1a,0x1b,0x1c,0x1d,0x1e,0x1f,
            0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,0x2a,0x2b,0x2c,0x2d,0x2e,0x2f
        };
        static const uint8_t salt[12] = {
            0xa0,0xa1,0xa2,0xa3,0xa4,0xa5,0xa6,0xa7,0xa8,0xa9,0xaa,0xab
        };
        cc_spdm_record_ctx_t rc;
        cc_spdm_record_init(&rc, 0xDEADBEEF, 0, key, salt, key, salt);
        /* fuzz_record.c consumes the first two bytes as the RX counter, so the
         * record itself must start at offset 2 of the seed. */
        static uint8_t rec[512];
        rec[0] = 0; rec[1] = 0;
        size_t rec_len = sizeof rec - 2;
        const uint8_t app[] = { 0x11, 0x60, 0x00, 0x00, 'm','e','a','s' };
        if (cc_spdm_record_encode(&rc, app, sizeof app, NULL, 0, rec + 2, &rec_len) == CC_OK) {
            FILE *rf = fopen(argv[2], "wb");
            if (rf) { fwrite(rec, 1, rec_len + 2, rf); fclose(rf);
                      printf("wrote a valid secured record seed to %s\n", argv[2]); }
        }
    }

    FILE *f = fopen(argv[1], "wb");
    if (!f) { perror(argv[1]); return 1; }
    fwrite(seed, 1, seed_len, f);
    fclose(f);
    printf("wrote %zu bytes of seed (a full successful handshake) to %s\n", seed_len, argv[1]);
    return 0;
}
