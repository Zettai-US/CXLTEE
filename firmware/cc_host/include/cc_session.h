/* cc_session.h — the SPDM requester: one call from "nothing" to a keyed,
 * attested GPU session. This is the top of the CC-host stack.
 *
 *   cc_session_open()      GET_VERSION … KEY_EXCHANGE/FINISH  -> keyed session
 *   cc_session_attest()    GET_MEASUREMENTS inside it -> evidence for gv_verify()
 *   cc_session_cc_keys()   exportMasterKey -> NVIDIA CC copy-engine keys
 *   cc_session_close()     wipe everything
 *
 * The ordering is the security argument. Keys exist before attestation, so the
 * report is fetched over a channel bound to those keys; and the CC data-path
 * keys are derived from the same session, so a GPU that fails verification
 * never has keys installed for it. Admission is therefore not a policy check
 * bolted on afterwards — it is the only path to a usable key.
 *
 * Everything that touches hardware goes through cc_platform.h. This module is
 * pure protocol and is exercised end-to-end on a host by supplying a loopback
 * platform, which is how its KATs run.
 *
 * Freestanding: no allocation, no globals. The session object is large enough
 * to hold a certificate chain, so callers own its storage (typically static).
 */
#ifndef CC_SESSION_H
#define CC_SESSION_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"
#include "cc_platform.h"
#include "cc_spdm_msg.h"
#include "cc_spdm_kdf.h"
#include "cc_spdm_record.h"
#include "cc_spdm_transcript.h"
#include "cc_ecdhe.h"
#include "cc_kdf.h"
#include "cc_attest.h"

/* Largest certificate chain we will accept from a responder. NVIDIA's device
 * chain is ~5 certs; this bounds the buffer without allocation. */
#ifndef CC_SESSION_MAX_CERT_CHAIN
#define CC_SESSION_MAX_CERT_CHAIN 4096
#endif

/* Largest single SPDM application message (handshake message, or the payload
 * inside a secured record). The real driver's attestation report is ~4.1 KB,
 * so 4096 is the practical floor. */
#ifndef CC_SESSION_MAX_MSG
#define CC_SESSION_MAX_MSG 4096
#endif

/* A secured record adds a header, the length field, and a tag around the
 * payload, so the working buffers must be larger than the message they carry. */
#define CC_SESSION_REC_OVERHEAD 64
#define CC_SESSION_BUF_LEN (CC_SESSION_MAX_MSG + CC_SESSION_REC_OVERHEAD)

typedef enum {
    CC_SESSION_RESET = 0,      /* nothing negotiated */
    CC_SESSION_NEGOTIATED,     /* version/caps/algorithms agreed */
    CC_SESSION_HANDSHAKING,    /* KEY_EXCHANGE done, handshake keys live */
    CC_SESSION_ESTABLISHED,    /* FINISH verified, data keys live */
    CC_SESSION_FAILED          /* terminal: any failure lands here */
} cc_session_state_t;

typedef struct {
    const cc_platform_t *plat;
    cc_session_state_t   state;

    cc_spdm_conn_t       conn;         /* negotiated version + algorithms */
    cc_hash_t            hash;
    size_t               hash_len;
    uint16_t             spdm_version; /* bin_str form, e.g. 0x1100 */

    cc_spdm_transcript_t transcript;
    cc_spdm_secrets_t    secrets;
    cc_spdm_record_ctx_t records;

    uint32_t             session_id;   /* (rsp<<16)|req, as SPDM composes it */
    uint16_t             req_session_id;

    /* Deferred certificate-to-session binding. KEY_EXCHANGE_RSP is received
     * before the caller has validated and extracted the responder's leaf key,
     * so retain exactly the SPDM 1.1 signature input and signature until
     * cc_session_authenticate_peer_p384() verifies them. */
    uint8_t              key_exchange_sig_hash[CC_HASH_MAX_SIZE];
    size_t               key_exchange_sig_hash_len;
    uint8_t              key_exchange_signature[96];
    size_t               key_exchange_signature_len;
    uint8_t              peer_authenticated;

    /* Fabric-KDF state (hardened custody path, cc_platform.h §5). Deliberately
     * NOT key material: `seeded` records that the export master secret has been
     * handed to fabric, and `generation` mirrors the ratchet counter so firmware
     * can require it to advance monotonically. A stale generation means the
     * fabric reused a key, which with GCM risks IV/key reuse, so it fails
     * closed. Both are safe to read by anyone — that is the point. */
    uint8_t              fabric_kdf_seeded;
    uint32_t             fabric_kdf_generation;

    /* The responder's certificate chain, as received. Handed to the verifier;
     * this module authenticates the handshake, it does not judge the chain. */
    uint8_t  cert_chain[CC_SESSION_MAX_CERT_CHAIN];
    size_t   cert_chain_len;

    /* Message scratch. Deliberately here rather than on the stack: the Rocket
     * has no heap and a shallow stack, so the whole memory cost of a session
     * is sizeof(cc_session_t) — one number, visible to the integrator, instead
     * of 8 KB frames appearing deep inside the handshake. */
    uint8_t  msgbuf[CC_SESSION_BUF_LEN];
    uint8_t  rspbuf[CC_SESSION_BUF_LEN];
} cc_session_t;

