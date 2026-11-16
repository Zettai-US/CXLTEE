#include "sb_pmp.h"

#define PMP_A_NAPOT 0x18u
#define PMP_L       0x80u

static int is_power_of_two(uint64_t value)
{
    return value != 0 && (value & (value - 1u)) == 0;
}

static sb_pmp_status_t validate_region(const sb_pmp_region_t *region,
                                       uint8_t expected_permissions,
                                       int optional)
{
    if (optional && region->size == 0)
        return region->base == 0 && region->permissions == 0 ?
               SB_PMP_OK : SB_PMP_ERR_SIZE;
    if (region->size < 8 || !is_power_of_two(region->size))
        return SB_PMP_ERR_SIZE;
    if ((region->base & (region->size - 1u)) != 0)
        return SB_PMP_ERR_ALIGNMENT;
    if (region->base > UINT64_MAX - region->size)
        return SB_PMP_ERR_SIZE;
    if (region->permissions != expected_permissions ||
        ((region->permissions & SB_PMP_W) != 0 &&
         (region->permissions & SB_PMP_R) == 0))
        return SB_PMP_ERR_PERMISSION;
    return SB_PMP_OK;
}

static int regions_overlap(const sb_pmp_region_t *a,
                           const sb_pmp_region_t *b)
{
    if (a->size == 0 || b->size == 0)
        return 0;
    return a->base < b->base + b->size && b->base < a->base + a->size;
}

static uint64_t napot_address(const sb_pmp_region_t *region)
{
    return (region->base >> 2) | ((region->size >> 3) - 1u);
}

sb_pmp_status_t sb_pmp_build_plan(const sb_pmp_policy_t *policy,
                                  sb_pmp_plan_t *plan)
{
    const sb_pmp_region_t *regions[4];
    const uint8_t permissions[4] = {
        SB_PMP_RX, SB_PMP_RW, SB_PMP_RW, SB_PMP_RW
    };
    sb_pmp_status_t status;

    if (policy == 0 || plan == 0)
        return SB_PMP_ERR_ARGUMENT;
    regions[0] = &policy->runtime;
    regions[1] = &policy->workspace;
    regions[2] = &policy->shared_ciphertext;
    regions[3] = &policy->safe_mmio;

    for (unsigned i = 0; i < 4; ++i) {
        /* Native MMIO deployments have no Rocket external memory port.
         * A canonical zero shared region leaves PMP entry 2 OFF: S-mode
         * accesses outside the remaining whitelist are still denied. */
        status = validate_region(regions[i], permissions[i], i == 2 || i == 3);
        if (status != SB_PMP_OK)
            return status;
    }
    for (unsigned i = 0; i < 4; ++i)
        for (unsigned j = i + 1; j < 4; ++j)
            if (regions_overlap(regions[i], regions[j]))
                return SB_PMP_ERR_OVERLAP;

    for (unsigned i = 0; i < SB_PMP_ENTRY_COUNT; ++i)
        plan->pmpaddr[i] = 0;
    plan->pmpcfg0 = 0;
    plan->active_entries = 0;
    for (unsigned i = 0; i < 4; ++i) {
        if (regions[i]->size == 0)
            continue;
        plan->pmpaddr[i] = napot_address(regions[i]);
        plan->pmpcfg0 |= (uint64_t)(PMP_L | PMP_A_NAPOT |
                                    regions[i]->permissions) << (8u * i);
        ++plan->active_entries;
    }
    return SB_PMP_OK;
}

sb_pmp_status_t sb_pmp_apply_plan(const sb_pmp_plan_t *plan,
                                  const sb_pmp_csr_io_t *io)
{
    uint64_t value;

    if (plan == 0 || io == 0 || io->write_addr == 0 ||
        io->read_addr == 0 || io->write_cfg0 == 0 ||
        io->read_cfg0 == 0 || io->fence == 0)
        return SB_PMP_ERR_ARGUMENT;
    if (!io->read_cfg0(io->ctx, &value))
        return SB_PMP_ERR_CSR;
    /* Rocket resets A and L, but may retain R/W/X in OFF entries across a
     * hart reset. Those permission bits grant no access while A is OFF.
     * Reject every active or locked entry; clear only inactive, unlocked
     * state and verify the clear before changing any address. */
    if ((value & UINT64_C(0x9898989898989898)) != 0)
        return SB_PMP_ERR_PRELOCKED;
    if (!io->write_cfg0(io->ctx, 0))
        return SB_PMP_ERR_CSR;
    if (!io->read_cfg0(io->ctx, &value))
        return SB_PMP_ERR_CSR;
    if (value != 0)
        return SB_PMP_ERR_READBACK;
    for (unsigned i = 0; i < SB_PMP_ENTRY_COUNT; ++i)
        if (!io->write_addr(io->ctx, i, plan->pmpaddr[i]))
            return SB_PMP_ERR_CSR;
    if (!io->write_cfg0(io->ctx, plan->pmpcfg0))
        return SB_PMP_ERR_CSR;
    io->fence(io->ctx);

    if (!io->read_cfg0(io->ctx, &value))
        return SB_PMP_ERR_CSR;
    if (value != plan->pmpcfg0)
        return SB_PMP_ERR_READBACK;
    for (unsigned i = 0; i < SB_PMP_ENTRY_COUNT; ++i) {
        if (!io->read_addr(io->ctx, i, &value))
            return SB_PMP_ERR_CSR;
        if (value != plan->pmpaddr[i])
            return SB_PMP_ERR_READBACK;
    }
    return SB_PMP_OK;
}
