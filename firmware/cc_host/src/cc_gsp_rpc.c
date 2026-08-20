/* cc_gsp_rpc.c — confidential GSP control channel (see cc_gsp_rpc.h). */
#include "cc_gsp_rpc.h"

static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(void *p, size_t n)
{
    volatile uint8_t *q = (volatile uint8_t *)p;
    for (size_t i = 0; i < n; i++) q[i] = 0;
}
static void put_le32(uint8_t *p, uint32_t v)
{
    p[0]=(uint8_t)v; p[1]=(uint8_t)(v>>8); p[2]=(uint8_t)(v>>16); p[3]=(uint8_t)(v>>24);
}
static uint32_t get_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1]<<8) | ((uint32_t)p[2]<<16) | ((uint32_t)p[3]<<24);
}

cc_status_t cc_gsp_rpc_init(cc_gsp_rpc_t *r, const uint8_t *emk)
{
    if (r == NULL || emk == NULL) return CC_ERR_NULL;

    uint8_t k_tx[CC_KEY_LEN], k_rx[CC_KEY_LEN];
    cc_status_t st = cc_derive_global_key(emk, CC_LABEL_CPU_GSP_LOCKED_RPC, k_tx);
    if (st == CC_OK) st = cc_derive_global_key(emk, CC_LABEL_GSP_CPU_LOCKED_RPC, k_rx);
    if (st != CC_OK) goto out;

    cc_memzero(r, sizeof(*r));
    /* Control-plane messages are small and infrequent; a 32-bit counter is
     * ample and matches what the RPC channel uses. Exhaustion still fails
     * closed rather than reusing an IV. */
    st = cc_channel_init(&r->tx, k_tx, NULL, NULL, CC_CTR_32);
    if (st == CC_OK) st = cc_channel_init(&r->rx, k_rx, NULL, NULL, CC_CTR_32);
    if (st == CC_OK) r->ready = 1;

out:
    cc_memzero(k_tx, sizeof k_tx);
    cc_memzero(k_rx, sizeof k_rx);
    if (st != CC_OK) cc_memzero(r, sizeof(*r));
    return st;
}

void cc_gsp_rpc_wipe(cc_gsp_rpc_t *r)
{
    if (r) cc_memzero(r, sizeof(*r));
}

cc_status_t cc_gsp_rpc_build(cc_gsp_rpc_t *r, uint32_t function,
                             const uint8_t *payload, size_t payload_len,
                             uint8_t *out, size_t *out_len)
{
    if (r == NULL || out == NULL || out_len == NULL) return CC_ERR_NULL;
    if (payload == NULL && payload_len) return CC_ERR_NULL;
    if (!r->ready) return CC_ERR_STATE;

    size_t total = CC_RPC_HDR_LEN + payload_len;
    if (total > CC_RPC_MAX_MSG) return CC_ERR_SIZE;
    if (*out_len < total) { *out_len = total; return CC_ERR_SIZE; }

    cc_memzero(out, CC_RPC_HDR_LEN);
    put_le32(out +  0, CC_RPC_HDR_VERSION);
    put_le32(out +  4, CC_RPC_SIGNATURE);
    put_le32(out +  8, (uint32_t)total);
    put_le32(out + 12, function);
    /* rpc_result / rpc_result_private are responder-filled; leave zero. */
    put_le32(out + 24, ++r->sequence);
    if (payload_len) cc_memcpy(out + CC_RPC_HDR_LEN, payload, payload_len);

    *out_len = total;
    return CC_OK;
}

