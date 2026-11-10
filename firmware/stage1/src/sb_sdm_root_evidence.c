#include "sb_sdm_root_verify.h"

#include "sb_trust_mmio.h"

#include <stddef.h>
#include <stdint.h>

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static uint32_t load_le32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] |
           ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) |
           ((uint32_t)bytes[3] << 24);
}

sb_sdm_root_status_t sb_sdm_root_bind_measurements(
    const sb_sdm_authenticated_measurements_t *authenticated,
    sb_sdm_root_evidence_t *evidence)
{
    sb_sdm_measurement_evidence_t parsed;
    sb_sdm_measurement_status_t status;

    if (authenticated == NULL || evidence == NULL)
        return SB_SDM_ROOT_ARGUMENT;

    secure_clear(evidence, sizeof *evidence);
    secure_clear(&parsed, sizeof parsed);
    if (!authenticated->certificate_chain_valid ||
        !authenticated->lifecycle_valid ||
        !authenticated->measurement_signature_valid ||
        !authenticated->fresh_nonce_valid)
        return SB_SDM_ROOT_UNVERIFIED;

    status = sb_sdm_measurements_verify(authenticated->record,
                                        authenticated->record_length,
                                        authenticated->policy, &parsed);
    if (status != SB_SDM_MEASUREMENT_OK) {
        secure_clear(&parsed, sizeof parsed);
        if (status == SB_SDM_MEASUREMENT_ARGUMENT)
            return SB_SDM_ROOT_ARGUMENT;
        if (status == SB_SDM_MEASUREMENT_POLICY)
            return SB_SDM_ROOT_POLICY;
        return SB_SDM_ROOT_FORMAT;
    }

    for (size_t word = 0; word < 12u; ++word) {
        evidence->configuration_measurement[word] =
            load_le32(parsed.record_digest + word * sizeof(uint32_t));
    }
    evidence->policy = SB_TRUST_ROOT_AUTHENTICATED |
                       SB_TRUST_ROOT_PRODUCTION |
                       SB_TRUST_ROOT_DEBUG_LOCKED;
    secure_clear(&parsed, sizeof parsed);
    return SB_SDM_ROOT_OK;
}
