/* cc_platform.h — THE HARDWARE/SOFTWARE BOUNDARY.
 *
 * Everything in this stack that cannot be pure computation lives behind this
 * one interface: moving bytes, getting entropy, and handing keys to the fabric.
 * Nothing here is a stub — these fields are the complete service surface the
 * session engine can use, and the engine calls no hardware any other way.
 *
 * That is deliberate, and it is what makes the split clean:
 *   - the firmware side (this repo) is fully testable on a host, because a test
 *     harness supplies the same vtable;
 *   - the hardware side has an exact, enumerable contract to implement, with no
 *     hidden assumptions buried in the protocol code;
 *   - swapping the transport (host courier today, RISC-V-driven doorbell after
 *     WS-0/P0.2) changes one vtable, not the engine.
 *
 * Implementations, present and planned:
 *   test/plat_loopback.c   — in-process responder, used by the KATs
 *   (Rocket firmware)      — BAR mailbox + doorbell, validated independent
 *                            entropy provider, fabric key slots and fabric KDF
 *
 * Threading/reentrancy: the engine is single-threaded and calls these
 * synchronously. Implementations may block; they must not call back into the
 * engine.
 */
#ifndef CC_PLATFORM_H
#define CC_PLATFORM_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"

/* ---- 1. transport ------------------------------------------------------
 * One SPDM message out, one response back. The transport is UNTRUSTED: it may
 * drop, delay, reorder, replay or corrupt anything. That is not a caveat, it is
 * the threat model — the protocol above detects all of it, which is why the
 * host may act as courier during bring-up without being in the TCB.
 *
 * On entry *resp_len is the response buffer capacity; on success it is the
 * response length. Return CC_ERR_* on a transport failure (no reply, overflow).
 */
typedef cc_status_t (*cc_plat_send_recv_fn)(void *ctx,
                                            const uint8_t *req, size_t req_len,
                                            uint8_t *resp, size_t *resp_len);

/* Explicit SPDM message class, matching NVIDIA's descriptor values. A secured
 * SPDM command (e.g. FINISH or GET_MEASUREMENTS) is distinct from application
 * traffic even though both carry secured records. Never infer this from bytes.
 * The callback must honor the input response capacity; validating its returned
 * length cannot undo an out-of-bounds callback write. The response type is
 * mandatory on success. Select this callback on a RESET
 * session with cc_session_set_spdm_transport(); it does not replace generic
 * platform.send_recv users such as the separate RPC component. */
typedef enum {
    CC_SPDM_TRANSPORT_NORMAL=0,
    CC_SPDM_TRANSPORT_SECURED=1,
    CC_SPDM_TRANSPORT_APPLICATION=2
} cc_spdm_transport_type_t;
typedef cc_status_t (*cc_plat_spdm_send_recv_fn)(void *ctx,
    cc_spdm_transport_type_t request_type,const uint8_t *req,size_t req_len,
    uint8_t *resp,size_t *resp_len,cc_spdm_transport_type_t *response_type);

/* ---- 2. entropy --------------------------------------------------------
 * Must be cryptographically strong: it seeds the ephemeral ECDHE key and the
 * attestation nonce. The Agilex 7 Mailbox Client does not establish a random
 * byte service; the Rocket binding must use the independently validated
 * provider behind sb_entropy_fill(). Returning fewer bytes than asked is a
 * failure, not a short read — silently proceeding with weak entropy would
 * compromise the session.
 */
typedef cc_status_t (*cc_plat_random_fn)(void *ctx, uint8_t *out, size_t len);

/* ---- 3. fabric key slots — REQUIRED -----------------------------------
 * The HSM rule, and the reason this is not optional: the Rocket is a ~100-200
 * MHz soft core with no crypto units. It could not encrypt a data path at line
 * rate even if we wanted it to, and wanting it to would be the wrong design —
 * bulk crypto belongs in fabric (~35 GB/s AES-GCM), firmware only orchestrates.
 *
 * Firmware derives a data-path key and installs it into a numbered fabric
 * slot; the fabric does not expose readback. Firmware C custody means the key
 * and channel seed can exist in private Rocket memory, which is part of the TCB.
 *
 * There is deliberately NO fallback in which firmware keeps the key and does
 * the crypto itself: that path would be both unusably slow and a strictly
 * weaker security posture, so it is not offered.
 *
 * `slot` is a fabric key-slot index; `key` is CC_AEAD_KEY_LEN bytes. The caller
 * wipes transient installation copies; the managed session retains required
 * private per-channel copies until retirement or teardown.
 */
