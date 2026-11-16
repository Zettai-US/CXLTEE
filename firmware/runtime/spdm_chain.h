#ifndef CXLTEE_RUNTIME_SPDM_CHAIN_H
#define CXLTEE_RUNTIME_SPDM_CHAIN_H

#include <stddef.h>
#include <stdint.h>

#define CXLTEE_SPDM_CHAIN_MAX_CERTS 8u

typedef struct {
    const uint8_t *certs[CXLTEE_SPDM_CHAIN_MAX_CERTS];
    size_t cert_lens[CXLTEE_SPDM_CHAIN_MAX_CERTS];
    size_t n_certs;
} cxltee_spdm_chain_t;

/* Parse the SPDM 1.1 SHA-256 certificate-chain object:
 * LE16 Length || LE16 Reserved || RootHash[32] || root-to-leaf DER.
 * SPDM permits omission of the root certificate. RootHash must always equal
 * the provisioned root hash; if the root is present it must exactly match.
 * The returned verifier chain is reversed to leaf-first and excludes root. */
int cxltee_spdm_chain_parse_sha256(const uint8_t *chain, size_t chain_len,
                                   const uint8_t *root_der,
                                   size_t root_der_len,
                                   cxltee_spdm_chain_t *parsed);

/* SHA-384 negotiated profile: identical framing with RootHash[48]. */
int cxltee_spdm_chain_parse_sha384(const uint8_t *chain, size_t chain_len,
                                   const uint8_t *root_der,
                                   size_t root_der_len,
                                   cxltee_spdm_chain_t *parsed);

/* Complete a leaf-first chain using provisioned, leaf-first intermediates.
 * Any overlapping suffix must match exactly. This does NOT verify signatures:
 * the entire completed chain must still validate against the original root. */
int cxltee_spdm_chain_add_issuers(cxltee_spdm_chain_t *parsed,
    const uint8_t *const *issuers, const size_t *issuer_lens, size_t count);

/* NVIDIA partial chain: RootHash binds the first wire certificate (IK).
 * All returned certificates remain untrusted, including IK. The caller MUST
 * complete and verify them through provisioned issuers to the NVIDIA L1 CA. */
int cxltee_spdm_chain_parse_nvidia_sha384(const uint8_t *chain, size_t chain_len,
                                         cxltee_spdm_chain_t *parsed);

#endif
