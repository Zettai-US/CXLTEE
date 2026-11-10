#include "teardown.h"

#include "platform.h"

static void secure_zero(void *address, size_t length)
{
    volatile uint8_t *bytes = address;
    while (length-- != 0u)
        *bytes++ = 0u;
}

void cxltee_teardown_init(cxltee_teardown_t *teardown,
                          cxltee_teardown_read32_fn read32,
                          cxltee_teardown_write32_fn write32,
                          void *io_ctx)
{
    if (teardown == NULL)
        return;
    secure_zero(teardown, sizeof *teardown);
    teardown->read32 = read32;
    teardown->write32 = write32;
    teardown->io_ctx = io_ctx;
}

void cxltee_teardown_set_close_callbacks(
    cxltee_teardown_t *teardown,
    cxltee_teardown_close_fn revoke_admission,
    cxltee_teardown_close_fn close_requester,
    cxltee_teardown_close_fn close_responder,
    cxltee_teardown_close_fn close_signer,
    void *close_ctx)
{
    if (teardown == NULL)
        return;
    teardown->revoke_admission = revoke_admission;
    teardown->close_requester = close_requester;
    teardown->close_responder = close_responder;
    teardown->close_signer = close_signer;
    teardown->close_ctx = close_ctx;
}

int cxltee_teardown_add_buffer(cxltee_teardown_t *teardown,
                               void *address, size_t length)
{
    if (teardown == NULL || address == NULL || length == 0u ||
        teardown->buffer_count == CXLTEE_TEARDOWN_MAX_BUFFERS)
        return 0;
    teardown->buffers[teardown->buffer_count].address = address;
    teardown->buffers[teardown->buffer_count].length = length;
    teardown->buffer_count++;
    return 1;
}

cxltee_teardown_poll_result_t cxltee_teardown_poll(
    cxltee_teardown_t *teardown)
{
    uint32_t status;

    if (teardown == NULL || teardown->read32 == NULL)
        return CXLTEE_TEARDOWN_FAULTED;
    if (teardown->request_latched)
        return CXLTEE_TEARDOWN_REQUESTED;
    if (teardown->fault_latched)
        return CXLTEE_TEARDOWN_FAULTED;

    status = teardown->read32(teardown->io_ctx,
                              CXLTEE_FW_TEARDOWN_STATUS_ADDR);
    if ((status & CXLTEE_FW_TEARDOWN_FAULT) != 0u)
        teardown->fault_latched = 1;
    if ((status & CXLTEE_FW_TEARDOWN_REQUEST) != 0u) {
        teardown->captured_epoch =
            (status & CXLTEE_FW_TEARDOWN_EPOCH) != 0u;
        teardown->request_latched = 1;
        return CXLTEE_TEARDOWN_REQUESTED;
    }
    return teardown->fault_latched ? CXLTEE_TEARDOWN_FAULTED :
                                     CXLTEE_TEARDOWN_NONE;
}

int cxltee_teardown_sensitive_allowed(const cxltee_teardown_t *teardown)
{
    return teardown != NULL && !teardown->request_latched &&
           !teardown->fault_latched;
}

uint32_t cxltee_teardown_epoch(const cxltee_teardown_t *teardown)
{
    return teardown == NULL ? 0u : teardown->captured_epoch;
}

int cxltee_teardown_quiesce_and_ack(cxltee_teardown_t *teardown,
                                    uint32_t epoch)
{
    if (teardown == NULL || teardown->write32 == NULL ||
        !teardown->request_latched || teardown->quiesced ||
        epoch != teardown->captured_epoch)
        return -1;

    if (teardown->revoke_admission != NULL)
        teardown->revoke_admission(teardown->close_ctx);
    if (teardown->close_requester != NULL)
        teardown->close_requester(teardown->close_ctx);
    if (teardown->close_responder != NULL)
        teardown->close_responder(teardown->close_ctx);
    if (teardown->close_signer != NULL)
        teardown->close_signer(teardown->close_ctx);
    for (size_t index = 0u; index < teardown->buffer_count; ++index)
        secure_zero(teardown->buffers[index].address,
                    teardown->buffers[index].length);

    teardown->quiesced = 1;
    teardown->write32(teardown->io_ctx, CXLTEE_FW_TEARDOWN_ACK_ADDR,
                      CXLTEE_FW_TEARDOWN_ACK_VALUE(epoch));
    return 0;
}
