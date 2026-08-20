#ifndef CXLTEE_DEVICE_IDENTITY_H
#define CXLTEE_DEVICE_IDENTITY_H

#include <stddef.h>
#include <stdint.h>

#define CXLTEE_DEVICE_CHAIN_MAX       8192u
#define CXLTEE_DEVICE_KEY_OBJECT_MAX  364u
#define CXLTEE_DEVICE_P384_PUBLIC_KEY 97u

typedef struct {
    const uint8_t *spdm_cert_chain;
    size_t spdm_cert_chain_len;
    const uint8_t *wrapped_key_object;
    size_t wrapped_key_object_len;
    const uint8_t *leaf_public_key;
    size_t leaf_public_key_len;
    uint32_t key_uid;
    uint32_t first_context_id;
} cxltee_device_identity_t;

int cxltee_device_identity_load(cxltee_device_identity_t *identity);
int cxltee_device_identity_validate(const cxltee_device_identity_t *identity);

#endif
