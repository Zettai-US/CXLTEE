#include "sb_sdm_signer.h"

#include "bearssl.h"

#define MBOX_FCS_OPEN_CS_SESSION       0x0a0u
#define MBOX_FCS_CLOSE_CS_SESSION      0x0a1u
#define MBOX_FCS_IMPORT_CS_KEY         0x0a5u
#define MBOX_FCS_ECDSA_HASH_SIGN_REQ   0x084u

#define FCS_ECC_CURVE_NIST_P384        2u
#define FCS_CRYPTO_PARAM_SIZE          4u
#define FCS_FLAG_INIT                  (1u << 0)
#define FCS_FLAG_UPDATE                (1u << 1)
#define FCS_FLAG_FINALIZE              (1u << 2)
#define FCS_FLAG_OFFSET                24u
#define FCS_IMPORT_HEADER_WORDS        3u
#define FCS_SIGN_HEADER_WORDS          5u
#define FCS_HASH_WORDS                 (SB_SDM_SIGNER_SHA384_BYTES / 4u)
#define FCS_SIGN_REQUEST_WORDS         (FCS_SIGN_HEADER_WORDS + FCS_HASH_WORDS)
#define FCS_SIGNATURE_WORDS            (SB_SDM_SIGNER_P384_BYTES / 4u)
#define FCS_MAX_KEY_OBJECT_WORDS       (SB_SDM_SIGNER_MAX_KEY_OBJECT / 4u)
#define FCS_MAX_IMPORT_WORDS           (FCS_IMPORT_HEADER_WORDS + FCS_MAX_KEY_OBJECT_WORDS)

static void secure_clear(void *memory, size_t length)
{
    volatile uint8_t *bytes = (volatile uint8_t *)memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

static uint32_t load_le32(const uint8_t bytes[4])
{
    return (uint32_t)bytes[0] |
           ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) |
           ((uint32_t)bytes[3] << 24);
}

static void store_le32(uint8_t bytes[4], uint32_t word)
{
    bytes[0] = (uint8_t)word;
    bytes[1] = (uint8_t)(word >> 8);
    bytes[2] = (uint8_t)(word >> 16);
    bytes[3] = (uint8_t)(word >> 24);
}

static void signer_wipe(sb_sdm_signer_t *signer)
{
    if (signer == NULL)
        return;
    signer->mailbox = NULL;
    signer->session_id = 0u;
    signer->key_uid = 0u;
    signer->next_context_id = 0u;
    signer->ready = 0;
}

static cc_status_t close_owned_session(sb_sdm_signer_t *signer)
{
    size_t response_count = 0u;
    sb_sdm_mailbox_status_t status = SB_SDM_MAILBOX_ARGUMENT;
    uint32_t session_id;

    if (signer == NULL)
        return CC_ERR_NULL;
    session_id = signer->session_id;
    if (signer->mailbox != NULL && session_id != 0u) {
        status = sb_sdm_mailbox_command_mode(
            signer->mailbox, MBOX_FCS_CLOSE_CS_SESSION,
            SB_SDM_MAILBOX_DIRECT, &session_id, 1u, NULL, 0u,
            &response_count);
    }
    signer_wipe(signer);
    session_id = 0u;
    return status == SB_SDM_MAILBOX_OK && response_count == 0u ?
           CC_OK : CC_ERR_INTERNAL;
}

cc_status_t sb_sdm_signer_open(sb_sdm_signer_t *signer,
                               sb_sdm_mailbox_t *mailbox,
                               const uint8_t *wrapped_key_object,
                               size_t wrapped_key_object_len,
                               uint32_t key_uid,
                               uint32_t first_context_id)
{
    uint32_t request[FCS_MAX_IMPORT_WORDS];
    size_t response_count = 0u;
    size_t object_words;
    cc_status_t result = CC_ERR_INTERNAL;

    if (signer == NULL || mailbox == NULL || wrapped_key_object == NULL)
        return CC_ERR_NULL;
    signer_wipe(signer);
    if (wrapped_key_object_len == 0u ||
        wrapped_key_object_len > SB_SDM_SIGNER_MAX_KEY_OBJECT ||
        (wrapped_key_object_len & 3u) != 0u || key_uid == 0u ||
        first_context_id == 0u)
        return CC_ERR_SIZE;

    signer->mailbox = mailbox;
    if (sb_sdm_mailbox_command_mode(mailbox, MBOX_FCS_OPEN_CS_SESSION,
                                    SB_SDM_MAILBOX_DIRECT, NULL, 0u,
                                    &signer->session_id, 1u,
                                    &response_count) != SB_SDM_MAILBOX_OK ||
        response_count != 1u || signer->session_id == 0u)
        goto fail;

    request[0] = signer->session_id;
    request[1] = 0u;
    request[2] = 0u;
    object_words = wrapped_key_object_len / 4u;
    for (size_t word = 0u; word < object_words; ++word)
        request[FCS_IMPORT_HEADER_WORDS + word] =
            load_le32(wrapped_key_object + word * 4u);

    response_count = 0u;
    if (sb_sdm_mailbox_command_mode(
            mailbox, MBOX_FCS_IMPORT_CS_KEY, SB_SDM_MAILBOX_INDIRECT,
            request, FCS_IMPORT_HEADER_WORDS + object_words,
            NULL, 0u, &response_count) != SB_SDM_MAILBOX_OK ||
        response_count != 0u)
        goto fail;

    signer->key_uid = key_uid;
    signer->next_context_id = first_context_id;
    signer->ready = 1;
    result = CC_OK;
    goto out;

fail:
    if (signer->session_id != 0u)
        (void)close_owned_session(signer);
    else
        signer_wipe(signer);
out:
    secure_clear(request, sizeof request);
    return result;
}

