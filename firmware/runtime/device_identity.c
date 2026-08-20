#include "device_identity.h"

int cxltee_device_identity_validate(const cxltee_device_identity_t *identity)
{
    size_t encoded_length;

    if (identity == NULL || identity->spdm_cert_chain == NULL ||
        identity->wrapped_key_object == NULL ||
        identity->leaf_public_key == NULL ||
        identity->spdm_cert_chain_len < 52u ||
        identity->spdm_cert_chain_len > CXLTEE_DEVICE_CHAIN_MAX ||
        identity->spdm_cert_chain_len > UINT16_MAX ||
        identity->wrapped_key_object_len == 0u ||
        identity->wrapped_key_object_len > CXLTEE_DEVICE_KEY_OBJECT_MAX ||
        (identity->wrapped_key_object_len & 3u) != 0u ||
        identity->leaf_public_key_len != CXLTEE_DEVICE_P384_PUBLIC_KEY ||
        identity->leaf_public_key[0] != 0x04u ||
        identity->key_uid == 0u || identity->first_context_id == 0u)
        return 0;

    encoded_length = (size_t)identity->spdm_cert_chain[0] |
                     ((size_t)identity->spdm_cert_chain[1] << 8);
    return encoded_length == identity->spdm_cert_chain_len &&
           identity->spdm_cert_chain[2] == 0u &&
           identity->spdm_cert_chain[3] == 0u;
}
