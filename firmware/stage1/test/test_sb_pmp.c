#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "sb_pmp.h"

static unsigned run_count;
static unsigned fail_count;

static void expect(int condition, const char *name)
{
    ++run_count;
    if (!condition) {
        ++fail_count;
        fprintf(stderr, "FAIL: %s\n", name);
    } else {
        printf("PASS: %s\n", name);
    }
}

static sb_pmp_policy_t valid_policy(void)
{
    sb_pmp_policy_t policy = {
        .runtime = { UINT64_C(0x80040000), UINT64_C(0x40000), SB_PMP_RX },
        .workspace = { UINT64_C(0x80080000), UINT64_C(0x10000), SB_PMP_RW },
        .shared_ciphertext = {
            UINT64_C(0x100000000), UINT64_C(0x40000000), SB_PMP_RW
        },
        .safe_mmio = { UINT64_C(0x47ffe0000), UINT64_C(0x10000), SB_PMP_RW }
    };
    return policy;
}

static void test_policy_encoding(void)
{
    sb_pmp_policy_t policy = valid_policy();
    sb_pmp_plan_t plan;

    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_OK,
           "valid S-mode whitelist builds");
    expect(plan.pmpaddr[0] == UINT64_C(0x20017fff),
           "runtime NAPOT encoding is exact");
    expect(plan.pmpaddr[1] == UINT64_C(0x20021fff),
           "workspace NAPOT encoding is exact");
    expect(plan.pmpaddr[2] == UINT64_C(0x47ffffff),
           "shared ciphertext NAPOT encoding is exact");
    expect(plan.pmpaddr[3] == UINT64_C(0x11fff9fff),
           "safe MMIO NAPOT encoding is exact");
    expect(plan.pmpcfg0 == UINT64_C(0x000000009b9b9b9d),
           "runtime is RX while all other regions are locked NX");
    expect(plan.active_entries == 4, "only declared regions are exposed");

    policy.shared_ciphertext = (sb_pmp_region_t){0};
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_OK &&
           plan.active_entries == 3 && plan.pmpaddr[2] == 0 &&
           plan.pmpcfg0 == UINT64_C(0x9b009b9d),
           "native MMIO profile leaves shared entry OFF and remaining whitelist locked");
    policy.shared_ciphertext.permissions = SB_PMP_RW;
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_ERR_SIZE,
           "disabled shared entry cannot retain permissions");
    policy.shared_ciphertext.permissions = 0;
    policy.shared_ciphertext.base = UINT64_C(0x100000000);
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_ERR_SIZE,
           "disabled shared entry cannot retain an address");

    policy = valid_policy(); policy.runtime.size = UINT64_C(0x30000);
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_ERR_SIZE,
           "non-power-of-two size rejected");
    policy = valid_policy(); policy.workspace.base += 1;
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_ERR_ALIGNMENT,
           "misaligned base rejected");
    policy = valid_policy(); policy.workspace.base = UINT64_C(0x80070000);
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_ERR_OVERLAP,
           "overlapping regions rejected");
    policy = valid_policy(); policy.shared_ciphertext.permissions = SB_PMP_RWX;
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_ERR_PERMISSION,
           "executable shared ciphertext rejected");
    policy = valid_policy(); policy.safe_mmio.permissions = SB_PMP_W;
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_ERR_PERMISSION,
           "write-without-read permission rejected");
    policy = valid_policy();
    policy.safe_mmio = (sb_pmp_region_t){ 0 };
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_OK &&
           plan.active_entries == 3 &&
           ((plan.pmpcfg0 >> 24) & UINT64_C(0xff)) == 0,
           "optional MMIO region can remain inaccessible");
}

typedef struct {
    uint64_t addr[SB_PMP_ENTRY_COUNT];
    uint64_t cfg0;
    unsigned addr_writes;
    unsigned cfg_writes;
    unsigned fences;
    int corrupt_readback;
    int fail_write_index;
    int ignore_cfg_clear;
} mock_csr_t;

static int write_addr(void *opaque, unsigned index, uint64_t value)
{
    mock_csr_t *csr = opaque;
    if ((int)index == csr->fail_write_index)
        return 0;
    csr->addr[index] = value;
    ++csr->addr_writes;
    return 1;
}

static int read_addr(void *opaque, unsigned index, uint64_t *value)
{
    mock_csr_t *csr = opaque;
    *value = csr->addr[index];
    if (csr->corrupt_readback && index == 2)
        *value ^= 1;
    return 1;
}

static int write_cfg0(void *opaque, uint64_t value)
{
    mock_csr_t *csr = opaque;
    if (value != 0 || !csr->ignore_cfg_clear)
        csr->cfg0 = value;
    ++csr->cfg_writes;
    return 1;
}

