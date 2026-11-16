/* TEST ONLY: real SPDM, signatures and certificate validation; modeled FPGA. */
#include "TEST_fpga_identity.h"
#include "bearssl.h"
#include "cc_channel_binding.h"
#include "cc_responder.h"
#include "td_fpga_client.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static cc_session_t session;
static cc_responder_t responder;
static uint8_t chain[4096], selected_leaf[2048];
static size_t chain_len, leaf_len;
static unsigned fault, clock_calls, exchanges, seed, checks;
static td_fpga_identity_policy_t policy;
#define CHECK(x)                                                                                   \
    do {                                                                                           \
        ++checks;                                                                                  \
        assert(x);                                                                                 \
    } while (0)

static cc_status_t random_bytes(void *ctx, uint8_t *out, size_t length) {
    (void)ctx;
    if (fault == 11)
        return CC_ERR_INTERNAL;
    while (length--) {
        seed = seed * 1664525u + 1013904223u;
        *out++ = (uint8_t)(seed >> 24);
    }
    return CC_OK;
}
static cc_status_t sign_bytes(void *ctx, const uint8_t *digest, size_t length, uint8_t *out,
                              size_t *capacity) {
    (void)ctx;
    CHECK(length == 48 && *capacity >= 96);
    br_ec_private_key key = {BR_EC_secp384r1,
                             (unsigned char *)(fault == 5 ? wrong_scalar : device_scalar), 48};
    *capacity = br_ecdsa_i31_sign_raw(&br_ec_prime_i31, &br_sha384_vtable, digest, &key, out);
    return *capacity == 96 ? CC_OK : CC_ERR_INTERNAL;
}
static cc_status_t key_install(void *ctx, unsigned slot, const uint8_t *key, size_t length) {
    (void)ctx;
    (void)slot;
    (void)key;
    (void)length;
    CHECK(0); /* Identity authentication must never install data keys. */
    return CC_ERR_UNSUPPORTED;
}
static cc_status_t exchange(void *ctx, const uint8_t *in, size_t length, uint8_t *out,
                            size_t *capacity) {
    (void)ctx;
    ++exchanges;
    if (fault == 10 && exchanges == 4)
        return CC_ERR_INTERNAL;
    cc_responder_state_t before = responder.state;
    cc_status_t status = cc_responder_handle(&responder, in, length, out, capacity);
    if (status == CC_OK && fault == 9 && before == CC_RSP_HANDSHAKING && *capacity)
        out[*capacity - 1] ^= 1;
    return status;
}
static int clock_read(void *ctx, uint64_t *lo, uint64_t *hi) {
    (void)ctx;
    ++clock_calls;
    *lo = UINT64_C(1794000000);
    *hi = *lo + 2;
    if (fault == 6)
        *lo = *hi = UINT64_C(1735689600); /* Before certificate. */
    if (fault == 7)
        *hi = UINT64_C(1798761601); /* Upper bound after expiry. */
    if (fault == 8 && clock_calls == 2)
        *lo -= 1;
    if (fault == 12)
        return 0;
    if (fault == 13)
        *hi = *lo - 1;
    if (fault == 14)
        *lo = *hi = UINT64_MAX;
    return 1;
}
static const cc_platform_t platform = {
    .send_recv = exchange,
    .random = random_bytes,
    .key_install = key_install,
    .sign = sign_bytes,
};
static void hash256(const void *data, size_t length, uint8_t out[32]) {
    br_sha256_context hash;
    br_sha256_init(&hash);
    br_sha256_update(&hash, data, length);
    br_sha256_out(&hash, out);
}
static void reset(unsigned next_fault, int include_root) {
    memset(&session, 0, sizeof(session));
    cc_responder_close(&responder);
    fault = next_fault;
    clock_calls = exchanges = 0;
    seed = 73;
    leaf_len = fault == 4 ? sizeof(rogue_der) : sizeof(leaf_der);
    memcpy(selected_leaf, fault == 4 ? rogue_der : leaf_der, leaf_len);
    if (fault == 3)
        selected_leaf[leaf_len - 1] ^= 1;
    policy = (td_fpga_identity_policy_t){.root_der = root_der, .root_der_length = sizeof(root_der)};
    hash256(selected_leaf, leaf_len, policy.leaf_sha256);
    if (fault == 1)
        policy.leaf_sha256[0] ^= 1;
    if (fault == 15)
        memset(policy.leaf_sha256, 0, 32);
    if (fault == 16)
        policy.root_der_length = 4097;
    memset(chain, 0, sizeof(chain));
    br_sha384_context hash;
    br_sha384_init(&hash);
    br_sha384_update(&hash, root_der, sizeof(root_der));
    br_sha384_out(&hash, chain + 4);
    if (fault == 2)
        chain[4] ^= 1;
    chain_len = 52;
    if (include_root) {
        memcpy(chain + chain_len, root_der, sizeof(root_der));
        chain_len += sizeof(root_der);
    }
    memcpy(chain + chain_len, selected_leaf, leaf_len);
    chain_len += leaf_len;
    chain[0] = (uint8_t)chain_len;
    chain[1] = (uint8_t)(chain_len >> 8);
    CHECK(cc_responder_init(&responder, &platform, 0x11, CC_SPDM_HASH_SHA_384, chain, chain_len) ==
          CC_OK);
}
static int zero(const void *data, size_t length) {
    const uint8_t *bytes = data;
    uint8_t any = 0;
    while (length--)
        any |= *bytes++;
    return !any;
}
int main(void) {
    for (int root = 0; root < 2; ++root) {
        for (unsigned mode = 0; mode <= 16; ++mode) {
            reset(mode, root);
            cc_status_t status =
                td_fpga_client_open(&session, &platform, &policy, clock_read, NULL);
            if (!mode) {
                uint8_t a[48], b[48];
                CHECK(status == CC_OK && session.peer_authenticated);
                CHECK(session.state == CC_SESSION_ESTABLISHED);
                CHECK(cc_session_td_binding(&session, a) == CC_OK);
                CHECK(cc_responder_td_binding(&responder, b) == CC_OK);
                CHECK(!memcmp(a, b, sizeof(a)));
                CHECK(session.records.tx.sequence_number == responder.records.rx.sequence_number);
                CHECK(session.records.rx.sequence_number == responder.records.tx.sequence_number);
            } else {
                CHECK(status != CC_OK && session.state == CC_SESSION_FAILED);
                CHECK(!session.peer_authenticated &&
                      zero(&session.records, sizeof(session.records)));
                CHECK(zero(&session.secrets, sizeof(session.secrets)));
                CHECK(zero(session.msgbuf, sizeof(session.msgbuf)));
                CHECK(zero(session.rspbuf, sizeof(session.rspbuf)));
            }
            cc_session_t saved = session;
            unsigned before = exchanges;
            CHECK(td_fpga_client_open(&session, &platform, &policy, clock_read, NULL) ==
                  CC_ERR_STATE);
            CHECK(!memcmp(&saved, &session, sizeof(session)) && exchanges == before);
        }
    }
    reset(0, 0);
    CHECK(td_fpga_client_open(NULL, &platform, &policy, clock_read, NULL) == CC_ERR_NULL);
    CHECK(td_fpga_client_open(&session, (void *)&session, &policy, clock_read, NULL) ==
          CC_ERR_UNSUPPORTED);
    CHECK(td_fpga_client_open(&session, &platform, (void *)&session, clock_read, NULL) ==
          CC_ERR_UNSUPPORTED);
    CHECK(td_fpga_client_open(&session, &platform, &policy, clock_read, &session) ==
          CC_ERR_UNSUPPORTED);
    CHECK(!exchanges && zero(&session, sizeof(session)));
    policy.root_der = (void *)&session;
    CHECK(td_fpga_client_open(&session, &platform, &policy, clock_read, NULL) ==
          CC_ERR_UNSUPPORTED);
    CHECK(!exchanges && zero(&session, sizeof(session)));
    printf("FPGA identity client: %u checks PASS; 34 real SPDM/certificate cases, modeled FPGA\n",
           checks);
    return 0;
}
