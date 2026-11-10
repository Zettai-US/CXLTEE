#include "sb_sdm_mailbox.h"

#define RESPONSE_SOP          0x1u
#define RESPONSE_EOP          0x2u
#define RESPONSE_FILL_SHIFT   2u
#define HEADER_ERROR_MASK     0x7ffu
#define HEADER_INDIRECT_SHIFT 11u
#define HEADER_LENGTH_SHIFT   12u
#define HEADER_JOB_SHIFT      24u
#define HEADER_JOB_MASK       0x0fu
#define MAX_DRAIN_WORDS       (SB_SDM_MBOX_MAX_WORDS + 1u)
#define WAIT_TIMEOUT          (-1)
#define WAIT_CANCELLED        (-2)

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0;
}

static uint8_t allocate_job_id(sb_sdm_mailbox_t *mailbox)
{
    uint8_t job = mailbox->next_job_id & HEADER_JOB_MASK;
    if (job == 0u)
        job = 1u;
    mailbox->next_job_id = job == HEADER_JOB_MASK ?
                           1u : (uint8_t)(job + 1u);
    return job;
}

static int cancelled(const sb_sdm_mailbox_t *mailbox)
{
    return mailbox->cancel != NULL && mailbox->cancel(mailbox->cancel_ctx);
}

static int wait_command_space(sb_sdm_mailbox_t *mailbox)
{
    for (uint32_t poll = 0; poll < mailbox->max_polls; poll++) {
        if (cancelled(mailbox))
            return WAIT_CANCELLED;
        if (mailbox->read32(mailbox->io_ctx,
                            SB_SDM_MBOX_COMMAND_SPACE) != 0u)
            return 0;
    }
    return WAIT_TIMEOUT;
}

static int pop_response_word(sb_sdm_mailbox_t *mailbox,
                             uint32_t *word, uint32_t *flags)
{
    for (uint32_t poll = 0; poll < mailbox->max_polls; poll++) {
        if (cancelled(mailbox))
            return WAIT_CANCELLED;
        uint32_t fill = mailbox->read32(mailbox->io_ctx,
                                        SB_SDM_MBOX_RESPONSE_FILL);
        if ((fill >> RESPONSE_FILL_SHIFT) != 0u) {
            *flags = fill & (RESPONSE_SOP | RESPONSE_EOP);
            *word = mailbox->read32(mailbox->io_ctx,
                                    SB_SDM_MBOX_RESPONSE_DATA);
            return 0;
        }
    }
    return WAIT_TIMEOUT;
}

static int drain_to_eop(sb_sdm_mailbox_t *mailbox)
{
    for (uint32_t count = 0; count < MAX_DRAIN_WORDS; count++) {
        uint32_t word;
        uint32_t flags;
        int wait_status = pop_response_word(mailbox, &word, &flags);
        if (wait_status != 0)
            return wait_status;
        if ((flags & RESPONSE_EOP) != 0u)
            return 0;
    }
    return WAIT_TIMEOUT;
}

static sb_sdm_mailbox_status_t fail_response(
    sb_sdm_mailbox_status_t status,
    uint32_t *response_words,
    size_t response_capacity_words,
    size_t *response_word_count)
{
    if (response_words != NULL)
        secure_clear(response_words,
                     response_capacity_words * sizeof *response_words);
    if (response_word_count != NULL)
        *response_word_count = 0;
    return status;
}

void sb_sdm_mailbox_init(sb_sdm_mailbox_t *mailbox,
                         sb_sdm_mailbox_read32_fn read32,
                         sb_sdm_mailbox_write32_fn write32,
                         void *io_ctx,
                         uint32_t max_polls,
                         uint8_t first_job_id)
{
    if (mailbox == NULL)
        return;
    mailbox->read32 = read32;
    mailbox->write32 = write32;
    mailbox->io_ctx = io_ctx;
    mailbox->max_polls = max_polls;
    mailbox->next_job_id = first_job_id & HEADER_JOB_MASK;
    if (mailbox->next_job_id == 0u)
        mailbox->next_job_id = 1u;
    mailbox->cancel = NULL;
    mailbox->cancel_ctx = NULL;
    mailbox->last_command = 0u;
    mailbox->first_error_command = 0u;
    mailbox->first_error_code = 0u;
}

