/* gv_crypto.h — attestation-report signature verification (BearSSL-backed).
 *
 * This is the crux of "check the GPU": prove the attestation report was signed
 * by the private key matching the leaf certificate, over exactly the bytes the
 * parser isolated (gv_report.signed_data). Algorithm is ECDSA-P384 / SHA-384
 * (Hopper and Blackwell, per the NVIDIA C++ SDK), signature = raw r||s.
 *
 * No allocation, no globals. The crypto backend (BearSSL) is freestanding-clean
 * so this same file cross-compiles to bare-metal RV64.
 */
#ifndef GV_CRYPTO_H
#define GV_CRYPTO_H

#include <stddef.h>
#include <stdint.h>
#include "gv_status.h"
#include "gv_report.h"

/* An EC public key extracted from a certificate. `q` is the uncompressed point
 * (0x04 || X || Y); for P-384 that is 97 bytes. Copied out of any decoder so it
 * outlives the decoder context. */
typedef struct {
    int     curve;          /* BearSSL curve id (P-384 = 24) */
    uint8_t q[133];         /* uncompressed point, up to P-521 */
    size_t  qlen;
} gv_ec_pubkey_t;

/* SHA-384 of a buffer. */
void gv_sha384(const uint8_t *data, size_t len, uint8_t out[48]);

/* Verify the report's ECDSA signature over rep->signed_data using `leaf` (the
 * public key of cert_chain[0]). Returns GV_OK iff the signature is valid, the
 * curve matches, and lengths are consistent — else a specific GV_ERR_*. */
gv_status_t gv_verify_report_signature(const gv_report_t *rep,
                                       const gv_ec_pubkey_t *leaf);

#endif /* GV_CRYPTO_H */
