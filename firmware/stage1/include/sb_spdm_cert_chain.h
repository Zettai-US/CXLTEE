#ifndef CXLTEE_SB_SPDM_CERT_CHAIN_H
#define CXLTEE_SB_SPDM_CERT_CHAIN_H

#include <stddef.h>
#include <stdint.h>

#define SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE 97u

typedef enum {
    SB_SPDM_CERT_OK = 0,
    SB_SPDM_CERT_ARGUMENT,
    SB_SPDM_CERT_FORMAT,
    SB_SPDM_CERT_ROOT_HASH,
    SB_SPDM_CERT_DER,
    SB_SPDM_CERT_CHAIN,
    SB_SPDM_CERT_KEY,
    SB_SPDM_CERT_POLICY
} sb_spdm_cert_status_t;

/*
 * Verify an SPDM certificate-chain buffer using SHA-384 and a provisioned DER
 * trust anchor.  Certificates are consumed in SPDM root-to-leaf order; the
 * output is the validated leaf's uncompressed P-384 key.
 */
sb_spdm_cert_status_t sb_spdm_cert_chain_verify(
    const uint8_t *chain,
    size_t chain_length,
    const uint8_t *root_der,
    size_t root_der_length,
    uint32_t validation_days,
    uint32_t validation_seconds,
    uint8_t leaf_public_key[SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE]);

/* Additionally require authenticated DICE L0->L1->L2 roles, SPDM EKU,
 * and L1 flags proving configured, secure, non-recovery, non-debug state. */
sb_spdm_cert_status_t sb_spdm_cert_chain_verify_sdm(
    const uint8_t *chain, size_t chain_length,
    const uint8_t *root_der, size_t root_der_length,
    uint32_t validation_days, uint32_t validation_seconds,
    uint8_t leaf_public_key[SB_SPDM_CERT_P384_PUBLIC_KEY_SIZE]);

#endif
