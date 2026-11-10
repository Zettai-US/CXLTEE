#ifndef CXLTEE_SB_SDM_ROOT_VERIFY_H
#define CXLTEE_SB_SDM_ROOT_VERIFY_H

#include "sb_sdm_measurements.h"
#include "sb_sdm_spdm_transport.h"
#include "sb_spdm_requester.h"

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t configuration_measurement[12];
    uint32_t policy;
} sb_sdm_root_evidence_t;

typedef enum {
    SB_SDM_ROOT_OK = 0,
    SB_SDM_ROOT_ARGUMENT,
    SB_SDM_ROOT_TRANSPORT,
    SB_SDM_ROOT_UNVERIFIED,
    SB_SDM_ROOT_FORMAT,
    SB_SDM_ROOT_POLICY,
    SB_SDM_ROOT_PROVISIONING,
    SB_SDM_ROOT_CERTIFICATE,
    SB_SDM_ROOT_SIGNATURE
} sb_sdm_root_status_t;

typedef struct {
    const uint8_t *root_der;
    size_t root_der_length;
    sb_sdm_measurement_policy_t measurement_policy;
    uint32_t validation_days;
    uint32_t validation_seconds;
} sb_sdm_root_profile_t;

typedef struct {
    int certificate_chain_valid;
    int lifecycle_valid; /* authenticated L1 DICE operational flags checked */
    int measurement_signature_valid;
    int fresh_nonce_valid;
    const uint8_t *record;
    size_t record_length;
    const sb_sdm_measurement_policy_t *policy;
} sb_sdm_authenticated_measurements_t;

/*
 * The sole conversion point from authenticated SPDM results to the write-once
 * hardware root-gate payload.  All three authentication predicates are
 * mandatory and failure always clears the output.
 */
sb_sdm_root_status_t sb_sdm_root_bind_measurements(
    const sb_sdm_authenticated_measurements_t *authenticated,
    sb_sdm_root_evidence_t *evidence);

/*
 * Full composition point: acquire fresh SPDM evidence, validate the slot-0
 * chain to the provisioned root, verify the P-384 measurement signature, then
 * bind the policy-checked record into hardware-gate evidence.
 */
sb_sdm_root_status_t sb_sdm_root_verify_profile(
    sb_sdm_spdm_transport_t *transport,
    const sb_sdm_root_profile_t *profile,
    sb_spdm_requester_workspace_t *workspace,
    sb_sdm_root_evidence_t *evidence);

/*
 * Deployment hook.  The repository default returns unavailable so an image
 * without an explicitly provisioned SDM trust anchor remains fail closed.  A
 * board-specific authenticated Stage-1 image supplies a strong definition.
 */
int sb_sdm_root_load_profile(sb_sdm_root_profile_t *profile);

/*
 * Authenticate the SDM identity and bind its signed configuration measurement
 * and lifecycle/debug policy into evidence suitable for the write-once root
 * gate.  This wrapper uses sb_sdm_root_load_profile(); absent explicit board
 * provisioning, it returns PROVISIONING and never touches the root gate.
 */
sb_sdm_root_status_t sb_sdm_root_verify(
    sb_sdm_spdm_transport_t *transport,
    sb_sdm_root_evidence_t *evidence);

#endif
