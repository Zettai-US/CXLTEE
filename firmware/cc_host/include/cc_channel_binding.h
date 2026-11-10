#ifndef CC_CHANNEL_BINDING_H
#define CC_CHANNEL_BINDING_H
#include "cc_session.h"
#include "cc_responder.h"

#define CC_TD_BINDING_LEN 48

/* Derive a public binding to the actual private SPDM 1.1/SHA384 session.
 * No caller-provided exporter, transcript or session identifier is accepted.
 * Requester requires ESTABLISHED plus a verified responder handshake signature;
 * the leaf key must already be independently trusted by its caller.
 * Responder ESTABLISHED DOES NOT authenticate the TD requester: complete TD
 * proof/policy/possession admission remains mandatory before any key delivery.
 *
 * Binding = HKDF-Expand-SHA384(export_master_secret[48],
 *   "CXLTEE TD SPDM binding v1\0" || LE16(48) || LE16(0x1100) ||
 *   LE32(SPDM_SHA384_id=2) || LE32(session_id) || TH2[48], 48).
 * Profile includes P384 and AES256GCM. TH2 is through FINISH_RSP; application
 * record counters do not change it. Input state must remain private, immutable
 * and serialized during this call. No allocation or callbacks occur here.
 *
 * NULL output/overlap with session, platform table or responder's borrowed
 * certificate chain returns without writes (overlap: CC_ERR_UNSUPPORTED).
 * Other errors clear 48 output bytes. The input state is never modified.
 * Transient exporter bytes are wiped; runtime must also scrub retired crypto
 * stack frames. No GPU key is derived/installed or returned by these APIs. */
cc_status_t cc_session_td_binding(const cc_session_t *session,uint8_t out[CC_TD_BINDING_LEN]);
cc_status_t cc_responder_td_binding(const cc_responder_t *responder,uint8_t out[CC_TD_BINDING_LEN]);
#endif
