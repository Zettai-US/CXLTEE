/* cc_ecdhe.c — P-384 ECDHE over BearSSL's constant-time i31 EC engine. */
#include "cc_ecdhe.h"
#include "bearssl_ec.h"
#include "bearssl_hmac.h"
#include "bearssl_rand.h"
#include "bearssl_hash.h"

#define UNCOMPRESSED_LEN (1 + CC_ECDHE_PUBKEY_LEN)   /* 0x04 ‖ X ‖ Y */

static void cc_memcpy(uint8_t *d, const uint8_t *s, size_t n)
{
    for (size_t i = 0; i < n; i++) d[i] = s[i];
}
static void cc_memzero(void *p, size_t n)
{
    volatile uint8_t *q = (volatile uint8_t *)p;
    for (size_t i = 0; i < n; i++) q[i] = 0;
}

cc_status_t cc_ecdhe_generate(cc_ecdhe_keypair_t *kp,
                              const uint8_t *entropy, size_t entropy_len)
{
    if (kp == NULL || entropy == NULL) return CC_ERR_NULL;
    if (entropy_len < CC_ECDHE_PRIVKEY_LEN) return CC_ERR_SIZE;

    cc_memzero(kp, sizeof(*kp));

    const br_ec_impl *ec = &br_ec_prime_i31;
    unsigned char kbuf[BR_EC_KBUF_PRIV_MAX_SIZE];
    br_ec_private_key sk;

    /* Reduce the caller's entropy into a valid scalar for the curve. BearSSL
     * does the modular work, so a uniformly random input yields a uniformly
     * random private key. */
    br_hmac_drbg_context rng;
    br_hmac_drbg_init(&rng, &br_sha256_vtable, entropy, entropy_len);
    size_t klen = br_ec_keygen(&rng.vtable, ec, &sk, kbuf, BR_EC_secp384r1);
    if (klen == 0) { cc_memzero(kbuf, sizeof(kbuf)); return CC_ERR_INTERNAL; }

    unsigned char pbuf[UNCOMPRESSED_LEN];
    br_ec_public_key pk;
    size_t plen = br_ec_compute_pub(ec, &pk, pbuf, &sk);
    if (plen != UNCOMPRESSED_LEN || pbuf[0] != 0x04) {
        cc_memzero(kbuf, sizeof(kbuf)); cc_memzero(pbuf, sizeof(pbuf));
        return CC_ERR_INTERNAL;
    }

    /* P-384 scalars are 48 bytes; BearSSL may hand back a shorter big-endian
     * value, so left-pad rather than assuming a fixed length. */
    if (sk.xlen > CC_ECDHE_PRIVKEY_LEN) {
        cc_memzero(kbuf, sizeof(kbuf)); cc_memzero(pbuf, sizeof(pbuf));
        return CC_ERR_INTERNAL;
    }
    cc_memcpy(kp->priv + (CC_ECDHE_PRIVKEY_LEN - sk.xlen), sk.x, sk.xlen);
    cc_memcpy(kp->pub, pbuf + 1, CC_ECDHE_PUBKEY_LEN);   /* strip the 0x04 */
    kp->valid = 1;

    cc_memzero(kbuf, sizeof(kbuf));
    cc_memzero(pbuf, sizeof(pbuf));
    cc_memzero(&rng, sizeof(rng));
    return CC_OK;
}

cc_status_t cc_ecdhe_shared_secret(const cc_ecdhe_keypair_t *kp,
                                   const uint8_t peer_pub[CC_ECDHE_PUBKEY_LEN],
                                   uint8_t secret[CC_ECDHE_SECRET_LEN])
{
    if (kp == NULL || peer_pub == NULL || secret == NULL) return CC_ERR_NULL;
    if (!kp->valid) return CC_ERR_STATE;

    const br_ec_impl *ec = &br_ec_prime_i31;

    /* Rebuild the uncompressed point BearSSL expects. */
    unsigned char point[UNCOMPRESSED_LEN];
    point[0] = 0x04;
    cc_memcpy(point + 1, peer_pub, CC_ECDHE_PUBKEY_LEN);

    /* br_ec_impl::mul multiplies the point by our scalar in constant time and
     * returns 0 if the point is not on the curve — which is the check that
     * stops invalid-curve attacks, so its result is load-bearing. */
    uint32_t ok = ec->mul(point, sizeof(point), kp->priv, CC_ECDHE_PRIVKEY_LEN,
                          BR_EC_secp384r1);
    if (ok != 1) {
        cc_memzero(point, sizeof(point));
        cc_memzero(secret, CC_ECDHE_SECRET_LEN);
        return CC_ERR_VERIFY;                 /* peer point rejected */
    }

    /* SPDM's DHE secret is the X coordinate of the result. */
    cc_memcpy(secret, point + 1, CC_ECDHE_SECRET_LEN);
    cc_memzero(point, sizeof(point));
    return CC_OK;
}

void cc_ecdhe_wipe(cc_ecdhe_keypair_t *kp)
{
    if (kp) cc_memzero(kp, sizeof(*kp));
}
