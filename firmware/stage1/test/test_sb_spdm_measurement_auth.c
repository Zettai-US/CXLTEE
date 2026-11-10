#include "sb_spdm_measurement_auth.h"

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

static size_t build_request(uint8_t request[37])
{
    request[0] = 0x12;
    request[1] = 0xe0;
    request[2] = 0x01;
    request[3] = 0xff;
    for (uint8_t byte = 0; byte < 32; ++byte)
        request[4 + byte] = byte;
    request[36] = 0;
    return 37;
}

static size_t build_response(uint8_t *response)
{
    static const uint8_t signature[96] = {
        0x12,0xe7,0x08,0x0d,0x57,0x50,0x5f,0x9e,0xfe,0xb7,0xfe,0xa7,
        0xbe,0x4a,0x92,0x9e,0x52,0x4d,0x28,0xdc,0x01,0xf3,0x64,0x3a,
        0x87,0xd4,0x40,0x74,0xa8,0x54,0xb7,0xc7,0xd5,0xd0,0x17,0x30,
        0x52,0xd6,0xd7,0x7f,0xf2,0xf4,0x61,0x27,0x07,0x3a,0x3d,0xcd,
        0xb4,0xee,0x63,0xe8,0xdb,0x52,0xcb,0xe2,0x53,0xcb,0x0a,0x9b,
        0x8d,0xb4,0x9c,0x36,0xcb,0x21,0xde,0x9c,0x49,0x93,0x46,0x04,
        0x41,0x14,0x57,0x32,0x78,0x65,0x45,0xe9,0xec,0xb8,0x4a,0x74,
        0x7f,0x2f,0xb6,0x0e,0x24,0x45,0xb4,0x10,0x57,0x0f,0x54,0xcb
    };
    uint8_t record[80];
    size_t record_length = build_record(record);
    size_t offset = 0;

    response[offset++] = 0x12;
    response[offset++] = 0x60;
    response[offset++] = 0x00;
    response[offset++] = 0x00;
    response[offset++] = 0x02;
    response[offset++] = (uint8_t)record_length;
    response[offset++] = 0x00;
    response[offset++] = 0x00;
    memcpy(response + offset, record, record_length);
    offset += record_length;
    for (uint8_t byte = 32; byte < 64; ++byte)
        response[offset++] = byte;
    response[offset++] = 0;
    response[offset++] = 0;
    memcpy(response + offset, signature, sizeof signature);
    return offset + sizeof signature;
}

