#include "sb_attestation_transport.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint8_t d2h[SB_ATTEST_MAX_MESSAGE];
    uint8_t h2d[SB_ATTEST_MAX_MESSAGE];
    uint32_t d2h_len;
    uint32_t h2d_len;
    uint32_t status_reads;
    int submitted;
    int mode;
    int consumed;
} mock_t;

enum { MODE_REPLY, MODE_TIMEOUT, MODE_OVERSIZE, MODE_ERROR };

static uint64_t mock_read(void *opaque, uint32_t offset)
{
    mock_t *m = opaque;
    uint64_t value = 0;
    if (offset == SB_ATTEST_STATUS) {
        if (!m->submitted)
            return 0;
        m->status_reads++;
        if (m->mode == MODE_ERROR)
            return SB_ATTEST_STATUS_ERROR;
        if (m->mode == MODE_TIMEOUT)
            return SB_ATTEST_STATUS_D2H_PENDING;
        if (m->status_reads < 3)
            return SB_ATTEST_STATUS_D2H_PENDING;
        return SB_ATTEST_STATUS_H2D_PENDING;
    }
    if (offset == SB_ATTEST_RX_LEN)
        return m->mode == MODE_OVERSIZE ? SB_ATTEST_MAX_MESSAGE + 1u : m->h2d_len;
    if (offset < SB_ATTEST_MAX_MESSAGE) {
        for (unsigned i = 0; i < 8; i++)
            value |= (uint64_t)m->h2d[offset + i] << (8u * i);
    }
    return value;
}

static void mock_write(void *opaque, uint32_t offset, uint64_t value)
{
    mock_t *m = opaque;
    if (offset < SB_ATTEST_MAX_MESSAGE) {
        for (unsigned i = 0; i < 8; i++)
            m->d2h[offset + i] = (uint8_t)(value >> (8u * i));
    } else if (offset == SB_ATTEST_TX_LEN) {
        m->d2h_len = (uint32_t)value;
    } else if (offset == SB_ATTEST_TX_SUBMIT && (value & 1u)) {
        m->submitted = 1;
    } else if (offset == SB_ATTEST_RX_CONSUME && (value & 1u)) {
        m->consumed = 1;
    }
}

static int failures;
#define CHECK(c, n) do { \
    if (!(c)) { fprintf(stderr, "FAIL: %s\n", n); failures++; } \
    else printf("PASS: %s\n", n); \
} while (0)

int main(void)
{
    static const uint8_t request[13] = {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13
    };
    sb_attestation_transport_t transport;
    mock_t mock;
    uint8_t response[32];
    uint32_t response_len;

    memset(&mock, 0, sizeof(mock));
    memcpy(mock.h2d, "reply", 5);
    mock.h2d_len = 5;
    transport.read64 = mock_read;
    transport.write64 = mock_write;
    transport.relax = NULL;
    transport.ctx = &mock;
    transport.max_polls = 8;
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_send_recv(&transport, request, sizeof(request),
                                   response, &response_len) == SB_ATTEST_OK,
          "bounded courier exchange succeeds");
    CHECK(mock.d2h_len == sizeof(request) &&
          memcmp(mock.d2h, request, sizeof(request)) == 0,
          "request bytes and exact length are published");
    CHECK(mock.d2h[13] == 0 && mock.d2h[14] == 0 && mock.d2h[15] == 0,
          "final outbound word is zero padded");
    CHECK(response_len == 5 && memcmp(response, "reply", 5) == 0 &&
          mock.consumed,
          "response is copied then ownership consumed");

    memset(&mock, 0, sizeof(mock));
    mock.mode = MODE_TIMEOUT;
    transport.ctx = &mock;
    transport.max_polls = 3;
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_send_recv(&transport, request, sizeof(request),
                                   response, &response_len) == SB_ATTEST_TIMEOUT,
          "missing courier response times out");
    CHECK(response_len == 0 && response[0] == 0 && response[31] == 0,
          "timeout zeroes the caller response buffer");

    memset(&mock, 0, sizeof(mock));
    mock.mode = MODE_OVERSIZE;
    transport.ctx = &mock;
    transport.max_polls = 8;
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_send_recv(&transport, request, sizeof(request),
                                   response, &response_len) == SB_ATTEST_RESPONSE_SIZE,
          "oversized inbound message fails closed");
    CHECK(mock.consumed && response_len == 0 && response[0] == 0,
          "bad inbound ownership is retired after zeroing output");

    memset(&mock, 0, sizeof(mock));
    mock.mode = MODE_ERROR;
    transport.ctx = &mock;
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_send_recv(&transport, request, sizeof(request),
                                   response, &response_len) == SB_ATTEST_HW_ERROR,
          "sticky mailbox error aborts exchange");
    CHECK(response_len == 0 && response[0] == 0,
          "hardware error cannot return stale plaintext");

    response_len = sizeof(response);
    CHECK(sb_attestation_send_recv(&transport, request,
                                   SB_ATTEST_MAX_MESSAGE + 1u,
                                   response, &response_len) == SB_ATTEST_ARGUMENT,
          "oversized outbound request is rejected before MMIO");

    if (failures != 0)
        return 1;
    puts("ALL sb_attestation_transport TESTS PASSED");
    return 0;
}
