#include "sb_spdm_measurement_auth.h"

#include "sb_stage1.h"
#include "bearssl.h"

#include <stddef.h>
#include <stdint.h>

#define SPDM_VERSION_12 0x12u
#define SPDM_GET_MEASUREMENTS 0xe0u
#define SPDM_MEASUREMENTS 0x60u
#define SPDM_SIGNED_MEASUREMENTS 0x01u
#define SPDM_ALL_MEASUREMENTS 0xffu
#define SPDM_REQUEST_SIZE_12 37u
#define SPDM_RESPONSE_FIXED_SIZE 8u
#define SPDM_NONCE_SIZE 32u
#define SPDM_SIGNING_CONTEXT_SIZE 100u

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static void copy_bytes(uint8_t *destination, const uint8_t *source,
                       size_t length)
{
    for (size_t i = 0; i < length; ++i)
        destination[i] = source[i];
}

static uint16_t load_le16(const uint8_t *bytes)
{
    return (uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8);
}

static size_t load_le24(const uint8_t *bytes)
{
    return (size_t)bytes[0] | ((size_t)bytes[1] << 8) |
           ((size_t)bytes[2] << 16);
}

static int record_block_count(const uint8_t *record, size_t length,
                              uint8_t *count)
{
    size_t offset = 0;
    unsigned blocks = 0;

    while (offset < length) {
        size_t measurement_size;
        if (length - offset < 4u)
            return 0;
        measurement_size = load_le16(record + offset + 2u);
        if (measurement_size > length - offset - 4u)
            return 0;
        offset += 4u + measurement_size;
        if (++blocks > 254u)
            return 0;
    }
    *count = (uint8_t)blocks;
    return blocks != 0u;
}

sb_spdm_measurement_auth_status_t sb_spdm_measurement_signing_digest(
    const uint8_t *vca,
    size_t vca_length,
    const uint8_t *request,
    size_t request_length,
    const uint8_t *response_without_signature,
    size_t response_without_signature_length,
    uint8_t l1l2_digest[SB_SPDM_SHA384_SIZE],
    uint8_t signing_digest[SB_SPDM_SHA384_SIZE])
{
    static const uint8_t prefix[] = "dmtf-spdm-v1.2.*";
    static const uint8_t purpose[] = "responder-measurements signing";
    uint8_t signing_context[SPDM_SIGNING_CONTEXT_SIZE];
    sb_sha384_ctx_t sha;

    if (vca == NULL || vca_length == 0u || request == NULL ||
        request_length == 0u || response_without_signature == NULL ||
        response_without_signature_length == 0u || l1l2_digest == NULL ||
        signing_digest == NULL)
        return SB_SPDM_MEAS_AUTH_ARGUMENT;

    if (request[0] != SPDM_VERSION_12 ||
        response_without_signature[0] != SPDM_VERSION_12)
        return SB_SPDM_MEAS_AUTH_FORMAT;

    secure_clear(signing_context, sizeof signing_context);
    for (size_t copy = 0; copy < 4u; ++copy) {
        copy_bytes(signing_context + copy * (sizeof prefix - 1u), prefix,
                   sizeof prefix - 1u);
    }
    copy_bytes(signing_context + sizeof signing_context -
                   (sizeof purpose - 1u),
               purpose, sizeof purpose - 1u);

    sb_sha384_init(&sha);
    sb_sha384_update(&sha, vca, vca_length);
    sb_sha384_update(&sha, request, request_length);
    sb_sha384_update(&sha, response_without_signature,
                     response_without_signature_length);
    sb_sha384_final(&sha, l1l2_digest);

    sb_sha384_init(&sha);
    sb_sha384_update(&sha, signing_context, sizeof signing_context);
    sb_sha384_update(&sha, l1l2_digest, SB_SPDM_SHA384_SIZE);
    sb_sha384_final(&sha, signing_digest);
    secure_clear(&sha, sizeof sha);
    secure_clear(signing_context, sizeof signing_context);
    return SB_SPDM_MEAS_AUTH_OK;
}