static int read_cfg0(void *opaque, uint64_t *value)
{
    mock_csr_t *csr = opaque;
    *value = csr->cfg0;
    return 1;
}

static void fence_io(void *opaque)
{
    mock_csr_t *csr = opaque;
    ++csr->fences;
}

static sb_pmp_csr_io_t mock_io(mock_csr_t *csr)
{
    const sb_pmp_csr_io_t io = {
        .write_addr = write_addr,
        .read_addr = read_addr,
        .write_cfg0 = write_cfg0,
        .read_cfg0 = read_cfg0,
        .fence = fence_io,
        .ctx = csr
    };
    return io;
}

static void test_apply_and_readback(void)
{
    sb_pmp_policy_t policy = valid_policy();
    sb_pmp_plan_t plan;
    mock_csr_t csr;
    sb_pmp_csr_io_t io;
    memset(&csr, 0, sizeof csr);
    csr.fail_write_index = -1;
    io = mock_io(&csr);
    expect(sb_pmp_build_plan(&policy, &plan) == SB_PMP_OK,
           "apply fixture builds");
    expect(sb_pmp_apply_plan(&plan, &io) == SB_PMP_OK,
           "PMP plan writes and reads back");
    expect(csr.addr_writes == SB_PMP_ENTRY_COUNT && csr.cfg_writes == 2 &&
           csr.fences == 1 && csr.cfg0 == plan.pmpcfg0,
           "all addresses precede one locked final configuration");

    memset(&csr, 0, sizeof csr); csr.fail_write_index = -1;
    csr.cfg0 = UINT64_C(0x80);
    io = mock_io(&csr);
    expect(sb_pmp_apply_plan(&plan, &io) == SB_PMP_ERR_PRELOCKED,
           "preconfigured PMP cannot be overwritten");
    expect(csr.addr_writes == 0 && csr.cfg_writes == 0,
           "locked OFF entry is rejected without writes");

    /* Match this Rocket's warm-reset behavior: only A/L reset to zero. */
    for (unsigned entry = 0; entry < SB_PMP_ENTRY_COUNT; ++entry) {
        memset(&csr, 0, sizeof csr); csr.fail_write_index = -1;
        csr.cfg0 = UINT64_C(7) << (entry * 8);
        io = mock_io(&csr);
        expect(sb_pmp_apply_plan(&plan, &io) == SB_PMP_OK &&
               csr.cfg0 == plan.pmpcfg0,
               "inactive unlocked permission residue is cleared and plan installed");
        for (unsigned mode = 1; mode < 4; ++mode) {
            memset(&csr, 0, sizeof csr); csr.fail_write_index = -1;
            csr.cfg0 = (uint64_t)(mode << 3) << (entry * 8);
            io = mock_io(&csr);
            expect(sb_pmp_apply_plan(&plan, &io) == SB_PMP_ERR_PRELOCKED &&
                   csr.addr_writes == 0 && csr.cfg_writes == 0,
                   "every active address mode remains rejected without writes");
        }
        memset(&csr, 0, sizeof csr); csr.fail_write_index = -1;
        csr.cfg0 = UINT64_C(0x80) << (entry * 8);
        io = mock_io(&csr);
        expect(sb_pmp_apply_plan(&plan, &io) == SB_PMP_ERR_PRELOCKED &&
               csr.addr_writes == 0 && csr.cfg_writes == 0,
               "any retained lock remains rejected without writes");
    }

    memset(&csr, 0, sizeof csr); csr.fail_write_index = -1;
    csr.cfg0 = UINT64_C(0x03000305); csr.ignore_cfg_clear = 1;
    io = mock_io(&csr);
    expect(sb_pmp_apply_plan(&plan, &io) == SB_PMP_ERR_READBACK &&
           csr.addr_writes == 0 && csr.cfg_writes == 1,
           "ignored OFF-state clear fails before programming addresses");

    memset(&csr, 0, sizeof csr); csr.fail_write_index = -1;
    csr.corrupt_readback = 1;
    io = mock_io(&csr);
    expect(sb_pmp_apply_plan(&plan, &io) == SB_PMP_ERR_READBACK,
           "address readback corruption fails closed");

    memset(&csr, 0, sizeof csr); csr.fail_write_index = 3;
    io = mock_io(&csr);
    expect(sb_pmp_apply_plan(&plan, &io) == SB_PMP_ERR_CSR,
           "CSR write failure is reported");
}

int main(void)
{
    test_policy_encoding();
    test_apply_and_readback();
    if (fail_count) {
        fprintf(stderr, "%u/%u PMP tests failed\n", fail_count, run_count);
        return 1;
    }
    printf("ALL %u PMP TESTS PASSED\n", run_count);
    return 0;
}
