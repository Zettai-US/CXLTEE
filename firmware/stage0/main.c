#include <stdint.h>

#include "platform.h"

_Static_assert(CXLTEE_STAGE1_ENTRY >= CXLTEE_STAGE1_BASE,
               "Stage 1 entry below Stage 1 memory");
_Static_assert(CXLTEE_STAGE1_ENTRY < CXLTEE_STAGE1_LIMIT,
               "Stage 1 entry outside Stage 1 memory");

uintptr_t __attribute__((noinline)) stage0_authorize_handoff(void)
{
    if (CXLTEE_BOOT_STATE != CXLTEE_BOOT_RESET_LOCKED)
        return 0;
    /* Stage 1 must run to obtain and verify the SDM root evidence. */
    if ((CXLTEE_BOOT_STATUS & CXLTEE_BOOT_STATUS_ZEROIZED) == 0u)
        return 0;

    CXLTEE_BOOT_COMMAND = CXLTEE_BOOT_CMD_ENTER_STAGE1;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
    return (uintptr_t)CXLTEE_STAGE1_ENTRY;
}
