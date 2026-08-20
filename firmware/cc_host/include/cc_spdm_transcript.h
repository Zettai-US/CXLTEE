/* cc_spdm_transcript.h — the SPDM handshake transcript (TH1 / TH2).
 *
 * Session keys are bound to the exact handshake that produced them by hashing
 * a running transcript. Two snapshots matter:
 *
 *   TH1 = H( VCA || [DIGESTS] || H(cert_chain) || message_k-through-Signature )
 *   TH2 = H( ...the same, plus ResponderVerifyData, then all of FINISH/FINISH_RSP )
 *
 * where VCA is GET_VERSION‖VERSION‖GET_CAPABILITIES‖CAPABILITIES‖
 * NEGOTIATE_ALGORITHMS‖ALGORITHMS. Note the certificate chain enters as its
 * **hash**, not raw — a detail that silently produces wrong-but-plausible keys
 * if missed, which is why this module exists instead of open-coded hashing.
 *
 * Implementation note: this keeps a single running hash rather than buffering
 * the transcript, because TH2 extends TH1 and a snapshot never disturbs the
 * state. That matters on the Rocket — a handshake with a certificate chain
 * would otherwise mean kilobytes of buffer.
 *
 * Append order is the caller's responsibility and is exactly libspdm's; see
 * cc_session.c, which is the one place that drives it.
 *
 * Contract source: libspdm 3.5.0 inside NVIDIA open-gpu-kernel-modules
 * (read-only reference) — libspdm_calculate_th1_hash / th2_hash and the
 * requester's append_message_k / append_message_f ordering.
 *
 * Freestanding: no allocation, no libc, no globals.
 */
#ifndef CC_SPDM_TRANSCRIPT_H
#define CC_SPDM_TRANSCRIPT_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"
#include "cc_hkdf.h"

/* Opaque storage for the running hash context. Sized for the largest backend
 * context and checked with a static assertion in the .c, so the public header
 * stays free of crypto-library types. */
#define CC_TRANSCRIPT_CTX_WORDS 48

typedef struct {
    cc_hash_t hash;
    int       started;
    uint64_t  opaque[CC_TRANSCRIPT_CTX_WORDS];   /* 8-byte aligned by type */
} cc_spdm_transcript_t;

/* Begin an empty transcript for the negotiated session hash. */
cc_status_t cc_transcript_init(cc_spdm_transcript_t *t, cc_hash_t hash);

/* Append raw message bytes, exactly as they appeared on the wire. */
cc_status_t cc_transcript_append(cc_spdm_transcript_t *t,
                                 const uint8_t *data, size_t len);

/* Append H(cert_chain) — the certificate chain contributes hashed, not raw. */
cc_status_t cc_transcript_append_cert_chain(cc_spdm_transcript_t *t,
                                            const uint8_t *cert_chain, size_t len);

/* Snapshot the transcript hash so far (TH1, then later TH2). Does not disturb
 * the running state, so it may be called as often as needed.
 * `out` receives cc_hash_size(hash) bytes. */
cc_status_t cc_transcript_hash(const cc_spdm_transcript_t *t, uint8_t *out);

/* Wipe the transcript state. */
void cc_transcript_wipe(cc_spdm_transcript_t *t);

#endif /* CC_SPDM_TRANSCRIPT_H */
