#include <stddef.h>
#include <stdint.h>

#include "cxltee_runtime_handoff.h"
#include "platform.h"
#include "sb_pmp.h"
#include "sb_runtime_admit.h"
#include "sb_runtime_profile.h"
#include "sb_sdm_flash.h"
#include "sb_embedded_media.h"
#include "sb_sdm_mailbox.h"
#include "sb_sdm_root_verify.h"
#include "sb_managed_root.h"
#include "sb_sdm_spdm_transport.h"
#include "sb_trust_mmio.h"

static sb_sdm_mailbox_t sdm_mailbox;
static sb_sdm_spdm_transport_t sdm_spdm_transport;
static sb_sdm_root_evidence_t root_evidence;
static sb_sdm_flash_t runtime_flash;
static sb_embedded_media_t embedded_media;
static sb_runtime_profile_t runtime_profile;
static sb_verify_workspace_t verify_workspace;
static sb_verify_result_t verify_result;

static void __attribute__((noreturn)) stage1_fail_stop(void);

#define CXLTEE_RUNTIME_BASE      UINT64_C(0x80040000)
#define CXLTEE_RUNTIME_CAPACITY  UINT32_C(0x40000)
#define CXLTEE_WORKSPACE_BASE    UINT64_C(0x80080000)
#define CXLTEE_WORKSPACE_END     UINT64_C(0x80090000)
#define CXLTEE_ROOT_REFRESH_POLL_LIMIT UINT32_C(1000000)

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

