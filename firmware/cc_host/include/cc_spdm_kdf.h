/* cc_spdm_kdf.h — the SPDM session key schedule (DSP0274), TLS-1.3-shaped.
 *
 * This is the seam between the SPDM handshake and everything downstream: it
 * turns the ECDHE shared secret into the session's traffic keys AND into the
 * **export master secret**. NVIDIA's CC `exportMasterKey` is its first 32
 * bytes, including when the SPDM session uses SHA-384 (48-byte secrets).
 *
 *   dhe_secret ──Extract(salt=0)──> handshake_secret
 *                                     ├─Expand("req hs data", TH1)─> req handshake secret
 *                                     └─Expand("rsp hs data", TH1)─> rsp handshake secret
 *                  Expand("derived") ─┘
 *                        │
 *                      salt1 ──Extract(ikm=0)──> master_secret
 *                                                  ├─Expand("req app data", TH2)─> req data secret
 *                                                  ├─Expand("rsp app data", TH2)─> rsp data secret
 *                                                  └─Expand("exp master",   TH2)─> EXPORT MASTER
 *
 *   per direction:  key = Expand(secret, "key")   iv = Expand(secret, "iv")
 *                   finished_key = Expand(handshake secret, "finished")
 *
 * TH1/TH2 are transcript hashes: TH1 over the messages through KEY_EXCHANGE_RSP
 * (up to but excluding its ResponderVerifyData), TH2 through FINISH. The
 * transcript binds the keys to the exact handshake that produced them — pass
 * them in; computing them belongs to the requester state machine.
 *
 * Every HKDF `info` is an SPDM "bin_str": LE16(output length) || "spdm<M>.<m> "
 * || label || optional context. The version digits are part of the bytes, so a
 * 1.1 session and a 1.2 session derive different keys from the same secret.
 *
 * Contract source: libspdm 3.5.0 as shipped inside NVIDIA
 * open-gpu-kernel-modules (read-only reference); reimplemented, no code copied.
 *
 * Freestanding: no allocation, no libc, no globals.
 */
#ifndef CC_SPDM_KDF_H
#define CC_SPDM_KDF_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"
#include "cc_hkdf.h"

/* SPDM version as the on-wire uint16: major in bits 15:12, minor in 11:8. */
#define CC_SPDM_VERSION_11 0x1100u
#define CC_SPDM_VERSION_12 0x1200u

/* bin_str labels (DSP0274). Wire format — exact bytes matter. */
#define CC_SPDM_LABEL_DERIVED      "derived"
#define CC_SPDM_LABEL_REQ_HS_DATA  "req hs data"
#define CC_SPDM_LABEL_RSP_HS_DATA  "rsp hs data"
#define CC_SPDM_LABEL_REQ_APP_DATA "req app data"
#define CC_SPDM_LABEL_RSP_APP_DATA "rsp app data"
#define CC_SPDM_LABEL_KEY          "key"
#define CC_SPDM_LABEL_IV           "iv"
#define CC_SPDM_LABEL_FINISHED     "finished"
#define CC_SPDM_LABEL_EXP_MASTER   "exp master"
#define CC_SPDM_LABEL_TRAFFIC_UPD  "traffic upd"

/* Longest bin_str we build: 2 + 8 + strlen("req app data") + 48. */
#define CC_SPDM_BIN_STR_MAX 72

/* Build an SPDM bin_str into `out`.
 *   out = LE16(length) || "spdm1.1 " (version patched) || label || [context]
 * `context` may be NULL (omitted). `length` is the intended HKDF output size in
 * bytes — it is part of the derivation input, not of this buffer's size.
 * Returns the built size in *out_len (which on entry holds the capacity). */
cc_status_t cc_spdm_bin_concat(uint16_t spdm_version,
                               const char *label, size_t label_len,
                               const uint8_t *context, size_t context_len,
                               uint16_t length,
                               uint8_t *out, size_t *out_len);

/* Session secrets. `hash` fixes every size: secrets are cc_hash_size(hash). */
typedef struct {
    cc_hash_t hash;
    uint16_t  version;
    uint8_t   handshake_secret[CC_HASH_MAX_SIZE];
    uint8_t   request_handshake_secret[CC_HASH_MAX_SIZE];
    uint8_t   response_handshake_secret[CC_HASH_MAX_SIZE];
    uint8_t   master_secret[CC_HASH_MAX_SIZE];
    uint8_t   request_data_secret[CC_HASH_MAX_SIZE];
    uint8_t   response_data_secret[CC_HASH_MAX_SIZE];
    uint8_t   export_master_secret[CC_HASH_MAX_SIZE];
} cc_spdm_secrets_t;

/* Stage 1 (after KEY_EXCHANGE_RSP): DHE secret + TH1 -> handshake secrets. */
cc_status_t cc_spdm_derive_handshake_secrets(cc_spdm_secrets_t *s,
                                             cc_hash_t hash, uint16_t version,
                                             const uint8_t *dhe_secret, size_t dhe_len,
                                             const uint8_t *th1, size_t th1_len);

/* Stage 2 (after FINISH): TH2 -> master secret, data secrets, export master.
 * Requires stage 1 to have run on the same struct. */
cc_status_t cc_spdm_derive_data_secrets(cc_spdm_secrets_t *s,
                                        const uint8_t *th2, size_t th2_len);

/* Per-direction AEAD material from a traffic secret (handshake or data). */
cc_status_t cc_spdm_derive_aead_key_iv(const cc_spdm_secrets_t *s,
                                       const uint8_t *traffic_secret,
                                       uint8_t *key, size_t key_len,
                                       uint8_t *iv, size_t iv_len);

/* Next application traffic secret; does not change the export master or CE
 * ratchet. Input/output may coincide; output must be outside the secrets object.
 * Output storage has CC_HASH_MAX_SIZE bytes (unused tail is cleared). */
cc_status_t cc_spdm_next_traffic_secret(const cc_spdm_secrets_t *s,
    const uint8_t *current, uint8_t next[CC_HASH_MAX_SIZE]);

/* finished_key = Expand(handshake secret for that direction, "finished"). */
cc_status_t cc_spdm_derive_finished_key(const cc_spdm_secrets_t *s,
                                        const uint8_t *handshake_secret,
                                        uint8_t *finished_key);

/* Copy out the export master secret (the CC key schedule's root).
 * `out_len` must equal the session hash size — for a SHA-256 session that is
 * 32 bytes, which is exactly CC_MASTER_KEY_LEN. */
cc_status_t cc_spdm_export_master_key(const cc_spdm_secrets_t *s,
                                      uint8_t *out, size_t out_len);

/* NVIDIA 595.91.07 requests exactly 32 bytes from libspdm's prefix exporter,
 * then uses HKDF-SHA256 for CC regardless of the negotiated SPDM hash.
 * This explicit adapter leaves the generic full-secret exporter unchanged. */
cc_status_t cc_spdm_export_nvidia_master_key(const cc_spdm_secrets_t *s,
                                             uint8_t *out, size_t out_len);

/* Wipe all session secrets. */
void cc_spdm_secrets_wipe(cc_spdm_secrets_t *s);

#endif /* CC_SPDM_KDF_H */
