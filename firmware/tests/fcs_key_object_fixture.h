#ifndef CXLTEE_TEST_FCS_KEY_OBJECT_FIXTURE_H
#define CXLTEE_TEST_FCS_KEY_OBJECT_FIXTURE_H
#include <stddef.h>
#include <stdint.h>
#define TEST_FCS_OBJECT_BYTES 160u
/* Synthetic envelope only. Dummy ciphertext and MAC cannot pass real SDM
 * authentication and must never be used as deployment credentials. */
static inline void test_fcs_put32(uint8_t *p, uint32_t v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = (uint8_t)(v >> (8u * i));
}
static inline void test_fcs_object(uint8_t object[TEST_FCS_OBJECT_BYTES], uint32_t uid)
{
    for (size_t i = 0; i < TEST_FCS_OBJECT_BYTES; ++i) object[i] = 0u;
    test_fcs_put32(object, UINT32_C(0x43736b4f));
    object[4] = TEST_FCS_OBJECT_BYTES;
    test_fcs_put32(object + 8, uid);
    object[20] = 1u; /* device UDS wrapping */
    object[22] = 3u; /* 384 bits */
    object[23] = 3u; /* NIST curve */
    object[24] = 4u; /* sign */
    test_fcs_put32(object + 44, UINT32_C(0x43736b64));
    for (size_t i = 48; i < TEST_FCS_OBJECT_BYTES; ++i) object[i] = 0xa5u;
}
#endif
