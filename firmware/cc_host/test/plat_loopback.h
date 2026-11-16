/* plat_loopback.h — an in-process SPDM responder + platform implementation.
 *
 * This is a real peer, not a mock: it runs the responder half of the same
 * handshake (its own ECDHE key, its own transcript, its own key schedule) and
 * answers over the cc_platform_t interface. That makes the requester's state
 * machine, transcript ordering and record framing testable end to end on a
 * host, with no board and no GPU.
 *
 * It also supports fault injection, because the interesting question is not
 * "does the happy path work" but "does the requester refuse everything it
 * should" — a responder that lies about algorithms, forges verify-data, or
 * demands mutual auth must be rejected, and each of those is a switch here.
 */
#ifndef PLAT_LOOPBACK_H
#define PLAT_LOOPBACK_H

#include <stdint.h>
#include <stddef.h>
#include "cc_platform.h"
#include "cc_spdm_kdf.h"
#include "cc_spdm_record.h"
#include "cc_spdm_transcript.h"
#include "cc_ecdhe.h"

/* What the responder should get wrong, if anything. */
typedef enum {
    LB_FAULT_NONE = 0,
    LB_FAULT_BAD_VERSION,        /* offers only a version we did not ask for */
    LB_FAULT_DOWNGRADE_HASH,     /* selects a hash we never offered */
    LB_FAULT_DOWNGRADE_AEAD,     /* selects an AEAD suite we never offered */
    LB_FAULT_NO_KEY_EX_CAP,      /* claims it cannot do key exchange */
    LB_FAULT_BAD_KEY_EX_SIGNATURE, /* corrupts KEY_EXCHANGE_RSP.Signature */
    LB_FAULT_BAD_VERIFY_DATA,    /* corrupts ResponderVerifyData (KEY_EXCHANGE) */
    LB_FAULT_BAD_FINISH_HMAC,    /* corrupts the sealed FINISH_RSP record */
    LB_FAULT_MUT_AUTH,           /* demands mutual authentication */
    LB_FAULT_SPDM_ERROR,         /* answers KEY_EXCHANGE with an SPDM ERROR */
    LB_FAULT_TRUNCATED_CERT      /* never finishes sending the certificate chain */
} lb_fault_t;

typedef struct {
    lb_fault_t fault;
    uint8_t maintenance_period; /* opt-in test peer heartbeat/key-update caps */

    /* responder-side handshake state */
    uint8_t              version;
    cc_hash_t            hash;
    size_t               hash_len;
    uint16_t             spdm_version;
    uint16_t             req_session_id;   /* captured from KEY_EXCHANGE */
    cc_spdm_transcript_t transcript;
    cc_spdm_secrets_t    secrets;
    cc_ecdhe_keypair_t   kp;
    cc_spdm_record_ctx_t records;
    cc_spdm_record_ctx_t hs_records;  /* handshake-keyed, for FINISH_RSP */
    int                  handshaking;
    int                  established;

    /* Deterministic test identity used to sign KEY_EXCHANGE_RSP. The public
     * half is exposed so requester KATs can model a separately validated leaf
     * certificate without depending on a DER parser in this focused test. */
    uint8_t              identity_priv[48];
    uint8_t              identity_pub[97];
    size_t               identity_pub_len;

    /* the certificate chain this responder serves */
    const uint8_t *cert_chain;
    size_t         cert_chain_len;
    size_t         cert_sent;

    /* canned attestation response returned inside the session */
    const uint8_t *meas_response;
    size_t         meas_response_len;

    /* Pin the next 32-byte random request (used to replay a captured
     * attestation exchange, whose signature covers its original nonce). */
    const uint8_t *pin_nonce;

    /* deterministic entropy for reproducible tests */
    uint32_t rng_state;

    /* Modelled fabric key slots. Records only that a slot was WRITTEN and with
     * what length — never the key bytes, mirroring the real fabric where the
     * Rocket cannot read a slot back. */
    unsigned slot_writes;
    unsigned last_slot;
    size_t   last_key_len;

    /* Modelled FABRIC-SIDE ratchet (cc_platform.h §5). These fields stand in for
     * state that lives inside the fabric, where firmware cannot reach it. They
     * are readable here only because this struct *is* the fabric for test
     * purposes — that is what lets a KAT prove the fabric path derives exactly
     * the same keys as the software path. Nothing in firmware may read them. */
    uint8_t  fab_seed[32];
    int      fab_seeded;
    uint32_t fab_generation;
    uint8_t  fab_h2d[32];      /* last keys the "fabric" derived, for comparison */
    uint8_t  fab_d2h[32];

    /* observability */
    unsigned messages_handled;
} lb_ctx_t;

/* Build a platform table backed by this responder. */
void lb_init(lb_ctx_t *lb, cc_platform_t *plat,
             const uint8_t *cert_chain, size_t cert_chain_len,
             const uint8_t *meas_response, size_t meas_response_len);

/* lb_init already wires the hardened fabric-KDF path, so every KAT exercises the
 * custody model a real platform must provide. This re-arms the modelled ratchet
 * (generation back to 0) when a test wants a fresh one. */
void lb_enable_fabric_kdf(lb_ctx_t *lb, cc_platform_t *plat);

/* Model a platform whose fabric cannot derive — the bring-up scaffold. A normal
 * build's cc_platform_check will refuse the resulting table, which is the point;
 * only a CC_ALLOW_SOFTWARE_RATCHET build can use it. */
void lb_disable_fabric_kdf(cc_platform_t *plat);

#endif /* PLAT_LOOPBACK_H */
