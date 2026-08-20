#include "sb_spdm_requester.h"

#include "sb_stage1.h"

#include <stddef.h>
#include <stdint.h>

#define SPDM_VERSION_10             0x10u
#define SPDM_VERSION_12             0x12u
#define SPDM_GET_VERSION            0x84u
#define SPDM_VERSION                0x04u
#define SPDM_GET_CAPABILITIES       0xe1u
#define SPDM_CAPABILITIES           0x61u
#define SPDM_NEGOTIATE_ALGORITHMS   0xe3u
#define SPDM_ALGORITHMS             0x63u
#define SPDM_GET_DIGESTS            0x81u
#define SPDM_DIGESTS                0x01u
#define SPDM_GET_CERTIFICATE        0x82u
#define SPDM_CERTIFICATE            0x02u
#define SPDM_GET_MEASUREMENTS       0xe0u
#define SPDM_MEASUREMENTS           0x60u

#define SPDM_CAP_CERT               UINT32_C(0x00000002)
#define SPDM_CAP_MEAS_SIG           UINT32_C(0x00000010)
#define SPDM_MEAS_SPEC_DMTF         0x01u
#define SPDM_BASE_ASYM_ECDSA_P384   UINT32_C(0x00000080)
#define SPDM_BASE_HASH_SHA384       UINT32_C(0x00000002)
#define SPDM_MEAS_HASH_SHA384       UINT32_C(0x00000004)
#define SPDM_MEAS_ATTR_SIGNED       0x01u
#define SPDM_MEAS_ALL               0xffu
#define SPDM_MIN_TRANSFER_SIZE      42u

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static uint16_t load_le16(const uint8_t *bytes)
{
    return (uint16_t)((uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8));
}

static uint32_t load_le24(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16);
}

static uint32_t load_le32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

static void store_le16(uint8_t *bytes, uint16_t value)
{
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8);
}

static void store_le32(uint8_t *bytes, uint32_t value)
{
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8);
    bytes[2] = (uint8_t)(value >> 16);
    bytes[3] = (uint8_t)(value >> 24);
}

static int all_zero(const uint8_t *bytes, size_t length)
{
    uint8_t value = 0;
    for (size_t i = 0; i < length; ++i)
        value |= bytes[i];
    return value == 0u;
}

static int equal_bytes(const uint8_t *left, const uint8_t *right,
                       size_t length)
{
    uint8_t difference = 0;
    for (size_t i = 0; i < length; ++i)
        difference |= (uint8_t)(left[i] ^ right[i]);
    return difference == 0u;
}

static unsigned popcount8(uint8_t value)
{
    unsigned count = 0;
    while (value != 0u) {
        count += value & 1u;
        value >>= 1;
    }
    return count;
}

/* Accept only the SDM command's unavoidable final 0..3 zero pad bytes. */
static int exact_with_word_padding(const uint8_t *message,
                                   size_t received_length,
                                   size_t protocol_length)
{
    if (received_length < protocol_length ||
        received_length - protocol_length > 3u)
        return 0;
    return all_zero(message + protocol_length,
                    received_length - protocol_length);
}

static int append_vca(sb_spdm_requester_workspace_t *workspace,
                      const uint8_t *bytes, size_t length)
{
    if (length > sizeof workspace->vca - workspace->vca_length)
        return 0;
    for (size_t i = 0; i < length; ++i)
        workspace->vca[workspace->vca_length + i] = bytes[i];
    workspace->vca_length += length;
    return 1;
}

static sb_spdm_requester_status_t fail(
    sb_spdm_requester_workspace_t *workspace,
    sb_spdm_requester_status_t status)
{
    if (workspace != NULL)
        secure_clear(workspace, sizeof *workspace);
    return status;
}

static int exchange(const sb_spdm_requester_platform_t *platform,
                    const uint8_t *request, size_t request_length,
                    sb_spdm_requester_workspace_t *workspace,
                    size_t *response_length)
{
    *response_length = sizeof workspace->response;
    secure_clear(workspace->response, sizeof workspace->response);
    return platform->send_recv(platform->ctx, request, request_length,
                               workspace->response, response_length) == 0;
}

