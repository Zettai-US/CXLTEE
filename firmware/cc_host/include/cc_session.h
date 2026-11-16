/* cc_session.h — the SPDM requester: one call from "nothing" to a keyed,
 * attested GPU session. This is the top of the CC-host stack.
 *
 *   cc_session_open()      GET_VERSION … KEY_EXCHANGE/FINISH  -> keyed session
 *   cc_session_attest()    GET_MEASUREMENTS inside it -> evidence for gv_verify()
 *   cc_session_cc_keys()   exportMasterKey -> NVIDIA CC copy-engine keys
 *   cc_session_install_initial_keys_in_firmware() explicit C-custody boot path
 *   cc_session_init_firmware() / cc_session_rm_*() persistent private RM custody
 *   cc_session_close()     wipe session storage (hardware scrub is separate)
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
#include "cc_rm_state.h"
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

typedef enum {
    CC_CUSTODY_FABRIC = 0,
    CC_CUSTODY_FIRMWARE = 1
} cc_custody_t;

typedef struct {
    const cc_platform_t *plat;
    cc_plat_spdm_send_recv_fn spdm_transport;
    void *spdm_transport_ctx;
    cc_session_state_t   state;
    cc_custody_t         custody;

    cc_spdm_conn_t       conn;         /* negotiated version + algorithms */
    cc_hash_t            hash;
    size_t               hash_len;
    uint16_t             spdm_version; /* bin_str form, e.g. 0x1100 */

    cc_spdm_transcript_t transcript;
    cc_spdm_secrets_t    secrets;
    cc_spdm_record_ctx_t records;

    uint32_t             session_id;   /* (rsp<<16)|req, as SPDM composes it */
    uint16_t             req_session_id;
    uint8_t              heartbeat_period; /* authenticated KEY_EXCHANGE_RSP */
    /* Native CXL ingress: a sealing attempt consumes its reservation forever
     * in this authenticated session, independently of RM/GPU completion. */
    uint64_t             ingress_reservation_floor;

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
    /* C custody is claimed once, either by initial-only installation (transient
     * key buffers) or by the persistent RM manager below, never both. */
    uint8_t              firmware_keys_attempted;
    cc_rm_state_t        rm; /* persistent private C-custody key manager */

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

/* Explicit production C-custody mode; requires transport, entropy and hardware
 * key installation, but no fabric KDF. It is not the legacy software fallback. */
cc_status_t cc_session_init_firmware(cc_session_t *s, const cc_platform_t *plat);

/* Select typed SPDM transport before opening this private session. RESET only;
 * close clears the selection. Once selected, every SPDM exchange uses it and
 * any callback/type/length error is terminal, with no byte-only fallback.
 * Callback/context must remain valid, private and serialized for the session;
 * callbacks must not reenter or mutate session state. The base platform's
 * mandatory services still apply. No TD/GPU authorization is supplied here. */
cc_status_t cc_session_set_spdm_transport(cc_session_t *s,
    cc_plat_spdm_send_recv_fn transport,void *context);

/* Persistent firmware-owned RM state. These are private C APIs, not a host
 * mailbox. GPU handshake authentication is checked here; GPU measurement policy
 * is the runtime's responsibility. Production TD authentication and encryption
 * MUST precede delivery of any output to RM. Callers serialize all operations.
 *
 * Start derives all globals and the CE seed from this GPU session exactly once.
 * Global rotations are per key; CE allocation/rotation consumes a single ordered
 * session ratchet. Cookies are strictly increasing firmware identifiers, not
 * reusable RM channel handles. Reads never consume a ratchet position.
 *
 * Output objects must be outside `s`; overlap returns CC_ERR_UNSUPPORTED without
 * mutation. Other errors clear a supplied output. Wipe output copies and retired
 * crypto stack frames after use. Close/SPDM failure clears all cached material;
 * hardware slots must separately be revoked and drained by the runtime.
 */
cc_status_t cc_session_rm_start(cc_session_t *s);
cc_status_t cc_session_rm_global(const cc_session_t *s, uint32_t id,
                                  cc_rm_global_material_t *out);
cc_status_t cc_session_rm_update_global(cc_session_t *s, uint32_t id,
                                         uint64_t expected_generation,
                                         cc_rm_global_material_t *out);
unsigned cc_session_rm_channel_capacity(const cc_session_t *s);
cc_status_t cc_session_rm_allocate_channel(cc_session_t *s, uint64_t cookie,
                                            uint64_t next_generation,
                                            cc_rm_channel_material_t *out);
cc_status_t cc_session_rm_channel(const cc_session_t *s, uint64_t cookie,
                                   uint64_t generation, cc_rm_channel_material_t *out);
cc_status_t cc_session_rm_rotate_channel(cc_session_t *s, uint64_t cookie,
                                          uint64_t generation, uint64_t next_generation,
                                          cc_rm_channel_material_t *out);
cc_status_t cc_session_rm_pin_channel(cc_session_t *s, uint64_t cookie, uint64_t generation);
/* Unpin only after the trusted caller establishes GPU DMA drain and FPGA revoke
 * plus idle. This API records that decision; it cannot prove hardware quiescence.
 * Never expose it as an unauthenticated command or treat a host flag as proof. */
cc_status_t cc_session_rm_unpin_channel(cc_session_t *s, uint64_t cookie, uint64_t generation);
cc_status_t cc_session_rm_retire_channel(cc_session_t *s, uint64_t cookie, uint64_t generation);

/* Run the full handshake to an established session.
 *   `spdm_version`  on-wire version byte to negotiate (0x11 for SPDM 1.1)
 *   `base_hash_algo` CC_SPDM_HASH_SHA_256 or _384. NVIDIA's reference profile
 *                    uses SHA-384; CC takes a separate 32-byte exporter prefix.
 *   `slot_id`        responder certificate slot to use
 * On any failure the session moves to CC_SESSION_FAILED and all key material
 * is wiped before returning. */
