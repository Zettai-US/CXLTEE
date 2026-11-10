#ifndef CXLTEE_STAGE1_PLATFORM_H
#define CXLTEE_STAGE1_PLATFORM_H

#include <stdint.h>

#define CXLTEE_BOOT_CSR_BASE  UINT64_C(0x47fff0080)
#define CXLTEE_TRUST_CSR_BASE UINT64_C(0x47fff0000)
#define CXLTEE_SDM_MBOX_BASE  UINT64_C(0x47ffe0000)

#define CXLTEE_BOOT_STATE_OFFSET   UINT32_C(0x00)
#define CXLTEE_BOOT_COMMAND_OFFSET UINT32_C(0x04)
#define CXLTEE_BOOT_STATUS_OFFSET  UINT32_C(0x08)
#define CXLTEE_BOOT_ERROR_OFFSET   UINT32_C(0x0c)
#define CXLTEE_TEARDOWN_STATUS_OFFSET UINT32_C(0x10)
#define CXLTEE_BOOT_GENERATION_OFFSET UINT32_C(0x18)

#define CXLTEE_BOOT_STAGE1_RUNNING 1u
#define CXLTEE_BOOT_RUNTIME_VERIFY 2u
#define CXLTEE_BOOT_POLICY_LOCKED  3u
#define CXLTEE_BOOT_CMD_BEGIN_VERIFY UINT32_C(0x02)
#define CXLTEE_BOOT_CMD_RUNTIME_VERIFIED UINT32_C(0x03)
#define CXLTEE_BOOT_CMD_FORCE_FAIL   UINT32_C(0x7f)

#define CXLTEE_BOOT_STATUS_ZEROIZED (UINT32_C(1) << 0)
#define CXLTEE_TEARDOWN_STATUS_LOCKED_READY (UINT32_C(1) << 3)
#define CXLTEE_TEARDOWN_STATUS_ROOT_REFRESH_PENDING (UINT32_C(1) << 4)

static inline uint32_t cxltee_mmio_read32(uint64_t base, uint32_t offset)
{
    return *(volatile uint32_t *)(uintptr_t)(base + offset);
}

static inline void cxltee_mmio_write32(uint64_t base, uint32_t offset,
                                       uint32_t value)
{
    *(volatile uint32_t *)(uintptr_t)(base + offset) = value;
}

#endif
