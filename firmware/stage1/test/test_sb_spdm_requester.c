#include "sb_spdm_requester.h"

#include "sb_stage1.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CERT_SIZE 3500u

typedef enum {
    FAULT_NONE = 0,
    FAULT_DOWNGRADE,
    FAULT_CAPABILITY,
    FAULT_ALGORITHM,
    FAULT_DIGEST,
    FAULT_CERT_REMAINDER,
    FAULT_MEASUREMENT
} fault_t;

typedef struct {
    unsigned call;
    int entropy_ok;
    fault_t fault;
    uint8_t cert[CERT_SIZE];
    uint8_t cert_digest[48];
} peer_t;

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

static void put_le16(uint8_t *p, uint16_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

static void put_le32(uint8_t *p, uint32_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)(value >> 16);
    p[3] = (uint8_t)(value >> 24);
}

static int copy_response(const uint8_t *source, size_t source_length,
                         uint8_t *response, size_t *response_length)
{
    if (*response_length < source_length)
        return -1;
    memcpy(response, source, source_length);
    *response_length = source_length;
    return 0;
}

static int fake_random(void *ctx, uint8_t *output, size_t output_length)
{
    peer_t *peer = ctx;
    if (!peer->entropy_ok || output_length != 32u)
        return -1;
    for (size_t i = 0; i < output_length; ++i)
        output[i] = (uint8_t)(0xa0u + i);
    return 0;
}

static int fake_send_recv(void *ctx, const uint8_t *request,
                          size_t request_length, uint8_t *response,
                          size_t *response_length)
{
    peer_t *peer = ctx;
    uint8_t message[SB_SPDM_REQUESTER_RESPONSE_MAX];
    size_t length = 0;

    memset(message, 0, sizeof message);
    switch (peer->call++) {
    case 0:
        if (request_length != 4 || request[0] != 0x10 || request[1] != 0x84)
            return -1;
        message[0] = 0x10; message[1] = 0x04; message[5] = 1;
        message[6] = 0; message[7] = peer->fault == FAULT_DOWNGRADE ? 0x11 : 0x12;
        length = 8;
        break;
    case 1:
        if (request_length != 20 || request[0] != 0x12 ||
            request[1] != 0xe1 || request[8] != 0 || request[9] != 0 ||
            request[10] != 0 || request[11] != 0)
            return -1;
        message[0] = 0x12; message[1] = 0x61;
        put_le32(message + 8, peer->fault == FAULT_CAPABILITY ? 0x02u : 0x12u);
        put_le32(message + 12, SB_SPDM_REQUESTER_RESPONSE_MAX);
        put_le32(message + 16, SB_SPDM_REQUESTER_RESPONSE_MAX);
        length = 20;
        break;
    case 2:
        if (request_length != 32 || request[0] != 0x12 || request[1] != 0xe3)
            return -1;
        message[0] = 0x12; message[1] = 0x63;
        put_le16(message + 4, 36); message[6] = 1;
        put_le32(message + 8, peer->fault == FAULT_ALGORITHM ? 2u : 4u);
        put_le32(message + 12, 0x80u);
        put_le32(message + 16, 0x02u);
        length = 36;
        break;
    case 3:
        if (request_length != 4 || request[1] != 0x81)
            return -1;
        message[0] = 0x12; message[1] = 0x01; message[3] = 1;
        memcpy(message + 4, peer->cert_digest, 48);
        if (peer->fault == FAULT_DIGEST)
            message[4] ^= 1u;
        length = 52;
        break;
    case 4:
    case 5: {
        size_t offset;
        size_t portion;
        size_t remainder;
        if (request_length != 8 || request[1] != 0x82)
            return -1;
        offset = (size_t)request[4] | ((size_t)request[5] << 8);
        if (offset >= CERT_SIZE)
            return -1;
        portion = CERT_SIZE - offset;
        if (portion > SB_SPDM_REQUESTER_CERT_CHUNK)
            portion = SB_SPDM_REQUESTER_CERT_CHUNK;
        remainder = CERT_SIZE - offset - portion;
        message[0] = 0x12; message[1] = 0x02;
        put_le16(message + 4, (uint16_t)portion);
        put_le16(message + 6, (uint16_t)remainder);
        if (peer->fault == FAULT_CERT_REMAINDER && peer->call == 6)
            put_le16(message + 6, (uint16_t)(remainder + 1u));
        memcpy(message + 8, peer->cert + offset, portion);
        length = 8u + portion;
        /* Exercise the SDM mailbox's word-rounded zero padding. */
        while ((length & 3u) != 0u)
            message[length++] = 0;
        break;
    }
    case 6:
        if (request_length != 37 || request[1] != 0xe0 ||
            request[2] != 1 || request[3] != 0xff)
            return -1;
        message[0] = 0x12;
        message[1] = peer->fault == FAULT_MEASUREMENT ? 0x7f : 0x60;
        message[4] = 1;
        message[5] = 7; /* one minimal DMTF block */
        message[8] = 2; message[9] = 1; message[10] = 3;
        message[12] = 1; message[13] = 0; message[14] = 0xaa;
        memcpy(message + 15, request + 4, 32);
        /* opaque length is zero; signature is a bounded dummy here. */
        memset(message + 49, 0, 2 + 96);
        length = 147;
        while ((length & 3u) != 0u)
            message[length++] = 0;
        break;
    default:
        return -1;
    }
    return copy_response(message, length, response, response_length);
}