void sb_sdm_mailbox_set_cancel(sb_sdm_mailbox_t *mailbox,
                               sb_sdm_mailbox_cancel_fn cancel,
                               void *cancel_ctx)
{
    if (mailbox == NULL)
        return;
    mailbox->cancel = cancel;
    mailbox->cancel_ctx = cancel_ctx;
}

sb_sdm_mailbox_status_t sb_sdm_mailbox_command_mode(
    sb_sdm_mailbox_t *mailbox,
    uint16_t command,
    sb_sdm_mailbox_mode_t mode,
    const uint32_t *request_words,
    size_t request_word_count,
    uint32_t *response_words,
    size_t response_capacity_words,
    size_t *response_word_count)
{
    uint32_t response_header;
    uint32_t flags;
    uint32_t command_header;
    unsigned response_error;
    size_t response_length;
    uint8_t response_job;
    uint8_t job;
    int wait_status;

    if (response_word_count != NULL)
        *response_word_count = 0;
    if (response_words != NULL)
        secure_clear(response_words,
                     response_capacity_words * sizeof *response_words);

    if (mailbox == NULL || mailbox->read32 == NULL ||
        mailbox->write32 == NULL || mailbox->max_polls == 0u ||
        response_word_count == NULL || command > 0x7ffu ||
        (mode != SB_SDM_MAILBOX_DIRECT &&
         mode != SB_SDM_MAILBOX_INDIRECT) ||
        request_word_count > SB_SDM_MBOX_MAX_WORDS ||
        (request_word_count != 0u && request_words == NULL) ||
        (response_capacity_words != 0u && response_words == NULL))
        return SB_SDM_MAILBOX_ARGUMENT;

    mailbox->last_command = command;
    wait_status = wait_command_space(mailbox);
    if (wait_status == WAIT_CANCELLED)
        return fail_response(SB_SDM_MAILBOX_CANCELLED, response_words,
                             response_capacity_words, response_word_count);
    if (wait_status != 0)
        return fail_response(SB_SDM_MAILBOX_TIMEOUT, response_words,
                             response_capacity_words, response_word_count);

    job = allocate_job_id(mailbox);
    command_header = ((uint32_t)job << HEADER_JOB_SHIFT) |
                     ((uint32_t)request_word_count << HEADER_LENGTH_SHIFT) |
                     ((uint32_t)mode << HEADER_INDIRECT_SHIFT) |
                     command;
    if (cancelled(mailbox))
        return fail_response(SB_SDM_MAILBOX_CANCELLED, response_words,
                             response_capacity_words, response_word_count);
    mailbox->write32(mailbox->io_ctx,
                     request_word_count == 0u ? SB_SDM_MBOX_COMMAND_EOP :
                                                SB_SDM_MBOX_COMMAND_DATA,
                     command_header);

    for (size_t i = 0; i < request_word_count; i++) {
        wait_status = wait_command_space(mailbox);
        if (wait_status == WAIT_CANCELLED)
            return fail_response(SB_SDM_MAILBOX_CANCELLED, response_words,
                                 response_capacity_words,
                                 response_word_count);
        if (wait_status != 0)
            return fail_response(SB_SDM_MAILBOX_TIMEOUT, response_words,
                                 response_capacity_words,
                                 response_word_count);
        mailbox->write32(mailbox->io_ctx,
                         i + 1u == request_word_count ?
                         SB_SDM_MBOX_COMMAND_EOP : SB_SDM_MBOX_COMMAND_DATA,
                         request_words[i]);
    }

    wait_status = pop_response_word(mailbox, &response_header, &flags);
    if (wait_status == WAIT_CANCELLED)
        return fail_response(SB_SDM_MAILBOX_CANCELLED, response_words,
                             response_capacity_words, response_word_count);
    if (wait_status != 0)
        return fail_response(SB_SDM_MAILBOX_TIMEOUT, response_words,
                             response_capacity_words, response_word_count);

    response_error = response_header & HEADER_ERROR_MASK;
    response_length = (response_header >> HEADER_LENGTH_SHIFT) &
                      SB_SDM_MBOX_MAX_WORDS;
    response_job = (uint8_t)((response_header >> HEADER_JOB_SHIFT) &
                             HEADER_JOB_MASK);

    if ((flags & RESPONSE_SOP) == 0u ||
        ((response_length == 0u) != ((flags & RESPONSE_EOP) != 0u))) {
        if ((flags & RESPONSE_EOP) == 0u)
            if (drain_to_eop(mailbox) == WAIT_CANCELLED)
                return fail_response(SB_SDM_MAILBOX_CANCELLED,
                                     response_words,
                                     response_capacity_words,
                                     response_word_count);
        return fail_response(SB_SDM_MAILBOX_FRAMING, response_words,
                             response_capacity_words, response_word_count);
    }
    if (response_error != 0u) {
        /* Do not attribute an error from another transaction to this command.
         * Retain the first error across cleanup commands for diagnosis. */
        if (response_job == job && mailbox->first_error_code == 0u) {
            mailbox->first_error_command = command;
            mailbox->first_error_code = (uint16_t)response_error;
        }
        if ((flags & RESPONSE_EOP) == 0u)
            if (drain_to_eop(mailbox) == WAIT_CANCELLED)
                return fail_response(SB_SDM_MAILBOX_CANCELLED,
                                     response_words,
                                     response_capacity_words,
                                     response_word_count);
        return fail_response(SB_SDM_MAILBOX_RESPONSE_ERROR, response_words,
                             response_capacity_words, response_word_count);
    }
    if (response_job != job) {
        if ((flags & RESPONSE_EOP) == 0u)
            if (drain_to_eop(mailbox) == WAIT_CANCELLED)
                return fail_response(SB_SDM_MAILBOX_CANCELLED,
                                     response_words,
                                     response_capacity_words,
                                     response_word_count);
        return fail_response(SB_SDM_MAILBOX_WRONG_JOB, response_words,
                             response_capacity_words, response_word_count);
    }
    if (response_length > response_capacity_words) {
        if ((flags & RESPONSE_EOP) == 0u)
            if (drain_to_eop(mailbox) == WAIT_CANCELLED)
                return fail_response(SB_SDM_MAILBOX_CANCELLED,
                                     response_words,
                                     response_capacity_words,
                                     response_word_count);
        return fail_response(SB_SDM_MAILBOX_CAPACITY, response_words,
                             response_capacity_words, response_word_count);
    }

    for (size_t i = 0; i < response_length; i++) {
        uint32_t word;
        uint32_t expected_eop = i + 1u == response_length ?
                                RESPONSE_EOP : 0u;
        wait_status = pop_response_word(mailbox, &word, &flags);
        if (wait_status == WAIT_CANCELLED)
            return fail_response(SB_SDM_MAILBOX_CANCELLED, response_words,
                                 response_capacity_words,
                                 response_word_count);
        if (wait_status != 0)
            return fail_response(SB_SDM_MAILBOX_TIMEOUT, response_words,
                                 response_capacity_words,
                                 response_word_count);
        response_words[i] = word;
        if ((flags & RESPONSE_SOP) != 0u ||
            (flags & RESPONSE_EOP) != expected_eop) {
            if ((flags & RESPONSE_EOP) == 0u)
                if (drain_to_eop(mailbox) == WAIT_CANCELLED)
                    return fail_response(SB_SDM_MAILBOX_CANCELLED,
                                         response_words,
                                         response_capacity_words,
                                         response_word_count);
            return fail_response(SB_SDM_MAILBOX_FRAMING, response_words,
                                 response_capacity_words,
                                 response_word_count);
        }
    }

    *response_word_count = response_length;
    return SB_SDM_MAILBOX_OK;
}

sb_sdm_mailbox_status_t sb_sdm_mailbox_command(
    sb_sdm_mailbox_t *mailbox,
    uint16_t command,
    const uint32_t *request_words,
    size_t request_word_count,
    uint32_t *response_words,
    size_t response_capacity_words,
    size_t *response_word_count)
{
    return sb_sdm_mailbox_command_mode(
        mailbox, command, SB_SDM_MAILBOX_DIRECT,
        request_words, request_word_count,
        response_words, response_capacity_words, response_word_count);
}
