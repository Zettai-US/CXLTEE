#ifndef CXLTEE_SB_SPDM_MEASUREMENT_AUTH_H
#define CXLTEE_SB_SPDM_MEASUREMENT_AUTH_H

#include <stddef.h>
#include <stdint.h>

#define SB_SPDM_P384_PUBLIC_KEY_SIZE 97u
#define SB_SPDM_P384_SIGNATURE_SIZE 96u
#define SB_SPDM_SHA384_SIZE 48u

typedef enum {
    SB_SPDM_MEAS_AUTH_OK = 0,
    SB_SPDM_MEAS_AUTH_ARGUMENT,
    SB_SPDM_MEAS_AUTH_FORMAT,
    SB_SPDM_MEAS_AUTH_SIGNATURE
} sb_spdm_measurement_auth_status_t;

typedef struct {
    const uint8_t *record;
    size_t record_length;
    const uint8_t *responder_nonce;
    uint8_t number_of_blocks;
    uint8_t slot_id;
} sb_spdm_measurement_view_t;

/* Exact DSP0274 1.2 two-hash signing construction for MEASUREMENTS. */
sb_spdm_measurement_auth_status_t sb_spdm_measurement_signing_digest(
    const uint8_t *vca,
    size_t vca_length,
    const uint8_t *request,
    size_t request_length,
    const uint8_t *response_without_signature,
    size_t response_without_signature_length,
    uint8_t l1l2_digest[SB_SPDM_SHA384_SIZE],
    uint8_t signing_digest[SB_SPDM_SHA384_SIZE]);

/*
 * Parse a signed SPDM 1.2 MEASUREMENTS transaction and verify its raw
 * ECDSA-P384 r||s signature.  The public key must already come from a chain
 * validated to the provisioned SDM trust anchor.
 */
sb_spdm_measurement_auth_status_t sb_spdm_measurement_authenticate(
    const uint8_t *vca,
    size_t vca_length,
    const uint8_t *request,
    size_t request_length,
    const uint8_t *response,
    size_t response_length,
    const uint8_t public_key[SB_SPDM_P384_PUBLIC_KEY_SIZE],
    sb_spdm_measurement_view_t *view);

#endif
