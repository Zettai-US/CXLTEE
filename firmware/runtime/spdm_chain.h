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

#endif
