/* cc_ccsl.h — the CC secured-message layer (NVIDIA "CCSL" wire crypto).
 *
 * Every confidential transfer to/from the GPU — copy-engine payloads, GSP RPCs
 * — is AES-256-GCM under a key from the CC key schedule (cc_kdf.h), with a
 * 96-bit IV built as:
 *
 *     IV_used = counter_IV  XOR  IV_mask
 *
 * where `counter_IV` holds a little-endian message counter in its low 4 bytes
 * (32-bit mode) or low 8 bytes (64-bit mode), and `IV_mask` is a per-direction
 * mask agreed during session setup. The counter is incremented BEFORE each
 * message, and **must never wrap**: a repeated (key, IV) pair in GCM leaks the
 * XOR of plaintexts and, worse, the GHASH authentication key. Exhaustion is a
 * hard error (CC_ERR_IV_OVERFLOW) that forces a rekey — never a wrap.
 *
 * Each direction is an independent channel with its own key, counter and mask.
 *
 * Contract source: NVIDIA open-gpu-kernel-modules `ccsl.c` (read-only
 * reference); reimplemented here, no code copied.
 *
 * Freestanding: no allocation, no libc, no globals. Constant-time AES (bitslice)
 * and constant-time GHASH — this runs inside the TEE, so table-driven AES would
 * be a cache-timing side channel.
 */
#ifndef CC_CCSL_H
#define CC_CCSL_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"
#include "cc_kdf.h"

#define CC_IV_LEN   12   /* 96-bit GCM IV */
#define CC_TAG_LEN  16   /* GCM authentication tag */

typedef enum {
    CC_CTR_32 = 0,   /* counter in IV[0..3]  little-endian */
    CC_CTR_64 = 1    /* counter in IV[0..7]  little-endian */
} cc_ctr_size_t;

/* One direction of a session (H2D or D2H). */
typedef struct {
    uint8_t       key[CC_KEY_LEN];
    uint8_t       iv[CC_IV_LEN];        /* counter IV (pre-XOR) */
    uint8_t       iv_mask[CC_IV_LEN];
    cc_ctr_size_t ctr_size;
} cc_channel_t;

/* Initialise a channel. `iv` and `iv_mask` may be NULL (treated as all-zero,
 * which is how Blackwell per-channel CE bundles start). */
cc_status_t cc_channel_init(cc_channel_t *ch,
                            const uint8_t key[CC_KEY_LEN],
                            const uint8_t iv[CC_IV_LEN],
                            const uint8_t iv_mask[CC_IV_LEN],
                            cc_ctr_size_t ctr_size);

/* Wipe a channel's secrets. */
void cc_channel_wipe(cc_channel_t *ch);

/* Advance the channel counter by `increment` (>=1) without encrypting — used
 * when the peer consumed IVs we must stay in step with. Fails
 * CC_ERR_IV_OVERFLOW rather than wrapping. */
cc_status_t cc_channel_advance(cc_channel_t *ch, uint64_t increment);

/* Encrypt: increments the counter, then seals `len` bytes.
 * `pt` and `ct` may alias (in-place). `aad` may be NULL when aad_len == 0.
 * On success `tag` holds the 16-byte GCM tag. */
cc_status_t cc_ccsl_encrypt(cc_channel_t *ch,
                            const uint8_t *aad, size_t aad_len,
                            const uint8_t *pt, size_t len,
                            uint8_t *ct, uint8_t tag[CC_TAG_LEN]);

/* Decrypt + verify. Returns CC_ERR_AUTH and ZEROES `pt` if the tag is wrong —
 * unauthenticated plaintext is never released to the caller.
 *
 * Note: like the reference implementation, the receive counter advances on
 * every attempt, so a forged message desynchronises the channel. That is a
 * denial of service the untrusted courier already has by dropping messages;
 * it is not a confidentiality or authenticity break. */
cc_status_t cc_ccsl_decrypt(cc_channel_t *ch,
                            const uint8_t *aad, size_t aad_len,
                            const uint8_t *ct, size_t len,
                            uint8_t *pt, const uint8_t tag[CC_TAG_LEN]);

/* Explicit-IV variants: use `counter_iv` as given (still XORed with the
 * channel mask) and do NOT touch the channel counter. Needed when the peer
 * dictates the IV — e.g. replaying a GSP-provided bundle. */
cc_status_t cc_ccsl_encrypt_with_iv(const cc_channel_t *ch,
                                    const uint8_t counter_iv[CC_IV_LEN],
                                    const uint8_t *aad, size_t aad_len,
                                    const uint8_t *pt, size_t len,
                                    uint8_t *ct, uint8_t tag[CC_TAG_LEN]);
cc_status_t cc_ccsl_decrypt_with_iv(const cc_channel_t *ch,
                                    const uint8_t counter_iv[CC_IV_LEN],
                                    const uint8_t *aad, size_t aad_len,
                                    const uint8_t *ct, size_t len,
                                    uint8_t *pt, const uint8_t tag[CC_TAG_LEN]);

#endif /* CC_CCSL_H */
