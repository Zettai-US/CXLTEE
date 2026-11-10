#include "sb_sdm_measurements.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static unsigned tests_run;
static unsigned tests_failed;

static void expect_status(sb_sdm_measurement_status_t actual,
                          sb_sdm_measurement_status_t expected,
                          const char *label)
{
    ++tests_run;
    if (actual != expected) {
        ++tests_failed;
        fprintf(stderr, "FAIL: %s (status %d, expected %d)\n",
                label, (int)actual, (int)expected);
    } else {
        printf("PASS: %s\n", label);
    }
}

static size_t build_record(uint8_t *record)
{
    static const uint8_t device_state[] = {
        0x01, 0x01, 0x0b, 0x00, 0x82, 0x08, 0x00,
        0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    size_t offset = 0;

    memcpy(record + offset, device_state, sizeof device_state);
    offset += sizeof device_state;

    /* DMTF SHA-384 measurement for the loaded IO section (index 2). */
    record[offset++] = 0x02;
    record[offset++] = 0x01;
    record[offset++] = 0x33;
    record[offset++] = 0x00;
    record[offset++] = 0x01;
    record[offset++] = 0x30;
    record[offset++] = 0x00;
    for (uint8_t byte = 0; byte < 48; ++byte)
        record[offset++] = byte;

    return offset;
}

static sb_sdm_measurement_policy_t production_policy(void)
{
    sb_sdm_measurement_policy_t policy = {
        .device_state_expected = {0x00, 0x00, 0x00, 0x02,
                                  0x00, 0x00, 0x00, 0x00},
        .device_state_mask = {0xff, 0xff, 0xff, 0xff,
                              0x00, 0x00, 0x00, 0xff}
    };
    return policy;
}

int main(void)
{
    static const uint8_t expected_digest[48] = {
        0x1a, 0x72, 0xfd, 0x61, 0x37, 0x7b, 0x7f, 0x63,
        0xa3, 0x1e, 0x58, 0x96, 0xb6, 0xbe, 0xb8, 0x55,
        0x99, 0x1a, 0x77, 0xba, 0xa4, 0x59, 0x1d, 0xf6,
        0x77, 0x1e, 0xb5, 0x91, 0x82, 0xce, 0x6b, 0xea,
        0x3d, 0x3e, 0x0d, 0xfe, 0x0d, 0x32, 0xb4, 0x6c,
        0x4a, 0x5f, 0x2d, 0xca, 0x69, 0xd2, 0xa4, 0x5d
    };
    uint8_t record[128];
    uint8_t duplicate[256];
    size_t record_length = build_record(record);
    sb_sdm_measurement_policy_t policy = production_policy();
    sb_sdm_measurement_evidence_t evidence;

    memset(&evidence, 0xa5, sizeof evidence);
    expect_status(sb_sdm_measurements_verify(record, record_length,
                                             &policy, &evidence),
                  SB_SDM_MEASUREMENT_OK,
                  "valid Altera-style measurement record accepted");
    expect_status(memcmp(evidence.record_digest, expected_digest,
                         sizeof expected_digest) == 0
                      ? SB_SDM_MEASUREMENT_OK
                      : SB_SDM_MEASUREMENT_FORMAT,
                  SB_SDM_MEASUREMENT_OK,
                  "whole authenticated record is SHA-384 bound");
    expect_status(memcmp(evidence.device_state,
                         policy.device_state_expected, 4) == 0 &&
                      evidence.block_count == 2 &&
                      evidence.configuration_block_count == 1
                      ? SB_SDM_MEASUREMENT_OK
                      : SB_SDM_MEASUREMENT_FORMAT,
                  SB_SDM_MEASUREMENT_OK,
                  "device state is canonicalized and sections counted");

    expect_status(sb_sdm_measurements_verify(record, record_length - 1,
                                             &policy, &evidence),
                  SB_SDM_MEASUREMENT_FORMAT,
                  "truncated record rejected");

    memcpy(duplicate, record, record_length);
    memcpy(duplicate + record_length, record, record_length);
    expect_status(sb_sdm_measurements_verify(duplicate, record_length * 2,
                                             &policy, &evidence),
                  SB_SDM_MEASUREMENT_DUPLICATE,
                  "duplicate measurement indices rejected");

    expect_status(sb_sdm_measurements_verify(record, 15, &policy, &evidence),
                  SB_SDM_MEASUREMENT_MISSING,
                  "record without configuration section rejected");
    expect_status(sb_sdm_measurements_verify(record + 15,
                                             record_length - 15,
                                             &policy, &evidence),
                  SB_SDM_MEASUREMENT_MISSING,
                  "record without device state rejected");

    policy.device_state_expected[3] ^= 1u;
    expect_status(sb_sdm_measurements_verify(record, record_length,
                                             &policy, &evidence),
                  SB_SDM_MEASUREMENT_POLICY,
                  "device-state policy mismatch rejected");

    policy = production_policy();
    memset(policy.device_state_mask, 0, sizeof policy.device_state_mask);
    expect_status(sb_sdm_measurements_verify(record, record_length,
                                             &policy, &evidence),
                  SB_SDM_MEASUREMENT_POLICY,
                  "empty device-state policy mask rejected");

    policy = production_policy();
    record[1] = 0x00;
    expect_status(sb_sdm_measurements_verify(record, record_length,
                                             &policy, &evidence),
                  SB_SDM_MEASUREMENT_FORMAT,
                  "non-DMTF measurement specification rejected");
    record[1] = 0x01;
    record[4] = 0x02;
    expect_status(sb_sdm_measurements_verify(record, record_length,
                                             &policy, &evidence),
                  SB_SDM_MEASUREMENT_FORMAT,
                  "hashed device-state substitution rejected");

    if (tests_failed != 0) {
        fprintf(stderr, "%u/%u tests failed\n", tests_failed, tests_run);
        return 1;
    }
    printf("ALL sb_sdm_measurements TESTS PASSED (%u checks)\n", tests_run);
    return 0;
}
