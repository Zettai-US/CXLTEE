/* cc_hkdf.h — HKDF (RFC 5869) over the hashes the CC stack needs.
 *
 * Two layers use HKDF with different shapes, so the primitive lives here once:
 *   - the SPDM session key schedule (cc_spdm_kdf.h) uses Extract *and* Expand,
 *     over the negotiated session hash;
 *   - the NVIDIA CC key schedule (cc_kdf.h) uses Expand only, always SHA-256,
 *     with the exportMasterKey as PRK.
 *
 * Freestanding: no allocation, no libc, no globals.
 */
#ifndef CC_HKDF_H
#define CC_HKDF_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"

typedef enum {
    CC_HASH_SHA256 = 0,
    CC_HASH_SHA384 = 1
} cc_hash_t;

#define CC_HASH_MAX_SIZE 48

/* Output size in bytes, or 0 if `h` is not a supported hash. */
size_t cc_hash_size(cc_hash_t h);

/* One-shot digest of `in`; `out` must hold cc_hash_size(h) bytes. */
cc_status_t cc_hash(cc_hash_t h, const uint8_t *in, size_t in_len, uint8_t *out);

/* HKDF-Extract (RFC 5869 §2.2): PRK = HMAC(salt, IKM).
 * `salt` may be NULL (treated as hash_size zero bytes, per the RFC default).
 * `prk` receives cc_hash_size(h) bytes. */
cc_status_t cc_hkdf_extract(cc_hash_t h,
                            const uint8_t *salt, size_t salt_len,
                            const uint8_t *ikm, size_t ikm_len,
                            uint8_t *prk);

/* HKDF-Expand (RFC 5869 §2.3) with the PRK supplied directly.
 * `info` need not be NUL-terminated; exactly `info_len` bytes are used. */
cc_status_t cc_hkdf_expand(cc_hash_t h,
                           const uint8_t *prk, size_t prk_len,
                           const uint8_t *info, size_t info_len,
                           uint8_t *out, size_t out_len);

#endif /* CC_HKDF_H */