sb_spdm_measurement_auth_status_t sb_spdm_measurement_authenticate(
    const uint8_t *vca,
    size_t vca_length,
    const uint8_t *request,
    size_t request_length,
    const uint8_t *response,
    size_t response_length,
    const uint8_t public_key[SB_SPDM_P384_PUBLIC_KEY_SIZE],
    sb_spdm_measurement_view_t *view)
{
    uint8_t l1l2_digest[SB_SPDM_SHA384_SIZE];
    uint8_t signing_digest[SB_SPDM_SHA384_SIZE];
    uint8_t parsed_blocks;
    size_t record_length;
    size_t cursor;
    uint16_t opaque_length;
    size_t unsigned_length;
    size_t signed_message_length;
    br_ec_public_key key;
    uint32_t signature_valid;

    if (vca == NULL || vca_length == 0u || request == NULL ||
        response == NULL || public_key == NULL || view == NULL)
        return SB_SPDM_MEAS_AUTH_ARGUMENT;
    secure_clear(view, sizeof *view);

    if (request_length != SPDM_REQUEST_SIZE_12 ||
        request[0] != SPDM_VERSION_12 ||
        request[1] != SPDM_GET_MEASUREMENTS ||
        request[2] != SPDM_SIGNED_MEASUREMENTS ||
        request[3] != SPDM_ALL_MEASUREMENTS ||
        (request[36] & 0xf0u) != 0u ||
        response_length < SPDM_RESPONSE_FIXED_SIZE + SPDM_NONCE_SIZE +
                              2u + SB_SPDM_P384_SIGNATURE_SIZE)
        return SB_SPDM_MEAS_AUTH_FORMAT;

    if (response[0] != SPDM_VERSION_12 ||
        response[1] != SPDM_MEASUREMENTS || response[2] != 0u ||
        (response[3] & 0xc0u) != 0u ||
        (response[3] & 0x30u) == 0x30u ||
        (response[3] & 0x0fu) != request[36] ||
        response[4] == 0u || response[4] == 0xffu)
        return SB_SPDM_MEAS_AUTH_FORMAT;

    record_length = load_le24(response + 5u);
    cursor = SPDM_RESPONSE_FIXED_SIZE;
    if (record_length > response_length - cursor)
        return SB_SPDM_MEAS_AUTH_FORMAT;
    if (!record_block_count(response + cursor, record_length,
                            &parsed_blocks) || parsed_blocks != response[4])
        return SB_SPDM_MEAS_AUTH_FORMAT;
    cursor += record_length;
    if (response_length - cursor < SPDM_NONCE_SIZE + 2u +
                                   SB_SPDM_P384_SIGNATURE_SIZE)
        return SB_SPDM_MEAS_AUTH_FORMAT;
    cursor += SPDM_NONCE_SIZE;
    opaque_length = load_le16(response + cursor);
    cursor += 2u;
    /* This profile negotiates OpaqueDataFmt NONE. */
    if (opaque_length != 0u)
        return SB_SPDM_MEAS_AUTH_FORMAT;
    unsigned_length = cursor;
    if (response_length - unsigned_length < SB_SPDM_P384_SIGNATURE_SIZE ||
        response_length - unsigned_length >
            SB_SPDM_P384_SIGNATURE_SIZE + 3u)
        return SB_SPDM_MEAS_AUTH_FORMAT;
    signed_message_length = unsigned_length + SB_SPDM_P384_SIGNATURE_SIZE;
    for (size_t byte = signed_message_length; byte < response_length; ++byte) {
        if (response[byte] != 0u)
            return SB_SPDM_MEAS_AUTH_FORMAT;
    }

    if (sb_spdm_measurement_signing_digest(
            vca, vca_length, request, request_length, response,
            unsigned_length, l1l2_digest, signing_digest) !=
        SB_SPDM_MEAS_AUTH_OK)
        return SB_SPDM_MEAS_AUTH_FORMAT;

    if (public_key[0] != 0x04u) {
        secure_clear(l1l2_digest, sizeof l1l2_digest);
        secure_clear(signing_digest, sizeof signing_digest);
        return SB_SPDM_MEAS_AUTH_FORMAT;
    }
    key.curve = BR_EC_secp384r1;
    key.q = (unsigned char *)(uintptr_t)public_key;
    key.qlen = SB_SPDM_P384_PUBLIC_KEY_SIZE;
    signature_valid = br_ecdsa_i31_vrfy_raw(
        &br_ec_prime_i31, signing_digest, sizeof signing_digest, &key,
        response + unsigned_length, SB_SPDM_P384_SIGNATURE_SIZE);
    secure_clear(l1l2_digest, sizeof l1l2_digest);
    secure_clear(signing_digest, sizeof signing_digest);
    if (signature_valid == 0u)
        return SB_SPDM_MEAS_AUTH_SIGNATURE;

    view->record = response + SPDM_RESPONSE_FIXED_SIZE;
    view->record_length = record_length;
    view->responder_nonce = response + SPDM_RESPONSE_FIXED_SIZE + record_length;
    view->number_of_blocks = parsed_blocks;
    view->slot_id = response[3] & 0x0fu;
    return SB_SPDM_MEAS_AUTH_OK;
}