cc_status_t cc_gsp_rpc_seal(cc_gsp_rpc_t *r,
                            const uint8_t *msg, size_t msg_len,
                            uint8_t *out, uint8_t tag[CC_TAG_LEN])
{
    if (r == NULL) return CC_ERR_NULL;
    if (!r->ready) return CC_ERR_STATE;
    /* The header authenticates as AAD so the GSP cannot be fed a body from one
     * RPC under the header of another. */
    if (msg_len < CC_RPC_HDR_LEN) return CC_ERR_SIZE;
    return cc_ccsl_encrypt(&r->tx, msg, CC_RPC_HDR_LEN,
                           msg + CC_RPC_HDR_LEN, msg_len - CC_RPC_HDR_LEN,
                           out + CC_RPC_HDR_LEN, tag);
}

cc_status_t cc_gsp_rpc_open(cc_gsp_rpc_t *r,
                            const uint8_t *msg, size_t msg_len,
                            const uint8_t tag[CC_TAG_LEN],
                            uint8_t *out, size_t *out_len,
                            uint32_t *rpc_result)
{
    if (r == NULL || msg == NULL || out == NULL || out_len == NULL) return CC_ERR_NULL;
    if (!r->ready) return CC_ERR_STATE;
    if (msg_len < CC_RPC_HDR_LEN) return CC_ERR_SIZE;

    size_t body_len = msg_len - CC_RPC_HDR_LEN;
    if (*out_len < body_len) { *out_len = body_len; return CC_ERR_SIZE; }

    cc_status_t st = cc_ccsl_decrypt(&r->rx, msg, CC_RPC_HDR_LEN,
                                     msg + CC_RPC_HDR_LEN, body_len, out, tag);
    if (st != CC_OK) return st;

    /* Authenticated — but a reply for a different RPC must not be accepted as
     * this one's answer. */
    if (get_le32(msg + 24) != r->sequence) {
        cc_memzero(out, body_len);
        return CC_ERR_RESP_CODE;
    }
    if (get_le32(msg + 4) != CC_RPC_SIGNATURE) {
        cc_memzero(out, body_len);
        return CC_ERR_RESP_CODE;
    }
    if (rpc_result) *rpc_result = get_le32(msg + 16);

    *out_len = body_len;
    return CC_OK;
}

cc_status_t cc_gsp_rpc_call(cc_gsp_rpc_t *r, const cc_platform_t *plat,
                            uint32_t function,
                            const uint8_t *payload, size_t payload_len,
                            uint8_t *resp, size_t *resp_len,
                            uint32_t *rpc_result)
{
    if (r == NULL || plat == NULL || resp == NULL || resp_len == NULL) return CC_ERR_NULL;
    if (plat->send_recv == NULL) return CC_ERR_NULL;
    if (!r->ready) return CC_ERR_STATE;

    uint8_t msg[CC_RPC_MAX_MSG];
    size_t msg_len = sizeof msg;
    cc_status_t st = cc_gsp_rpc_build(r, function, payload, payload_len, msg, &msg_len);
    if (st != CC_OK) return st;

    /* Seal in place: the header travels as authenticated cleartext (the GSP
     * needs it to route), the body as ciphertext, the tag appended. */
    uint8_t tag[CC_TAG_LEN];
    st = cc_gsp_rpc_seal(r, msg, msg_len, msg, tag);
    if (st != CC_OK) goto out;
    if (msg_len + CC_TAG_LEN > sizeof msg) { st = CC_ERR_SIZE; goto out; }
    cc_memcpy(msg + msg_len, tag, CC_TAG_LEN);

    uint8_t in[CC_RPC_MAX_MSG];
    size_t in_len = sizeof in;
    st = plat->send_recv(plat->ctx, msg, msg_len + CC_TAG_LEN, in, &in_len);
    if (st != CC_OK) goto out;
    if (in_len < CC_RPC_HDR_LEN + CC_TAG_LEN) { st = CC_ERR_SIZE; goto out; }

    st = cc_gsp_rpc_open(r, in, in_len - CC_TAG_LEN, in + in_len - CC_TAG_LEN,
                         resp, resp_len, rpc_result);

out:
    cc_memzero(msg, sizeof msg);
    cc_memzero(tag, sizeof tag);
    return st;
}
