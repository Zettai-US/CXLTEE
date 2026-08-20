/* cc_aead.h — AES-256-GCM, the one AEAD implementation in the CC stack.
 *
 * Two layers need it with different framing (cc_ccsl.h for the NVIDIA CC data
 * path, cc_spdm_record.h for SPDM secured messages), so the primitive lives
 * here once rather than being reimplemented per layer.
 *
 * Constant-time by construction: bitsliced AES (br_aes_ct64) and constant-time
 * GHASH (br_ghash_ctmul64). This runs beside the keys inside the TEE, where a
 * table-driven AES would be a cache-timing side channel.
 *
 * Freestanding: no allocation, no libc, no globals.
 */
#ifndef CC_AEAD_H
#define CC_AEAD_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"

#define CC_AEAD_KEY_LEN 32
#define CC_AEAD_TAG_LEN 16

/* Encrypt-and-authenticate. `pt` and `ct` may alias (in-place). `len` may be 0
 * (authenticated-but-empty payload). `aad` may be NULL when aad_len == 0. */
cc_status_t cc_aes_gcm_seal(const uint8_t *key, size_t key_len,
                            const uint8_t *iv, size_t iv_len,
                            const uint8_t *aad, size_t aad_len,
                            const uint8_t *pt, size_t len,
                            uint8_t *ct, uint8_t tag[CC_AEAD_TAG_LEN]);

/* Verify-and-decrypt. Returns CC_ERR_AUTH and zeroes `pt` on tag mismatch —
 * unauthenticated plaintext is never released to the caller. */
cc_status_t cc_aes_gcm_open(const uint8_t *key, size_t key_len,
                            const uint8_t *iv, size_t iv_len,
                            const uint8_t *aad, size_t aad_len,
                            const uint8_t *ct, size_t len,
                            uint8_t *pt, const uint8_t tag[CC_AEAD_TAG_LEN]);

#endif /* CC_AEAD_H */
