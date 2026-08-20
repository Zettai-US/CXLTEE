/* cc_spdm_record.h — SPDM secured-message record layer (DSP0274 §"Secured
 * Messages"), the envelope that carries SPDM traffic once a session exists.
 *
 * This is what lets attestation run *inside* the session: GET_MEASUREMENTS and
 * its response travel as secured records, so the report that reaches
 * gv_verify() is bound to the session we key the GPU with — not to some
 * unauthenticated side channel.
 *
 * Record layout (encrypt-and-MAC session type):
 *
 *   +-- authenticated as AAD ------------------------+
 *   | session_id (4, LE)                             |
 *   | sequence_number (0..8, LE)  transport-specific |
 *   | length (2, LE) = ciphertext + tag              |
 *   +------------------------------------------------+
 *   | ENCRYPTED: app_data_length (2, LE)             |
 *   |            app_data (n)                        |
 *   |            random padding (p)                  |
 *   +------------------------------------------------+
 *   | tag (16)                                       |
 *   +------------------------------------------------+
 *
 * The AEAD IV is `salt XOR sequence_number` — the salt comes from the key
 * schedule ("iv" label, cc_spdm_kdf.h) and the sequence number is a per-
 * direction counter. Both sides track it implicitly, which is why a record can
 * omit it from the header entirely (seq_hdr_len == 0).
 *
 * Replay and reorder are caught for free: a record only authenticates under the
 * sequence number the receiver expects next. The counter **must never wrap**
 * (GCM IV reuse); exhaustion is a hard error demanding a rekey.
 *
 * Contract source: libspdm 3.5.0 as shipped inside NVIDIA
 * open-gpu-kernel-modules (read-only reference); reimplemented, no code copied.
 *
 * Freestanding: no allocation, no libc, no globals.
 */
#ifndef CC_SPDM_RECORD_H
#define CC_SPDM_RECORD_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"
#include "cc_aead.h"

#define CC_SPDM_SALT_LEN      12   /* == AEAD IV length for AES-GCM */
#define CC_SPDM_MAX_SEQ_HDR    8
#define CC_SPDM_REC_HDR_MAX   (4 + CC_SPDM_MAX_SEQ_HDR + 2)

/* One direction of a secured session. */
typedef struct {
    uint8_t  key[CC_AEAD_KEY_LEN];
    uint8_t  salt[CC_SPDM_SALT_LEN];
    uint64_t sequence_number;
} cc_spdm_dir_t;

typedef struct {
    uint32_t      session_id;
    uint8_t       seq_hdr_len;   /* sequence-number bytes carried in the header, 0..8 */
    cc_spdm_dir_t tx;            /* records we send */
    cc_spdm_dir_t rx;            /* records we receive */
} cc_spdm_record_ctx_t;

/* Set up a context. `tx_key`/`tx_salt` and `rx_key`/`rx_salt` come from the key
 * schedule: for a requester, tx = request_* and rx = response_* material. */
cc_status_t cc_spdm_record_init(cc_spdm_record_ctx_t *ctx,
                                uint32_t session_id, uint8_t seq_hdr_len,
                                const uint8_t *tx_key, const uint8_t *tx_salt,
                                const uint8_t *rx_key, const uint8_t *rx_salt);

void cc_spdm_record_wipe(cc_spdm_record_ctx_t *ctx);

/* Exact encoded size for an application message with `pad_len` padding bytes. */
size_t cc_spdm_record_size(uint8_t seq_hdr_len, size_t app_len, size_t pad_len);

/* Encode one application message as a secured record.
 *
 * `pad`/`pad_len` is optional random padding (length hiding); pass NULL/0 for
 * none. It must be caller-supplied because a freestanding target has no
 * entropy source of its own — on the Rocket it comes from the SDM TRNG.
 *
 * `*out_len` is the buffer capacity on entry, the record length on return.
 * The TX sequence number advances only on success. */
cc_status_t cc_spdm_record_encode(cc_spdm_record_ctx_t *ctx,
                                  const uint8_t *app, size_t app_len,
                                  const uint8_t *pad, size_t pad_len,
                                  uint8_t *out, size_t *out_len);

/* Decode and verify one secured record.
 *
 * `*app_len` is the capacity on entry, the application-message length on
 * return. Returns CC_ERR_AUTH on tag mismatch, wrong session id, or a record
 * that does not authenticate at the expected sequence number (replay/reorder).
 * The RX sequence number advances only on success, so a forged record cannot
 * desynchronise a healthy stream. */
cc_status_t cc_spdm_record_decode(cc_spdm_record_ctx_t *ctx,
                                  const uint8_t *rec, size_t rec_len,
                                  uint8_t *app, size_t *app_len);

#endif /* CC_SPDM_RECORD_H */
