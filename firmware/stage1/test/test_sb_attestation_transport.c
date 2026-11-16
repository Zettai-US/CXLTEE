#include "sb_attestation_transport.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint8_t d2h[SB_ATTEST_MAX_MESSAGE];
    uint8_t h2d[SB_ATTEST_MAX_MESSAGE];
    uint8_t tx_frame[SB_ATTEST_FRAME_BYTES];
    uint32_t d2h_total;
    uint32_t h2d_total;
    uint32_t tx_length;
    uint32_t tx_offset;
    uint32_t tx_total;
    uint64_t tx_flags;
    uint32_t rx_offset;
    uint32_t submitted_frames;
    uint32_t consumed_frames;
    uint32_t status_reads;
    int tx_pending;
    int rx_pending;
    int mode;
} mock_t;

enum {
    MODE_REPLY,
    MODE_TIMEOUT,
    MODE_OVERSIZE,
    MODE_ERROR,
    MODE_BAD_OFFSET,
    MODE_ERROR_SECOND_FRAME
};

static uint32_t current_rx_length(const mock_t *m)
{
    uint32_t remaining = m->h2d_total - m->rx_offset;
    return remaining < SB_ATTEST_FRAME_BYTES ?
           remaining : SB_ATTEST_FRAME_BYTES;
}

static void host_step(mock_t *m)
{
    if (m->tx_pending) {
        m->tx_pending = 0;
        if ((m->tx_flags & SB_ATTEST_FRAME_LAST) != 0u)
            m->rx_pending = m->mode != MODE_TIMEOUT;
    }
}

static uint64_t mock_read(void *opaque, uint32_t offset)
{
    mock_t *m = opaque;
    uint64_t value = 0;

    if (offset == SB_ATTEST_STATUS) {
        m->status_reads++;
        if (m->mode == MODE_ERROR ||
            (m->mode == MODE_ERROR_SECOND_FRAME && m->rx_offset != 0u))
            return SB_ATTEST_STATUS_ERROR;
        if (m->mode != MODE_TIMEOUT && m->status_reads % 2u == 0u)
            host_step(m);
        return (m->tx_pending ? SB_ATTEST_STATUS_D2H_PENDING : 0u) |
               (m->rx_pending ? SB_ATTEST_STATUS_H2D_PENDING : 0u);
    }
    if (offset == SB_ATTEST_RX_LEN)
        return m->mode == MODE_OVERSIZE ?
               SB_ATTEST_FRAME_BYTES + 1u : current_rx_length(m);
    if (offset == SB_ATTEST_RX_OFFSET)
        return m->mode == MODE_BAD_OFFSET && m->rx_offset != 0u ?
               m->rx_offset + 1u : m->rx_offset;
    if (offset == SB_ATTEST_RX_TOTAL)
        return m->h2d_total;
    if (offset == SB_ATTEST_RX_FLAGS) {
        uint64_t flags = m->rx_offset == 0u ? SB_ATTEST_FRAME_FIRST : 0u;
        if (m->rx_offset + current_rx_length(m) == m->h2d_total)
            flags |= SB_ATTEST_FRAME_LAST;
        return flags;
    }
    if (offset < SB_ATTEST_FRAME_BYTES) {
        uint32_t available = current_rx_length(m);
        for (unsigned i = 0u; i < 8u && offset + i < available; ++i)
            value |= (uint64_t)m->h2d[m->rx_offset + offset + i] << (8u * i);
    }
    return value;
}

static void mock_write(void *opaque, uint32_t offset, uint64_t value)
{
    mock_t *m = opaque;

    if (offset < SB_ATTEST_FRAME_BYTES) {
        for (unsigned i = 0u; i < 8u && offset + i < SB_ATTEST_FRAME_BYTES;
             ++i)
            m->tx_frame[offset + i] = (uint8_t)(value >> (8u * i));
    } else if (offset == SB_ATTEST_TX_LEN) {
        m->tx_length = (uint32_t)value;
    } else if (offset == SB_ATTEST_TX_OFFSET) {
        m->tx_offset = (uint32_t)value;
    } else if (offset == SB_ATTEST_TX_TOTAL) {
        m->tx_total = (uint32_t)value;
    } else if (offset == SB_ATTEST_TX_FLAGS) {
        m->tx_flags = value;
    } else if (offset == SB_ATTEST_TX_SUBMIT && (value & 1u)) {
        memcpy(m->d2h + m->tx_offset, m->tx_frame, m->tx_length);
        m->tx_pending = 1;
        m->submitted_frames++;
        m->d2h_total = m->tx_offset + m->tx_length;
    } else if (offset == SB_ATTEST_RX_CONSUME && (value & 1u)) {
        m->rx_offset += current_rx_length(m);
        m->rx_pending = m->rx_offset < m->h2d_total;
        m->consumed_frames++;
    }
}

static int failures;
#define CHECK(c, n) do { \
    if (!(c)) { fprintf(stderr, "FAIL: %s\n", n); failures++; } \
    else printf("PASS: %s\n", n); \
} while (0)

