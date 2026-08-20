/* gv_verify.c — compose the A-part stages into one fail-closed trust decision. */
#include "gv_verify.h"
#include "gv_report.h"
#include "gv_crypto.h"
#include "gv_x509.h"
#include "gv_opaque.h"

/* Run a stage; on failure, record its name and return its error immediately. */
#define STAGE(name, expr) do {                              \
        gv_status_t _st = (expr);                           \
        if (_st != GV_OK) { *fail_stage = (name); return _st; } \
    } while (0)

/* Constant-time byte compare (no <string.h>; freestanding-clean). */
static int ct_eq(const uint8_t *a, const uint8_t *b, size_t n)
{
    uint8_t d = 0;
    for (size_t i = 0; i < n; i++) d |= (uint8_t)(a[i] ^ b[i]);
    return d == 0;
}

static void zero(void *p, size_t n) { for (size_t i = 0; i < n; i++) ((uint8_t *)p)[i] = 0; }

gv_status_t gv_verify(const gv_evidence_t *ev, const gv_policy_t *pol,
                      gv_claims_t *claims, const char **fail_stage)
{
    static const char *dummy;
    if (fail_stage == NULL) fail_stage = &dummy;
    *fail_stage = "input";
    if (ev == NULL || pol == NULL || claims == NULL) return GV_ERR_NULL;
    if (pol->settings == NULL || pol->device_root == NULL) return GV_ERR_NULL;
    if (ev->certs == NULL || ev->cert_lens == NULL || ev->n_certs == 0) return GV_ERR_NULL;
    zero(claims, sizeof(*claims));

    /* 1. Parse the (attacker-influenced) report — bounds-checked. */
    gv_report_t rep;
    STAGE("parse", gv_report_parse(ev->report, ev->report_len, pol->settings, &rep));

    /* 2. Validate the device cert chain to the NVIDIA Device Identity CA root,
     *    yielding the trusted leaf key. */
    gv_ec_pubkey_t leaf;
    STAGE("cert-chain", gv_x509_verify_chain(ev->certs, ev->cert_lens, ev->n_certs,
                                             pol->device_root, pol->val_days,
                                             pol->val_seconds, &leaf));

    /* 3. Verify the report signature under that trusted leaf key — from here the
     *    report contents (measurements, opaque, nonce) are authentic. */
    STAGE("signature", gv_verify_report_signature(&rep, &leaf));

    /* 4. FWID: bind the cert to THIS device's firmware (report opaque == cert DICE). */
    uint8_t cert_fwid[48];
    STAGE("fwid-cert", gv_x509_dice_fwid(ev->certs[0], ev->cert_lens[0], cert_fwid));
    const uint8_t *rep_fwid; uint16_t rep_fwid_len;
    STAGE("fwid-report", gv_opaque_find(rep.opaque, rep.opaque_len,
                                        GV_OPAQUE_FWID, &rep_fwid, &rep_fwid_len));
    if (rep_fwid_len != 48 || !ct_eq(rep_fwid, cert_fwid, 48)) {
        *fail_stage = "fwid-match";
        return GV_ERR_FWID_MISMATCH;
    }
    for (int i = 0; i < 48; i++) claims->fwid[i] = cert_fwid[i];

    /* 5. Freshness: the report must carry the nonce we issued. */
    if (pol->nonce != NULL) {
        if (!ct_eq(rep.req_nonce, pol->nonce, GV_NONCE_LEN)) {
            *fail_stage = "nonce";
            return GV_ERR_NONCE_MISMATCH;
        }
    }
    claims->req_nonce = rep.req_nonce;

    /* Extract claims used by RIM and reported upward (best-effort; absence is fine). */
    const uint8_t *nv; uint16_t nvs;
    claims->nvdec0_disabled =
        (gv_opaque_find(rep.opaque, rep.opaque_len, GV_OPAQUE_NVDEC0_STATUS, &nv, &nvs) == GV_OK
         && nvs >= 1 && nv[0] == 0x55);
    (void)gv_opaque_find(rep.opaque, rep.opaque_len, GV_OPAQUE_DRIVER_VERSION,
                         &claims->driver_version, &claims->driver_version_len);
    (void)gv_opaque_find(rep.opaque, rep.opaque_len, GV_OPAQUE_VBIOS_VERSION,
                         &claims->vbios_version, &claims->vbios_version_len);

    /* 6. RIM: runtime measurements must match the provisioned goldens. */
    if (pol->goldens != NULL) {
        STAGE("rim", gv_rim_verify(&rep, pol->goldens, claims->nvdec0_disabled));
    }

    *fail_stage = NULL;   /* GPU_TRUSTED */
    return GV_OK;
}
