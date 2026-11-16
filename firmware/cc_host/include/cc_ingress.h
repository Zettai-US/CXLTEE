#ifndef CXLTEE_CC_INGRESS_H
#define CXLTEE_CC_INGRESS_H
#include "cc_session.h"
#include "cc_responder.h"

enum { CC_INGRESS_HEADER_BYTES = 128, CC_INGRESS_PAGE_BYTES = 4096,
       CC_INGRESS_RECORD_BYTES = 4352 };

/* The existing FPGA CXLTC001 decoder uses a fixed nonce. Each record MUST
 * therefore have an independent K1. Derivation binds the authenticated SPDM
 * exporter, session ID, monotonically consumed reservation and entire trusted
 * header. This is distinct from the older session-wide producer-vault key.
 * Header is a private catalog value, never selected from untrusted storage.
 * No change to the CXLTC001 RTL wire format is required. */
int cc_ingress_header_valid(const uint8_t header[CC_INGRESS_HEADER_BYTES]);
cc_status_t cc_responder_ingress_key(const cc_responder_t *, uint64_t reservation,
    const uint8_t header[CC_INGRESS_HEADER_BYTES], uint8_t key[32]);

/* TD-only seal into a PRIVATE record. Publish ciphertext only after success.
 * One owner, serialized with SPDM/RM. All inputs/output and session/platform
 * are disjoint; caller owns the full stated extents. No private pointer or key
 * is accepted from a host courier. The reservation is burned before crypto;
 * success, failed publication, or ambiguous GPU execution cannot reuse it.
 * Do not copy/restore session state. Cache an already sealed record if needed;
 * never reseal or resubmit an ambiguously consumed native reservation.
 * The runtime independently enforces its native reservation high-water mark.
 * This encrypts ingress only: it proves neither FPGA processing nor GPU DMA. */
cc_status_t cc_session_seal_ingress(cc_session_t *, uint64_t reservation,
    const uint8_t header[CC_INGRESS_HEADER_BYTES],
    const uint8_t plaintext[CC_INGRESS_PAGE_BYTES],
    uint8_t record[CC_INGRESS_RECORD_BYTES]);
#endif