sb_spdm_requester_status_t sb_spdm_requester_acquire(
    const sb_spdm_requester_platform_t *platform,
    sb_spdm_requester_workspace_t *workspace)
{
    uint8_t request[40];
    uint8_t slot_digest[SB_SPDM_REQUESTER_DIGEST_SIZE];
    uint8_t computed_digest[SB_SPDM_REQUESTER_DIGEST_SIZE];
    size_t response_length;
    size_t protocol_length;
    size_t certificate_total = 0u;
    sb_sha384_ctx_t sha;

    if (platform == NULL || platform->send_recv == NULL ||
        platform->random == NULL || workspace == NULL)
        return SB_SPDM_REQUESTER_ARGUMENT;
    secure_clear(workspace, sizeof *workspace);
    secure_clear(request, sizeof request);
    secure_clear(slot_digest, sizeof slot_digest);
    secure_clear(computed_digest, sizeof computed_digest);

    /* GET_VERSION is always sent with the 1.0 header version. */
    request[0] = SPDM_VERSION_10;
    request[1] = SPDM_GET_VERSION;
    if (!exchange(platform, request, 4u, workspace, &response_length))
        return fail(workspace, SB_SPDM_REQUESTER_TRANSPORT);
    if (response_length < 8u || workspace->response[0] != SPDM_VERSION_10 ||
        workspace->response[1] != SPDM_VERSION ||
        workspace->response[2] != 0u || workspace->response[3] != 0u ||
        workspace->response[4] != 0u || workspace->response[5] == 0u) {
        return fail(workspace, SB_SPDM_REQUESTER_VERSION);
    }
    protocol_length = 6u + (size_t)workspace->response[5] * 2u;
    if (!exact_with_word_padding(workspace->response, response_length,
                                 protocol_length))
        return fail(workspace, SB_SPDM_REQUESTER_VERSION);
    {
        int found_12 = 0;
        for (size_t offset = 6u; offset < protocol_length; offset += 2u) {
            if (load_le16(workspace->response + offset) == UINT16_C(0x1200))
                found_12 = 1;
        }
        if (!found_12)
            return fail(workspace, SB_SPDM_REQUESTER_VERSION);
    }
    if (!append_vca(workspace, request, 4u) ||
        !append_vca(workspace, workspace->response, protocol_length))
        return fail(workspace, SB_SPDM_REQUESTER_CAPACITY);

    secure_clear(request, sizeof request);
    request[0] = SPDM_VERSION_12;
    request[1] = SPDM_GET_CAPABILITIES;
    /* Match Altera's verifier profile: the requester advertises no responder
     * role.  Responder CERT_CAP and MEAS_CAP_SIG are checked below. */
    store_le32(request + 12, SB_SPDM_REQUESTER_RESPONSE_MAX);
    store_le32(request + 16, SB_SPDM_REQUESTER_RESPONSE_MAX);
    if (!exchange(platform, request, 20u, workspace, &response_length))
        return fail(workspace, SB_SPDM_REQUESTER_TRANSPORT);
    if (!exact_with_word_padding(workspace->response, response_length, 20u) ||
        workspace->response[0] != SPDM_VERSION_12 ||
        workspace->response[1] != SPDM_CAPABILITIES ||
        workspace->response[2] != 0u || workspace->response[3] != 0u ||
        workspace->response[4] != 0u ||
        !all_zero(workspace->response + 6, 2u) ||
        (load_le32(workspace->response + 8) &
         (SPDM_CAP_CERT | SPDM_CAP_MEAS_SIG)) !=
            (SPDM_CAP_CERT | SPDM_CAP_MEAS_SIG) ||
        load_le32(workspace->response + 12) < SPDM_MIN_TRANSFER_SIZE ||
        load_le32(workspace->response + 16) <
            load_le32(workspace->response + 12)) {
        return fail(workspace, SB_SPDM_REQUESTER_CAPABILITIES);
    }
    if (!append_vca(workspace, request, 20u) ||
        !append_vca(workspace, workspace->response, 20u))
        return fail(workspace, SB_SPDM_REQUESTER_CAPACITY);

    secure_clear(request, sizeof request);
    request[0] = SPDM_VERSION_12;
    request[1] = SPDM_NEGOTIATE_ALGORITHMS;
    store_le16(request + 4, 32u);
    request[6] = SPDM_MEAS_SPEC_DMTF;
    store_le32(request + 8, SPDM_BASE_ASYM_ECDSA_P384);
    store_le32(request + 12, SPDM_BASE_HASH_SHA384);
    if (!exchange(platform, request, 32u, workspace, &response_length))
        return fail(workspace, SB_SPDM_REQUESTER_TRANSPORT);
    if (response_length < 36u || workspace->response[0] != SPDM_VERSION_12 ||
        workspace->response[1] != SPDM_ALGORITHMS ||
        workspace->response[2] != 0u || workspace->response[3] != 0u)
        return fail(workspace, SB_SPDM_REQUESTER_ALGORITHMS);
    protocol_length = load_le16(workspace->response + 4);
    if (protocol_length != 36u ||
        !exact_with_word_padding(workspace->response, response_length,
                                 protocol_length) ||
        workspace->response[6] != SPDM_MEAS_SPEC_DMTF ||
        workspace->response[7] != 0u ||
        load_le32(workspace->response + 8) != SPDM_MEAS_HASH_SHA384 ||
        load_le32(workspace->response + 12) != SPDM_BASE_ASYM_ECDSA_P384 ||
        load_le32(workspace->response + 16) != SPDM_BASE_HASH_SHA384 ||
        !all_zero(workspace->response + 20, 16u)) {
        return fail(workspace, SB_SPDM_REQUESTER_ALGORITHMS);
    }
    if (!append_vca(workspace, request, 32u) ||
        !append_vca(workspace, workspace->response, protocol_length))
        return fail(workspace, SB_SPDM_REQUESTER_CAPACITY);

    secure_clear(request, sizeof request);
    request[0] = SPDM_VERSION_12;
    request[1] = SPDM_GET_DIGESTS;
    if (!exchange(platform, request, 4u, workspace, &response_length))
        return fail(workspace, SB_SPDM_REQUESTER_TRANSPORT);
    if (response_length < 4u || workspace->response[0] != SPDM_VERSION_12 ||
        workspace->response[1] != SPDM_DIGESTS ||
        workspace->response[2] != 0u ||
        (workspace->response[3] & 1u) == 0u)
        return fail(workspace, SB_SPDM_REQUESTER_DIGESTS);
    protocol_length = 4u + (size_t)popcount8(workspace->response[3]) *
                             SB_SPDM_REQUESTER_DIGEST_SIZE;
    if (!exact_with_word_padding(workspace->response, response_length,
                                 protocol_length))
        return fail(workspace, SB_SPDM_REQUESTER_DIGESTS);
    for (size_t i = 0; i < sizeof slot_digest; ++i)
        slot_digest[i] = workspace->response[4u + i];

    do {
        size_t portion_length;
        size_t remainder_length;
        size_t next_offset;
        size_t request_portion = SB_SPDM_REQUESTER_CERT_CHUNK;

        if (workspace->certificate_chain_length > UINT16_MAX)
            return fail(workspace, SB_SPDM_REQUESTER_CERTIFICATE);
        if (certificate_total != 0u &&
            request_portion > certificate_total -
                              workspace->certificate_chain_length) {
            request_portion = certificate_total -
                              workspace->certificate_chain_length;
        }
        if (request_portion == 0u || request_portion > UINT16_MAX)
            return fail(workspace, SB_SPDM_REQUESTER_CERTIFICATE);

        secure_clear(request, sizeof request);
        request[0] = SPDM_VERSION_12;
        request[1] = SPDM_GET_CERTIFICATE;
        store_le16(request + 4,
                   (uint16_t)workspace->certificate_chain_length);
        store_le16(request + 6, (uint16_t)request_portion);
        if (!exchange(platform, request, 8u, workspace, &response_length))
            return fail(workspace, SB_SPDM_REQUESTER_TRANSPORT);
        if (response_length < 8u ||
            workspace->response[0] != SPDM_VERSION_12 ||
            workspace->response[1] != SPDM_CERTIFICATE ||
            workspace->response[2] != 0u || workspace->response[3] != 0u)
            return fail(workspace, SB_SPDM_REQUESTER_CERTIFICATE);
        portion_length = load_le16(workspace->response + 4);
        remainder_length = load_le16(workspace->response + 6);
        protocol_length = 8u + portion_length;
        if (portion_length == 0u || portion_length > request_portion ||
            !exact_with_word_padding(workspace->response, response_length,
                                     protocol_length) ||
            portion_length > sizeof workspace->certificate_chain -
                             workspace->certificate_chain_length)
            return fail(workspace, SB_SPDM_REQUESTER_CERTIFICATE);
        next_offset = workspace->certificate_chain_length + portion_length;
        if (next_offset > SIZE_MAX - remainder_length)
            return fail(workspace, SB_SPDM_REQUESTER_CERTIFICATE);
        if (certificate_total == 0u) {
            certificate_total = next_offset + remainder_length;
            if (certificate_total > sizeof workspace->certificate_chain)
                return fail(workspace, SB_SPDM_REQUESTER_CAPACITY);
        } else if (next_offset + remainder_length != certificate_total) {
            return fail(workspace, SB_SPDM_REQUESTER_CERTIFICATE);
        }
        for (size_t i = 0; i < portion_length; ++i)
            workspace->certificate_chain[workspace->certificate_chain_length + i] =
                workspace->response[8u + i];
        workspace->certificate_chain_length = next_offset;
    } while (workspace->certificate_chain_length != certificate_total);

    sb_sha384_init(&sha);
    sb_sha384_update(&sha, workspace->certificate_chain,
                     workspace->certificate_chain_length);
    sb_sha384_final(&sha, computed_digest);
    if (!equal_bytes(slot_digest, computed_digest, sizeof slot_digest))
        return fail(workspace, SB_SPDM_REQUESTER_DIGESTS);

    secure_clear(workspace->measurement_request,
                 sizeof workspace->measurement_request);
    workspace->measurement_request[0] = SPDM_VERSION_12;
    workspace->measurement_request[1] = SPDM_GET_MEASUREMENTS;
    workspace->measurement_request[2] = SPDM_MEAS_ATTR_SIGNED;
    workspace->measurement_request[3] = SPDM_MEAS_ALL;
    if (platform->random(platform->ctx, workspace->measurement_request + 4u,
                         SB_SPDM_REQUESTER_NONCE_SIZE) != 0)
        return fail(workspace, SB_SPDM_REQUESTER_ENTROPY);
    workspace->measurement_request[36] = 0u;
    workspace->measurement_request_length =
        SB_SPDM_REQUESTER_MEAS_REQUEST_SIZE;
    response_length = sizeof workspace->measurement_response;
    secure_clear(workspace->measurement_response,
                 sizeof workspace->measurement_response);
    if (platform->send_recv(platform->ctx, workspace->measurement_request,
                            workspace->measurement_request_length,
                            workspace->measurement_response,
                            &response_length) != 0)
        return fail(workspace, SB_SPDM_REQUESTER_TRANSPORT);
    if (response_length < 8u ||
        workspace->measurement_response[0] != SPDM_VERSION_12 ||
        workspace->measurement_response[1] != SPDM_MEASUREMENTS ||
        (workspace->measurement_response[3] & 0xcfu) != 0u ||
        workspace->measurement_response[4] == 0u ||
        workspace->measurement_response[4] == 0xffu)
        return fail(workspace, SB_SPDM_REQUESTER_MEASUREMENTS);
    {
        size_t record_length = load_le24(workspace->measurement_response + 5u);
        size_t opaque_offset;
        size_t opaque_length;
        if (record_length == 0u || record_length > response_length - 8u)
            return fail(workspace, SB_SPDM_REQUESTER_MEASUREMENTS);
        opaque_offset = 8u + record_length + SB_SPDM_REQUESTER_NONCE_SIZE;
        if (opaque_offset > response_length ||
            response_length - opaque_offset < 2u)
            return fail(workspace, SB_SPDM_REQUESTER_MEASUREMENTS);
        opaque_length = load_le16(workspace->measurement_response +
                                  opaque_offset);
        if (opaque_length > SIZE_MAX - opaque_offset - 2u - 96u)
            return fail(workspace, SB_SPDM_REQUESTER_MEASUREMENTS);
        protocol_length = opaque_offset + 2u + opaque_length + 96u;
        if (!exact_with_word_padding(workspace->measurement_response,
                                     response_length, protocol_length))
            return fail(workspace, SB_SPDM_REQUESTER_MEASUREMENTS);
    }
    workspace->measurement_response_length = response_length;

    secure_clear(request, sizeof request);
    secure_clear(slot_digest, sizeof slot_digest);
    secure_clear(computed_digest, sizeof computed_digest);
    secure_clear(workspace->response, sizeof workspace->response);
    return SB_SPDM_REQUESTER_OK;
}
