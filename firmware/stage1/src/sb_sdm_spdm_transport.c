#include "sb_sdm_spdm_transport.h"

#define MCTP_RESERVED          0x00u
#define MCTP_INITIATOR_ID      0x01u
#define MCTP_REQUEST_FLAGS     0x13u
#define MCTP_SPDM_MESSAGE_TYPE 0x05u
#define MCTP_TAG_OWNER         0x10u
#define MCTP_RESPONSE_FLAGS    0x03u
#define SPDM_MIN_MESSAGE_BYTES 4u
#define SDM_DEVICE_BUSY        0x1ffu
#define SDM_MAX_ATTEMPTS       64u
#define SDM_BACKOFF_ITERATIONS 32000u

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static uint8_t word_byte(const uint32_t *words, size_t index)
{
    return (uint8_t)(words[index / 4u] >> ((index % 4u) * 8u));
}

static void set_word_byte(uint32_t *words, size_t index, uint8_t value)
{
    words[index / 4u] |= (uint32_t)value << ((index % 4u) * 8u);
}

static sb_sdm_spdm_status_t fail(sb_sdm_spdm_transport_t *transport,
                                 uint8_t *response,
                                 size_t response_capacity,
                                 size_t *response_length,
                                 sb_sdm_spdm_status_t status)
{
    if (response != NULL)
        secure_clear(response, response_capacity);
    if (response_length != NULL)
        *response_length = 0u;
    if (transport != NULL) {
        secure_clear(transport->request_words,
                     sizeof transport->request_words);
        secure_clear(transport->response_words,
                     sizeof transport->response_words);
    }
    return status;
}

void sb_sdm_spdm_transport_init(sb_sdm_spdm_transport_t *transport,
                                sb_sdm_mailbox_t *mailbox)
{
    if (transport == NULL)
        return;
    secure_clear(transport, sizeof *transport);
    transport->mailbox = mailbox;
}

sb_sdm_spdm_status_t sb_sdm_spdm_send_recv(
    sb_sdm_spdm_transport_t *transport,
    const uint8_t *request,
    size_t request_length,
    uint8_t *response,
    size_t *response_length)
{
    size_t response_capacity = response_length == NULL ?
                               0u : *response_length;
    size_t request_bytes;
    size_t request_word_count;
    size_t response_word_count = 0u;
    size_t wrapped_response_bytes;
    size_t raw_response_bytes;
    sb_sdm_mailbox_status_t mailbox_status;

    if (response_length != NULL)
        *response_length = 0u;
    if (response != NULL)
        secure_clear(response, response_capacity);

    if (transport == NULL || transport->mailbox == NULL ||
        request == NULL || request_length < SPDM_MIN_MESSAGE_BYTES ||
        request_length > SB_SDM_SPDM_MAX_MESSAGE_BYTES ||
        response == NULL || response_length == NULL)
        return fail(transport, response, response_capacity, response_length,
                    SB_SDM_SPDM_ARGUMENT);

    secure_clear(transport->request_words, sizeof transport->request_words);
    secure_clear(transport->response_words, sizeof transport->response_words);

    set_word_byte(transport->request_words, 0u, MCTP_RESERVED);
    set_word_byte(transport->request_words, 1u, MCTP_INITIATOR_ID);
    set_word_byte(transport->request_words, 2u, MCTP_REQUEST_FLAGS);
    set_word_byte(transport->request_words, 3u, MCTP_SPDM_MESSAGE_TYPE);
    for (size_t i = 0; i < request_length; i++)
        set_word_byte(transport->request_words,
                      SB_SDM_SPDM_MCTP_HEADER_BYTES + i, request[i]);

    request_bytes = SB_SDM_SPDM_MCTP_HEADER_BYTES + request_length;
    request_word_count = (request_bytes + 3u) / 4u;
    uint16_t prior_command = transport->mailbox->first_error_command;
    uint16_t prior_error = transport->mailbox->first_error_code;
    for (unsigned attempt = 0; ; ++attempt) {
        mailbox_status = sb_sdm_mailbox_command(
            transport->mailbox, SB_SDM_SPDM_MCTP_COMMAND,
            transport->request_words, request_word_count,
            transport->response_words, SB_SDM_SPDM_BUFFER_WORDS,
            &response_word_count);
        if (mailbox_status != SB_SDM_MAILBOX_RESPONSE_ERROR ||
            !transport->mailbox->last_response_complete ||
            transport->mailbox->last_empty_response_error != SDM_DEVICE_BUSY ||
            attempt + 1u == SDM_MAX_ATTEMPTS)
            break;
        /* Reconfiguration can temporarily leave SDM busy. Only a complete,
         * matching-job, empty rejection is safe to resubmit. A timeout,
         * malformed frame or data-bearing error is not a busy rejection. */
        for (volatile uint32_t i = 0; i < SDM_BACKOFF_ITERATIONS; ++i) {
            if (transport->mailbox->cancel &&
                transport->mailbox->cancel(transport->mailbox->cancel_ctx))
                return fail(transport, response, response_capacity,
                            response_length, SB_SDM_SPDM_MAILBOX);
        }
        transport->mailbox->first_error_command = prior_command;
        transport->mailbox->first_error_code = prior_error;
    }
    if (mailbox_status != SB_SDM_MAILBOX_OK)
        return fail(transport, response, response_capacity, response_length,
                    SB_SDM_SPDM_MAILBOX);

    wrapped_response_bytes = response_word_count * 4u;
    if (wrapped_response_bytes <
        SB_SDM_SPDM_MCTP_HEADER_BYTES + SPDM_MIN_MESSAGE_BYTES ||
        word_byte(transport->response_words, 0u) != MCTP_RESERVED ||
        word_byte(transport->response_words, 1u) != MCTP_INITIATOR_ID ||
        (word_byte(transport->response_words, 2u) &
         (uint8_t)~MCTP_TAG_OWNER) != MCTP_RESPONSE_FLAGS ||
        word_byte(transport->response_words, 3u) !=
        MCTP_SPDM_MESSAGE_TYPE)
        return fail(transport, response, response_capacity, response_length,
                    SB_SDM_SPDM_FRAMING);

    raw_response_bytes = wrapped_response_bytes -
                         SB_SDM_SPDM_MCTP_HEADER_BYTES;
    if (raw_response_bytes > response_capacity)
        return fail(transport, response, response_capacity, response_length,
                    SB_SDM_SPDM_CAPACITY);

    for (size_t i = 0; i < raw_response_bytes; i++)
        response[i] = word_byte(transport->response_words,
                                SB_SDM_SPDM_MCTP_HEADER_BYTES + i);
    *response_length = raw_response_bytes;

    secure_clear(transport->request_words, sizeof transport->request_words);
    secure_clear(transport->response_words, sizeof transport->response_words);
    return SB_SDM_SPDM_OK;
}
