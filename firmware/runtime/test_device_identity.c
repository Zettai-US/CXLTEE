#include "device_identity.h"

#include <stdio.h>
#include <string.h>
#include "../tests/fcs_key_object_fixture.h"

static unsigned failures;
static void expect(int condition, const char *name)
{
    if (condition)
        printf("PASS: %s\n", name);
    else {
        fprintf(stderr, "FAIL: %s\n", name);
        failures++;
    }
}

int main(void)
{
    uint8_t chain[52] = {0};
    uint8_t object[TEST_FCS_OBJECT_BYTES];
    uint8_t public_key[97] = {0x04};
    cxltee_device_identity_t identity = {
        chain, sizeof chain, object, sizeof object,
        public_key, sizeof public_key, 7u, 9u
    };

    test_fcs_object(object, 7u);
    chain[0] = sizeof chain;
    expect(cxltee_device_identity_validate(&identity),
           "bounded wrapped P-384 identity profile is accepted");
    const unsigned bad_offsets[] = {0,4,6,7,8,12,16,20,21,22,23,24,28,31,44};
    const uint8_t bad_values[] = {0,112,1,1,8,1,1,0,1,2,1,0,1,255,0};
    for (size_t i = 0; i < sizeof bad_values; ++i) {
        uint8_t saved = object[bad_offsets[i]];
        object[bad_offsets[i]] = bad_values[i];
        expect(!cxltee_device_identity_validate(&identity),
               "plaintext or malformed FCS envelope rejected");
        object[bad_offsets[i]] = saved;
    }
    memset(object + sizeof object - 48u, 0, 48u);
    expect(!cxltee_device_identity_validate(&identity), "absent MAC rejected");
    test_fcs_object(object, 7u);
    object[20] = 2u;
    object[24] = 12u;
    expect(cxltee_device_identity_validate(&identity),
           "PUF protection and sign-plus-verify permission accepted structurally");
    test_fcs_object(object, 7u);
    for (size_t length = 0; length < sizeof object; ++length) {
        identity.wrapped_key_object_len = length;
        expect(!cxltee_device_identity_validate(&identity), "short object rejected");
    }
    identity.wrapped_key_object_len = sizeof object;
    test_fcs_put32(object + 28, UINT32_MAX);
    expect(!cxltee_device_identity_validate(&identity), "condition length overflow rejected");
    test_fcs_object(object, 7u);
    uint8_t conditional[368];
    const size_t condition_lengths[] = {8u, 200u};
    for (size_t i = 0; i < sizeof condition_lengths / sizeof condition_lengths[0]; ++i) {
        size_t length = condition_lengths[i];
        memcpy(conditional, object, 32u);
        memset(conditional + 32u, 0, length);
        memcpy(conditional + 32u + length, object + 32u, sizeof object - 32u);
        size_t total = sizeof object + length;
        conditional[4] = (uint8_t)total;
        conditional[5] = (uint8_t)(total >> 8);
        test_fcs_put32(conditional + 28, (uint32_t)length);
        identity.wrapped_key_object = conditional;
        identity.wrapped_key_object_len = total;
        expect(cxltee_device_identity_validate(&identity),
               "bounded conditions accepted structurally");
    }
    identity.wrapped_key_object_len = sizeof conditional;
    expect(!cxltee_device_identity_validate(&identity), "oversized object rejected");
    identity.wrapped_key_object = object;
    identity.wrapped_key_object_len = sizeof object;
    identity.key_uid = 0u;
    expect(!cxltee_device_identity_validate(&identity),
           "zero key UID is rejected");
    identity.key_uid = 7u;
    identity.wrapped_key_object_len = 15u;
    expect(!cxltee_device_identity_validate(&identity),
           "unaligned wrapped object is rejected");
    identity.wrapped_key_object_len = sizeof object;
    public_key[0] = 0x03u;
    expect(!cxltee_device_identity_validate(&identity),
           "non-uncompressed P-384 public key is rejected");
    memset(&identity, 0xa5, sizeof identity);
    expect(!cxltee_device_identity_load(&identity) &&
           identity.spdm_cert_chain == NULL && identity.key_uid == 0u,
           "checked-in identity profile fails closed");

    if (failures != 0u)
        return 1;
    puts("ALL cxltee_device_identity TESTS PASSED");
    return 0;
}
