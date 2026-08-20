#ifndef CXLTEE_SB_SDM_SPDM_TRANSPORT_H
#define CXLTEE_SB_SDM_SPDM_TRANSPORT_H

#include "sb_sdm_mailbox.h"

#include <stddef.h>
#include <stdint.h>

#define SB_SDM_SPDM_MCTP_COMMAND       0x194u
#define SB_SDM_SPDM_MCTP_HEADER_BYTES  4u
#define SB_SDM_SPDM_MAX_MESSAGE_BYTES  4092u
#define SB_SDM_SPDM_BUFFER_WORDS       1024u

typedef enum {
    SB_SDM_SPDM_OK = 0,
    SB_SDM_SPDM_ARGUMENT,
    SB_SDM_SPDM_MAILBOX,
    SB_SDM_SPDM_FRAMING,
    SB_SDM_SPDM_CAPACITY
} sb_sdm_spdm_status_t;

/*
 * Caller-owned transport state.  The scratch arrays are deliberately not on
 * the Rocket stack: certificate and measurement responses can approach the
 * negotiated SPDM message limit.
 */
typedef struct {
    sb_sdm_mailbox_t *mailbox;
    uint32_t request_words[SB_SDM_SPDM_BUFFER_WORDS];
    uint32_t response_words[SB_SDM_SPDM_BUFFER_WORDS];
} sb_sdm_spdm_transport_t;

void sb_sdm_spdm_transport_init(sb_sdm_spdm_transport_t *transport,
                                sb_sdm_mailbox_t *mailbox);

/*
 * Carry one unsecured SPDM message through the Agilex SDM MCTP command.
 *
 * On entry, *response_length is the response capacity.  On success it is the
 * raw SPDM byte count after the four-byte Altera MCTP wrapper.  The count is
 * word-rounded because command 0x194 reports words, not the responder's
 * original byte count; the SPDM message parser owns removal of protocol-level
 * padding.  On every failure, the caller-visible output is cleared and its
 * length becomes zero.
 */
sb_sdm_spdm_status_t sb_sdm_spdm_send_recv(
    sb_sdm_spdm_transport_t *transport,
    const uint8_t *request,
    size_t request_length,
    uint8_t *response,
    size_t *response_length);

#endif