typedef cc_status_t (*cc_plat_key_install_fn)(void *ctx, unsigned slot,
                                              const uint8_t *key, size_t key_len);

/* ---- 4. device identity signature — required only to BE attested --------
 * When this device acts as an SPDM Responder (the DSM role: the TD attests us),
 * it must sign the handshake transcript with the device identity key. That key
 * is a root-of-trust secret and must NOT live in firmware — it belongs in the
 * SDM/fabric, and firmware asks for a signature over a digest it supplies.
 *
 * Same custody argument as the fabric key slots: a compromised Rocket can ask
 * for signatures but cannot steal the identity key.
 *
 * `tbs` is the transcript hash to sign; `sig` receives the raw r||s form SPDM
 * carries (96 bytes for ECDSA-P384). NULL if this device never acts as a
 * responder — cc_session (requester) does not need it.
 */
typedef cc_status_t (*cc_plat_sign_fn)(void *ctx,
                                       const uint8_t *tbs, size_t tbs_len,
                                       uint8_t *sig, size_t *sig_len);

/* ---- 5. legacy fabric-side key derivation -----------------------------
 * These hooks serve the explicit legacy fabric-custody API. The production
 * firmware-C path selected by cc_session_init_firmware does not call them;
 * its final GPU keys and ordered CE seed are owned by private RISC-V C state.
 * The caller installs selected keys into hardware for bulk cryptography.
 *
 * Legacy cc_session_init requires both callbacks (except its explicit bring-up
 * macro); firmware initialization permits both or neither, rejecting a partial
 * pair. Custody is selected explicitly, never inferred from a missing callback.
 *
 * Fabric derivation can reduce resident software seed material but cannot make
 * a compromised firmware SPDM endpoint unable to reconstruct its GPU keys.
 * Neither mode makes the untrusted host a permissible plaintext key recipient.
 */
typedef cc_status_t (*cc_plat_kdf_seed_fn)(void *ctx,
                                           const uint8_t *emk, size_t emk_len);

typedef cc_status_t (*cc_plat_kdf_derive_fn)(void *ctx,
                                             unsigned h2d_slot, unsigned d2h_slot,
                                             uint32_t *generation);

/* ---- 6. monotonic time (optional) --------------------------------------
 * Milliseconds since an arbitrary origin, used only for transport timeouts.
 * May be NULL, in which case the engine does not time out and relies on the
 * transport to fail — acceptable because a stalled courier is a denial of
 * service the courier already has.
 */
typedef uint64_t (*cc_plat_now_ms_fn)(void *ctx);

/* The platform vtable. `ctx` is passed to every call and is the implementation's
 * own state (mailbox base address, device handle, test fixture, ...). */
typedef struct {
    cc_plat_send_recv_fn   send_recv;
    cc_plat_random_fn      random;
    cc_plat_key_install_fn key_install;   /* REQUIRED — data-path keys go to fabric */
    cc_plat_sign_fn        sign;          /* required only for the responder role */
    cc_plat_kdf_seed_fn    kdf_seed;      /* REQUIRED PAIR — fabric-side ratchet */
    cc_plat_kdf_derive_fn  kdf_derive;    /*   (see §5; both, always)            */
    cc_plat_now_ms_fn      now_ms;        /* may be NULL */
    void                  *ctx;
} cc_platform_t;

/* Validate a platform table before use: send_recv, random, key_install and the
 * kdf_seed/kdf_derive pair must all be present. Called by cc_session_init, so a
 * miswired integration fails immediately and loudly rather than at the first
 * crypto operation.
 *
 * With CC_ALLOW_SOFTWARE_RATCHET defined, a table lacking the KDF pair is
 * accepted (bring-up only) but must still be all-or-nothing. */
cc_status_t cc_platform_check(const cc_platform_t *plat);
/* Explicit firmware custody: same mandatory I/O and key-install callbacks;
 * fabric KDF callbacks may both be absent. A partial pair remains invalid. */
cc_status_t cc_platform_check_firmware(const cc_platform_t *plat);

/* Non-zero when the platform derives data-path keys in fabric. In a normal
 * build this is always true for any table that passed cc_platform_check — it
 * stays exported so a CC_ALLOW_SOFTWARE_RATCHET build, and the security
 * argument, can assert which custody model is actually in force. */
int cc_platform_has_fabric_kdf(const cc_platform_t *plat);

#endif /* CC_PLATFORM_H */
