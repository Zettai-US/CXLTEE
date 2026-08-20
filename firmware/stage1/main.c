#include <stddef.h>
#include <stdint.h>

#include "cxltee_runtime_handoff.h"
#include "platform.h"
#include "sb_pmp.h"
#include "sb_runtime_admit.h"
#include "sb_runtime_profile.h"
#include "sb_sdm_flash.h"
#include "sb_sdm_mailbox.h"
#include "sb_sdm_root_verify.h"
#include "sb_sdm_spdm_transport.h"
#include "sb_trust_mmio.h"

static sb_sdm_mailbox_t sdm_mailbox;
static sb_sdm_spdm_transport_t sdm_spdm_transport;
static sb_sdm_root_evidence_t root_evidence;
static sb_sdm_flash_t runtime_flash;
static sb_runtime_profile_t runtime_profile;
static sb_verify_workspace_t verify_workspace;
static sb_verify_result_t verify_result;

#define CXLTEE_RUNTIME_BASE      UINT64_C(0x80040000)
#define CXLTEE_RUNTIME_CAPACITY  UINT32_C(0x40000)
#define CXLTEE_WORKSPACE_BASE    UINT64_C(0x80080000)
#define CXLTEE_WORKSPACE_END     UINT64_C(0x80090000)

_Static_assert(CXLTEE_SHA384_SIZE == SB_SHA384_DIGEST_SIZE,
               "Stage-1 and Runtime measurement ABI must match");

static uint32_t sdm_read32(void *ctx, uint32_t offset)
{
    (void)ctx;
    return cxltee_mmio_read32(CXLTEE_SDM_MBOX_BASE, offset);
}

static void sdm_write32(void *ctx, uint32_t offset, uint32_t value)
{
    (void)ctx;
    cxltee_mmio_write32(CXLTEE_SDM_MBOX_BASE, offset, value);
}

