#ifndef CXLTEE_SB_SDM_MAILBOX_H
#define CXLTEE_SB_SDM_MAILBOX_H

#include <stddef.h>
#include <stdint.h>

#define SB_SDM_MBOX_COMMAND_DATA   0x00u
#define SB_SDM_MBOX_COMMAND_EOP    0x04u
#define SB_SDM_MBOX_COMMAND_SPACE  0x08u
#define SB_SDM_MBOX_RESPONSE_DATA  0x14u
#define SB_SDM_MBOX_RESPONSE_FILL  0x18u

#define SB_SDM_MBOX_MAX_WORDS      0x7ffu

typedef uint32_t (*sb_sdm_mailbox_read32_fn)(void *ctx, uint32_t offset);
typedef void (*sb_sdm_mailbox_write32_fn)(void *ctx, uint32_t offset,
                                          uint32_t value);
typedef int (*sb_sdm_mailbox_cancel_fn)(void *ctx);

typedef struct {
    sb_sdm_mailbox_read32_fn read32;
    sb_sdm_mailbox_write32_fn write32;
    void *io_ctx;
    uint32_t max_polls;
    uint8_t next_job_id;
    sb_sdm_mailbox_cancel_fn cancel;
    void *cancel_ctx;
    /* Public diagnostics only: no command payload, key or certificate data. */
    uint16_t last_command;
    uint16_t first_error_command;
    uint16_t first_error_code;
} sb_sdm_mailbox_t;

typedef enum {
    SB_SDM_MAILBOX_OK = 0,
    SB_SDM_MAILBOX_ARGUMENT,
    SB_SDM_MAILBOX_TIMEOUT,
    SB_SDM_MAILBOX_FRAMING,
    SB_SDM_MAILBOX_RESPONSE_ERROR,
    SB_SDM_MAILBOX_WRONG_JOB,
    SB_SDM_MAILBOX_CAPACITY,
    SB_SDM_MAILBOX_CANCELLED
} sb_sdm_mailbox_status_t;

typedef enum {
    SB_SDM_MAILBOX_DIRECT = 0,
    SB_SDM_MAILBOX_INDIRECT = 1
} sb_sdm_mailbox_mode_t;

void sb_sdm_mailbox_init(sb_sdm_mailbox_t *mailbox,
                         sb_sdm_mailbox_read32_fn read32,
                         sb_sdm_mailbox_write32_fn write32,
                         void *io_ctx,
                         uint32_t max_polls,
                         uint8_t first_job_id);
void sb_sdm_mailbox_set_cancel(sb_sdm_mailbox_t *mailbox,
                               sb_sdm_mailbox_cancel_fn cancel,
                               void *cancel_ctx);

/* Execute one direct or indirect SDM command and consume exactly one framed
 * response. Indirect mode is the documented header bit used by FCS key import;
 * the request words remain the exact SDM command payload. */
sb_sdm_mailbox_status_t sb_sdm_mailbox_command_mode(
    sb_sdm_mailbox_t *mailbox,
    uint16_t command,
    sb_sdm_mailbox_mode_t mode,
    const uint32_t *request_words,
    size_t request_word_count,
    uint32_t *response_words,
    size_t response_capacity_words,
    size_t *response_word_count);

/* Compatibility wrapper for the overwhelmingly common direct command. */
sb_sdm_mailbox_status_t sb_sdm_mailbox_command(
    sb_sdm_mailbox_t *mailbox,
    uint16_t command,
    const uint32_t *request_words,
    size_t request_word_count,
    uint32_t *response_words,
    size_t response_capacity_words,
    size_t *response_word_count);

#endif
