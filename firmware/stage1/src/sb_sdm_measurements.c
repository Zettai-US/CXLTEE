#include "sb_sdm_measurements.h"

#include "sb_stage1.h"

#include <stddef.h>
#include <stdint.h>

#define DMTF_MEASUREMENT_SPECIFICATION 0x01u
#define DMTF_RAW_DEVICE_STATE_TYPE 0x82u
#define DMTF_SHA384_MEASUREMENT_TYPE 0x01u
#define DMTF_HEADER_SIZE 3u
#define SHA384_SIZE 48u

static uint16_t load_le16(const uint8_t *bytes)
{
    return (uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8);
}

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static int is_configuration_index(uint8_t index)
{
    return (index >= 2u && index <= 5u) ||
           (index >= 0x40u && index <= 0x5fu);
}

static int index_seen(const uint8_t seen[32], uint8_t index)
{
    return (seen[index >> 3] & (uint8_t)(1u << (index & 7u))) != 0u;
}

static void mark_index(uint8_t seen[32], uint8_t index)
{
    seen[index >> 3] |= (uint8_t)(1u << (index & 7u));
}

static sb_sdm_measurement_status_t fail(
    sb_sdm_measurement_evidence_t *evidence,
    sb_sdm_measurement_status_t status)
{
    secure_clear(evidence, sizeof *evidence);
    return status;
}

sb_sdm_measurement_status_t sb_sdm_measurements_verify(
    const uint8_t *record,
    size_t record_length,
    const sb_sdm_measurement_policy_t *policy,
    sb_sdm_measurement_evidence_t *evidence)
{
    uint8_t seen[32] = {0};
    sb_sha384_ctx_t sha;
    size_t offset = 0;
    int have_device_state = 0;
    int policy_checks_state = 0;

    if (record == NULL || record_length == 0u || policy == NULL ||
        evidence == NULL)
        return SB_SDM_MEASUREMENT_ARGUMENT;

    secure_clear(evidence, sizeof *evidence);
    for (size_t byte = 0; byte < SB_SDM_DEVICE_STATE_SIZE; ++byte)
        policy_checks_state |= policy->device_state_mask[byte] != 0u;
    if (!policy_checks_state)
        return SB_SDM_MEASUREMENT_POLICY;

    while (offset < record_length) {
        uint8_t index;
        uint8_t specification;
        uint16_t measurement_size;
        uint8_t dmtf_type;
        uint16_t value_size;
        const uint8_t *value;

        if (record_length - offset < 4u)
            return fail(evidence, SB_SDM_MEASUREMENT_FORMAT);

        index = record[offset];
        specification = record[offset + 1u];
        measurement_size = load_le16(record + offset + 2u);
        if (index_seen(seen, index))
            return fail(evidence, SB_SDM_MEASUREMENT_DUPLICATE);
        mark_index(seen, index);

        if (specification != DMTF_MEASUREMENT_SPECIFICATION ||
            measurement_size < DMTF_HEADER_SIZE ||
            measurement_size > record_length - offset - 4u)
            return fail(evidence, SB_SDM_MEASUREMENT_FORMAT);

        dmtf_type = record[offset + 4u];
        value_size = load_le16(record + offset + 5u);
        if ((size_t)value_size + DMTF_HEADER_SIZE != measurement_size)
            return fail(evidence, SB_SDM_MEASUREMENT_FORMAT);
        value = record + offset + 7u;

        if (index == 1u) {
            if (dmtf_type != DMTF_RAW_DEVICE_STATE_TYPE ||
                value_size != SB_SDM_DEVICE_STATE_SIZE)
                return fail(evidence, SB_SDM_MEASUREMENT_FORMAT);

            /* Altera canonicalizes only the little-endian 32-bit flag word. */
            evidence->device_state[0] = value[3];
            evidence->device_state[1] = value[2];
            evidence->device_state[2] = value[1];
            evidence->device_state[3] = value[0];
            for (size_t byte = 4u; byte < SB_SDM_DEVICE_STATE_SIZE; ++byte)
                evidence->device_state[byte] = value[byte];
            have_device_state = 1;
        } else if (is_configuration_index(index)) {
            if (dmtf_type != DMTF_SHA384_MEASUREMENT_TYPE ||
                value_size != SHA384_SIZE)
                return fail(evidence, SB_SDM_MEASUREMENT_FORMAT);
            evidence->configuration_block_count++;
        }

        evidence->block_count++;
        offset += 4u + measurement_size;
    }

    if (!have_device_state || evidence->configuration_block_count == 0u)
        return fail(evidence, SB_SDM_MEASUREMENT_MISSING);

    for (size_t byte = 0; byte < SB_SDM_DEVICE_STATE_SIZE; ++byte) {
        uint8_t difference = evidence->device_state[byte] ^
                             policy->device_state_expected[byte];
        if ((difference & policy->device_state_mask[byte]) != 0u)
            return fail(evidence, SB_SDM_MEASUREMENT_POLICY);
    }

    sb_sha384_init(&sha);
    sb_sha384_update(&sha, record, record_length);
    sb_sha384_final(&sha, evidence->record_digest);
    secure_clear(&sha, sizeof sha);
    secure_clear(seen, sizeof seen);
    return SB_SDM_MEASUREMENT_OK;
}