cc_status_t sb_sdm_signer_close(sb_sdm_signer_t *signer)
{
    if (signer == NULL)
        return CC_ERR_NULL;
    if (signer->mailbox == NULL || signer->session_id == 0u) {
        signer_wipe(signer);
        return CC_OK;
    }
    return close_owned_session(signer);
}

cc_status_t sb_sdm_signer_sign(void *opaque,
                               const uint8_t *tbs, size_t tbs_len,
                               uint8_t *sig, size_t *sig_len)
{
    sb_sdm_signer_t *signer = (sb_sdm_signer_t *)opaque;
    uint32_t request[FCS_SIGN_REQUEST_WORDS];
    uint32_t response[FCS_SIGNATURE_WORDS];
    size_t response_count = 0u;
    size_t capacity;
    cc_status_t result = CC_ERR_INTERNAL;

    if (sig_len == NULL)
        return CC_ERR_NULL;
    capacity = *sig_len;
    *sig_len = 0u;
    if (sig != NULL)
        secure_clear(sig, capacity);
    if (signer == NULL || tbs == NULL || sig == NULL)
        return CC_ERR_NULL;
    if (!signer->ready || signer->mailbox == NULL ||
        signer->session_id == 0u || signer->next_context_id == 0u)
        return CC_ERR_UNSUPPORTED;
    if (tbs_len != SB_SDM_SIGNER_SHA384_BYTES ||
        capacity < SB_SDM_SIGNER_P384_BYTES)
        return CC_ERR_SIZE;
    if (signer->next_context_id == UINT32_MAX) {
        (void)close_owned_session(signer);
        return CC_ERR_INTERNAL;
    }

    request[0] = signer->session_id;
    request[1] = signer->next_context_id;
    request[2] = FCS_CRYPTO_PARAM_SIZE |
                 ((FCS_FLAG_INIT | FCS_FLAG_UPDATE | FCS_FLAG_FINALIZE)
                  << FCS_FLAG_OFFSET);
    request[3] = signer->key_uid;
    request[4] = FCS_ECC_CURVE_NIST_P384;
    for (size_t word = 0u; word < FCS_HASH_WORDS; ++word)
        request[FCS_SIGN_HEADER_WORDS + word] =
            load_le32(tbs + word * 4u);

    if (sb_sdm_mailbox_command_mode(
            signer->mailbox, MBOX_FCS_ECDSA_HASH_SIGN_REQ,
            SB_SDM_MAILBOX_DIRECT, request, FCS_SIGN_REQUEST_WORDS,
            response, FCS_SIGNATURE_WORDS,
            &response_count) != SB_SDM_MAILBOX_OK ||
        response_count != FCS_SIGNATURE_WORDS)
        goto fatal;

    for (size_t word = 0u; word < FCS_SIGNATURE_WORDS; ++word)
        store_le32(sig + word * 4u, response[word]);
    signer->next_context_id++;
    result = CC_OK;
    goto out;

fatal:
    (void)close_owned_session(signer);
out:
    secure_clear(request, sizeof request);
    secure_clear(response, sizeof response);
    if (result != CC_OK) {
        secure_clear(sig, capacity);
        return result;
    }
    *sig_len = SB_SDM_SIGNER_P384_BYTES;
    return CC_OK;
}

cc_status_t sb_sdm_signer_verify_identity(
    sb_sdm_signer_t *signer,
    const uint8_t public_key[SB_SDM_SIGNER_P384_PUBLIC_BYTES],
    size_t public_key_len)
{
    static const uint8_t challenge[] =
        "CXLTEE SDM identity binding v1";
    uint8_t digest[SB_SDM_SIGNER_SHA384_BYTES];
    uint8_t signature[SB_SDM_SIGNER_P384_BYTES];
    br_sha384_context hash;
    br_ec_public_key key;
    size_t signature_len = sizeof signature;
    cc_status_t status;
    uint32_t verified;

    if (signer == NULL || public_key == NULL)
        return CC_ERR_NULL;
    if (!signer->ready || signer->mailbox == NULL ||
        signer->session_id == 0u)
        return CC_ERR_UNSUPPORTED;
    if (public_key_len != SB_SDM_SIGNER_P384_PUBLIC_BYTES ||
        public_key[0] != 0x04u)
        return CC_ERR_SIZE;

    br_sha384_init(&hash);
    br_sha384_update(&hash, challenge, sizeof challenge - 1u);
    br_sha384_out(&hash, digest);
    secure_clear(&hash, sizeof hash);
    status = sb_sdm_signer_sign(signer, digest, sizeof digest,
                                signature, &signature_len);
    if (status != CC_OK) {
        secure_clear(digest, sizeof digest);
        return status;
    }

    key.curve = BR_EC_secp384r1;
    key.q = (unsigned char *)(uintptr_t)public_key;
    key.qlen = public_key_len;
    verified = br_ecdsa_i31_vrfy_raw(&br_ec_prime_i31,
                                      digest, sizeof digest, &key,
                                      signature, signature_len);
    secure_clear(digest, sizeof digest);
    secure_clear(signature, sizeof signature);
    secure_clear(&key, sizeof key);
    if (verified != 0u)
        return CC_OK;

    (void)close_owned_session(signer);
    return CC_ERR_VERIFY;
}