static void root_commit(const sb_sdm_root_evidence_t *evidence,
                        uint32_t generation)
{
    for (size_t word = 0; word < SB_TRUST_ROOT_MEASUREMENT_WORDS; word++) {
        cxltee_mmio_write32(CXLTEE_TRUST_CSR_BASE,
                            SB_TRUST_ROOT_MEASUREMENT_WORD0 +
                                (uint32_t)(word * sizeof(uint32_t)),
                            evidence->configuration_measurement[word]);
    }
    cxltee_mmio_write32(CXLTEE_TRUST_CSR_BASE, SB_TRUST_ROOT_POLICY,
                        evidence->policy);
    cxltee_mmio_write32(CXLTEE_TRUST_CSR_BASE, SB_TRUST_ROOT_GENERATION,
                        generation);
    __asm__ volatile("fence iorw, iorw" ::: "memory");
    cxltee_mmio_write32(CXLTEE_TRUST_CSR_BASE, SB_TRUST_ROOT_COMMIT,
                        SB_TRUST_ROOT_COMMIT_VALID);
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

/* Observational breadcrumb at existing private DEBUG_STATUS CSR. It grants
 * no authority; PF1 exposes only a synchronized read-only status snapshot. */
static void stage1_diagnostic(uint32_t value)
{
    cxltee_mmio_write32(CXLTEE_TRUST_CSR_BASE, UINT32_C(0x30), value);
    __asm__ volatile("fence iorw, iorw" ::: "memory");
}

static void verify_and_commit_root(uint32_t generation)
{
    stage1_diagnostic(UINT32_C(0x53010000));
#if CXLTEE_MANAGED_DEPLOYMENT
    uint8_t expected_uid[8];
    sb_sdm_root_status_t status = SB_SDM_ROOT_PROVISIONING;
    if (sb_managed_root_load_uid(expected_uid))
        status = sb_managed_root_collect(&sdm_spdm_transport, expected_uid,
                                         &root_evidence);
#else
    sb_sdm_root_status_t status = sb_sdm_root_verify(&sdm_spdm_transport,
                                                    &root_evidence);
#endif
    if (status != SB_SDM_ROOT_OK) {
        uint32_t command = sdm_mailbox.first_error_code != 0u ?
            sdm_mailbox.first_error_command : sdm_mailbox.last_command;
        stage1_diagnostic(UINT32_C(0xd0000000) |
            (((uint32_t)status & 0xfu) << 24) |
            (((uint32_t)sdm_mailbox.first_error_code & 0x7ffu) << 11) |
            (command & 0x7ffu));
        stage1_fail_stop();
    }
    root_commit(&root_evidence, generation);
    uint32_t root_state = cxltee_mmio_read32(CXLTEE_TRUST_CSR_BASE, SB_TRUST_STATUS);
    if (((root_state & SB_TRUST_STATUS_MANAGED_DEPLOYMENT) != 0u) !=
        (CXLTEE_MANAGED_DEPLOYMENT != 0))
        stage1_fail_stop();
    stage1_diagnostic(UINT32_C(0x53020000));
}

static void wait_for_generation_locked_ready(uint32_t boot_generation)
{
    for (uint32_t poll = 0; poll < CXLTEE_ROOT_REFRESH_POLL_LIMIT; poll++) {
        uint32_t generation = cxltee_mmio_read32(
            CXLTEE_BOOT_CSR_BASE, CXLTEE_BOOT_GENERATION_OFFSET);
        uint32_t status = cxltee_mmio_read32(
            CXLTEE_BOOT_CSR_BASE, CXLTEE_TEARDOWN_STATUS_OFFSET);
        if (generation != boot_generation)
            stage1_fail_stop();
        if ((status & (CXLTEE_TEARDOWN_STATUS_LOCKED_READY |
                       CXLTEE_TEARDOWN_STATUS_ROOT_REFRESH_PENDING)) ==
            (CXLTEE_TEARDOWN_STATUS_LOCKED_READY |
             CXLTEE_TEARDOWN_STATUS_ROOT_REFRESH_PENDING))
            return;
    }
    stage1_fail_stop();
}

static void refresh_root_for_generation(uint32_t boot_generation)
{
    verify_and_commit_root(boot_generation);
    for (uint32_t poll = 0; poll < CXLTEE_ROOT_REFRESH_POLL_LIMIT; poll++) {
        uint32_t status = cxltee_mmio_read32(
            CXLTEE_TRUST_CSR_BASE, SB_TRUST_STATUS);
        if ((status & SB_TRUST_STATUS_ROOT_LOST) != 0u)
            stage1_fail_stop();
        if ((status & (SB_TRUST_STATUS_ROOT_READY |
                       SB_TRUST_STATUS_ROOT_REFRESH_CURRENT)) ==
            (SB_TRUST_STATUS_ROOT_READY |
             SB_TRUST_STATUS_ROOT_REFRESH_CURRENT))
            return;
    }
    stage1_fail_stop();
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

/* IA780i Rocket inclusive-cache control: flush64 is at base + 0x200.
 * FENCE.I alone does not drain dirty L2 lines into private runtime RAM.
 * Complete coherent line writebacks before admission irreversibly locks RAM.
 * The control write response waits for the cache flush response. This runs
 * only in Stage1 M-mode; runtime S-mode is not granted this control aperture.
 */
static void drain_runtime_cache(void)
{
    volatile uint64_t *const flush64 =
        (volatile uint64_t *)(uintptr_t)UINT64_C(0x02010200);
    __asm__ volatile("fence iorw, iorw\n\tfence.i" ::: "memory");
    for (uint64_t address = CXLTEE_RUNTIME_BASE;
         address < CXLTEE_RUNTIME_BASE + CXLTEE_RUNTIME_CAPACITY;
         address += UINT64_C(64)) {
        *flush64 = address;
        __asm__ volatile("fence iorw, iorw" ::: "memory");
    }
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
        /* Runtime reads the cycle CSR; S-mode cannot write it or inhibit it.
         * Keep U-mode counter access disabled. */
        "li t0, 1\n\t"
        "csrc mcountinhibit, t0\n\t"
        "csrw mcounteren, t0\n\t"
        "csrw scounteren, zero\n\t"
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
    uint32_t boot_generation = cxltee_mmio_read32(
        CXLTEE_BOOT_CSR_BASE, CXLTEE_BOOT_GENERATION_OFFSET);

    if (boot_state != CXLTEE_BOOT_STAGE1_RUNNING ||
        (boot_status & CXLTEE_BOOT_STATUS_ZEROIZED) == 0u)
        stage1_fail_stop();

    sb_sdm_mailbox_init(&sdm_mailbox, sdm_read32, sdm_write32, NULL,
                        UINT32_C(1000000), 1u);
    sb_sdm_spdm_transport_init(&sdm_spdm_transport, &sdm_mailbox);

    if (boot_generation == 0u)
        verify_and_commit_root(boot_generation);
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
    stage1_diagnostic(UINT32_C(0x53030000));
    if (!sb_runtime_load_profile(&runtime_profile) ||
        !sb_runtime_profile_validate(&runtime_profile)) {
        stage1_diagnostic(UINT32_C(0xe1000000));
        stage1_fail_stop();
    }

    if (runtime_profile.media_kind == SB_RUNTIME_MEDIA_EMBEDDED_ROM) {
        embedded_media.bytes = (const volatile uint8_t *)(uintptr_t)SB_EMBEDDED_SLOT_BASE;
        embedded_media.size = SB_EMBEDDED_SLOT_SIZE;
        boot_media.read_exact = sb_embedded_read_exact;
        boot_media.ctx = &embedded_media;
    } else {
        sb_sdm_flash_init(&runtime_flash, &sdm_mailbox,
                          runtime_profile.flash_slot_base,
                          runtime_profile.manifest.slot_size,
                          runtime_profile.flash_chip_select);
        if (sb_sdm_flash_open(&runtime_flash) != SB_SDM_FLASH_OK)
            stage1_fail_stop();
        boot_media.read_exact = sb_sdm_flash_read_exact;
        boot_media.ctx = &runtime_flash;
    }
    boot_media.slot_size = runtime_profile.manifest.slot_size;
    signature_verifier.verify_p384 = sb_runtime_verify_p384;
    signature_verifier.ctx = &runtime_profile;
    stage1_diagnostic(UINT32_C(0x53040000));
    verify_status = sb_verify_runtime(
        &boot_media, &runtime_profile.manifest,
        (uint8_t *)(uintptr_t)CXLTEE_RUNTIME_BASE,
        CXLTEE_RUNTIME_CAPACITY, &signature_verifier,
        &verify_workspace, &verify_result);
    if ((runtime_profile.media_kind == SB_RUNTIME_MEDIA_SDM_QSPI &&
         sb_sdm_flash_close(&runtime_flash) != SB_SDM_FLASH_OK) ||
        verify_status != SB_OK) {
        stage1_diagnostic(UINT32_C(0xe2000000) | (uint32_t)verify_status);
        stage1_fail_stop();
    }

    drain_runtime_cache();
    prepare_runtime_handoff(&verify_result);
    admit_io.write32 = trust_write32;
    admit_io.read32 = trust_read32;
    admit_io.fence = trust_fence;
    admit_io.apply_pmp = apply_hart_pmp;
    admit_io.ctx = NULL;
    admit_status = sb_runtime_admit(&runtime_profile, &verify_result,
                                    &admit_io);
    if (admit_status != SB_RUNTIME_ADMIT_OK) {
        stage1_diagnostic(UINT32_C(0xe3000000) | (uint32_t)admit_status);
        stage1_fail_stop();
    }

    cxltee_mmio_write32(CXLTEE_BOOT_CSR_BASE,
                        CXLTEE_BOOT_COMMAND_OFFSET,
                        CXLTEE_BOOT_CMD_RUNTIME_VERIFIED);
    __asm__ volatile("fence iorw, iorw\n\tfence.i" ::: "memory");
    if (cxltee_mmio_read32(CXLTEE_BOOT_CSR_BASE,
                           CXLTEE_BOOT_STATE_OFFSET) !=
        CXLTEE_BOOT_POLICY_LOCKED)
        stage1_fail_stop();
    if (boot_generation != 0u) {
        wait_for_generation_locked_ready(boot_generation);
        refresh_root_for_generation(boot_generation);
    }
    stage1_diagnostic(UINT32_C(0x53050000));
    enter_runtime_s_mode(verify_result.entry_point);
}