cc_status_t cc_session_open(cc_session_t *s, uint8_t spdm_version,
                            uint32_t base_hash_algo, uint8_t slot_id);

/* Validate the certificate chain BEFORE KEY_EXCHANGE, then authenticate its
 * signature BEFORE FINISH. This avoids spending certificate-validation time
 * inside the responder's established-session heartbeat interval. The trusted
 * callback must authorize the chain's leaf against its configured trust
 * policy and return its P-384 point (97 bytes); it is never a host verdict
 * hook. A certificate-backed pin must have been root/time validated first.
 * A pin does not validate a newly returned certificate chain or measurement:
 * the caller must perform those checks before authorizing application data. */
typedef cc_status_t (*cc_session_verify_chain_fn)(void *context,
    const uint8_t *chain, size_t chain_len, uint8_t public_key[97]);
cc_status_t cc_session_open_verified_p384(cc_session_t *s, uint8_t spdm_version,
    uint32_t base_hash_algo, uint8_t slot_id,
    cc_session_verify_chain_fn verify_chain, void *context);

/* Fetch a signed attestation report over the established session.
 * Generates a fresh nonce from platform entropy, issues GET_MEASUREMENTS as a
 * secured record, and assembles `request‖response` evidence for gv_verify().
 * The nonce is returned so the caller can pin it in the verifier policy. */
cc_status_t cc_session_attest(cc_session_t *s, uint8_t slot_id,
                              uint8_t nonce_out[CC_ATTEST_NONCE_LEN],
                              uint8_t *evidence, size_t *evidence_len);

/* Same secured report, bound to the trusted TD caller's exact nonce. This
 * does not authorize a GPU or replace runtime measurement-policy verification.
 * Caller owns private nonce/output storage outside the session object. */
cc_status_t cc_session_attest_nonce(cc_session_t *s, uint8_t slot_id,
    const uint8_t nonce[CC_ATTEST_NONCE_LEN], uint8_t *evidence, size_t *evidence_len);

/* Established, authenticated session maintenance. Callers serialize these with
 * every other session operation and enforce their own deadline/lease. These
 * functions perform real secured SPDM exchanges; they do not refresh TD policy
 * or establish GPU DMA drain. HEARTBEAT requires a negotiated nonzero period.
 * key_update updates the requester direction (both_directions=0) or both (1),
 * then confirms with VERIFY_NEW_KEY. It preserves the exporter and RM CE keys.
 * No automatic retry, old-key fallback or rollback after an uncertain exchange:
 * protocol, transport, entropy or authentication errors terminally erase the
 * session. The runtime must separately revoke/drain hardware on failure. */
cc_status_t cc_session_heartbeat(cc_session_t *s);
cc_status_t cc_session_key_update(cc_session_t *s, int both_directions);

/* Copy out the responder's certificate chain (for the verifier). */
cc_status_t cc_session_cert_chain(const cc_session_t *s,
                                  const uint8_t **chain, size_t *len);

/* Bind the handshaking or established SPDM 1.1 session to the trust-validated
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
 * Keys are not returned to the caller. Bulk crypto runs in fabric. This API
 * prefers fabric derivation; the separate explicit C-custody API below derives
 * transient AES keys in firmware and installs them through key_install.
 *
 * TWO CUSTODY MODELS, chosen automatically by what the platform provides:
 *
 *   fabric KDF present (cc_platform_has_fabric_kdf) — HARDENED. The ratchet
 *     lives in fabric; firmware hands over the export master secret once and
 *     thereafter only commands "advance and derive". It holds no seed and no
 *     AES key at any instant. SPDM secrets still permit regeneration of those
 *     keys. `ratchet` is unused and SHOULD be NULL.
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

/* Explicit C-custody boot path, independent of CC_ALLOW_SOFTWARE_RATCHET:
 * derive seed and initial H2D/D2H AES keys in firmware, write the slots, then
 * erase its explicitly owned key buffers. Publish generation 1 only after both
 * writes. The runtime MUST scrub retired stack frames after return: underlying
 * crypto helpers can leave key-equivalent copies. Kept out of line for this
 * erasure boundary. The standalone API does not erase its entire call stack.
 * Call only after GPU evidence authorization, with the data plane closed and
 * empty destination slots. This is not a channel rotation API.
 *
 * Any operational failure terminally wipes the software session. Hardware
 * writes are NOT atomic: the caller MUST revoke/scrub even if a slot write
 * reports failure, before permitting traffic or attempting a new session.
 * Repeated installation and mixing with the fabric-KDF path are rejected. */
cc_status_t cc_session_install_initial_keys_in_firmware(
    cc_session_t *s, unsigned h2d_slot, unsigned d2h_slot,
    uint32_t *generation);

/* Send an APPLICATION message over the established session and receive the
 * reply, both as secured records. This is the general-purpose path the GSP RPC
 * layer will sit on. Encoding, transport or decoding failure is terminal: the
 * peer's sequence progress may be uncertain. Clear the response capacity and
 * length, erase session keys/cache, and require a fresh session; the caller must
 * also revoke hardware slots and scrub retired crypto stack frames.
 * GET_MEASUREMENTS uses the separate SECURED-SPDM path inside attest(). */
cc_status_t cc_session_exchange(cc_session_t *s,
                                const uint8_t *req, size_t req_len,
                                uint8_t *resp, size_t *resp_len);

/* Wipe every secret. Safe to call in any state. */
void cc_session_close(cc_session_t *s);

/* Current state, for diagnostics and for the admission FSM. */
cc_session_state_t cc_session_state(const cc_session_t *s);

#endif /* CC_SESSION_H */
