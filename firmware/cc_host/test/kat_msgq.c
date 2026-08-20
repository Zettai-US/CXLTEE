/* kat_msgq.c — the GSP message-queue ring.
 *
 * The ring lives in memory the peer can also write, so the tests that matter
 * are the hostile ones: a header claiming a geometry that would walk us out of
 * the buffer must be refused, not believed.
 */
#include <stdio.h>
#include <string.h>
#include "cc_gsp_msgq.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)

#define RING_LEN 4096
static uint8_t ring[RING_LEN];

/* Write a raw uint32 into the shared header, as a hostile peer would. */
static void poke(size_t off, uint32_t v)
{
    ring[off]=(uint8_t)v; ring[off+1]=(uint8_t)(v>>8);
    ring[off+2]=(uint8_t)(v>>16); ring[off+3]=(uint8_t)(v>>24);
}

int main(void)
{
    cc_msgq_t tx, rx;
    memset(ring, 0, sizeof ring);

    CHECK(cc_msgq_init_producer(&tx, ring, sizeof ring, 64, 16) == CC_OK,
          "producer ring initialised (64-byte slots x16)");
    CHECK(cc_msgq_attach_consumer(&rx, ring, sizeof ring) == CC_OK,
          "consumer attaches by parsing the peer's header");
    CHECK(rx.msg_size == 64 && rx.msg_count == 16,
          "consumer recovered the geometry the producer published");
    CHECK(cc_msgq_occupancy(&tx) == 0 && cc_msgq_space(&tx) == 15,
          "empty ring: one slot kept free so full != empty");

    /* ---- round-trip ------------------------------------------------------ */
    uint8_t msg[64], got[64]; size_t got_len;
    for (int i = 0; i < 64; i++) msg[i] = (uint8_t)(i + 1);
    CHECK(cc_msgq_push(&tx, msg, sizeof msg) == CC_OK, "push one message");
    CHECK(cc_msgq_occupancy(&rx) == 1, "consumer sees it");
    got_len = sizeof got;
    CHECK(cc_msgq_pop(&rx, got, &got_len) == CC_OK && got_len == 64 &&
          memcmp(got, msg, 64) == 0, "pop returns it intact");
    CHECK(cc_msgq_occupancy(&rx) == 0, "ring empty again");

    /* A short message is zero-padded to the slot, so no stale bytes leak from
     * a previous message in the same slot. */
    uint8_t small[8] = { 0xAA,0xBB,0xCC,0xDD,0xEE,0xFF,0x11,0x22 };
    cc_msgq_push(&tx, small, sizeof small);
    got_len = sizeof got;
    cc_msgq_pop(&rx, got, &got_len);
    int padded = 1;
    for (int i = 8; i < 64; i++) if (got[i] != 0) padded = 0;
    CHECK(memcmp(got, small, 8) == 0 && padded,
          "short message zero-padded — no stale bytes from the previous occupant");

    /* ---- fill, back-pressure, drain -------------------------------------- */
    for (int i = 0; i < 15; i++) { msg[0] = (uint8_t)i; cc_msgq_push(&tx, msg, sizeof msg); }
    CHECK(cc_msgq_space(&tx) == 0, "ring reports full after msg_count-1 pushes");
    CHECK(cc_msgq_push(&tx, msg, sizeof msg) == CC_ERR_STATE,
          "push on a full ring is refused (back-pressure, not corruption)");
    int order_ok = 1;
    for (int i = 0; i < 15; i++) {
        got_len = sizeof got;
        if (cc_msgq_pop(&rx, got, &got_len) != CC_OK || got[0] != (uint8_t)i) order_ok = 0;
    }
    CHECK(order_ok, "all 15 drain back in FIFO order");
    CHECK(cc_msgq_pop(&rx, got, &got_len) == CC_ERR_STATE, "pop on an empty ring is refused");

    /* ---- pointers wrap ---------------------------------------------------- */
    poke(16, 0xFFFFFFF0u);                       /* writePtr near wrap */
    poke(tx.rx_hdr_off, 0xFFFFFFF0u);            /* readPtr matches */
    int wrap_ok = 1;
    for (int i = 0; i < 32; i++) {
        msg[0] = (uint8_t)i;
        if (cc_msgq_push(&tx, msg, sizeof msg) != CC_OK) { wrap_ok = 0; break; }
        got_len = sizeof got;
        if (cc_msgq_pop(&rx, got, &got_len) != CC_OK || got[0] != (uint8_t)i) { wrap_ok = 0; break; }
    }
    CHECK(wrap_ok, "counters wrap through UINT32_MAX without losing a message");

    /* ---- a hostile peer header ------------------------------------------- */
    cc_msgq_t bad;
    struct { const char *name; size_t off; uint32_t val; } attacks[] = {
        { "msg_count x msg_size overflows the buffer", 12, 0xFFFFFFFFu },
        { "msg_size not a power of two",                8, 63u },
        { "msg_size below the 16-byte floor",           8, 8u },
        { "entry_off points past the end",             28, 0xFFFFFF00u },
        { "entry_off overlaps the TX header",          28, 4u },
        { "rx_hdr_off points past the end",            24, 0xFFFFFF00u },
        { "msg_count too small to distinguish states", 12, 1u },
    };
    int all_refused = 1;
    for (size_t i = 0; i < sizeof attacks / sizeof attacks[0]; i++) {
        memset(ring, 0, sizeof ring);
        cc_msgq_init_producer(&tx, ring, sizeof ring, 64, 16);
        poke(attacks[i].off, attacks[i].val);
        cc_status_t st = cc_msgq_attach_consumer(&bad, ring, sizeof ring);
        if (st == CC_OK) { printf("  FAIL accepted: %s\n", attacks[i].name); all_refused = 0; fails++; }
        else printf("  ok   refused: %s\n", attacks[i].name);
    }
    CHECK(all_refused, "every malformed peer geometry refused before any pointer math");

    /* A bad version is a different protocol, not a bad ring. */
    memset(ring, 0, sizeof ring);
    cc_msgq_init_producer(&tx, ring, sizeof ring, 64, 16);
    poke(0, 99u);
    CHECK(cc_msgq_attach_consumer(&bad, ring, sizeof ring) == CC_ERR_UNSUPPORTED,
          "unknown ring version rejected as unsupported");

    /* A peer lying about occupancy must not make us read a slot that is not
     * there; the reported count is clamped to the ring. */
    memset(ring, 0, sizeof ring);
    cc_msgq_init_producer(&tx, ring, sizeof ring, 64, 16);
    cc_msgq_attach_consumer(&rx, ring, sizeof ring);
    poke(16, 0x10000u);                          /* writePtr wildly ahead */
    CHECK(cc_msgq_occupancy(&rx) == 15,
          "an impossible write pointer is clamped to the ring, not trusted");

    /* Role discipline. */
    CHECK(cc_msgq_pop(&tx, got, &got_len) == CC_ERR_STATE, "a producer cannot pop");
    CHECK(cc_msgq_push(&rx, msg, sizeof msg) == CC_ERR_STATE, "a consumer cannot push");

    printf(fails ? "\nMSGQ KAT FAILED (%d)\n" : "\nMSGQ KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
