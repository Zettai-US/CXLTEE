/* cc_attest.h — GET_MEASUREMENTS: the join between the CC session and the
 * GPU-Verifier (WS-6a meets WS-1).
 *
 * Attestation runs *inside* the established session. The requester issues an
 * SPDM GET_MEASUREMENTS carrying a nonce it chose; the GPU answers with a
 * signed MEASUREMENTS response. The evidence the verifier consumes is the
 * concatenation of both:
 *
 *     evidence = [ 37-byte GET_MEASUREMENTS request ][ MEASUREMENTS response ]
 *
 * That framing is not incidental — the signature covers it, so the request
 * (and therefore our nonce) is inside the signed region. Replaying an old
 * report fails because the nonce will not match the one we just issued.
 *
 * This module is deliberately transport-agnostic: it builds the request and
 * assembles the evidence, and the caller carries the bytes (over the secured
 * records of cc_spdm_record.h, or over any other courier). Two benefits: no
 * large scratch buffers on a small stack, and the same code works whether the
 * host, the Rocket, or a test harness is doing the carrying.
 *
 * Freestanding: no allocation, no libc, no globals.
 */
#ifndef CC_ATTEST_H
#define CC_ATTEST_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"

#define CC_ATTEST_REQ_LEN     37    /* SPDM GET_MEASUREMENTS request */
#define CC_ATTEST_NONCE_LEN   32

/* SPDM request/response codes (DSP0274). */
#define CC_SPDM_GET_MEASUREMENTS 0xE0
#define CC_SPDM_MEASUREMENTS     0x60
#define CC_SPDM_ERROR            0x7F

/* Param1 attributes: bit 0 asks the responder to sign the response. */
#define CC_MEAS_ATTR_SIGNED   0x01
/* Param2 operation: request every measurement block. */
#define CC_MEAS_OP_ALL_BLOCKS 0xFF

/* Request layout: version | 0xE0 | Param1 | Param2 | nonce(32) | slot. */
#define CC_ATTEST_REQ_NONCE_OFF 4
#define CC_ATTEST_REQ_SLOT_OFF  36

/* Build the 37-byte GET_MEASUREMENTS request.
 * `spdm_version` is the on-wire version byte (0x11 for SPDM 1.1).
 * `nonce` must be freshly generated — it is the anti-replay binding, so it
 * must come from a real entropy source (on the Rocket: the SDM TRNG). */
cc_status_t cc_attest_build_request(uint8_t spdm_version, uint8_t slot_id,
                                    const uint8_t nonce[CC_ATTEST_NONCE_LEN],
                                    uint8_t out[CC_ATTEST_REQ_LEN]);

/* Sanity-check a MEASUREMENTS response before assembling evidence: confirms it
 * is a MEASUREMENTS (not an SPDM ERROR) at the expected version. Full parsing
 * and all security checks belong to the verifier — this only avoids handing it
 * something that is obviously not a report. */
cc_status_t cc_attest_check_response(const uint8_t *resp, size_t resp_len,
                                     uint8_t spdm_version);

/* Assemble evidence = request || response for the verifier.
 * `*out_len` is the buffer capacity on entry, the evidence length on return. */
cc_status_t cc_attest_assemble(const uint8_t req[CC_ATTEST_REQ_LEN],
                               const uint8_t *resp, size_t resp_len,
                               uint8_t *out, size_t *out_len);

#endif /* CC_ATTEST_H */
