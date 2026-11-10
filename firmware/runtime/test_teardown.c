#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "platform.h"
#include "sb_attestation_transport.h"
#include "sb_sdm_mailbox.h"
#include "teardown.h"

typedef struct {
    uint32_t status;
    uint32_t ack_value;
    unsigned order;
    unsigned revoke_order;
    unsigned requester_order;
    unsigned responder_order;
    unsigned signer_order;
    unsigned ack_order;
    unsigned sensitive_calls;
} teardown_fixture_t;

static uint32_t teardown_read32(void *opaque, uintptr_t address)
{
    teardown_fixture_t *fixture = opaque;
    assert(address == CXLTEE_FW_TEARDOWN_STATUS_ADDR);
    return fixture->status;
}

static void teardown_write32(void *opaque, uintptr_t address, uint32_t value)
{
    teardown_fixture_t *fixture = opaque;
    assert(address == CXLTEE_FW_TEARDOWN_ACK_ADDR);
    fixture->ack_value = value;
    fixture->ack_order = ++fixture->order;
}

static void revoke(void *opaque)
{
    teardown_fixture_t *fixture = opaque;
    fixture->revoke_order = ++fixture->order;
}

static void close_requester(void *opaque)
{
    teardown_fixture_t *fixture = opaque;
    fixture->requester_order = ++fixture->order;
}

static void close_responder(void *opaque)
{
    teardown_fixture_t *fixture = opaque;
    fixture->responder_order = ++fixture->order;
}

static void close_signer(void *opaque)
{
    teardown_fixture_t *fixture = opaque;
    fixture->signer_order = ++fixture->order;
}

static void setup_teardown(cxltee_teardown_t *teardown,
                           teardown_fixture_t *fixture)
{
    cxltee_teardown_init(teardown, teardown_read32, teardown_write32,
                         fixture);
    cxltee_teardown_set_close_callbacks(
        teardown, revoke, close_requester, close_responder, close_signer,
        fixture);
}

static void test_request_and_epoch_capture_blocks_sensitive_work(void)
{
    cxltee_teardown_t teardown;
    teardown_fixture_t fixture = {0};

    setup_teardown(&teardown, &fixture);
    assert(cxltee_teardown_sensitive_allowed(&teardown));
    fixture.status = CXLTEE_FW_TEARDOWN_REQUEST |
                     CXLTEE_FW_TEARDOWN_EPOCH;
    assert(cxltee_teardown_poll(&teardown) == CXLTEE_TEARDOWN_REQUESTED);
    assert(cxltee_teardown_epoch(&teardown) == 1u);
    assert(!cxltee_teardown_sensitive_allowed(&teardown));

    if (cxltee_teardown_sensitive_allowed(&teardown))
        fixture.sensitive_calls++;
    assert(fixture.sensitive_calls == 0u);
}

static void test_all_state_is_closed_and_wiped_before_ack(void)
{
    cxltee_teardown_t teardown;
    teardown_fixture_t fixture = {0};
    uint8_t request[31];
    uint8_t response[47];
    uint64_t signer_workspace[9];

    memset(request, 0xa5, sizeof request);
    memset(response, 0x5a, sizeof response);
    memset(signer_workspace, 0xcc, sizeof signer_workspace);
    setup_teardown(&teardown, &fixture);
    assert(cxltee_teardown_add_buffer(&teardown, request, sizeof request));
    assert(cxltee_teardown_add_buffer(&teardown, response, sizeof response));
    assert(cxltee_teardown_add_buffer(&teardown, signer_workspace,
                                      sizeof signer_workspace));

    fixture.status = CXLTEE_FW_TEARDOWN_REQUEST;
    assert(cxltee_teardown_poll(&teardown) == CXLTEE_TEARDOWN_REQUESTED);
    assert(cxltee_teardown_quiesce_and_ack(&teardown, 0u) == 0);

    for (size_t i = 0; i < sizeof request; ++i)
        assert(request[i] == 0u);
    for (size_t i = 0; i < sizeof response; ++i)
        assert(response[i] == 0u);
    for (size_t i = 0; i < sizeof signer_workspace / sizeof *signer_workspace;
         ++i)
        assert(signer_workspace[i] == 0u);
    assert(fixture.revoke_order != 0u);
    assert(fixture.requester_order > fixture.revoke_order);
    assert(fixture.responder_order > fixture.requester_order);
    assert(fixture.signer_order > fixture.responder_order);
    assert(fixture.ack_order > fixture.signer_order);
    assert(fixture.ack_value == CXLTEE_FW_TEARDOWN_ACK_VALUE(0u));
}