static void root_commit(const sb_sdm_root_evidence_t *evidence)
{
    for (size_t word = 0; word < SB_TRUST_ROOT_MEASUREMENT_WORDS; word++) {
        cxltee_mmio_write32(CXLTEE_TRUST_CSR_BASE,
                            SB_TRUST_ROOT_MEASUREMENT_WORD0 +
                                (uint32_t)(word * sizeof(uint32_t)),
                            evidence->configuration_measurement[word]);
    }
    cxltee_mmio_write32(CXLTEE_TRUST_CSR_BASE, SB_TRUST_ROOT_POLICY,
                        evidence->policy);
    __asm__ volatile("fence iorw, iorw" ::: "memory");
    cxltee_mmio_write32(CXLTEE_TRUST_CSR_BASE, SB_TRUST_ROOT_COMMIT,
                        SB_TRUST_ROOT_COMMIT_VALID);
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

static void trust_write32(void *ctx, uint32_t offset, uint32_t value)
{
    (void)ctx;
    cxltee_mmio_write32(CXLTEE_TRUST_CSR_BASE, offset, value);
}

static uint32_t trust_read32(void *ctx, uint32_t offset)
{
    (void)ctx;
    return cxltee_mmio_read32(CXLTEE_TRUST_CSR_BASE, offset);
}

static void trust_fence(void *ctx)
{
    (void)ctx;
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

static sb_pmp_status_t apply_hart_pmp(void *ctx,
                                      const sb_pmp_plan_t *plan)
{
    (void)ctx;
    return sb_pmp_apply_riscv(plan);
}

static void prepare_runtime_handoff(const sb_verify_result_t *result)
{
    volatile cxltee_runtime_handoff_t *handoff =
        (volatile cxltee_runtime_handoff_t *)(uintptr_t)CXLTEE_WORKSPACE_BASE;
    handoff->magic = CXLTEE_HANDOFF_MAGIC;
    handoff->version = CXLTEE_HANDOFF_VERSION;
    handoff->security_version = result->security_version;
    for (size_t byte = 0u; byte < sizeof result->measurement; ++byte)
        handoff->runtime_measurement[byte] = result->measurement[byte];
    __asm__ volatile("fence rw, rw" ::: "memory");
}

static void __attribute__((noreturn)) enter_runtime_s_mode(uint64_t entry)
{
    register uintptr_t handoff_address = (uintptr_t)CXLTEE_WORKSPACE_BASE;
    register uintptr_t stack_address = (uintptr_t)CXLTEE_WORKSPACE_END;
    register uintptr_t entry_address = (uintptr_t)entry;

    __asm__ volatile(
        "fence rw, rw\n\t"
        "fence.i\n\t"
        "csrw satp, zero\n\t"
        "sfence.vma zero, zero\n\t"
        "csrw mie, zero\n\t"
        "csrw mepc, %[entry]\n\t"
        "csrr t0, mstatus\n\t"
        "li t1, 0x1888\n\t"
        "not t1, t1\n\t"
        "and t0, t0, t1\n\t"
        "li t1, 0x800\n\t"
        "or t0, t0, t1\n\t"
        "csrw mstatus, t0\n\t"
        "mv sp, %[stack]\n\t"
        "mv a0, %[handoff]\n\t"
        "mret\n\t"
        :
        : [entry] "r"(entry_address), [stack] "r"(stack_address),
          [handoff] "r"(handoff_address)
        : "t0", "t1", "memory");
    __builtin_unreachable();
}

static void __attribute__((noreturn)) stage1_fail_stop(void)
{
    cxltee_mmio_write32(CXLTEE_BOOT_CSR_BASE,
                        CXLTEE_BOOT_COMMAND_OFFSET,
                        CXLTEE_BOOT_CMD_FORCE_FAIL);
    __asm__ volatile("fence iorw, iorw" ::: "memory");
    for (;;) {
        __asm__ volatile("wfi");
    }
}

void __attribute__((noreturn)) stage1_main(void)
{
    sb_boot_media_t boot_media;
    sb_signature_verifier_t signature_verifier;
    sb_runtime_admit_io_t admit_io;
    sb_status_t verify_status;
    sb_runtime_admit_status_t admit_status;
    uint32_t boot_state = cxltee_mmio_read32(
        CXLTEE_BOOT_CSR_BASE, CXLTEE_BOOT_STATE_OFFSET);
    uint32_t boot_status = cxltee_mmio_read32(
        CXLTEE_BOOT_CSR_BASE, CXLTEE_BOOT_STATUS_OFFSET);

    if (boot_state != CXLTEE_BOOT_STAGE1_RUNNING ||
        (boot_status & CXLTEE_BOOT_STATUS_ZEROIZED) == 0u)
        stage1_fail_stop();

    sb_sdm_mailbox_init(&sdm_mailbox, sdm_read32, sdm_write32, NULL,
                        UINT32_C(1000000), 1u);
    sb_sdm_spdm_transport_init(&sdm_spdm_transport, &sdm_mailbox);

    if (sb_sdm_root_verify(&sdm_spdm_transport, &root_evidence) !=
        SB_SDM_ROOT_OK)
        stage1_fail_stop();

    root_commit(&root_evidence);
    if ((cxltee_mmio_read32(CXLTEE_TRUST_CSR_BASE, SB_TRUST_STATUS) &
         SB_TRUST_STATUS_ROOT_READY) == 0u)
        stage1_fail_stop();

    cxltee_mmio_write32(CXLTEE_BOOT_CSR_BASE,
                        CXLTEE_BOOT_COMMAND_OFFSET,
                        CXLTEE_BOOT_CMD_BEGIN_VERIFY);
    __asm__ volatile("fence iorw, iorw" ::: "memory");

    if (cxltee_mmio_read32(CXLTEE_BOOT_CSR_BASE,
                           CXLTEE_BOOT_STATE_OFFSET) !=
        CXLTEE_BOOT_RUNTIME_VERIFY)
        stage1_fail_stop();
    if (!sb_runtime_load_profile(&runtime_profile) ||
        !sb_runtime_profile_validate(&runtime_profile))
        stage1_fail_stop();

    sb_sdm_flash_init(&runtime_flash, &sdm_mailbox,
                      runtime_profile.flash_slot_base,
                      runtime_profile.manifest.slot_size,
                      runtime_profile.flash_chip_select);
    if (sb_sdm_flash_open(&runtime_flash) != SB_SDM_FLASH_OK)
        stage1_fail_stop();

    boot_media.read_exact = sb_sdm_flash_read_exact;
    boot_media.ctx = &runtime_flash;
    boot_media.slot_size = runtime_profile.manifest.slot_size;
    signature_verifier.verify_p384 = sb_runtime_verify_p384;
    signature_verifier.ctx = &runtime_profile;
    verify_status = sb_verify_runtime(
        &boot_media, &runtime_profile.manifest,
        (uint8_t *)(uintptr_t)CXLTEE_RUNTIME_BASE,
        CXLTEE_RUNTIME_CAPACITY, &signature_verifier,
        &verify_workspace, &verify_result);
    if (sb_sdm_flash_close(&runtime_flash) != SB_SDM_FLASH_OK ||
        verify_status != SB_OK)
        stage1_fail_stop();

    prepare_runtime_handoff(&verify_result);
    admit_io.write32 = trust_write32;
    admit_io.read32 = trust_read32;
    admit_io.fence = trust_fence;
    admit_io.apply_pmp = apply_hart_pmp;
    admit_io.ctx = NULL;
    admit_status = sb_runtime_admit(&runtime_profile, &verify_result,
                                    &admit_io);
    if (admit_status != SB_RUNTIME_ADMIT_OK)
        stage1_fail_stop();

    cxltee_mmio_write32(CXLTEE_BOOT_CSR_BASE,
                        CXLTEE_BOOT_COMMAND_OFFSET,
                        CXLTEE_BOOT_CMD_RUNTIME_VERIFIED);
    __asm__ volatile("fence iorw, iorw\n\tfence.i" ::: "memory");
    if (cxltee_mmio_read32(CXLTEE_BOOT_CSR_BASE,
                           CXLTEE_BOOT_STATE_OFFSET) !=
        CXLTEE_BOOT_POLICY_LOCKED)
        stage1_fail_stop();
    enter_runtime_s_mode(verify_result.entry_point);
}
