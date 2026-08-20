#ifndef CXLTEE_SB_SDM_SIGNER_H
#define CXLTEE_SB_SDM_SIGNER_H

#include <stddef.h>
#include <stdint.h>

#include "cc_status.h"
#include "sb_sdm_mailbox.h"

#define SB_SDM_SIGNER_SHA384_BYTES        48u
#define SB_SDM_SIGNER_P384_BYTES          96u
#define SB_SDM_SIGNER_P384_PUBLIC_BYTES   97u
#define SB_SDM_SIGNER_MAX_KEY_OBJECT      364u

typedef struct {
    sb_sdm_mailbox_t *mailbox;
    uint32_t session_id;
    uint32_t key_uid;
    uint32_t next_context_id;
    int ready;
} sb_sdm_signer_t;

/* Own one long-lived FCS crypto session and import one SDM-wrapped key object.
 * IMPORT returns status only; key_uid is an attribute provisioned into the
 * wrapped object and is usable only within this session. */
cc_status_t sb_sdm_signer_open(sb_sdm_signer_t *signer,
                               sb_sdm_mailbox_t *mailbox,
                               const uint8_t *wrapped_key_object,
                               size_t wrapped_key_object_len,
                               uint32_t key_uid,
                               uint32_t first_context_id);

/* Close the owned FCS session and wipe every session-scoped identifier. */
cc_status_t sb_sdm_signer_close(sb_sdm_signer_t *signer);

/* cc_plat_sign_fn-compatible SHA-384/ECDSA-P384 FCS signer. Only raw r||s
 * leaves the SDM service; the private key never enters firmware plaintext. */
cc_status_t sb_sdm_signer_sign(void *ctx,
                               const uint8_t *tbs, size_t tbs_len,
                               uint8_t *sig, size_t *sig_len);

/* Prove that the imported key matches the provisioned SPDM leaf certificate
 * before exposing the signer to a peer. Mismatch is fatal to the FCS session. */
cc_status_t sb_sdm_signer_verify_identity(
    sb_sdm_signer_t *signer,
    const uint8_t public_key[SB_SDM_SIGNER_P384_PUBLIC_BYTES],
    size_t public_key_len);

#endif
