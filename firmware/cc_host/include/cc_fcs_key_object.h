#ifndef CC_FCS_KEY_OBJECT_H
#define CC_FCS_KEY_OBJECT_H

#include <stddef.h>
#include <stdint.h>

/* Agilex 7 FCS version-0 P-384 signing envelope. These checks only admit
 * a structurally protected object. SDM must authenticate its MAC on import;
 * the signer challenge must then bind it to the certificate public key.
 * Neither the protection flag nor a nonzero MAC proves authenticity here.
 */
#define CC_FCS_P384_OBJECT_MIN 160u
#define CC_FCS_KEY_OBJECT_MAX 364u

static inline uint32_t cc_fcs_load_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static inline int cc_fcs_wrapped_p384_valid(const uint8_t *object,
                                           size_t length, uint32_t uid)
{
    uint32_t conditions, usage;
    uint8_t mac_nonzero = 0u;
    size_t encoded_length;

    if (object == NULL || uid == 0u || length < CC_FCS_P384_OBJECT_MIN ||
        length > CC_FCS_KEY_OBJECT_MAX || (length & 3u) != 0u)
        return 0;
    encoded_length = (size_t)object[4] | ((size_t)object[5] << 8);
    usage = cc_fcs_load_le32(object + 24);
    conditions = cc_fcs_load_le32(object + 28);
    if (cc_fcs_load_le32(object) != UINT32_C(0x43736b4f) ||
        encoded_length != length || object[6] != 0u || object[7] != 0u ||
        cc_fcs_load_le32(object + 8) != uid ||
        cc_fcs_load_le32(object + 12) != 0u ||
        cc_fcs_load_le32(object + 16) != 0u ||
        (object[20] != 1u && object[20] != 2u) || object[21] != 0u ||
        object[22] != 3u || object[23] != 3u ||
        (usage != 4u && usage != 12u) || (conditions & 7u) != 0u ||
        conditions != length - CC_FCS_P384_OBJECT_MIN)
        return 0;

    /* Conditions stay opaque here: SDM enforces their authenticated policy.
     * The length comparison above bounds every following access, including
     * on 32-bit hosts where an unchecked offset addition could wrap. */
    if (cc_fcs_load_le32(object + 44u + conditions) != UINT32_C(0x43736b64))
        return 0;
    for (size_t i = length - 48u; i < length; ++i)
        mac_nonzero |= object[i];
    return mac_nonzero != 0u;
}

#endif