static void init_transport(sb_attestation_transport_t *transport,
                           mock_t *mock)
{
    memset(mock, 0, sizeof(*mock));
    memset(transport, 0, sizeof(*transport));
    transport->read64 = mock_read;
    transport->write64 = mock_write;
    transport->relax = NULL;
    transport->ctx = mock;
    transport->max_polls = 16u;
}

typedef struct { uint64_t value; unsigned calls; int fail, rollback; } counter_t;
static int mock_counter(void *ctx, uint64_t *ticks)
{
    counter_t *c = ctx;
    ++c->calls;
    if (c->fail) return 0;
    *ticks = c->rollback && c->calls > 10u ? 0u : c->value++;
    return 1;
}
static int all_zero(const uint8_t *p, size_t n)
{
    while (n--) if (*p++) return 0;
    return 1;
}

int main(void)
{
    static uint8_t request[4001];
    static uint8_t expected_response[4121];
    static uint8_t response[SB_ATTEST_MAX_MESSAGE];
    sb_attestation_transport_t transport;
    mock_t mock;
    uint32_t response_len;

    for (uint32_t i = 0u; i < sizeof(request); ++i)
        request[i] = (uint8_t)(i * 13u + 7u);
    for (uint32_t i = 0u; i < sizeof(expected_response); ++i)
        expected_response[i] = (uint8_t)(i * 29u + 3u);

    init_transport(&transport, &mock);
    memcpy(mock.h2d, expected_response, sizeof(expected_response));
    mock.h2d_total = sizeof(expected_response);
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_send_recv(&transport, request, sizeof(request),
                                   response, &response_len) == SB_ATTEST_OK,
          "fragmented courier exchange succeeds");
    CHECK(mock.submitted_frames == 2u && mock.d2h_total == sizeof(request) &&
          mock.tx_total == sizeof(request) &&
          memcmp(mock.d2h, request, sizeof(request)) == 0,
          "4,001-byte request is published as two contiguous frames");
    CHECK(response_len == sizeof(expected_response) &&
          memcmp(response, expected_response, sizeof(expected_response)) == 0 &&
          mock.consumed_frames == 2u,
          "4,121-byte Blackwell-sized response reassembles exactly");
    CHECK(mock.d2h[sizeof(request)] == 0u &&
          mock.d2h[sizeof(request) + 1u] == 0u,
          "final outbound word is zero padded");

    init_transport(&transport, &mock);
    memcpy(mock.h2d, expected_response, sizeof(expected_response));
    mock.h2d_total = sizeof(expected_response);
    mock.rx_pending = 1;
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_recv_send(&transport, response, &response_len,
                                   request, sizeof(request)) == SB_ATTEST_OK,
          "fragmented responder courier exchange succeeds");
    CHECK(response_len == sizeof(expected_response) &&
          memcmp(response, expected_response, sizeof(expected_response)) == 0 &&
          mock.consumed_frames == 2u,
          "responder reassembles the peer request exactly");
    CHECK(mock.submitted_frames == 2u &&
          mock.d2h_total == sizeof(request) &&
          memcmp(mock.d2h, request, sizeof(request)) == 0,
          "responder publishes its 4,001-byte response in two frames");

    init_transport(&transport, &mock);
    memcpy(mock.h2d, expected_response, sizeof(expected_response));
    mock.h2d_total = sizeof(expected_response);
    mock.rx_pending = 1;
    response_len = sizeof(response);
    CHECK(sb_attestation_receive(&transport, response, &response_len) ==
              SB_ATTEST_OK &&
          response_len == sizeof(expected_response) &&
          memcmp(response, expected_response, response_len) == 0,
          "split responder receive returns a complete request first");
    request[0] = (uint8_t)(response[0] ^ 0x5au);
    CHECK(sb_attestation_send(&transport, request, sizeof(request)) ==
              SB_ATTEST_OK &&
          mock.d2h[0] == (uint8_t)(expected_response[0] ^ 0x5au),
          "response can be computed from the received request before send");
    request[0] = 7u;

    init_transport(&transport, &mock);
    mock.mode = MODE_TIMEOUT;
    transport.max_polls = 3u;
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_send_recv(&transport, request, 13u,
                                   response, &response_len) == SB_ATTEST_TIMEOUT,
          "missing courier response times out");
    CHECK(response_len == 0u && response[0] == 0u &&
          response[sizeof(response) - 1u] == 0u,
          "timeout zeroes the complete caller response buffer");

    init_transport(&transport, &mock);
    mock.mode = MODE_OVERSIZE;
    mock.h2d_total = sizeof(expected_response);
    transport.max_polls = 8u;
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_send_recv(&transport, request, 13u,
                                   response, &response_len) ==
          SB_ATTEST_RESPONSE_SIZE,
          "oversized inbound frame fails closed");
    CHECK(mock.consumed_frames == 1u && response_len == 0u &&
          response[0] == 0u,
          "bad inbound frame is retired after zeroing output");

    init_transport(&transport, &mock);
    mock.mode = MODE_BAD_OFFSET;
    memcpy(mock.h2d, expected_response, sizeof(expected_response));
    mock.h2d_total = sizeof(expected_response);
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_send_recv(&transport, request, 13u,
                                   response, &response_len) ==
          SB_ATTEST_RESPONSE_SIZE,
          "noncontiguous second response frame is rejected");
    CHECK(response_len == 0u && response[0] == 0u &&
          response[3839] == 0u,
          "malformed continuation wipes already copied first frame");

    init_transport(&transport, &mock);
    mock.mode = MODE_ERROR;
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_send_recv(&transport, request, 13u,
                                   response, &response_len) ==
          SB_ATTEST_HW_ERROR,
          "sticky mailbox error aborts exchange");
    CHECK(response_len == 0u && response[0] == 0u,
          "hardware error cannot return stale plaintext");

    response_len = sizeof(response);
    CHECK(sb_attestation_send_recv(&transport, request,
                                   SB_ATTEST_MAX_MESSAGE + 1u,
                                   response, &response_len) ==
          SB_ATTEST_ARGUMENT,
          "oversized logical request is rejected before MMIO");

    init_transport(&transport, &mock);
    mock.mode = MODE_TIMEOUT;
    transport.max_polls = 2u;
    response_len = sizeof(response);
    memset(response, 0xa5, sizeof(response));
    CHECK(sb_attestation_recv_send(&transport, response, &response_len,
                                   request, 4u) == SB_ATTEST_TIMEOUT &&
          response_len == 0u && response[0] == 0u,
          "responder receive timeout wipes its request buffer");

    counter_t counter = {0};
    init_transport(&transport, &mock);
    memcpy(mock.h2d, expected_response, sizeof expected_response);
    mock.h2d_total = sizeof expected_response;
    transport.max_polls = UINT32_MAX;
    CHECK(sb_attestation_transport_set_deadline(&transport, mock_counter, &counter, 10000),
          "independent counter deadline configured");
    response_len = sizeof response;
    CHECK(sb_attestation_send_recv(&transport, request, sizeof request, response, &response_len) ==
          SB_ATTEST_OK && response_len == sizeof expected_response &&
          !memcmp(response, expected_response, response_len),
          "bounded fragmented exchange retains byte-exact behavior");

    init_transport(&transport, &mock);
    memcpy(mock.h2d, expected_response, sizeof expected_response);
    mock.h2d_total = sizeof expected_response;
    transport.max_polls = UINT32_MAX;
    counter = (counter_t){0};
    sb_attestation_transport_set_deadline(&transport, mock_counter, &counter, 600);
    response_len = sizeof response;
    memset(response, 0xa5, sizeof response);
    CHECK(sb_attestation_send_recv(&transport, request, sizeof request, response, &response_len) ==
          SB_ATTEST_TIMEOUT && mock.submitted_frames == 2 && !response_len &&
          all_zero(response, sizeof response),
          "one deadline spans TX plus RX fragments and erases partial output");

    for (unsigned mode = 0; mode < 3; ++mode) {
        init_transport(&transport, &mock);
        mock.mode = MODE_TIMEOUT;
        transport.max_polls = UINT32_MAX;
        counter = (counter_t){.fail = mode == 1, .rollback = mode == 2};
        sb_attestation_transport_set_deadline(&transport, mock_counter, &counter, 100);
        response_len = sizeof response;
        memset(response, 0xa5, sizeof response);
        CHECK(sb_attestation_receive(&transport, response, &response_len) == SB_ATTEST_TIMEOUT &&
              !response_len && all_zero(response, sizeof response) && counter.calls <= 101,
              "missing reply, counter failure or rollback fail closed with bounded work");
    }

    init_transport(&transport, &mock);
    mock.mode = MODE_TIMEOUT;
    transport.max_polls = UINT32_MAX;
    counter = (counter_t){0};
    sb_attestation_transport_set_deadline(&transport, mock_counter, &counter, 100);
    CHECK(sb_attestation_send(&transport, request, 13) == SB_ATTEST_TIMEOUT && counter.calls <= 101,
          "send waits for consumption only within its counter deadline");

    for (unsigned send_first = 0; send_first < 2; ++send_first) {
        init_transport(&transport, &mock);
        mock.mode = MODE_ERROR_SECOND_FRAME;
        memcpy(mock.h2d, expected_response, sizeof expected_response);
        mock.h2d_total = sizeof expected_response;
        mock.rx_pending = !send_first;
        response_len = sizeof response;
        memset(response, 0xa5, sizeof response);
        sb_attestation_result_t status = send_first ?
            sb_attestation_send_recv(&transport, request, 13, response, &response_len) :
            sb_attestation_receive(&transport, response, &response_len);
        CHECK(status == SB_ATTEST_HW_ERROR && !response_len && all_zero(response, sizeof response),
              "hardware error after a complete first RX frame erases every copied byte");
    }
    CHECK(!sb_attestation_transport_set_deadline(&transport, NULL, &counter, 100) &&
          !sb_attestation_transport_set_deadline(&transport, mock_counter, &counter, 0),
          "invalid deadline configuration is rejected");

    if (failures != 0)
        return 1;
    puts("ALL sb_attestation_transport TESTS PASSED");
    return 0;
}
