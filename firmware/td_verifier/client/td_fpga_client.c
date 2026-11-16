#include "td_fpga_client.h"
#include "bearssl.h"
#include "gv_x509.h"
#include "spdm_chain.h"
#include <string.h>

static int overlap(const void *a, size_t n, const void *b, size_t m) {
    uintptr_t x = (uintptr_t)a, y = (uintptr_t)b;
    return a && b && n && m && (x <= y ? y - x < n : x - y < m);
}

static int nonzero(const void *p, size_t n) {
    const uint8_t *bytes = p;
    uint8_t value = 0;
    while (n--)
        value |= *bytes++;
    return value != 0;
}

static cc_status_t fail(cc_session_t *session, cc_status_t status) {
    cc_session_close(session);
    session->state = CC_SESSION_FAILED;
    return status;
}

static int verify_at(const cxltee_spdm_chain_t *chain, const gv_trust_anchor_t *anchor,
                     uint64_t unix_time, gv_ec_pubkey_t *leaf) {
    uint64_t days = unix_time / UINT64_C(86400) + UINT64_C(719528);
    if (!unix_time || days > UINT32_MAX)
        return 0;
    return gv_x509_verify_chain(chain->certs, chain->cert_lens, chain->n_certs, anchor,
                                (uint32_t)days, (uint32_t)(unix_time % 86400), leaf) == GV_OK &&
           leaf->curve == BR_EC_secp384r1 && leaf->qlen == 97 && leaf->q[0] == 4;
}

cc_status_t td_fpga_client_open(cc_session_t *session, const cc_platform_t *platform,
                                const td_fpga_identity_policy_t *policy, td_fpga_time_fn clock,
                                void *clock_context) {
    if (!session || !platform || !policy || !clock)
        return CC_ERR_NULL;
    /* Check fixed-size objects before dereferencing borrowed policy fields. */
    if (overlap(session, sizeof(*session), platform, sizeof(*platform)) ||
        overlap(session, sizeof(*session), policy, sizeof(*policy)))
        return CC_ERR_UNSUPPORTED;
    if (overlap(session, sizeof(*session), policy->root_der, policy->root_der_length) ||
        overlap(session, sizeof(*session), platform->ctx, 1) ||
        overlap(session, sizeof(*session), clock_context, 1))
        return CC_ERR_UNSUPPORTED;
    if (nonzero(session, sizeof(*session)))
        return CC_ERR_STATE;
    if (!policy->root_der || !policy->root_der_length || policy->root_der_length > 4096 ||
        !nonzero(policy->leaf_sha256, sizeof(policy->leaf_sha256)))
        return fail(session, CC_ERR_VERIFY);

    uint64_t earliest = 0, latest = 0, before_earliest = 0, before_latest = 0;
    if (!clock(clock_context, &before_earliest, &before_latest) || !before_earliest ||
        before_latest < before_earliest)
        return fail(session, CC_ERR_VERIFY);

    cc_status_t result = cc_session_init_firmware(session, platform);
    if (result == CC_OK)
        result = cc_session_open(session, 0x11, CC_SPDM_HASH_SHA_384, 0);
    if (result != CC_OK)
        return fail(session, result);

    cxltee_spdm_chain_t chain;
    gv_trust_anchor_t anchor;
    gv_ec_pubkey_t leaf;
    uint8_t digest[32];
    br_sha256_context hash;
    if (!clock(clock_context, &earliest, &latest) || earliest < before_earliest ||
        latest < before_latest || latest < earliest ||
        !cxltee_spdm_chain_parse_sha384(session->cert_chain, session->cert_chain_len,
                                        policy->root_der, policy->root_der_length, &chain) ||
        gv_x509_build_ta(policy->root_der, policy->root_der_length, &anchor) != GV_OK)
        return fail(session, CC_ERR_VERIFY);

    br_sha256_init(&hash);
    br_sha256_update(&hash, chain.certs[0], chain.cert_lens[0]);
    br_sha256_out(&hash, digest);
    if (memcmp(digest, policy->leaf_sha256, sizeof(digest)) ||
        !verify_at(&chain, &anchor, earliest, &leaf) || !verify_at(&chain, &anchor, latest, &leaf))
        return fail(session, CC_ERR_VERIFY);

    result = cc_session_authenticate_peer_p384(session, leaf.q, leaf.qlen);
    return result == CC_OK ? CC_OK : fail(session, result);
}
