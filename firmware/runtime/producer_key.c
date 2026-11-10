#include "producer_key.h"

#include "cc_hkdf.h"

#define PRODUCER_INFO_PREFIX "cxltee producer ingress v1"
#define PRODUCER_KEY_BYTES 32u

static void secure_zero(void *memory, size_t length)
{
    volatile uint8_t *bytes = memory;
    while (length-- != 0u)
        *bytes++ = 0u;
}

cc_status_t cxltee_derive_producer_key(
    const cc_responder_t *responder, uint8_t key_out[32])
{
    static const uint8_t prefix[] = PRODUCER_INFO_PREFIX;
    uint8_t emk[CC_HASH_MAX_SIZE];
    uint8_t info[sizeof prefix - 1u + 4u];
    size_t emk_len;
    cc_status_t status;

    if (key_out == NULL)
        return CC_ERR_NULL;
    secure_zero(key_out, PRODUCER_KEY_BYTES);
    if (responder == NULL)
        return CC_ERR_NULL;
    if (cc_responder_state(responder) != CC_RSP_ESTABLISHED ||
        responder->session_id == 0u)
        return CC_ERR_STATE;
    emk_len = cc_hash_size(responder->hash);
    if (emk_len == 0u)
        return CC_ERR_UNSUPPORTED;

    for (size_t i = 0u; i < sizeof prefix - 1u; ++i)
        info[i] = prefix[i];
    info[sizeof prefix - 1u] = (uint8_t)responder->session_id;
    info[sizeof prefix] = (uint8_t)(responder->session_id >> 8);
    info[sizeof prefix + 1u] = (uint8_t)(responder->session_id >> 16);
    info[sizeof prefix + 2u] = (uint8_t)(responder->session_id >> 24);

    status = cc_responder_export_master_key(responder, emk, emk_len);
    if (status == CC_OK)
        status = cc_hkdf_expand(responder->hash, emk, emk_len,
                                info, sizeof info, key_out, PRODUCER_KEY_BYTES);
    if (status != CC_OK)
        secure_zero(key_out, PRODUCER_KEY_BYTES);
    secure_zero(emk, sizeof emk);
    secure_zero(info, sizeof info);
    return status;
}

cc_status_t cxltee_install_producer_key(
    const cc_responder_t *responder,
    const cc_platform_t *platform,
    unsigned producer_slot)
{
    uint8_t key[PRODUCER_KEY_BYTES];
    if (responder == NULL || platform == NULL || platform->key_install == NULL)
        return CC_ERR_NULL;
    cc_status_t status = cxltee_derive_producer_key(responder, key);
    if (status == CC_OK)
        status = platform->key_install(platform->ctx, producer_slot,
                                       key, sizeof key);
    secure_zero(key, sizeof key);
    return status;
}
