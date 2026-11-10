#include "sb_sdm_root_verify.h"
#include "sb_trust_mmio.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static unsigned tests_run;
static unsigned tests_failed;

static void expect(int condition, const char *label)
{
    ++tests_run;
    if (!condition) {
        ++tests_failed;
        fprintf(stderr, "FAIL: %s\n", label);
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

    memcpy(record, device_state, sizeof device_state);
    offset += sizeof device_state;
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

static sb_sdm_measurement_policy_t test_policy(void)
{
    sb_sdm_measurement_policy_t policy = {
        .device_state_expected = {0x00, 0x00, 0x00, 0x02,
                                  0x00, 0x00, 0x00, 0x00},
        .device_state_mask = {0xff, 0xff, 0xff, 0xff,
                              0x00, 0x00, 0x00, 0xff}
    };
    return policy;
}

static int evidence_is_zero(const sb_sdm_root_evidence_t *evidence)
{
    const uint8_t *bytes = (const uint8_t *)evidence;
    for (size_t i = 0; i < sizeof *evidence; ++i) {
        if (bytes[i] != 0u)
            return 0;
    }
    return 1;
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
    uint8_t record[96];
    uint8_t reconstructed[48];
    const size_t record_length = build_record(record);
    sb_sdm_measurement_policy_t policy = test_policy();
    sb_sdm_root_evidence_t evidence;
    sb_sdm_authenticated_measurements_t authenticated = {
        .certificate_chain_valid = 1,
        .lifecycle_valid = 1,
        .measurement_signature_valid = 1,
        .fresh_nonce_valid = 1,
        .record = record,
        .record_length = record_length,
        .policy = &policy
    };

    memset(&evidence, 0xa5, sizeof evidence);
    expect(sb_sdm_root_bind_measurements(&authenticated, &evidence) ==
               SB_SDM_ROOT_OK,
           "fully authenticated measurements bind root evidence");
    for (size_t word = 0; word < 12; ++word) {
        reconstructed[word * 4] =
            (uint8_t)evidence.configuration_measurement[word];
        reconstructed[word * 4 + 1] =
            (uint8_t)(evidence.configuration_measurement[word] >> 8);
        reconstructed[word * 4 + 2] =
            (uint8_t)(evidence.configuration_measurement[word] >> 16);
        reconstructed[word * 4 + 3] =
            (uint8_t)(evidence.configuration_measurement[word] >> 24);
    }
    expect(memcmp(reconstructed, expected_digest, sizeof expected_digest) == 0,
           "root measurement words preserve record SHA-384");
    expect(evidence.policy == (SB_TRUST_ROOT_AUTHENTICATED |
                               SB_TRUST_ROOT_PRODUCTION |
                               SB_TRUST_ROOT_DEBUG_LOCKED),
           "matched production policy sets all root prerequisites");

    authenticated.lifecycle_valid = 0;
    memset(&evidence, 0xa5, sizeof evidence);
    expect(sb_sdm_root_bind_measurements(&authenticated, &evidence) ==
               SB_SDM_ROOT_UNVERIFIED && evidence_is_zero(&evidence),
           "missing authenticated lifecycle cannot grant production/debug flags");
    authenticated.lifecycle_valid = 1;

    authenticated.certificate_chain_valid = 0;
    memset(&evidence, 0xa5, sizeof evidence);
    expect(sb_sdm_root_bind_measurements(&authenticated, &evidence) ==
               SB_SDM_ROOT_UNVERIFIED && evidence_is_zero(&evidence),
           "untrusted certificate chain cannot create evidence");
    authenticated.certificate_chain_valid = 1;
    authenticated.measurement_signature_valid = 0;
    memset(&evidence, 0xa5, sizeof evidence);
    expect(sb_sdm_root_bind_measurements(&authenticated, &evidence) ==
               SB_SDM_ROOT_UNVERIFIED && evidence_is_zero(&evidence),
           "missing measurement signature cannot create evidence");
    authenticated.measurement_signature_valid = 1;
    authenticated.fresh_nonce_valid = 0;
    memset(&evidence, 0xa5, sizeof evidence);
    expect(sb_sdm_root_bind_measurements(&authenticated, &evidence) ==
               SB_SDM_ROOT_UNVERIFIED && evidence_is_zero(&evidence),
           "stale measurement response cannot create evidence");

    authenticated.fresh_nonce_valid = 1;
    policy.device_state_expected[3] ^= 1u;
    memset(&evidence, 0xa5, sizeof evidence);
    expect(sb_sdm_root_bind_measurements(&authenticated, &evidence) ==
               SB_SDM_ROOT_POLICY && evidence_is_zero(&evidence),
           "authenticated but disallowed device state fails closed");

    if (tests_failed != 0) {
        fprintf(stderr, "%u/%u tests failed\n", tests_failed, tests_run);
        return 1;
    }
    printf("ALL sb_sdm_root_evidence TESTS PASSED (%u checks)\n", tests_run);
    return 0;
}
