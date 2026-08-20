#ifndef CXLTEE_SB_SDM_MEASUREMENTS_H
#define CXLTEE_SB_SDM_MEASUREMENTS_H

#include <stddef.h>
#include <stdint.h>

#define SB_SDM_DEVICE_STATE_SIZE 8u
#define SB_SDM_MEASUREMENT_DIGEST_SIZE 48u

typedef struct {
    /* Canonical byte order used by Altera RIM vendorInfo fields. */
    uint8_t device_state_expected[SB_SDM_DEVICE_STATE_SIZE];
    uint8_t device_state_mask[SB_SDM_DEVICE_STATE_SIZE];
} sb_sdm_measurement_policy_t;

typedef struct {
    uint8_t record_digest[SB_SDM_MEASUREMENT_DIGEST_SIZE];
    uint8_t device_state[SB_SDM_DEVICE_STATE_SIZE];
    uint8_t block_count;
    uint8_t configuration_block_count;
} sb_sdm_measurement_evidence_t;

typedef enum {
    SB_SDM_MEASUREMENT_OK = 0,
    SB_SDM_MEASUREMENT_ARGUMENT,
    SB_SDM_MEASUREMENT_FORMAT,
    SB_SDM_MEASUREMENT_DUPLICATE,
    SB_SDM_MEASUREMENT_MISSING,
    SB_SDM_MEASUREMENT_POLICY
} sb_sdm_measurement_status_t;

/*
 * Validate an SPDM MeasurementRecord returned by libspdm or extracted from a
 * signed MEASUREMENTS response.  Authentication of that response is a caller
 * prerequisite; this routine provides strict structural and policy parsing.
 */
sb_sdm_measurement_status_t sb_sdm_measurements_verify(
    const uint8_t *record,
    size_t record_length,
    const sb_sdm_measurement_policy_t *policy,
    sb_sdm_measurement_evidence_t *evidence);

#endif
