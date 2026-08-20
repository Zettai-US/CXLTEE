/* gv_verify.h — the GPU-Verifier decision: one call that turns an attestation
 * report into a trust verdict (GPU_TRUSTED / REJECTED).
 *
 * This is the top of the A-part stack. It composes the tested stages in the
 * security-correct order, fail-closed:
 *
 *   parse -> cert-chain (to NVIDIA root) -> signature (under the trusted leaf)
 *         -> FWID device binding -> nonce freshness -> RIM measurements
 *
 * The decision the CC-host / admission FSM gates on: only GV_OK releases keys.
 *
 * Contract:
 *   - No allocation, no globals; safe to call from bare-metal firmware.
 *   - Inputs are attacker-influenced (report + cert chain arrive via an
 *     untrusted courier); every stage is bounds-checked and authenticated.
 *   - `claims` is populated ONLY on GV_OK; its pointer fields alias `report`.
 */
#ifndef GV_VERIFY_H
#define GV_VERIFY_H

#include <stddef.h>
#include <stdint.h>
#include "gv_status.h"
#include "gv_settings.h"
#include "gv_x509.h"     /* gv_trust_anchor_t */
#include "gv_rim.h"      /* gv_golden_set_t */

/* Untrusted input: the report + the device certificate chain (leaf-first). */
typedef struct {
    const uint8_t        *report;      size_t report_len;
    const uint8_t *const *certs;       /* leaf .. (drop the on-wire root) */
    const size_t         *cert_lens;
    size_t                n_certs;      /* number of certs to validate to the root */
} gv_evidence_t;

/* Trust configuration (provisioned, in the TCB): what we anchor to and expect. */
typedef struct {
    const gv_settings_t     *settings;      /* Hopper / Blackwell */
    const gv_trust_anchor_t *device_root;   /* NVIDIA Device Identity CA (built once) */
    const gv_golden_set_t   *goldens;       /* provisioned RIM goldens (NULL => skip RIM) */
    const uint8_t           *nonce;         /* 32B nonce we issued (NULL => skip freshness) */
    uint32_t                 val_days;      /* cert-chain validation time (BearSSL epoch) */
    uint32_t                 val_seconds;
} gv_policy_t;

/* Verified trust claims — valid only when gv_verify returns GV_OK. Pointer
 * fields alias the caller's `report` buffer. */
typedef struct {
    uint8_t        fwid[48];             /* the verified device firmware id */
    const uint8_t *req_nonce;            /* the (matched) request nonce */
    const uint8_t *driver_version;  uint16_t driver_version_len;
    const uint8_t *vbios_version;   uint16_t vbios_version_len;
    int            nvdec0_disabled;      /* opaque NVDEC0_STATUS == 0x55 */
} gv_claims_t;

/* Verify `ev` against `pol`. Returns GV_OK == GPU_TRUSTED (and fills `claims`);
 * otherwise the failing stage's error, and — if `fail_stage` is non-NULL — a
 * static string naming the stage that rejected (for diagnostics/logging).
 * `claims` and `fail_stage` may not be NULL. */
gv_status_t gv_verify(const gv_evidence_t *ev, const gv_policy_t *pol,
                      gv_claims_t *claims, const char **fail_stage);

#endif /* GV_VERIFY_H */