static void test_wrong_epoch_ack_is_rejected(void)
{
    cxltee_teardown_t teardown;
    teardown_fixture_t fixture = {0};

    setup_teardown(&teardown, &fixture);
    fixture.status = CXLTEE_FW_TEARDOWN_REQUEST |
                     CXLTEE_FW_TEARDOWN_EPOCH;
    assert(cxltee_teardown_poll(&teardown) == CXLTEE_TEARDOWN_REQUESTED);
    assert(cxltee_teardown_quiesce_and_ack(&teardown, 0u) != 0);
    assert(fixture.order == 0u);
    assert(fixture.ack_value == 0u);
}

typedef struct {
    unsigned reads;
    int submitted;
} attest_cancel_fixture_t;

static uint64_t attest_read64(void *opaque, uint32_t offset)
{
    attest_cancel_fixture_t *fixture = opaque;
    if (offset != SB_ATTEST_STATUS)
        return 0u;
    if (!fixture->submitted)
        return 0u;
    fixture->reads++;
    return SB_ATTEST_STATUS_D2H_PENDING;
}

static void attest_write64(void *opaque, uint32_t offset, uint64_t value)
{
    attest_cancel_fixture_t *fixture = opaque;
    (void)value;
    if (offset == SB_ATTEST_TX_SUBMIT)
        fixture->submitted = 1;
}

static int attest_cancel(void *opaque)
{
    attest_cancel_fixture_t *fixture = opaque;
    return fixture->reads >= 2u;
}

static void test_attestation_polling_is_cancellable(void)
{
    sb_attestation_transport_t transport = {0};
    attest_cancel_fixture_t fixture = {0};
    uint8_t byte = 0x5au;

    transport.read64 = attest_read64;
    transport.write64 = attest_write64;
    transport.ctx = &fixture;
    transport.max_polls = 100u;
    sb_attestation_transport_set_cancel(&transport, attest_cancel, &fixture);
    assert(sb_attestation_send(&transport, &byte, 1u) ==
           SB_ATTEST_CANCELLED);
    assert(fixture.reads < transport.max_polls);
}

typedef struct {
    unsigned reads;
} sdm_cancel_fixture_t;

static uint32_t sdm_read32(void *opaque, uint32_t offset)
{
    sdm_cancel_fixture_t *fixture = opaque;
    assert(offset == SB_SDM_MBOX_COMMAND_SPACE);
    fixture->reads++;
    return 0u;
}

static void sdm_write32(void *opaque, uint32_t offset, uint32_t value)
{
    (void)opaque;
    (void)offset;
    (void)value;
    assert(!"cancelled SDM poll must not publish a command");
}

static int sdm_cancel(void *opaque)
{
    sdm_cancel_fixture_t *fixture = opaque;
    return fixture->reads >= 3u;
}

static void test_sdm_polling_is_cancellable(void)
{
    sb_sdm_mailbox_t mailbox;
    sdm_cancel_fixture_t fixture = {0};
    size_t response_words = 9u;

    sb_sdm_mailbox_init(&mailbox, sdm_read32, sdm_write32, &fixture,
                        100u, 1u);
    sb_sdm_mailbox_set_cancel(&mailbox, sdm_cancel, &fixture);
    assert(sb_sdm_mailbox_command(&mailbox, 1u, NULL, 0u, NULL, 0u,
                                  &response_words) ==
           SB_SDM_MAILBOX_CANCELLED);
    assert(response_words == 0u);
    assert(fixture.reads < mailbox.max_polls);
}

int main(void)
{
    test_request_and_epoch_capture_blocks_sensitive_work();
    test_all_state_is_closed_and_wiped_before_ack();
    test_wrong_epoch_ack_is_rejected();
    test_attestation_polling_is_cancellable();
    test_sdm_polling_is_cancellable();
    return 0;
}