static void peer_init(peer_t *peer)
{
    sb_sha384_ctx_t sha;
    memset(peer, 0, sizeof *peer);
    peer->entropy_ok = 1;
    for (size_t i = 0; i < sizeof peer->cert; ++i)
        peer->cert[i] = (uint8_t)(i * 17u + 3u);
    sb_sha384_init(&sha);
    sb_sha384_update(&sha, peer->cert, sizeof peer->cert);
    sb_sha384_final(&sha, peer->cert_digest);
}

static sb_spdm_requester_status_t run(peer_t *peer,
                                      sb_spdm_requester_workspace_t *workspace)
{
    sb_spdm_requester_platform_t platform = {
        fake_send_recv, fake_random, peer
    };
    return sb_spdm_requester_acquire(&platform, workspace);
}

int main(void)
{
    peer_t peer;
    sb_spdm_requester_workspace_t workspace;

    peer_init(&peer);
    expect(run(&peer, &workspace) == SB_SPDM_REQUESTER_OK,
           "strict SPDM 1.2 evidence acquisition succeeds");
    expect(peer.call == 7 && workspace.vca_length == 120,
           "requester executes exact seven-step flow and VCA transcript");
    expect(workspace.certificate_chain_length == CERT_SIZE &&
               memcmp(workspace.certificate_chain, peer.cert, CERT_SIZE) == 0,
           "chunked certificate chain reassembles exactly");
    expect(workspace.measurement_request_length == 37 &&
               workspace.measurement_request[4] == 0xa0 &&
               workspace.measurement_response_length == 148,
           "fresh signed measurement transaction is retained");

    peer_init(&peer); peer.entropy_ok = 0;
    expect(run(&peer, &workspace) == SB_SPDM_REQUESTER_ENTROPY,
           "entropy failure is fail closed");
    peer_init(&peer); peer.fault = FAULT_DOWNGRADE;
    expect(run(&peer, &workspace) == SB_SPDM_REQUESTER_VERSION,
           "SPDM downgrade is rejected");
    peer_init(&peer); peer.fault = FAULT_CAPABILITY;
    expect(run(&peer, &workspace) == SB_SPDM_REQUESTER_CAPABILITIES,
           "unsigned-measurement responder is rejected");
    peer_init(&peer); peer.fault = FAULT_ALGORITHM;
    expect(run(&peer, &workspace) == SB_SPDM_REQUESTER_ALGORITHMS,
           "non-SHA384 measurement selection is rejected");
    peer_init(&peer); peer.fault = FAULT_DIGEST;
    expect(run(&peer, &workspace) == SB_SPDM_REQUESTER_DIGESTS,
           "certificate chain must match GET_DIGESTS");
    peer_init(&peer); peer.fault = FAULT_CERT_REMAINDER;
    expect(run(&peer, &workspace) == SB_SPDM_REQUESTER_CERTIFICATE,
           "inconsistent certificate remainder is rejected");
    peer_init(&peer); peer.fault = FAULT_MEASUREMENT;
    expect(run(&peer, &workspace) == SB_SPDM_REQUESTER_MEASUREMENTS,
           "SPDM ERROR cannot become measurement evidence");

    if (tests_failed != 0) {
        fprintf(stderr, "%u/%u tests failed\n", tests_failed, tests_run);
        return 1;
    }
    printf("ALL sb_spdm_requester TESTS PASSED (%u checks)\n", tests_run);
    return 0;
}
