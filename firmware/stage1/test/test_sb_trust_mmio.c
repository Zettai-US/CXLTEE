#include <stdint.h>

#include "sb_trust_mmio.h"

_Static_assert(SB_TRUST_IOPMP_INDEX == 0x180u, "IOPMP index offset drift");
_Static_assert(SB_TRUST_IOPMP_CONTROL == 0x184u, "IOPMP control drift");
_Static_assert(SB_TRUST_IOPMP_COMMAND == 0x19cu, "IOPMP command drift");
_Static_assert(SB_TRUST_KEY_WORD0 == 0x200u, "key staging offset drift");
_Static_assert(SB_TRUST_KEY_COMMAND == 0x220u, "key command drift");
_Static_assert(SB_TRUST_KEY_STATUS == 0x224u, "key status drift");
_Static_assert(SB_TRUST_KDF_EMK_WORD0 == 0x240u, "KDF staging drift");
_Static_assert(SB_TRUST_KDF_COMMAND == 0x260u, "KDF command drift");
_Static_assert(SB_TRUST_KDF_STATUS == 0x264u, "KDF status drift");
_Static_assert(SB_TRUST_KDF_GENERATION == 0x268u, "KDF generation drift");

int main(void)
{
    uint32_t read_only = sb_trust_iopmp_control(1, 1, 0);
    uint32_t read_write = sb_trust_iopmp_control(1, 1, 1);

    if (read_only != (SB_TRUST_IOPMP_ENABLE | SB_TRUST_IOPMP_ALLOW_READ))
        return 1;
    if (read_write != (SB_TRUST_IOPMP_ENABLE |
                       SB_TRUST_IOPMP_ALLOW_READ |
                       SB_TRUST_IOPMP_ALLOW_WRITE))
        return 2;
    if (SB_TRUST_IOPMP_COMMIT == SB_TRUST_IOPMP_LOCK)
        return 3;
    return 0;
}