int main(void)
{
    static const uint8_t vca[] = {
        0x12,0x84,0x00,0x00, 0x12,0x04,0x00,0x00,
        0x12,0xe1,0x00,0x00, 0x12,0x61,0x00,0x00
    };
    static const uint8_t expected_l1l2[48] = {
        0x6d,0x9d,0x23,0x95,0xa9,0xc6,0xa3,0x69,0x25,0x44,0x17,0xfa,
        0xc0,0x5b,0x61,0xe2,0x9f,0xbf,0xb5,0x30,0x15,0x5a,0xa3,0x98,
        0x87,0x3f,0x06,0x57,0xf9,0xbb,0xd3,0x8c,0xa4,0x2f,0x5f,0x62,
        0xa8,0x2f,0x10,0x5e,0xf9,0x01,0x98,0x0b,0x08,0x1b,0x85,0xed
    };
    static const uint8_t expected_digest[48] = {
        0x17,0xeb,0x6b,0x58,0x80,0x4f,0xd1,0xe5,0x50,0xec,0xab,0x10,
        0x7a,0xff,0x97,0x22,0x43,0x7c,0x6b,0xd9,0x3b,0x4f,0x61,0x4b,
        0x01,0x10,0x4b,0x09,0xe7,0x06,0x74,0x7e,0xea,0x40,0xba,0xe1,
        0xf7,0xa0,0x12,0x60,0x7a,0xec,0xdf,0xd7,0x50,0x4e,0x27,0x0b
    };
    static const uint8_t public_key[97] = {
        0x04,0xaa,0x87,0xca,0x22,0xbe,0x8b,0x05,0x37,0x8e,0xb1,0xc7,
        0x1e,0xf3,0x20,0xad,0x74,0x6e,0x1d,0x3b,0x62,0x8b,0xa7,0x9b,
        0x98,0x59,0xf7,0x41,0xe0,0x82,0x54,0x2a,0x38,0x55,0x02,0xf2,
        0x5d,0xbf,0x55,0x29,0x6c,0x3a,0x54,0x5e,0x38,0x72,0x76,0x0a,
        0xb7,0x36,0x17,0xde,0x4a,0x96,0x26,0x2c,0x6f,0x5d,0x9e,0x98,
        0xbf,0x92,0x92,0xdc,0x29,0xf8,0xf4,0x1d,0xbd,0x28,0x9a,0x14,
        0x7c,0xe9,0xda,0x31,0x13,0xb5,0xf0,0xb8,0xc0,0x0a,0x60,0xb1,
        0xce,0x1d,0x7e,0x81,0x9d,0x7a,0x43,0x1d,0x7c,0x90,0xea,0x0e,
        0x5f
    };
    uint8_t request[37];
    uint8_t response[224];
    uint8_t l1l2[48];
    uint8_t digest[48];
    size_t request_length = build_request(request);
    size_t response_length = build_response(response);
    sb_spdm_measurement_view_t view;

    expect(sb_spdm_measurement_signing_digest(
               vca, sizeof vca, request, request_length,
               response, response_length - 96, l1l2, digest) ==
               SB_SPDM_MEAS_AUTH_OK,
           "SPDM 1.2 measurement signing digest constructed");
    expect(memcmp(l1l2, expected_l1l2, 48) == 0,
           "L1L2 digest matches independent vector");
    expect(memcmp(digest, expected_digest, 48) == 0,
           "SPDM 1.2 context digest matches independent vector");

    expect(sb_spdm_measurement_authenticate(
               vca, sizeof vca, request, request_length,
               response, response_length, public_key, &view) ==
               SB_SPDM_MEAS_AUTH_OK,
           "valid raw P-384 measurement signature accepted");
    expect(view.record_length == 70 && view.number_of_blocks == 2 &&
               view.record == response + 8,
           "authenticated response exposes bounded measurement view");

    response[response_length] = 0;
    expect(sb_spdm_measurement_authenticate(
               vca, sizeof vca, request, request_length,
               response, response_length + 1, public_key, &view) ==
               SB_SPDM_MEAS_AUTH_OK,
           "one SDM word-rounding pad byte accepted");
    response[response_length] = 0xa5;
    expect(sb_spdm_measurement_authenticate(
               vca, sizeof vca, request, request_length,
               response, response_length + 1, public_key, &view) ==
               SB_SPDM_MEAS_AUTH_FORMAT,
           "nonzero SDM padding rejected");
    response[response_length] = 0;

    request[4] ^= 1u;
    expect(sb_spdm_measurement_authenticate(
               vca, sizeof vca, request, request_length,
               response, response_length, public_key, &view) ==
               SB_SPDM_MEAS_AUTH_SIGNATURE,
           "request nonce tamper breaks signature");
    request[4] ^= 1u;
    response[8] ^= 1u;
    expect(sb_spdm_measurement_authenticate(
               vca, sizeof vca, request, request_length,
               response, response_length, public_key, &view) ==
               SB_SPDM_MEAS_AUTH_SIGNATURE,
           "measurement record tamper breaks signature");
    response[8] ^= 1u;
    response[response_length - 1] ^= 1u;
    expect(sb_spdm_measurement_authenticate(
               vca, sizeof vca, request, request_length,
               response, response_length, public_key, &view) ==
               SB_SPDM_MEAS_AUTH_SIGNATURE,
           "signature tamper rejected");
    response[response_length - 1] ^= 1u;

    response[1] = 0x7f;
    expect(sb_spdm_measurement_authenticate(
               vca, sizeof vca, request, request_length,
               response, response_length, public_key, &view) ==
               SB_SPDM_MEAS_AUTH_FORMAT,
           "SPDM ERROR is not accepted as measurements");
    response[1] = 0x60;
    response[7] = 1;
    expect(sb_spdm_measurement_authenticate(
               vca, sizeof vca, request, request_length,
               response, response_length, public_key, &view) ==
               SB_SPDM_MEAS_AUTH_FORMAT,
           "oversized uint24 record length rejected");

    if (tests_failed != 0) {
        fprintf(stderr, "%u/%u tests failed\n", tests_failed, tests_run);
        return 1;
    }
    printf("ALL sb_spdm_measurement_auth TESTS PASSED (%u checks)\n",
           tests_run);
    return 0;
}
