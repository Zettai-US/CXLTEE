/* cc_ecdhe.h — ephemeral ECDHE over NIST P-384, as SPDM carries it.
 *
 * SPDM exchanges raw affine coordinates: the wire form is X‖Y, 48 bytes each,
 * with no point-format prefix. BearSSL works in the uncompressed encoding
 * (0x04‖X‖Y), so this module owns that conversion — it is exactly the sort of
 * off-by-one-prefix detail that produces a shared secret both sides compute
 * differently and no test notices until integration.
 *
 * The shared secret handed back is the X coordinate of the ECDH result, which
 * is what SPDM feeds into HKDF-Extract (see cc_spdm_kdf.h).
 *
 * Key generation needs real entropy. On the Rocket that is the SDM TRNG, which
 * is a platform service — so it arrives through cc_platform.h rather than being
 * assumed here.
 *
 * Freestanding: no allocation, no libc, no globals.
 */
#ifndef CC_ECDHE_H
#define CC_ECDHE_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"

#define CC_ECDHE_COORD_LEN   48                       /* P-384 field element */
#define CC_ECDHE_PUBKEY_LEN  (2 * CC_ECDHE_COORD_LEN) /* X‖Y, SPDM wire form */
#define CC_ECDHE_PRIVKEY_LEN 48
#define CC_ECDHE_SECRET_LEN  CC_ECDHE_COORD_LEN       /* shared secret = X */

/* An ephemeral key pair. Private material must not outlive the handshake:
 * call cc_ecdhe_wipe() once the shared secret is derived. */
typedef struct {
    uint8_t priv[CC_ECDHE_PRIVKEY_LEN];
    uint8_t pub[CC_ECDHE_PUBKEY_LEN];    /* X‖Y, ready for the wire */
    int     valid;
} cc_ecdhe_keypair_t;

/* Generate an ephemeral key pair from `entropy`, which must be uniformly
 * random and at least CC_ECDHE_PRIVKEY_LEN bytes. Entropy is supplied rather
 * than sourced so this stays freestanding and testable with fixed vectors;
 * production callers pass bytes from the platform TRNG. */
cc_status_t cc_ecdhe_generate(cc_ecdhe_keypair_t *kp,
                              const uint8_t *entropy, size_t entropy_len);

/* Compute the shared secret from our private key and the peer's X‖Y public
 * key. Rejects points that are not on the curve — an invalid-curve attack is
 * the classic way to learn a private key through a careless ECDH. */
cc_status_t cc_ecdhe_shared_secret(const cc_ecdhe_keypair_t *kp,
                                   const uint8_t peer_pub[CC_ECDHE_PUBKEY_LEN],
                                   uint8_t secret[CC_ECDHE_SECRET_LEN]);

void cc_ecdhe_wipe(cc_ecdhe_keypair_t *kp);

#endif /* CC_ECDHE_H */
