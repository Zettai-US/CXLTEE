/* gv_x509.h — certificate handling for GPU attestation.
 *
 * Stage 1 (this file): extract the leaf certificate's EC public key, so the
 * report signature can be checked against it. Operates on DER (the on-wire form
 * from NVML). PEM->DER conversion is a host/test concern, kept out of here.
 *
 * Stage 2 (later): full chain validation to the embedded NVIDIA Device Identity
 * root, and the Blackwell FWID (OID 2.23.133.5.4.1.1) match.
 */
#ifndef GV_X509_H
#define GV_X509_H

#include <stddef.h>
#include <stdint.h>
#include "gv_status.h"
#include "gv_crypto.h"

/* Decode a single DER certificate and copy out its EC public key.
 * Does NOT validate the certificate's signature (chain validation is separate).
 * Returns GV_OK on a well-formed EC (P-384) cert, else a specific GV_ERR_*. */
gv_status_t gv_x509_leaf_pubkey(const uint8_t *cert_der, size_t der_len,
                                gv_ec_pubkey_t *out);

/* A self-contained trust anchor built from a root certificate. Owns the copies
 * of the subject DN and public key that BearSSL's validator references, so it
 * outlives the decoder. On-device the root DER is a compiled-in constant baked
 * into the authenticated bitstream (the TCB); on host it is loaded from the
 * vendored NVIDIA Device Identity CA. */
#include "bearssl.h"
typedef struct {
    br_x509_trust_anchor ta;     /* references dn[] and q[] below */
    unsigned char        dn[300];
    unsigned char        q[133];
} gv_trust_anchor_t;

/* Build a trust anchor from a root certificate (DER). */
gv_status_t gv_x509_build_ta(const uint8_t *root_der, size_t der_len,
                             gv_trust_anchor_t *out);

/* Extract the 48-byte SHA-384 FWID from the leaf cert's Blackwell DICE
 * MultiTcbInfo extension (OID 2.23.133.5.4.1.1): the first FWID's digest of the
 * [6] FwIds field. Compared against the report's opaque FWID (field 20) to bind
 * the cert to this device's firmware. GV_OK / GV_ERR_NOT_FOUND / GV_ERR_CERT_DECODE. */
gv_status_t gv_x509_dice_fwid(const uint8_t *cert_der, size_t der_len,
                              uint8_t out_fwid[48]);

/* Validate an EE-first certificate chain (leaf .. last intermediate) against a
 * trust anchor, and return the validated leaf public key. `days`/`seconds` are
 * the BearSSL validation time; pass a time within the chain's validity. Returns
 * GV_OK only if the whole chain validates to `ta`. */
gv_status_t gv_x509_verify_chain(const uint8_t *const *certs, const size_t *lens,
                                 size_t n, const gv_trust_anchor_t *ta,
                                 uint32_t days, uint32_t seconds,
                                 gv_ec_pubkey_t *out_leaf);

#endif /* GV_X509_H */
