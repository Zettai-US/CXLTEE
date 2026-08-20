/* kat_gsp_rpc.c — the confidential GSP control channel.
 *
 * A mirrored peer plays the GSP: same key derivation, directions swapped. The
 * properties under test are the ones the channel exists to provide — the body
 * is confidential, the header is authenticated, replays and cross-RPC replies
 * are refused — not merely that a message round-trips.
 */
#include <stdio.h>
#include <string.h>
#include "cc_gsp_rpc.h"

static int fails = 0;
#define CHECK(c,m) do{ if(c)printf("  ok   %s\n",m); else {printf("  FAIL %s\n",m);fails++;} }while(0)

static uint8_t emk[CC_MASTER_KEY_LEN];
static cc_gsp_rpc_t gsp;          /* the peer: same keys, directions swapped */

/* Transport: hand the RPC to the modelled GSP and get its reply. */
static cc_status_t plat_send_recv(void *c, const uint8_t *req, size_t req_len,
                                  uint8_t *resp, size_t *resp_len)
{
    (void)c;
    if (req_len < CC_RPC_HDR_LEN + CC_TAG_LEN) return CC_ERR_SIZE;
    size_t body = req_len - CC_TAG_LEN;

    uint8_t plain[CC_RPC_MAX_MSG];
    size_t plain_len = sizeof plain;
    /* GSP receives on what the host sends: swap directions. */
    cc_status_t st = cc_ccsl_decrypt(&gsp.rx, req, CC_RPC_HDR_LEN,
                                     req + CC_RPC_HDR_LEN, body - CC_RPC_HDR_LEN,
                                     plain, req + body);
    if (st != CC_OK) return st;
    plain_len = body - CC_RPC_HDR_LEN;

    /* Echo the request header (so the sequence matches), mark success, and
     * return the payload back. */
    uint8_t out[CC_RPC_MAX_MSG];
    memcpy(out, req, CC_RPC_HDR_LEN);
    out[16] = 0; out[17] = 0; out[18] = 0; out[19] = 0;      /* rpc_result = OK */
    uint8_t tag[CC_TAG_LEN];
    st = cc_ccsl_encrypt(&gsp.tx, out, CC_RPC_HDR_LEN, plain, plain_len,
                         out + CC_RPC_HDR_LEN, tag);
    if (st != CC_OK) return st;
    size_t total = CC_RPC_HDR_LEN + plain_len;
    memcpy(out + total, tag, CC_TAG_LEN);
    total += CC_TAG_LEN;
    if (total > *resp_len) return CC_ERR_SIZE;
    memcpy(resp, out, total);
    *resp_len = total;
    return CC_OK;
}

