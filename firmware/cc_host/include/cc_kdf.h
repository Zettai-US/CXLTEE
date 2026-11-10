/* cc_kdf.h — the NVIDIA Confidential Compute key schedule.
 *
 * Everything hangs off one 32-byte secret, NVIDIA's SPDM exporter prefix, which
 * both sides (requester and GSP) hold after the DHE session handshake. Every
 * CC key is HKDF-SHA256-**Expand** of it — note Expand only, no Extract step:
 * the master key IS the PRK, and the "info" is a short ASCII label.
 *
 *   global key      = HKDF-Expand(exportMasterKey, "<label>", 32)
 *
 * Blackwell derives the copy-engine (LCE) keys per channel through a forward
 * ratchet instead, so a compromised current seed can't recover past keys:
 *
 *   seed_0     = HKDF-Expand(exportMasterKey, "ce_channel",      32)
 *   h2d_n      = HKDF-Expand(seed_n,          "update_key1",     32)
 *   d2h_n      = HKDF-Expand(seed_n,          "update_key2",     32)
 *   seed_{n+1} = HKDF-Expand(seed_n,          "update_keyseeed", 32)   [sic]
 *   (seed_n is then wiped)
 *
 * Contract source: NVIDIA open-gpu-kernel-modules (read-only reference) —
 * conf_compute_keystore_gb100.c / _gh100.c, cc_keystore.h. Reimplemented here,
 * no code copied. The labels are WIRE FORMAT: they must match byte-for-byte or
 * the two sides derive different keys. That includes NVIDIA's own misspelling
 * "update_keyseeed" (three e's) — do not "fix" it.
 *
 * Freestanding: no allocation, no libc, no globals.
 */
#ifndef CC_KDF_H
#define CC_KDF_H

#include <stddef.h>
#include <stdint.h>
#include "cc_status.h"

#define CC_KEY_LEN         32   /* AES-256-GCM key */
#define CC_MASTER_KEY_LEN  32   /* NVIDIA exportMasterKey prefix */
#define CC_SEED_LEN        32   /* per-channel key seed */

/* --- key-schedule labels (wire format — exact bytes matter) ------------- */
#define CC_LABEL_INITIAL_KEYSEED "ce_channel"
#define CC_LABEL_UPDATE_KEYSEED  "update_keyseeed"   /* sic: NVIDIA's spelling */
#define CC_LABEL_H2D_UPDATE_KEY  "update_key1"
#define CC_LABEL_D2H_UPDATE_KEY  "update_key2"

/* GSP keyspace (control plane: RPC + DMA) */
#define CC_LABEL_GSP_CPU_LOCKED_RPC "gsp_cpu_locked_rpc"
#define CC_LABEL_CPU_GSP_LOCKED_RPC "cpu_gsp_locked_rpc"
#define CC_LABEL_GSP_CPU_DMA        "gsp_cpu_dma"
#define CC_LABEL_CPU_GSP_DMA        "cpu_gsp_dma"

/* SEC2 keyspace */
#define CC_LABEL_CPU_SEC2_DATA_KERN "cpu_sec2_data_kernel"
#define CC_LABEL_CPU_SEC2_HMAC_KERN "cpu_sec2_hmac_kernel"

/* LCE (copy engine) labels are built: "Lce%02u_{h2d,d2h}_{user,kernel,p2p}" */
typedef enum { CC_DIR_H2D = 0, CC_DIR_D2H = 1 } cc_dir_t;
typedef enum { CC_CLASS_USER = 0, CC_CLASS_KERNEL = 1, CC_CLASS_P2P = 2 } cc_class_t;

#define CC_LCE_LABEL_MAX 20   /* "Lce00_h2d_kernel" + NUL, rounded up */

/* Build the LCE label for (lce, dir, class) into `out` (NUL-terminated).
 * `lce` is the keyspace index 0..15 as printed two-digit (Lce00..Lce15).
 * Returns CC_ERR_SIZE if out_len < CC_LCE_LABEL_MAX, CC_ERR_UNSUPPORTED on
 * bad enum/index. Sets *out_len_used to the label length (excluding NUL). */
cc_status_t cc_lce_label(unsigned lce, cc_dir_t dir, cc_class_t cls,
                         char *out, size_t out_len, size_t *out_len_used);

/* --- primitives --------------------------------------------------------- */

/* HKDF-SHA256-Expand (RFC 5869 §2.3) with the PRK supplied directly.
 * `info` need not be NUL-terminated; `info_len` bytes are used (NVIDIA passes
 * strlen(label), so the NUL is NOT part of the info). */
cc_status_t cc_hkdf_sha256_expand(const uint8_t *prk, size_t prk_len,
                                  const uint8_t *info, size_t info_len,
                                  uint8_t *out, size_t out_len);

/* --- key schedule ------------------------------------------------------- */

/* Global key: HKDF-Expand(master, label, 32). `label` is a NUL-terminated
 * string; its NUL is not included in the info (matching the driver). */
cc_status_t cc_derive_global_key(const uint8_t master[CC_MASTER_KEY_LEN],
                                 const char *label,
                                 uint8_t key[CC_KEY_LEN]);

/* Per-channel forward ratchet (Blackwell CE keys). */
typedef struct {
    uint8_t seed[CC_SEED_LEN];
    uint64_t generation;      /* how many times next() has advanced it */
} cc_keyseed_t;

/* seed_0 = HKDF-Expand(master, "ce_channel", 32). */
cc_status_t cc_keyseed_init(const uint8_t master[CC_MASTER_KEY_LEN],
                            cc_keyseed_t *ks);

/* Derive this channel's (h2d, d2h) pair from the current seed, then ratchet
 * the seed forward and wipe the old one. Either output pointer may be NULL.
 * Both may be NULL to discard one channel position. Callers must serialize.
 * A zeroed/wiped seed or exhausted UINT64_MAX generation fails CC_ERR_STATE;
 * a derived all-zero key/seed fails CC_ERR_WEAK_KEY. These failures wipe state
 * and supplied outputs. Outputs must not overlap each other or `ks`; overlap
 * fails CC_ERR_UNSUPPORTED without modifying anything. No generation wraps.
 * Underlying hash/HMAC stack frames still require the runtime's stack scrub. */
cc_status_t cc_keyseed_next(cc_keyseed_t *ks,
                            uint8_t h2d[CC_KEY_LEN],
                            uint8_t d2h[CC_KEY_LEN]);

/* Wipe a keyseed (call when tearing down a session). */
void cc_keyseed_wipe(cc_keyseed_t *ks);

#endif /* CC_KDF_H */