/* ---- lifecycle --------------------------------------------------------- */

/* Bind a session to a platform. Fails if the platform table is incomplete. */
cc_status_t cc_session_init(cc_session_t *s, const cc_platform_t *plat);

/* Run the full handshake to an established session.
 *   `spdm_version`  on-wire version byte to negotiate (0x11 for SPDM 1.1)
 *   `base_hash_algo` CC_SPDM_HASH_SHA_256 or _384; SHA-256 yields the 32-byte
 *                    exportMasterKey the NVIDIA CC schedule expects
 *   `slot_id`        responder certificate slot to use
 * On any failure the session moves to CC_SESSION_FAILED and all key material
 * is wiped before returning. */
cc_status_t cc_session_open(cc_session_t *s, uint8_t spdm_version,
                            uint32_t base_hash_algo, uint8_t slot_id);

/* Fetch a signed attestation report over the established session.
 * Generates a fresh nonce from platform entropy, issues GET_MEASUREMENTS as a
 * secured record, and assembles `request‖response` evidence for gv_verify().
 * The nonce is returned so the caller can pin it in the verifier policy. */
cc_status_t cc_session_attest(cc_session_t *s, uint8_t slot_id,
                              uint8_t nonce_out[CC_ATTEST_NONCE_LEN],
                              uint8_t *evidence, size_t *evidence_len);

/* Copy out the responder's certificate chain (for the verifier). */
cc_status_t cc_session_cert_chain(const cc_session_t *s,
                                  const uint8_t **chain, size_t *len);

/* Bind the established SPDM 1.1 session to the already trust-validated
 * responder certificate leaf. `public_key` is the SEC1 uncompressed P-384
 * point (0x04 || X || Y, 97 bytes). This verifies KEY_EXCHANGE_RSP.Signature;
 * no application traffic or CC data-path key release is permitted before it
 * succeeds. A verification failure terminally wipes the session. */
cc_status_t cc_session_authenticate_peer_p384(cc_session_t *s,
                                              const uint8_t *public_key,
                                              size_t public_key_len);

/* Derive the NVIDIA CC copy-engine keys for one channel from this session's
 * export master secret and install them into fabric key slots.
 *
 * The keys are NEVER returned: bulk crypto runs in fabric at line rate, the
 * Rocket only orchestrates, and a key firmware never holds cannot leak from it
 * (Inv-B). There is deliberately no variant that hands them back.
 *
 * TWO CUSTODY MODELS, chosen automatically by what the platform provides:
 *
 *   fabric KDF present (cc_platform_has_fabric_kdf) — HARDENED. The ratchet
 *     lives in fabric; firmware hands over the export master secret once and
 *     thereafter only commands "advance and derive". It holds no seed and no
 *     key at any instant. `ratchet` is unused and SHOULD be NULL.
 *
 *   otherwise — software ratchet. Keys still go only into fabric slots, but
 *     `*ratchet` holds seed_n for the session's lifetime, and seed_n yields
 *     every FUTURE h2d/d2h key. The forward ratchet protects past keys only,
 *     so this is strictly weaker; `ratchet` is then REQUIRED.
 *
 * Use cc_platform_has_fabric_kdf() if you need to assert which one is in force
 * rather than assume the stronger.
 *
 * Call ONLY after the GPU has been verified: this is the moment the design's
 * admission rule is enforced, and it is the caller's job not to reach it with
 * a REJECTED verdict. */
cc_status_t cc_session_cc_keys(cc_session_t *s,
                               cc_keyseed_t *ratchet,
                               unsigned h2d_slot, unsigned d2h_slot);

/* Send an application message over the established session and receive the
 * reply, both as secured records. This is the general-purpose path the GSP RPC
 * layer will sit on. */
cc_status_t cc_session_exchange(cc_session_t *s,
                                const uint8_t *req, size_t req_len,
                                uint8_t *resp, size_t *resp_len);

/* Wipe every secret. Safe to call in any state. */
void cc_session_close(cc_session_t *s);

/* Current state, for diagnostics and for the admission FSM. */
cc_session_state_t cc_session_state(const cc_session_t *s);

#endif /* CC_SESSION_H */
