/* cc_responder.h — the SPDM Responder: this device being attested (WS-2, DSM).
 *
 * The mirror of cc_session.h. Where the requester proves the GPU is trustworthy
 * to us, this proves WE are trustworthy to a peer — the TD attesting the FPGA.
 * Without it "three trusted dies" is asserted rather than established, because
 * nobody has a cryptographic basis to trust our device; with it, claim C1 has a
 * mechanism behind it.
 *
 * It costs far less than a second protocol stack: the transcript rules, key
 * schedule, ECDHE and secured-record framing are direction-agnostic and already
 * validated against DMTF libspdm. This module is the state machine and the
 * response encoders on top of them.
 *
 *   cc_responder_handle()  one request in, one response out
 *   cc_responder_export_master_key()  the session root, once ESTABLISHED
 *
 * Message-driven rather than call-driven, which is what the Rocket wants: the
 * mailbox hands us bytes, we hand bytes back, and there is no thread of control
 * to park.
 *
 * Requires `cc_platform_t::sign` — the device identity key lives in the
 * SDM/fabric, never in firmware.
 *
 * Freestanding: no allocation, no globals.
 */
#ifndef CC_RESPONDER_H
#define CC_RESPONDER_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"
#include "cc_platform.h"
#include "cc_spdm_msg.h"
#include "cc_spdm_kdf.h"
#include "cc_spdm_record.h"
#include "cc_spdm_transcript.h"
#include "cc_ecdhe.h"

#ifndef CC_RESPONDER_MAX_MSG
#define CC_RESPONDER_MAX_MSG 4096
#endif
#define CC_RESPONDER_BUF_LEN (CC_RESPONDER_MAX_MSG + 64)

typedef enum {
    CC_RSP_RESET = 0,       /* nothing negotiated */
    CC_RSP_NEGOTIATED,      /* VCA complete */
    CC_RSP_HANDSHAKING,     /* KEY_EXCHANGE_RSP sent, handshake keys live */
    CC_RSP_ESTABLISHED,     /* FINISH verified, data keys live */
    CC_RSP_FAILED
} cc_responder_state_t;

typedef struct {
    const cc_platform_t *plat;
    cc_responder_state_t state;

    uint8_t   version;              /* on-wire SPDM version we speak */
    cc_hash_t hash;
    size_t    hash_len;
    uint16_t  spdm_version;         /* bin_str form */

    cc_spdm_transcript_t transcript;
    cc_spdm_secrets_t    secrets;
    cc_spdm_record_ctx_t records;    /* data keys, once established */
    cc_spdm_record_ctx_t hs_records; /* handshake keys, for FINISH_RSP */
    cc_ecdhe_keypair_t   kp;

    uint32_t session_id;
    uint16_t req_session_id;
    uint16_t rsp_session_id;

    /* Our certificate chain, in SPDM chain format, supplied by the integrator
     * (baked into the authenticated bitstream). */
    const uint8_t *cert_chain;
    size_t         cert_chain_len;
    size_t         cert_sent;

    uint8_t scratch[CC_RESPONDER_BUF_LEN];
} cc_responder_t;

/* Bind a responder to a platform and its certificate chain. `plat->sign` must
 * be present: a responder that cannot sign cannot be attested. */
cc_status_t cc_responder_init(cc_responder_t *r, const cc_platform_t *plat,
                              uint8_t spdm_version, uint32_t base_hash_algo,
                              const uint8_t *cert_chain, size_t cert_chain_len);

/* Handle one request and produce one response. Handles both plain handshake
 * messages and (once keyed) secured records, choosing by session state.
 * On protocol failure it emits a well-formed SPDM ERROR rather than nothing,
 * because a silent responder is indistinguishable from a dead one. */
cc_status_t cc_responder_handle(cc_responder_t *r,
                                const uint8_t *req, size_t req_len,
                                uint8_t *rsp, size_t *rsp_len);

/* The session root, valid only in CC_RSP_ESTABLISHED. */
cc_status_t cc_responder_export_master_key(const cc_responder_t *r,
                                           uint8_t *out, size_t out_len);

cc_responder_state_t cc_responder_state(const cc_responder_t *r);
void cc_responder_close(cc_responder_t *r);

#endif /* CC_RESPONDER_H */
