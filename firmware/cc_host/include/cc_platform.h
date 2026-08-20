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
 * So firmware derives a data-path key and installs it into a numbered fabric
 * slot; the fabric uses it and never hands it back. A compromised Rocket can
 * then misuse a key through commands but cannot exfiltrate it (Inv-B).
 *
 * There is deliberately NO fallback in which firmware keeps the key and does
 * the crypto itself: that path would be both unusably slow and a strictly
 * weaker security posture, so it is not offered.
 *
 * `slot` is a fabric key-slot index; `key` is CC_AEAD_KEY_LEN bytes. The caller
 * wipes its copy immediately after installing.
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

/* ---- 5. fabric-side key derivation — REQUIRED -------------------------
 *
 * key_install closes the exfiltration path for a key that has already been
 * derived. It does nothing about the thing that *generates* them, and that is
 * the larger exposure. The NVIDIA CC schedule is a forward ratchet whose seed
 * currently lives in firmware for the whole session:
 *
 *     seed_0     = HKDF-Expand(exportMasterKey, "ce_channel")
 *     h2d_n      = HKDF-Expand(seed_n, "update_key1")
 *     d2h_n      = HKDF-Expand(seed_n, "update_key2")
 *     seed_{n+1} = HKDF-Expand(seed_n, "update_keyseeed")
 *
 * The ratchet protects PAST keys. It does nothing for FUTURE ones: a compromised
 * Rocket that reads seed_n derives every subsequent H2D/D2H key for the session.
 * So `cc_keyseed_t` in firmware memory — not the momentary key copy inside
 * cc_session_cc_keys() — is the real thing an attacker wants.
 *
 * If the fabric can run HKDF-SHA256 itself, this pair removes the RESIDENT seed.
 * Firmware hands over the export master secret ONCE, into a register it can
 * never read back, and thereafter only issues "advance and derive" commands, so
 * no data-path key material sits in firmware memory at any instant.
 *
 * WHAT THIS DOES *NOT* BUY — stated precisely, because an earlier version of
 * this comment overclaimed it as "firmware cannot obtain a key":
 *
 *   Firmware must hold the SPDM handshake secrets (`cc_spdm_secrets_t`) to speak
 *   the protocol at all. From those it can recompute the export master secret,
 *   hence seed_0 = HKDF(emk,"ce_channel"), hence EVERY h2d/d2h key. So an
 *   attacker with CODE EXECUTION on the Rocket can still derive them.
 *
 * What it does buy is real but narrower: no data-path key or seed is RESIDENT in
 * firmware memory, so a passive memory-disclosure bug — the far more common
 * class than full RCE — no longer yields keys, and the seed stops sitting in RAM
 * for the whole session. Defence in depth, not a new impossibility.
 *
 * Reaching a true "cannot obtain" would require the SPDM handshake secrets
 * themselves to live in fabric, i.e. fabric running the handshake key schedule
 * too. That is a larger change and is not done.
 *
 * There is exactly one ratchet per session, so the seed needs no slot index —
 * it lives in a dedicated fabric register, distinct from the numbered key slots
 * that key_install writes.
 *
 * WHY REQUIRED, not optional. This pair follows key_install's rule for the same
 * reason: the alternative is strictly weaker, so it is not offered. An earlier
 * version of this header made it optional, which meant a platform table that
 * simply *forgot* these two pointers silently got the weak software ratchet —
 * obtaining the weaker posture by omission, with nobody having to do anything.
 * That was inconsistent with the very check below, which already rejects a
 * HALF-pair on the grounds that it "would silently fall back while looking
 * hardened". A table with neither pointer did exactly that, and was accepted.
 *
 * The two arguments for keeping it optional do not survive contact:
 *   - "the tests need a software path" — they do not; test/plat_loopback.c
 *     models the fabric side, so every KAT can run fully hardened;
 *   - "some platform might lack fabric HKDF" — HKDF-SHA256 is HMAC-SHA256, run
 *     ONCE PER SESSION. Any fabric that can do the line-rate AES-256-GCM this
 *     design already requires (~35 GB/s) can do this.
 *
 * Provide BOTH. cc_platform_check rejects a table missing either one.
 *
 * BRING-UP ESCAPE HATCH: define CC_ALLOW_SOFTWARE_RATCHET at build time to
 * re-enable the in-firmware ratchet while the fabric HKDF RTL is still being
 * built. It is deliberately a compile-time opt-in and not a runtime flag, so
 * that a production image does not even CONTAIN the code that can derive a key.
 * It must be off at acceptance — see HW-HANDOFF.md §5.3.
 *
 * `generation` (may be NULL) receives the ratchet generation the fabric just
 * produced, so firmware can check it advances monotonically without ever
 * seeing key material.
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

/* Non-zero when the platform derives data-path keys in fabric. In a normal
 * build this is always true for any table that passed cc_platform_check — it
 * stays exported so a CC_ALLOW_SOFTWARE_RATCHET build, and the security
 * argument, can assert which custody model is actually in force. */
int cc_platform_has_fabric_kdf(const cc_platform_t *plat);

#endif /* CC_PLATFORM_H */