int main(void)
{
    printf("== GSP RPC: confidential control channel ==\n");
    for (size_t i = 0; i < sizeof emk; i++) emk[i] = (uint8_t)(i * 5 + 1);

    cc_gsp_rpc_t host;
    CHECK(cc_gsp_rpc_init(&host, emk) == CC_OK, "host channel derived from the export master key");

    /* The peer derives the same two keys and swaps them. */
    cc_gsp_rpc_t tmp;
    cc_gsp_rpc_init(&tmp, emk);
    memset(&gsp, 0, sizeof gsp);
    gsp.tx = tmp.rx; gsp.rx = tmp.tx; gsp.ready = 1;
    CHECK(memcmp(gsp.rx.key, host.tx.key, CC_KEY_LEN) == 0,
          "peer's receive key equals the host's send key (labels agree)");
    CHECK(memcmp(host.tx.key, host.rx.key, CC_KEY_LEN) != 0,
          "the two directions use different keys");

    /* Designated, not positional: cc_platform_t gains fields over time (the
     * fabric-KDF pair did), and a positional list silently mis-assigns them. */
    cc_platform_t plat = { .send_recv = plat_send_recv };

    /* ---- a real RPC round-trip ------------------------------------------ */
    const uint8_t payload[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0x04 };
    uint8_t resp[256]; size_t resp_len = sizeof resp; uint32_t rc = 0xFFFFFFFFu;
    cc_status_t st = cc_gsp_rpc_call(&host, &plat, CC_RPC_FUNC_DERIVE_LCE_KEYS,
                                     payload, sizeof payload, resp, &resp_len, &rc);
    CHECK(st == CC_OK, "DERIVE_LCE_KEYS round-trips over the sealed channel");
    CHECK(resp_len == sizeof payload && memcmp(resp, payload, sizeof payload) == 0,
          "response body recovered intact");
    CHECK(rc == 0, "rpc_result read from the authenticated header");

    /* ---- the body really is confidential --------------------------------- */
    uint8_t msg[CC_RPC_MAX_MSG]; size_t msg_len = sizeof msg;
    cc_gsp_rpc_t h2; cc_gsp_rpc_init(&h2, emk);
    cc_gsp_rpc_build(&h2, CC_RPC_FUNC_DERIVE_LCE_KEYS, payload, sizeof payload, msg, &msg_len);
    uint8_t tag[CC_TAG_LEN];
    cc_gsp_rpc_seal(&h2, msg, msg_len, msg, tag);
    CHECK(memcmp(msg + CC_RPC_HDR_LEN, payload, sizeof payload) != 0,
          "payload is ciphertext on the wire, not cleartext");
    uint32_t fn = (uint32_t)msg[12] | ((uint32_t)msg[13] << 8) |
                  ((uint32_t)msg[14] << 16) | ((uint32_t)msg[15] << 24);
    CHECK(fn == CC_RPC_FUNC_DERIVE_LCE_KEYS,
          "header stays readable (the GSP must route on it)");

    /* ---- header is authenticated: tampering with it breaks the tag -------- */
    cc_gsp_rpc_t peer; cc_gsp_rpc_init(&peer, emk);
    uint8_t bad[CC_RPC_MAX_MSG];
    memcpy(bad, msg, msg_len);
    bad[12] ^= 0x01;                                  /* swap the function code */
    uint8_t got[256]; size_t got_len = sizeof got;
    st = cc_ccsl_decrypt(&peer.tx, bad, CC_RPC_HDR_LEN,
                         bad + CC_RPC_HDR_LEN, msg_len - CC_RPC_HDR_LEN, got, tag);
    CHECK(st == CC_ERR_AUTH, "tampered header rejected (it is AAD, not free text)");

    /* ---- replay and cross-RPC replies ------------------------------------ */
    resp_len = sizeof resp;
    st = cc_gsp_rpc_call(&host, &plat, CC_RPC_FUNC_DERIVE_LCE_KEYS,
                         payload, sizeof payload, resp, &resp_len, &rc);
    CHECK(st == CC_OK, "a second RPC also succeeds (counters advanced in step)");

    /* A reply carrying the previous sequence must not be accepted. */
    cc_gsp_rpc_t h3; cc_gsp_rpc_init(&h3, emk);
    cc_gsp_rpc_t p3; cc_gsp_rpc_init(&p3, emk);
    msg_len = sizeof msg;
    cc_gsp_rpc_build(&h3, CC_RPC_FUNC_DERIVE_LCE_KEYS, payload, sizeof payload, msg, &msg_len);
    h3.sequence = 99;                                  /* pretend we sent #99 */
    uint8_t stale[CC_RPC_MAX_MSG];
    memcpy(stale, msg, msg_len);                       /* header still says #1 */
    uint8_t stag[CC_TAG_LEN];
    cc_ccsl_encrypt(&p3.rx, stale, CC_RPC_HDR_LEN, payload, sizeof payload,
                    stale + CC_RPC_HDR_LEN, stag);
    got_len = sizeof got;
    st = cc_gsp_rpc_open(&h3, stale, CC_RPC_HDR_LEN + sizeof payload, stag,
                         got, &got_len, NULL);
    CHECK(st == CC_ERR_RESP_CODE, "reply for a different RPC sequence refused");

    /* ---- hygiene --------------------------------------------------------- */
    cc_gsp_rpc_wipe(&host);
    uint8_t zero[CC_KEY_LEN] = {0};
    CHECK(memcmp(host.tx.key, zero, CC_KEY_LEN) == 0, "wipe clears the channel keys");
    CHECK(cc_gsp_rpc_call(&host, &plat, 1, payload, sizeof payload,
                          resp, &resp_len, NULL) == CC_ERR_STATE,
          "a wiped channel refuses to send");

    printf(fails ? "\nGSP-RPC KAT FAILED (%d)\n" : "\nGSP-RPC KAT PASSED\n", fails);
    return fails ? 1 : 0;
}
