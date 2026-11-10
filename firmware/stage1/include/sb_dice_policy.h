#ifndef SB_DICE_POLICY_H
#define SB_DICE_POLICY_H
#include <stddef.h>
#include <stdint.h>
typedef struct {
  unsigned present, layer, operational_flags, firmware_flags_present;
} sb_dice_policy_t;
/* Parse only; results are NOT authenticated until the original certificate
 * bytes pass chain signature validation. No trust may be granted from this API.
 */
int sb_dice_certificate_parse(const uint8_t *der, size_t size,
                              sb_dice_policy_t *out);
int sb_dice_extension_oid(const unsigned char *oid, size_t size);
#endif
